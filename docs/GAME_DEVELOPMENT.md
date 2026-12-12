# SD app development

All end-user apps belong on the SD card under /APPS as CYA2 packages. The
firmware contains the OS shell, Settings, and PC serial transfer service only.

CYA2 is a compact 8-byte-instruction stack VM with bounded memory, touch input,
2D drawing, integer arithmetic, branches, timing, and tone output. The
assembler is tools/cya_pack.py. The binary format and current instruction set
are documented in apps/README.md.

The runtime is intentionally shared. Features such as sprite sheets, tilemaps,
fixed-point 3D transforms, sampled audio, MP3 decoding, and Bluetooth A2DP
should be exposed through shared APIs/opcodes so individual SD packages remain
small. Do not add one-off app implementations to main.cpp or compile app
sources into the firmware.

## Hardware limits

The target is an original ESP32-D0WD-V3 with 320x240 SPI TFT and limited SRAM.
Assume no PSRAM and no GPU. Prefer RGB565 sprites, small tiles, fixed-point
math, cached assets, and incremental drawing. SD reads and display writes share
SPI resources; avoid large reads in latency-sensitive frame loops. Bluetooth
A2DP and MP3 are not implemented by the first CYA2 runtime and must be added
as platform services before an MP3-player package can use them.
