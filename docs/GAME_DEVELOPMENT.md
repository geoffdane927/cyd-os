# CYD-OS game development direction

## Current capability

SD apps use the small JSON `.cya` interpreter documented in the main README. Its current actions are `toast`, `counter`, and `open-files`. It is suitable for tiny touch utilities and demonstrations, **not** for making games yet. It does not load native machine code from SD.

## Intended game runtime

The project now includes a native C++ SDK in `include/CydApp.h`. It is the multipurpose route: apps can implement their own game loops, rendering, 3D math, sound synthesis, file formats, music playback, and UI without being constrained to a small JSON action vocabulary. The current OS shell still needs an app dispatcher before it can launch SDK app classes from its own Apps screen. Native apps are compiled as separate Launcher-managed firmware slots; the project does not load arbitrary native binaries from SD.

A bounded 2D bytecode/command VM may still be useful later for portable SD-hosted mini-apps, but it should be an optional layer, not the ceiling of what developers can build.

The VM should expose:
- A fixed 320×240 logical framebuffer using RGB565.
- A frame callback with delta time and a fixed-step update option.
- Touch state (x/y, pressed, released) without blocking the frame loop.
- Rectangles, lines, text, sprite blits, transparent color, and tile-map drawing.
- SD asset loading with a small cache; never reopen/decode the same image every frame.
- A bounded instruction count and memory budget per app so one game cannot starve the OS.
- A home/exit event and clean resource release when an app closes.

## Performance rules for games

- Use dirty rectangles or redraw only changed regions; do not clear and repaint the full display every loop.
- Keep game logic separate from rendering. Update at a capped 30 FPS initially; the 320×240 SPI TFT and shared SD/SPI bus are the real bottlenecks.
- Prefer RGB565 assets, small sprite sheets, and nearest-neighbor blits. Avoid runtime scaling and large alpha blends.
- Cache decoded sprites in PSRAM only if the board actually has PSRAM; this target should assume it does not. Keep RAM use explicit.
- Stream large maps and audio assets from SD in chunks. Avoid loading entire levels into heap.
- Use integer/fixed-point coordinates for hot paths; avoid repeated heap-allocating Arduino `String` operations in frame code.
- Keep SD reads outside the most time-sensitive draw section and avoid simultaneous display/SD transactions on the shared bus.

## Important hardware constraint

The CYD-2432S024R is an original ESP32 board with a 320×240 ILI9341 display. Do not design a game around native USB, PSRAM, a hardware video accelerator, or a high-resolution framebuffer. The game runtime must be measured on the actual clone before promising a frame rate.

## Native game builds

A native C/C++ game can be built into a separate Launcher-managed firmware app, but that is not the same as an SD-hosted `.cya` app. The current project does not yet provide a stable native game SDK or a native executable loader.
