# Native CYD-OS app examples

These examples target the original ESP32 CYD-2432S024R / ESP32-024 board and
use the reusable API in `include/CydApp.h`.

**Important distinction:** the current Launcher integration does not load
arbitrary native executables from the SD card. A native C++ app is compiled
into its own firmware image and installed as a separate Launcher-managed app
slot. It does not replace the Launcher boot manager. The built-in `.cya`
format remains for simple declarative utilities.

## SDK capabilities

- TFT drawing primitives, text and RGB565 colors through `Cyd::display()`
  and the convenience drawing calls.
- Raw XPT2046 touch samples through `Cyd::touchRead()`.
- SD file access through `Cyd::open()`.
- elapsed-time helpers and a non-blocking `CydApp` lifecycle.
- selectable GPIO tone output and ESP32 DAC sample output.
- Full C++ is available for custom math, state machines, parsers, audio
  synthesis, wireframe/low-poly rendering, and application-specific engines.

The SDK intentionally exposes the display and file APIs rather than forcing
apps into a single genre-specific scripting language. Build apps with
`-Os`, avoid heap allocation in frame loops, cache SD assets, and keep
rendering incremental. The ESP32 has no GPU and this board should be treated
as having no PSRAM.

## Hardware notes

- No onboard speaker is guaranteed. Use an external passive piezo/buzzer on a
  GPIO you have verified is safe on your particular board. Do not drive a
  speaker directly from a GPIO; use a suitable transistor/amplifier.
- The ESP32's 8-bit DAC outputs are on GPIO25 and GPIO26. Use an amplifier
  for audio playback. DAC availability and audio quality depend on the exact
  ESP32 variant.
- Touch samples are raw controller coordinates. Apply calibration and
  orientation transforms in the app before using them as screen coordinates.
- The display and SD card share SPI resources on the board. Avoid simultaneous
  transfers and never perform slow SD reads inside a time-critical render pass.

## App structure

Implement a class derived from `CydApp` with `begin()`, `update(dt)`,
`render()`, and optional `end()`. The OS shell currently does not yet have
the app dispatcher needed to load these classes dynamically; this is the
native-app development interface for separately compiled Launcher app images.
