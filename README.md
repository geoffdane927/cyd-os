# CYD-OS

A compact PDA-style environment for the ESP32-024 / CYD-2432S024R: ESP32, 2.4-inch ILI9341 display, XPT2046 resistive touch.

## Design

- Installs as a separate application managed by ESP32 Launcher. It does not replace Launcher, the bootloader, or the partition table.
- Includes a home screen, SD browser, on-device notepad with touch keyboard, four-function calculator, appearance settings, and touch calibration.
- Provides a reusable native C++ app SDK in `include/CydApp.h` for drawing, touch input, SD files, timing, GPIO tone output, and ESP32 DAC output.
- Includes native app examples for a touch Stylophone and a software wireframe 3D cube. Apps can use ordinary C++ for games, instruments, audio tools, visualizers, and utilities.
- Offers three persistent themes: iOS 6-inspired blue/light, Android 1.x-inspired dark/green, and a classic dark theme. Change them from Setup → Next Theme; the selection is saved in ESP32 NVS.
- Built-in Notepad and Calculator now render their screens only when content changes instead of repainting the entire display continuously while idle.
- Provides a Windows USB-serial file manager for SD card transfers over the board's CH340 connection.

## USB limitation

The ESP32-D0WD-V3 on this board does not have native USB device/OTG storage. USB-C connects through a CH340 serial bridge. Windows therefore cannot mount the SD card as a normal drive letter on this hardware. CYD-OS instead implements a serial file protocol; tools/cydos_pc.py lets Windows list, upload, download, create folders, and delete SD files over the same cable.

## Board pin map

This target follows the upstream Launcher CYD-2432S024R board definition:
- ILI9341 display: SCLK 14, MOSI 13, MISO 12, CS 15, DC 2, backlight 27.
- XPT2046 resistive touch: CS 33, IRQ 36, shared display SPI bus.
- SD: CS 5, SCLK 18, MISO 19, MOSI 23.

The app has a four-point touch calibration wizard. Run calibration in Settings, or send the PC utility command shown below if touch alignment makes the Settings button difficult to use. Pin mappings are taken from Launcher, not guessed from a similar CYD model.

## Build

Install PlatformIO Core:

    py -m pip install -U platformio
    pio run -e cyd_2432s024r

The application image is .pio/build/cyd_2432s024r/firmware.bin. This is an app image, not a complete flash image. Do not flash it at address 0x0. Install it through Launcher as a separate app/firmware slot. Check that Launcher has a free app partition large enough before installing; do not erase or repartition the existing Launcher installation.

For USB-only installation, use the official Launcher serial installer from [Launcher/tools/serial_flasher.py](https://raw.githubusercontent.com/bmorcelli/Launcher/main/tools/serial_flasher.py):

    py -m pip install pyserial esptool
    py serial_flasher.py -f .pio/build/cyd_2432s024r/firmware.bin -p COM4 -n CYD-OS

The first install creates a separate Launcher app slot. For a later update of that same CYD-OS slot, use the installer's --overwrite option. Do not use esptool write-flash at address 0x0. The Launcher serial installer transfers only the app image and leaves Launcher itself in place.

## Windows SD manager

Install pyserial:

    py -m pip install pyserial

Close Arduino Serial Monitor or any other program using COM4. With CYD-OS running as the active Launcher app:

    py tools/cydos_pc.py --port COM4 info
    py tools/cydos_pc.py --port COM4 ls /
    py tools/cydos_pc.py --port COM4 put .\myfile.txt /myfile.txt
    py tools/cydos_pc.py --port COM4 get /myfile.txt\n    py tools/cydos_pc.py --port COM4 calibrate\n    py tools/cydos_pc.py --port COM4 put apps/hello.cya /APPS/hello.cya

The default baud rate is 115200.

## App development

There are two distinct app types:

1. **Native C++ apps** use `include/CydApp.h`. They have direct access to the display, raw touch samples, SD files, timers, tone output, DAC output, and unrestricted C++ logic. See `examples/native/` for a Stylophone and a wireframe 3D example. This is the flexible route for games, 3D experiments, music players, synthesizers, and custom tools.
2. **Declarative .cya apps** are small JSON packages stored in `/APPS` on the SD card. They remain useful for simple screens and utilities, but are not a general-purpose programming language.

Native C++ apps are compiled into separate firmware images and installed as separate Launcher-managed app slots. The current OS does **not** dynamically load native code from the SD card; it also does not yet include the native app dispatcher that launches SDK classes from the OS shell. Do not treat the examples as ready-to-install binaries. They are source templates for separately compiled native apps. This avoids pretending an ESP32 can safely execute arbitrary desktop-style binaries from an SD card.

Buildable native examples are included:
```sh
pio run -e native_stylophone
pio run -e native_wireframe3d
pio run -e native_music_player
```
Their images are written to `.pio/build/native_stylophone/firmware.bin`, `.pio/build/native_wireframe3d/firmware.bin`, and `.pio/build/native_music_player/firmware.bin`. Install each as a separate Launcher app slot with the official serial installer, giving each a distinct app name. Do not flash either at address `0x0`. These targets use a small native runner and compile only the selected app source.

The CYD has no GPU. Wireframe and low-poly software 3D are possible; performance-heavy textured 3D is constrained by the ESP32 CPU, 320×240 SPI display, and memory. No onboard speaker is guaranteed; use a suitable external piezo/amplifier on a verified GPIO, or an amplifier connected to the ESP32 DAC. The Stylophone sample uses GPIO26 as a starter tone pin; verify it is free on your clone before connecting hardware.

## SD card and declarative apps

Use a FAT32-formatted SD card. CYD-OS creates /APPS when it mounts the card. Copy .cya packages into that folder.

Example package (apps/hello.cya):

    {
      "name": "Hello CYD",
      "text": "This tiny app is read from the SD card.",
      "button": "Say hello",
      "action": "toast"
    }

Supported starter actions are toast, counter, and open-files. This format is intentionally limited to simple declarative utilities. Use the native C++ SDK for custom rendering, frame loops, game logic, audio synthesis, or media playback.

## Development status

Initial development build; hardware behavior remains unverified. The CI build is being repaired after a framework-library/toolchain linker mismatch. The board pin map comes from the upstream Launcher S024R definition, but display orientation, touch calibration, SD initialization, serial transfers, and native audio output still need bench verification on the individual clone. Theme selection is implemented and persisted.
