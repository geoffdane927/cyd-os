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

## Bluetooth gamepad support

CYD-OS uses Bluepad32 4.2.2 with BTstack on the original dual-mode ESP32.
The pinned integration template keeps Arduino Core 3.2.1 and ESP-IDF 5.4.2,
matching the existing toolchain generation. Xbox Wireless controllers
(models 1708 and 1914) are supported by Bluepad32.

Bluetooth scanning starts automatically at boot. Open **Settings → Bluetooth
gamepad**, then hold the controller's Pair button until its Xbox logo flashes.
The screen reports connected controllers and can restart scanning. Pairing
keys are retained in NVS; CYD-OS does not erase them at startup. Bluepad32's
USB console is disabled so the existing 115200-baud CYD-OS PC file-transfer
protocol continues to own the serial port.

CYA2 apps can poll the controller with `gamepad SLOT FIELD`. Slot 0 is the
first controller. Fields are:

| Field | Value |
|---:|---|
| 0 | Connected (1/0) |
| 1–4 | Left X, left Y, right X, right Y axes (-511..512) |
| 5–6 | Throttle and brake triggers (0..1023) |
| 7–9 | Buttons, D-pad, miscellaneous buttons bitmasks |
| 10 | Controller battery (0..255; 0 means unknown) |
| 11–14 | A, B, X, Y (1/0) |
| 15–16 | LB, RB (1/0) |
| 17–18 | Start, Select/View (1/0) |

The `gamepad_test.asm` app is a small diagnostic. Build it with
`py tools/cya_pack.py apps/gamepad_test.asm gamepad_test.cya` and transfer it
to `/APPS/gamepad_test.cya`.

Mode7 rendering, track editing, and driving physics remain ordinary SD-card
app code. They do not require a native game engine or additional firmware
graphics opcodes.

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

On the first boot after each firmware version change, CYD-OS clears the previous touch calibration and requires a fresh four-point calibration before showing the Home screen. The firmware version is set in the root `CMakeLists.txt` (`project(cyd_os VERSION ...)`); increment it for every new firmware release so the calibration is repeated exactly once on that version. The calibration data and last-calibrated version are stored in NVS, independently of SD-card contents.

The BOOT button (GPIO0, active-low) returns to the Home screen from the file browser, Settings, Wi-Fi screen, keyboard, or a running CYA app. Press briefly; do not hold it while resetting the board.

The standard ESP32-2432S024R pinout does not expose a battery-voltage monitor to the ESP32. GPIO34 is wired to the front light sensor, not the battery. CYD-OS therefore cannot truthfully display battery percentage or five battery-level states on this board revision without a confirmed battery-sense output or an external voltage-monitor circuit. It does not sample GPIO34 as battery voltage.

## Build and install

For a fresh checkout, clone with submodules enabled:

    git clone --recurse-submodules https://github.com/geoffdane927/cyd-os.git
    cd cyd-os

For an existing checkout, initialize/update the pinned libraries with:

    git submodule update --init --recursive

Then build:

    py -m pip install "platformio==6.1.19"
    pio run -e cyd_2432s024r

### Windows build notes

Use a **Git checkout with recursive submodules**, not GitHub's **Download ZIP**
archive. The Bluepad32 integration is a Git submodule, and ZIP downloads omit
its contents. From PowerShell:

    git clone --recurse-submodules https://github.com/geoffdane927/cyd-os.git
    cd cyd-os
    git submodule update --init --recursive

ESP-IDF 5.4.2's Python requirements are not compatible with every Python
release. Use Python 3.11 for the PlatformIO environment (particularly if the
Windows Python launcher defaults to a newer release):

    py -3.11 -m venv .venv
    .venv\Scripts\python.exe -m pip install --upgrade pip
    .venv\Scripts\python.exe -m pip install "platformio==6.1.19"
    .venv\Scripts\pio.exe run -e cyd_2432s024r

If Python 3.11 is not installed, install it and rerun these commands. Do not
try to repair the missing submodule by creating an empty components folder;
the pinned Bluepad32, BTstack, and Arduino component sources are required.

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

CYA2 supports integer arithmetic, branches, touch input, 2D drawing, text,
timing, tone output, random numbers, SD file access, and Bluetooth gamepad
input. It does not include a built-in Mode7 renderer or 3D transform engine;
those can be implemented in external SD-card app code. Bluetooth controller
support is a shared runtime service, not an app embedded in firmware. The original ESP32 has no GPU and no
PSRAM should be assumed. The Bluetooth integration uses the original ESP32's
built-in dual-mode radio and makes no hardware or partition-table changes.
The checked-in `default.csv` is the same default OTA/NVS/SPIFFS partition map
used by the existing Arduino build; it is explicit because ESP-IDF requires
the CSV file to be present in the project. Arbitrary native binaries cannot be executed directly
from SD, so the runtime uses bounded bytecode rather than a native loader.

CI and physical board testing are still required; do not assume a successful
GitHub build proves touch, SD, or Launcher installation on the actual clone.
