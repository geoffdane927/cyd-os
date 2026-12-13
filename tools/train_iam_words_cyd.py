#!/usr/bin/env python3
"""Train the CYD-OS whole-word handwriting CNN/CTC model from IAM Words.

Install: py -m pip install torch pillow numpy
Dataset: IAM Handwriting Database word images plus words.txt annotations.
The exported HNW1 file is copied to /DATA/HANDWRITING.WN on the CYD SD card.
"""
from __future__ import annotations
import argparse
import math
import re
import struct
from pathlib import Path

import numpy as np
from PIL import Image
import torch
from torch import nn
from torch.utils.data import Dataset, DataLoader

WIDTH, HEIGHT, CLASSES, BLANK = 160, 64, 27, 0
LETTERS = re.compile(r"^[A-Za-z]{1,24}$")

class IAMWords(Dataset):
    def __init__(self, annotation_file: Path, image_root: Path):
        self.root = image_root
        self.items = []
        missing = 0
        for line in annotation_file.read_text(encoding="utf-8", errors="replace").splitlines():
            if not line or line.startswith("#"):
                continue
            fields = line.split()
            if len(fields) < 2:
                continue
            word_id, transcription = fields[0], fields[-1]
            if not LETTERS.fullmatch(transcription):
                continue
            pieces = word_id.split("-")
            if len(pieces) < 3:
                continue
            image_path = image_root / pieces[0][:3] / "-".join(pieces[:2]) / (word_id + ".png")
            if not image_path.is_file():
                missing += 1
                continue
            target = [ord(c.lower()) - ord("a") + 1 for c in transcription]
            self.items.append((image_path, target))
        if not self.items:
            raise RuntimeError(f"No IAM word images found under {image_root}; check the extracted image tree and words.txt.")
        print(f"Loaded {len(self.items):,} word images ({missing:,} missing files skipped).")

    def __len__(self):
        return len(self.items)

    def __getitem__(self, index):
        path, target = self.items[index]
        with Image.open(path) as source:
            image = source.convert("L")
            ink = image.point(lambda p: 255 if p < 190 else 0)
            bounds = ink.getbbox()
            canvas = Image.new("L", (WIDTH, HEIGHT), 0)
            if bounds:
                crop = ink.crop(bounds)
                scale = min(156.0 / crop.width, 56.0 / crop.height)
                nw = max(1, min(156, int(round(crop.width * scale))))
                nh = max(1, min(56, int(round(crop.height * scale))))
                crop = crop.resize((nw, nh), Image.Resampling.NEAREST)
                canvas.paste(crop, ((WIDTH - nw) // 2, (HEIGHT - nh) // 2))
        array = (np.asarray(canvas, dtype=np.float32) / 255.0).copy()
        return torch.from_numpy(array[None, :, :]), torch.tensor(target, dtype=torch.long)

def collate(batch):
    images = torch.stack([item[0] for item in batch])
    targets = torch.cat([item[1] for item in batch])
    target_lengths = torch.tensor([len(item[1]) for item in batch], dtype=torch.long)
    input_lengths = torch.full((len(batch),), WIDTH // 2, dtype=torch.long)
    return images, targets, input_lengths, target_lengths

class WordCTC(nn.Module):
    """160x64 bitmap -> 80 time steps -> blank/a-z logits."""
    def __init__(self):
        super().__init__()
        self.conv1 = nn.Conv2d(1, 8, 3, stride=(2, 2), padding=1)
        self.conv2 = nn.Conv2d(8, 16, 3, stride=(2, 1), padding=1)
        self.temporal = nn.Conv1d(16, 32, 5, padding=2)
        self.output = nn.Linear(32, CLASSES)

    def forward(self, x):
        x = torch.relu(self.conv1(x))
        x = torch.relu(self.conv2(x)).mean(dim=2)
        x = torch.relu(self.temporal(x)).transpose(1, 2)
        return self.output(x).log_softmax(dim=2).transpose(0, 1)

def export_hnw1(model: WordCTC, output: Path):
    state = model.cpu().state_dict()
    with output.open("wb") as f:
        f.write(struct.pack("<4sHHH", b"HNW1", WIDTH, HEIGHT, CLASSES))
        for name in ("conv1.weight", "conv1.bias", "conv2.weight", "conv2.bias",
                     "temporal.weight", "temporal.bias", "output.weight", "output.bias"):
            values = state[name].detach().numpy().astype("<f4", copy=False)
            f.write(values.tobytes(order="C"))
    print(f"Exported {output} ({output.stat().st_size:,} bytes)")
    print("Copy to the SD card as /DATA/HANDWRITING.WN")

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--words-txt", required=True, help="IAM words.txt annotation file")
    parser.add_argument("--images-root", required=True, help="extracted IAM words image directory")
    parser.add_argument("--output", default="HANDWRITING.WN")
    parser.add_argument("--epochs", type=int, default=35)
    parser.add_argument("--batch-size", type=int, default=64)
    parser.add_argument("--workers", type=int, default=2)
    parser.add_argument("--learning-rate", type=float, default=0.001)
    parser.add_argument("--seed", type=int, default=1234)
    args = parser.parse_args()
    if args.epochs < 1 or args.batch_size < 1:
        parser.error("--epochs and --batch-size must be positive")

    torch.manual_seed(args.seed)
    dataset = IAMWords(Path(args.words_txt), Path(args.images_root))
    order = torch.randperm(len(dataset)).tolist()
    split = max(1, int(len(order) * 0.95))
    train_set = torch.utils.data.Subset(dataset, order[:split])
    valid_set = torch.utils.data.Subset(dataset, order[split:])
    train_loader = DataLoader(train_set, batch_size=args.batch_size, shuffle=True,
                              num_workers=args.workers, collate_fn=collate)
    valid_loader = DataLoader(valid_set, batch_size=args.batch_size, shuffle=False,
                              num_workers=args.workers, collate_fn=collate) if len(valid_set) else None
    device = torch.device("cuda" if torch.cuda.is_available() else "cpu")
    print(f"Training whole-word CTC model on {device}; {len(train_set):,} train / {len(valid_set):,} validation words.")
    model = WordCTC().to(device)
    optimizer = torch.optim.AdamW(model.parameters(), lr=args.learning_rate)
    criterion = nn.CTCLoss(blank=BLANK, zero_infinity=True)
    best_loss, best_state = float("inf"), None

    for epoch in range(1, args.epochs + 1):
        model.train()
        total, batches = 0.0, 0
        for images, targets, input_lengths, target_lengths in train_loader:
            images, targets = images.to(device), targets.to(device)
            optimizer.zero_grad(set_to_none=True)
            logits = model(images)
            loss = criterion(logits, targets, input_lengths, target_lengths)
            loss.backward()
            torch.nn.utils.clip_grad_norm_(model.parameters(), 5.0)
            optimizer.step()
            total += float(loss.detach().cpu())
            batches += 1
        train_loss = total / max(1, batches)
        valid_loss = train_loss
        if valid_loader:
            model.eval()
            total, batches = 0.0, 0
            with torch.no_grad():
                for images, targets, input_lengths, target_lengths in valid_loader:
                    logits = model(images.to(device))
                    loss = criterion(logits, targets.to(device), input_lengths, target_lengths)
                    total += float(loss.cpu())
                    batches += 1
            valid_loss = total / max(1, batches)
        print(f"Epoch {epoch:02d}/{args.epochs}: train CTC loss={train_loss:.4f}, validation CTC loss={valid_loss:.4f}")
        if math.isfinite(valid_loss) and valid_loss < best_loss:
            best_loss = valid_loss
            best_state = {key: value.detach().cpu().clone() for key, value in model.state_dict().items()}

    if best_state is None:
        raise RuntimeError("Training did not produce a finite model.")
    model.load_state_dict(best_state)
    export_hnw1(model, Path(args.output))

if __name__ == "__main__":
    main()
