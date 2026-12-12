# CYD-OS

A compact PDA-style shell for the ESP32-024 / CYD-2432S024R (320x240 ILI9341,
XPT2046 touch, microSD, CH340 serial).

## Storage model

**The OS firmware is the platform, not the app collection.** Internal flash
contains the bootable CYD-OS shell, Settings, and the USB-serial transfer
service. User applications are stored as binary CYA2 packages on the SD card
under /APPS. Notes, games, drawing tools, music players, and other utilities
must be SD packages; they are not linked into the firmware.

The home screen contains Apps and Settings. The Apps browser lists packages
from /APPS and launches them from SD. Hold the top-left corner for about one
second to return from an app.

## CYA2 app format

CYA2 is a compact, versioned bytecode package. Its 28-byte little-endian
header points to fixed 8-byte instructions and a UTF-8 string pool. Code is
loaded from SD into bounded RAM, with a 32 KiB code limit, 8 KiB string limit,
32 integer variables, up to 128 stack words, and a 1,600-instruction budget
per frame. It is designed for small interactive programs without storing
machine code or per-app firmware in flash.

The packer and assembly examples are in tools/cya_pack.py and apps/*.asm.
Build and transfer a sample:

    py tools/cya_pack.py apps/hello.asm hello.cya
    py tools/cydos_pc.py --port COM4 put hello.cya /APPS/hello.cya

See apps/README.md for the binary layout and instruction reference.

## PC file transfer

The ESP32-D0WD-V3 uses a CH340 USB-serial bridge, not native USB mass storage.
Windows will not get an SD-card drive letter. The PC helper communicates over
the same USB cable:

    py -m pip install pyserial
    py tools/cydos_pc.py --port COM4 info
    py tools/cydos_pc.py --port COM4 ls /
    py tools/cydos_pc.py --port COM4 put hello.cya /APPS/hello.cya
    py tools/cydos_pc.py --port COM4 get /APPS/hello.cya
    py tools/cydos_pc.py --port COM4 calibrate

Close Arduino Serial Monitor before using the PC tool. Default baud is 115200.

## Board pin map

- ILI9341: SCLK 14, MOSI 13, MISO 12, CS 15, DC 2, backlight 27.
- XPT2046: CS 33, IRQ 36, shared display SPI.
- SD: CS 5, SCLK 18, MISO 19, MOSI 23.

The map follows the ESP32 Launcher CYD-2432S024R definition. Touch calibration
is saved in NVS. SD should be FAT32.

## Build and install

    py -m pip install -U platformio
    pio run -e cyd_2432s024r

Firmware output: .pio/build/cyd_2432s024r/firmware.bin. Keep ESP32 Launcher
installed. Do not write this app image at address 0x0 or repartition flash
without checking the Launcher's current slot layout. Install only into a
Launcher-managed app slot with enough free space.

## Current runtime scope

CYA2 currently supports integer arithmetic, branches, touch input, 2D drawing,
text, timing, tone output, and random numbers. It does not yet implement
Bluetooth A2DP, MP3 decoding, sprite/tilemap loading, floating-point math, or
3D transforms. Those are shared-runtime features to add once the compact
external-app foundation is verified. The original ESP32 has no GPU and no
PSRAM should be assumed. Arbitrary native binaries cannot be executed directly
from SD, so the runtime uses bounded bytecode rather than a native loader.

CI and physical board testing are still required; do not assume a successful
GitHub build proves touch, SD, or Launcher installation on the actual clone.
