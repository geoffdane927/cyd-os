#!/usr/bin/env python3
"""USB serial SD-card manager for CYD-OS and CH340-based CYD boards."""
import argparse
import os
import sys
import time
import serial

BAUD = 115200

def read_line(port, timeout=8):
    end = time.time() + timeout
    while time.time() < end:
        line = port.readline()
        if line:
            return line.decode("utf-8", "replace").strip()
    raise TimeoutError("No response. Check the COM port and close other serial monitors.")

def connect(port_name):
    port = serial.Serial(port_name, BAUD, timeout=0.25, write_timeout=10)
    time.sleep(1.8)
    port.reset_input_buffer()
    port.write(b"CYDOS HELLO\n")
    end = time.time() + 8
    while time.time() < end:
        line = port.readline().decode("utf-8", "replace").strip()
        if line == "CYDOS/1 READY":
            return port
    port.close()
    raise RuntimeError("CYD-OS did not answer. It must be running as the active Launcher app.")

def command(port, text):
    port.write((text + "\n").encode("utf-8"))
    return read_line(port)

def main():
    parser = argparse.ArgumentParser(description="Browse and transfer CYD-OS SD files over USB serial.")
    parser.add_argument("--port", required=True, help="Windows COM port, e.g. COM4")
    subs = parser.add_subparsers(dest="cmd", required=True)
    subs.add_parser("info")
    ls = subs.add_parser("ls"); ls.add_argument("path", nargs="?", default="/")
    get = subs.add_parser("get"); get.add_argument("remote"); get.add_argument("local", nargs="?")
    put = subs.add_parser("put"); put.add_argument("local"); put.add_argument("remote")
    mkdir = subs.add_parser("mkdir"); mkdir.add_argument("path")
    delete = subs.add_parser("delete"); delete.add_argument("path")\n    subs.add_parser("calibrate")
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
                print(("DIR  " if kind == "D" else "FILE ") + name + ("" if kind == "D" else "  " + size + " bytes"))
        elif args.cmd == "get":
            port.write(("GET " + args.remote + "\n").encode()); port.flush()
            header = read_line(port)
            if not header.startswith("DATA "): raise RuntimeError(header)
            remaining = int(header.split()[1])
            local = args.local or os.path.basename(args.remote)
            with open(local, "wb") as output:
                while remaining:
                    chunk = port.read(min(4096, remaining))
                    if not chunk: raise TimeoutError("Download stalled before all bytes arrived.")
                    output.write(chunk); remaining -= len(chunk)
            if read_line(port) != "DONE": raise RuntimeError("Missing transfer terminator")
            print("Downloaded to " + local)
        elif args.cmd == "put":
            size = os.path.getsize(args.local)
            port.write(("PUT " + args.remote + " " + str(size) + "\n").encode()); port.flush()
            if read_line(port) != "READY": raise RuntimeError("Device refused upload")
            with open(args.local, "rb") as source:
                while True:
                    chunk = source.read(1024)
                    if not chunk: break
                    port.write(chunk)
            result = read_line(port, 45)
            if result != "OK": raise RuntimeError(result)
            print("Uploaded " + str(size) + " bytes")
        elif args.cmd == "mkdir":
            print(command(port, "MKDIR " + args.path))
        elif args.cmd == "delete":
            print(command(port, "DELETE " + args.path))
        elif args.cmd == "calibrate":
            port.write(b"CALIBRATE\\n"); port.flush()
            print(read_line(port, timeout=140))
    finally:
        port.close()

if __name__ == "__main__":
    try: main()
    except Exception as exc:
        print("ERROR: " + str(exc), file=sys.stderr)
        sys.exit(1)
