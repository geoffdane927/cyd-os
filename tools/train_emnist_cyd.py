#!/usr/bin/env python3
"""Train a tiny EMNIST Letters model and export /DATA/HANDWRITING.NN for CYD-OS.

Dependencies: Python 3.10+ and NumPy (pip install numpy)
The output is a small quantized 16x16 -> 64 -> 26 model.
"""
from __future__ import annotations
import argparse
import gzip
import math
import os
import struct
import sys
import numpy as np

MAGIC_IMAGES = 2051
MAGIC_LABELS = 2049
SIDE = 16
HIDDEN = 64
CLASSES = 26

def read_idx_images(path: str) -> np.ndarray:
    with gzip.open(path, "rb") as f:
        header = f.read(16)
        if len(header) != 16:
            raise ValueError(f"{path}: truncated IDX image header")
        magic, count, rows, cols = struct.unpack(">IIII", header)
        if magic != MAGIC_IMAGES or rows != 28 or cols != 28:
            raise ValueError(f"{path}: expected EMNIST IDX images (magic 2051, 28x28)")
        raw = f.read()
    expected = count * rows * cols
    if len(raw) != expected:
        raise ValueError(f"{path}: expected {expected} image bytes, got {len(raw)}")
    # EMNIST's stored rasters are transposed; transpose each glyph to upright.
    return np.frombuffer(raw, dtype=np.uint8).reshape(count, rows, cols).transpose(0, 2, 1).copy()

def read_idx_labels(path: str) -> np.ndarray:
    with gzip.open(path, "rb") as f:
        header = f.read(8)
        if len(header) != 8:
            raise ValueError(f"{path}: truncated IDX label header")
        magic, count = struct.unpack(">II", header)
        if magic != MAGIC_LABELS:
            raise ValueError(f"{path}: expected IDX label magic 2049")
        raw = f.read()
    if len(raw) != count:
        raise ValueError(f"{path}: expected {count} labels, got {len(raw)}")
    labels = np.frombuffer(raw, dtype=np.uint8).copy()
    if labels.size and (labels.min() < 1 or labels.max() > 26):
        raise ValueError("Labels are not EMNIST Letters 1..26. Use the letters split.")
    return labels.astype(np.int64) - 1

def normalize16(bitmap: np.ndarray) -> np.ndarray:
    """Mirror the firmware's second-pass handwritingNormalize() operation."""
    ys, xs = np.nonzero(bitmap)
    result = np.zeros((16, 16), dtype=np.float32)
    if xs.size == 0:
        return result
    x0, x1 = int(xs.min()), int(xs.max())
    y0, y1 = int(ys.min()), int(ys.max())
    bw, bh = x1 - x0 + 1, y1 - y0 + 1
    tw = max(1, (bw * 14) // max(bw, bh))
    th = max(1, (bh * 14) // max(bw, bh))
    ox, oy = (16 - tw) // 2, (16 - th) // 2
    ink_y, ink_x = np.nonzero(bitmap[y0:y1 + 1, x0:x1 + 1])
    result[oy + (ink_y * th) // bh, ox + (ink_x * tw) // bw] = 1.0
    return result

def to_cyd_16x16(images: np.ndarray, threshold: int = 48) -> np.ndarray:
    """Match firmware's 16x16 binary, aspect-preserving, centered glyph format."""
    out = np.zeros((len(images), 256), dtype=np.float32)
    for i, image in enumerate(images):
        ys, xs = np.nonzero(image > threshold)
        if xs.size == 0:
            continue
        x0, x1 = int(xs.min()), int(xs.max())
        y0, y1 = int(ys.min()), int(ys.max())
        bw, bh = x1 - x0 + 1, y1 - y0 + 1
        tw = max(1, (bw * 14) // max(bw, bh))
        th = max(1, (bh * 14) // max(bw, bh))
        ox, oy = (16 - tw) // 2, (16 - th) // 2
        crop = image[y0:y1 + 1, x0:x1 + 1] > threshold
        ink_y, ink_x = np.nonzero(crop)
        dst_x = ox + (ink_x * tw) // bw
        dst_y = oy + (ink_y * th) // bh
        canvas = np.zeros((16, 16), dtype=np.float32)
        canvas[dst_y, dst_x] = 1.0
        # The firmware normalizes the cropped word glyph again before inference.
        canvas = normalize16(canvas)
        out[i] = canvas.reshape(256)
    return out

def one_hot(y: np.ndarray) -> np.ndarray:
    a = np.zeros((len(y), CLASSES), dtype=np.float32)
    a[np.arange(len(y)), y] = 1.0
    return a

def train_model(x: np.ndarray, y: np.ndarray, epochs: int, batch: int,
                learning_rate: float, seed: int):
    rng = np.random.default_rng(seed)
    n = x.shape[0]
    perm = rng.permutation(n)
    split = max(1, int(n * 0.90))
    tr, va = perm[:split], perm[split:]
    xt, yt = x[tr], y[tr]
    xv, yv = x[va], y[va]
    w1 = (rng.standard_normal((256, HIDDEN), dtype=np.float32) * math.sqrt(2 / 256)).astype(np.float32)
    b1 = np.zeros(HIDDEN, dtype=np.float32)
    w2 = (rng.standard_normal((HIDDEN, CLASSES), dtype=np.float32) * math.sqrt(2 / HIDDEN)).astype(np.float32)
    b2 = np.zeros(CLASSES, dtype=np.float32)
    params = [w1, b1, w2, b2]
    m = [np.zeros_like(p) for p in params]
    v = [np.zeros_like(p) for p in params]
    step = 0

    for epoch in range(1, epochs + 1):
        order = rng.permutation(len(xt))
        total_loss = 0.0
        for start in range(0, len(order), batch):
            ids = order[start:start + batch]
            xb, yb = xt[ids], yt[ids]
            z1 = xb @ w1 + b1
            h = np.maximum(z1, 0.0)
            logits = h @ w2 + b2
            logits -= logits.max(axis=1, keepdims=True)
            probs = np.exp(logits)
            probs /= probs.sum(axis=1, keepdims=True)
            total_loss += float(-np.log(np.maximum(probs[np.arange(len(ids)), yb], 1e-9)).sum())
            probs[np.arange(len(ids)), yb] -= 1.0
            probs /= len(ids)
            gw2 = h.T @ probs
            gb2 = probs.sum(axis=0)
            gh = probs @ w2.T
            gh[z1 <= 0] = 0
            gw1 = xb.T @ gh
            gb1 = gh.sum(axis=0)
            grads = [gw1, gb1, gw2, gb2]
            step += 1
            for j, (p, g) in enumerate(zip(params, grads)):
                m[j] = 0.9 * m[j] + 0.1 * g
                v[j] = 0.999 * v[j] + 0.001 * (g * g)
                mh = m[j] / (1.0 - 0.9 ** step)
                vh = v[j] / (1.0 - 0.999 ** step)
                p -= learning_rate * mh / (np.sqrt(vh) + 1e-8)
        val_acc = accuracy(xv, yv, w1, b1, w2, b2) if len(yv) else accuracy(xt, yt, w1, b1, w2, b2)
        print(f"Epoch {epoch:02d}/{epochs}: loss={total_loss / len(xt):.4f}, validation accuracy={val_acc * 100:.2f}%")
    return w1, b1, w2, b2

def accuracy(x, y, w1, b1, w2, b2) -> float:
    correct = 0
    for start in range(0, len(x), 1024):
        xb = x[start:start + 1024]
        h = np.maximum(xb @ w1 + b1, 0.0)
        pred = np.argmax(h @ w2 + b2, axis=1)
        correct += int(np.sum(pred == y[start:start + 1024]))
    return correct / max(1, len(y))

def export_model(path: str, w1, b1, w2, b2):
    # Per-layer symmetric int8 weight quantization; biases remain float32.
    s1 = max(float(np.max(np.abs(w1))) / 127.0, 1e-9)
    s2 = max(float(np.max(np.abs(w2))) / 127.0, 1e-9)
    q1 = np.clip(np.rint(w1 / s1), -127, 127).astype(np.int8)
    q2 = np.clip(np.rint(w2 / s2), -127, 127).astype(np.int8)
    with open(path, "wb") as f:
        f.write(struct.pack("<4sHHHff", b"HNN1", 256, HIDDEN, CLASSES, s1, s2))
        f.write(np.asarray(b1, dtype="<f4").tobytes())
        f.write(np.asarray(b2, dtype="<f4").tobytes())
        f.write(q1.tobytes(order="C"))
        f.write(q2.tobytes(order="C"))
    print(f"Exported {path}: {os.path.getsize(path):,} bytes")
    print("Copy this file to the SD card as /DATA/HANDWRITING.NN")

def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--images", required=True, help="emnist-letters-train-images-idx3-ubyte.gz")
    ap.add_argument("--labels", required=True, help="emnist-letters-train-labels-idx1-ubyte.gz")
    ap.add_argument("--test-images", help="optional EMNIST test image gzip")
    ap.add_argument("--test-labels", help="optional EMNIST test label gzip")
    ap.add_argument("--output", default="HANDWRITING.NN")
    ap.add_argument("--epochs", type=int, default=18)
    ap.add_argument("--batch-size", type=int, default=256)
    ap.add_argument("--learning-rate", type=float, default=0.002)
    ap.add_argument("--seed", type=int, default=1234)
    args = ap.parse_args()
    if args.epochs < 1 or args.batch_size < 1:
        ap.error("--epochs and --batch-size must be positive")
    print("Reading EMNIST IDX files...")
    images = read_idx_images(args.images)
    labels = read_idx_labels(args.labels)
    if len(images) != len(labels):
        raise ValueError("Training image and label counts do not match")
    print(f"Loaded {len(images):,} glyphs. Preparing 16x16 CYD inputs...")
    x = to_cyd_16x16(images)
    del images
    print(f"Training tiny MLP: 256 -> {HIDDEN} -> {CLASSES}")
    w1, b1, w2, b2 = train_model(x, labels, args.epochs, args.batch_size,
                                  args.learning_rate, args.seed)
    print(f"Training-set accuracy: {accuracy(x, labels, w1, b1, w2, b2) * 100:.2f}%")
    if args.test_images and args.test_labels:
        txi = read_idx_images(args.test_images)
        tyi = read_idx_labels(args.test_labels)
        if len(txi) != len(tyi):
            raise ValueError("Test image and label counts do not match")
        tx = to_cyd_16x16(txi)
        print(f"Test accuracy: {accuracy(tx, tyi, w1, b1, w2, b2) * 100:.2f}%")
    export_model(args.output, w1, b1, w2, b2)

if __name__ == "__main__":
    try:
        main()
    except Exception as exc:
        print(f"ERROR: {exc}", file=sys.stderr)
        raise
