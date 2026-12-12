# Native CYD-OS app examples

The actual buildable app sources live in `src/native_apps/` and use the reusable API in `include/CydApp.h`. These are compiled as independent Launcher app images, not loaded from the SD card.

From the repository root:

```sh
pio run -e native_stylophone
pio run -e native_wireframe3d
pio run -e native_music_player
```

- `native_stylophone`: touch-controlled eight-note instrument using a selectable GPIO tone output.
- `native_wireframe3d`: animated software-rendered rotating 3D cube.
- `native_music_player`: plays `/music.wav` from SD through GPIO25 DAC. The WAV must be unsigned 8-bit, mono, 8 kHz PCM with a standard 44-byte header. Connect GPIO25 to an audio amplifier; never connect a speaker directly.

Each image is placed in `.pio/build/<environment>/firmware.bin`. Install each with the Launcher serial installer as a distinct app slot; never flash an app image at address `0x0`.

The SDK offers TFT drawing, calibrated touch coordinates (when the OS calibration is saved in NVS), SD file access, timing, GPIO tone output, DAC output, and a C++ app lifecycle. It is intentionally not restricted to one genre: native code can implement custom 2D games, low-poly or wireframe 3D, instruments, audio players, sequencers, visualizers, and utilities.

The current CYD-2432S024R has no GPU and should be treated as having no PSRAM. Textured 3D and high-quality audio are limited by the ESP32 CPU, SPI display, and DAC. These are starter examples, not claims of desktop-class performance.
