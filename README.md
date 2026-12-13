# CYD-OS

A compact PDA-style shell for the ESP32-024 / CYD-2432S024R (320x240 ILI9341,
XPT2046 touch, microSD, CH340 serial).

## Storage model

**The OS firmware is the platform, not the app collection.** Internal flash
contains the bootable CYD-OS shell, Settings, and the USB-serial transfer
service. User applications are stored as binary CYA2 packages on the SD card
under /APPS. Notes, games, drawing tools, music players, and other utilities
must be SD packages; they are not linked into the firmware.

The home screen contains Apps and Settings. The firmware includes only the
compact default iOS 6-style theme; alternate built-in themes and their palette
selection code have been removed to reduce firmware size. The Apps browser
lists packages from /APPS and launches them from SD. Hold the top-left corner
for about one second to return from an app.

## CYA2 app format

CYA2 is a compact, versioned bytecode package. Its 28-byte little-endian
header points to fixed 8-byte instructions and a UTF-8 string pool. Code is
loaded from SD into bounded RAM, with a 32 KiB code limit, 8 KiB string limit,
32 integer variables, up to 128 stack words, and a 1,600-instruction budget
per frame. It is designed for small interactive programs without storing
machine code or per-app firmware in flash.

The packer and assembly examples are in tools/cya_pack.py and apps/*.asm. The CYA2 runtime exposes a bounded SD-card file API and a shared on-screen QWERTY keyboard, so apps can accept text input without embedding their own keyboard UI.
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

The BOOT button (GPIO0, active-low) returns to the Home screen from the file browser, Settings, Wi-Fi screen, keyboard, or a running CYA app. Press briefly; do not hold it while resetting the board.

The standard ESP32-2432S024R pinout does not expose a battery-voltage monitor to the ESP32. GPIO34 is wired to the front light sensor, not the battery. CYD-OS therefore cannot truthfully display battery percentage or five battery-level states on this board revision without a confirmed battery-sense output or an external voltage-monitor circuit. It does not sample GPIO34 as battery voltage.

## Build and install

    py -m pip install -U platformio
    pio run -e cyd_2432s024r

Firmware output: .pio/build/cyd_2432s024r/firmware.bin.

### Install through Launcher over USB (preserves Launcher)

This procedure is for **bmorcelli's ESP32 Launcher**, with its serial
`flash firmware` command enabled. It installs CYD-OS as a separate Launcher
app slot; it does not write a bootloader or partition table.

1. Boot the CYD into Launcher and connect it to the PC with a data-capable USB
   cable. In Windows Device Manager, note the CH340 COM port.
2. Open a serial terminal at 115200 baud and enter `help`. Confirm the
   Launcher lists `flash firmware`. Close the terminal afterward.
3. In the repository folder, install the host tools:

       py -m pip install -U platformio esptool pyserial

4. Build CYD-OS:

       pio run -e cyd_2432s024r

5. Download Launcher's `tools/serial_flasher.py` from
   https://raw.githubusercontent.com/bmorcelli/Launcher/main/tools/serial_flasher.py
   and save it in this repository folder.
6. Flash CYD-OS as a new app slot (replace COM4 with your port):

       py serial_flasher.py -f .pio/build/cyd_2432s024r/firmware.bin -p COM4 -n CYD-OS

7. Wait for the tool to report success. Launcher will reboot into CYD-OS.
   To update that same installed CYD-OS slot later, add `--overwrite` to the
   command in step 6.

**Do not** use `esptool write-flash`, `erase-flash`, or PlatformIO's
`upload` target for this Launcher-preserving procedure. Do not send the
firmware to address `0x0`, and do not flash a partition table or bootloader.
If your Launcher does not show `flash firmware` in `help`, stop here: this
serial-flasher method is not supported by that installed Launcher version.
Use its own app-install method instead; never guess a flash offset.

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
