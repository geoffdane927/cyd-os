#!/usr/bin/env python3
"""USB-serial SD-card manager for CYD-OS / CH340 boards."""
import argparse
import os
import sys
import time
import serial

BAUD = 115200

def read_line(port, timeout=8):
    deadline = time.time() + timeout
    while time.time() < deadline:
        line = port.readline()
        if line:
            return line.decode("utf-8", "replace").strip()
    raise TimeoutError("No response; check COM port and close other serial monitors.")

def connect(port_name):
    port = serial.Serial(port_name, BAUD, timeout=0.25, write_timeout=15)
    # Opening a CH340 serial port may reset the ESP32. Retry the handshake
    # rather than assuming the boot process always finishes within 1.8 seconds.
    time.sleep(1.8)
    deadline = time.monotonic() + 10
    while time.monotonic() < deadline:
        port.write(b"CYDOS HELLO\n")
        port.flush()
        attempt_end = time.monotonic() + 0.8
        while time.monotonic() < attempt_end:
            line = port.readline().decode("utf-8", "replace").strip()
            if line == "CYDOS/1 READY":
                return port
        time.sleep(0.2)
    port.close()
    raise RuntimeError("CYD-OS did not answer. It must be running in Launcher.")

def command(port, value):
    port.write((value + "\n").encode("utf-8"))
    port.flush()
    return read_line(port)

def send_all(port, data):
    view = memoryview(data)
    sent = 0
    while sent < len(view):
        n = port.write(view[sent:])
        if not n:
            raise TimeoutError("Serial upload stalled.")
        sent += n

def main():
    parser = argparse.ArgumentParser(description="Transfer SD-card files over USB serial.")
    parser.add_argument("--port", required=True, help="COM port, e.g. COM4")
    sub = parser.add_subparsers(dest="cmd", required=True)
    sub.add_parser("info")
    ls = sub.add_parser("ls"); ls.add_argument("path", nargs="?", default="/")
    get = sub.add_parser("get"); get.add_argument("remote"); get.add_argument("local", nargs="?")
    put = sub.add_parser("put"); put.add_argument("local"); put.add_argument("remote")
    mkdir = sub.add_parser("mkdir"); mkdir.add_argument("path")
    delete = sub.add_parser("delete"); delete.add_argument("path")
    sub.add_parser("calibrate")
    args = parser.parse_args()
    port = connect(args.port)
    try:
        if args.cmd == "info":
            print(command(port, "INFO"))
        elif args.cmd == "ls":
            port.write(("LIST " + args.path + "\n").encode()); port.flush()
            while True:
                line = read_line(port)
                if line == ".": break
                if line.startswith("ERR "): raise RuntimeError(line)
                kind, name, size = line.split("\t", 2)
                print(("DIR  " if kind == "D" else "FILE ") + name +
                      ("" if kind == "D" else "  " + size + " bytes"))
        elif args.cmd == "get":
            port.write(("GET " + args.remote + "\n").encode()); port.flush()
            header = read_line(port)
            if not header.startswith("DATA "): raise RuntimeError(header)
            remaining = int(header.split()[1])
            local = args.local or os.path.basename(args.remote)
            with open(local, "wb") as out:
                while remaining:
                    chunk = port.read(min(4096, remaining))
                    if not chunk: raise TimeoutError("Download stalled.")
                    out.write(chunk); remaining -= len(chunk)
            if read_line(port) != "DONE": raise RuntimeError("Missing DONE marker.")
            print("Downloaded " + local)
        elif args.cmd == "put":
            size = os.path.getsize(args.local)
            port.write(("PUT " + args.remote + " " + str(size) + "\n").encode()); port.flush()
            response = read_line(port)
            if response != "READY": raise RuntimeError(response)
            with open(args.local, "rb") as src:
                while True:
                    chunk = src.read(1024)
                    if not chunk: break
                    send_all(port, chunk)
            result = read_line(port, 60)
            if result != "OK": raise RuntimeError(result)
            print("Uploaded " + str(size) + " bytes")
        elif args.cmd == "mkdir":
            print(command(port, "MKDIR " + args.path))
        elif args.cmd == "delete":
            print(command(port, "DELETE " + args.path))
        elif args.cmd == "calibrate":
            port.write(b"CALIBRATE\n"); port.flush()
            print(read_line(port, timeout=140))
    finally:
        port.close()

if __name__ == "__main__":
    try: main()
    except Exception as exc:
        print("ERROR: " + str(exc), file=sys.stderr)
        sys.exit(1)
