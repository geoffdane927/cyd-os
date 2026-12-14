## CYA2 compatibility and CYA3 performance settings

The original **CYA2** package format remains supported unchanged. Existing
version-2 packages continue to run with the original 1,600-instruction-per-frame
limit and 16 ms frame pacing.

New packages can opt into the **CYA3** extended header by placing settings at
the very top of the assembly source, before labels or instructions:

```asm
.speed 8000
.option fastdraw
.option uncapped
```

- `.speed N` sets the maximum VM instructions executed per frame (1–12000).
  It increases the amount of game logic allowed each frame; it does not change
  the speed of an individual instruction. Default: 1,600.
- `.option fastdraw` wraps the frame's drawing commands in a shared TFT write
  transaction to reduce SPI transaction overhead. Disabled by default.
- `.option uncapped` removes the default 16 ms frame delay. The runtime still
  yields to FreeRTOS each frame so Bluetooth and OS services can run. Disabled
  by default.

A CYA3 header is emitted only when at least one setting is specified. Omitted
settings retain their old behavior. The firmware accepts both CYA2 and CYA3,
so old SD-card apps remain usable without rebuilding.

---

# SD-hosted applications

Apps are binary CYA2 packages stored in `/APPS` on the FAT32 card. App code
and assets are not linked into the firmware. These games run inside the existing
CYA2 virtual machine; installing them does not require reflashing CYD-OS.

## Included apps

| Source | App | Description |
|---|---|---|
| `hello.asm` | Hello | Basic runtime example. |
| `file_demo.asm` | SD File Demo | Creates a text file on the SD card, writes four bytes, reopens it, and draws the bytes back on screen. |
| `notepad.asm` | Notepad | SD-backed text notepad using the shared on-screen keyboard. |
| `touch_paint.asm` | Touch Paint | Simple touch drawing example. |
| `line_paint.asm` | Line Paint | Continuous line strokes, 9 ink colors, a white eraser, and clear-canvas button. |
| `tap_rush.asm` | Tap Rush | 30-second target-tapping score game. |
| `dodge_drop.asm` | Dodge Drop | Drag the paddle horizontally to dodge falling blocks. |
| `starfall_defender.asm` | Starfall Defender | Auto-firing space shooter: steer your ship, destroy two descending drones, build a score, and survive with three hull points. |
| `breakout_deluxe.asm` | Breakout Deluxe | Paddle-and-ball brick breaker with six destructible blocks, lives, score, and progressively faster levels. |
| `dungeon_shift.asm` | Dungeon Shift | Turn-based dungeon crawler: navigate a grid, collect a key and healing potion, evade a pursuing slime, and reach the exit. |
| `pong_classic.asm` | Pong Classic | Touch-controlled Pong with randomized paddle-hit angles, a slower and deliberately beatable CPU, and a steady non-flashing court; first to five points wins. |
| `fruit_slice.asm` | Fruit Slice | Swipe through randomly sized waves of one to three hollow, randomly colored fruit outlines; bombs remain solid black, are harmless if they fall, and end the game if sliced. |
| `gamepad_test.asm` | Gamepad Test | Bluetooth controller diagnostic showing connection state and left-stick axes. |\n| `mode7_racer.asm` | Mode 7 Racer | Touchscreen track editor with SD-card track saving, perspective Mode 7 driving, Xbox Bluetooth controller support, and touch fallback controls. |

## Build and transfer on Windows

Run these commands from the repository root (replace COM4 with your CYD's port).
Each command builds a standalone `.cya` package and copies it to the SD card. The notepad requires the updated firmware containing the shared keyboard opcode.

```bat
py tools\cya_pack.py apps\line_paint.asm line_paint.cya
py tools\cydos_pc.py --port COM4 put line_paint.cya /APPS/line_paint.cya

py tools\cya_pack.py apps\file_demo.asm file_demo.cya
py tools\cydos_pc.py --port COM4 put file_demo.cya /APPS/file_demo.cya

py tools\cya_pack.py apps\notepad.asm notepad.cya
py tools\cydos_pc.py --port COM4 put notepad.cya /APPS/notepad.cya

py tools\cya_pack.py apps\tap_rush.asm tap_rush.cya
py tools\cydos_pc.py --port COM4 put tap_rush.cya /APPS/tap_rush.cya

py tools\cya_pack.py apps\dodge_drop.asm dodge_drop.cya
py tools\cydos_pc.py --port COM4 put dodge_drop.cya /APPS/dodge_drop.cya

py tools\cya_pack.py apps\starfall_defender.asm starfall_defender.cya
py tools\cydos_pc.py --port COM4 put starfall_defender.cya /APPS/starfall_defender.cya

py tools\cya_pack.py apps\breakout_deluxe.asm breakout_deluxe.cya
py tools\cydos_pc.py --port COM4 put breakout_deluxe.cya /APPS/breakout_deluxe.cya

py tools\cya_pack.py apps\dungeon_shift.asm dungeon_shift.cya
py tools\cydos_pc.py --port COM4 put dungeon_shift.cya /APPS/dungeon_shift.cya

py tools\cya_pack.py apps\mode7_racer.asm mode7_racer.cya
py tools\cydos_pc.py --port COM4 put mode7_racer.cya /APPS/mode7_racer.cya
```

Open the CYD-OS Apps browser and tap an app to launch it. Hold the top-left
corner of an app for about one second to return to CYD-OS.

## Package/runtime reference

CYA2 uses a 28-byte little-endian header and fixed 8-byte instructions. The
string pool is NUL-terminated UTF-8. Code is capped at 32 KiB, strings at 8 KiB,
stack at 128 32-bit words, and each frame executes at most 1,600 instructions.
The packer defaults to a 64-word stack.

Assembly operations:
`push`, `load`, `store`, `add`, `sub`, `mul`, `div`, `mod`, `eq`,
`lt`, `gt`, `jmp`, `jz`, `dup`, `drop`, `clear`, `pixel`, `line`,
`fillrect`, `rect`, `circle`, `text`, `touch`, `wait`, `tone`,
`random`, `time`, `glyphtext` (draw one ASCII character), `gamepad SLOT FIELD`, `fileopen`, `fileread`, `filewrite`, `fileclose`, `filesize`, `fileseek`, `fileexists`, `filedelete`, `filemkdir`, `fileflush`, `canvasclear`, `canvasline`, `canvasdraw`, `bmpsave`, `bmpopen`, `keyboard`, `mapreset`, `mapline`, `mapdraw`, `mapsave`, `mapload`, `mode7`, `mode7drive`, `mode7reset`, and `end`.

Drawing arguments are pushed in natural order and popped in reverse:
`pixel(x,y,color)`, `line(x0,y0,x1,y1,color)`,
`fillrect/rect(x,y,width,height,color)`, and `circle(x,y,radius,color)`.
The `touch` instruction pushes x, y, down, pressed; store these in reverse
order into variables 0, 1, 2, 3.


## Shared on-screen keyboard

Any CYA2 app can open the OS-provided QWERTY keyboard:

```asm
keyboard "/DATA/INPUT.TXT"
store 7
```

The keyboard preloads the target file if it exists, supports lowercase and
one-shot Shift, Space, period, hyphen, Backspace, Cancel, and OK, and accepts
up to 120 characters. It returns 1 when OK saves the text to the selected SD
path, or 0 when the user cancels or the file operation fails. The keyboard is
part of the shared firmware runtime; apps do not need to include keyboard
drawing or touch-handling code. The parent directory is created for /DATA
when needed.

The notepad.asm filename is retained for compatibility with existing
app-install instructions, but it is now a simple notepad using
/DATA/NOTEPAD.TXT. No handwriting model, samples, dictionary, or training
data is used.
## App file access

CYA2 apps can now use the SD card directly without a PC transfer or firmware-specific app code. Paths are absolute (for example, `/DATA/notes.txt`) and must not contain `..` or backslashes. Create the parent directory first with `filemkdir`; it creates one directory level.

- `fileopen "/path" read|write|append`: open one file; pushes 1 on success, 0 on failure. `write` replaces/truncates the file; `append` adds to its end. Opening another file closes the previous app file.
- `fileread`: pushes the next byte (0–255), or -1 at end of file / on failure.
- `filewrite`: pops a value, writes its low 8 bits, then pushes 1 on success or 0 on failure.
- `filesize`: pushes the open file's byte size, or -1 if no file is open.
- `fileseek`: pops an absolute byte offset from the start and pushes 1 on success, 0 on failure.
- `fileflush`: flushes the open file and pushes 1 if a file is open, otherwise 0.
- `fileclose`: flushes and closes the current file.
- `fileexists "/path"`, `filedelete "/path"`, `filemkdir "/path"`: each pushes 1 on success / true and 0 otherwise.

Only one app file handle is open at a time. File data is byte-oriented; encode text as UTF-8 bytes yourself. To avoid an accidental runaway app filling the card, each app launch is limited to 512 KiB of successful writes. Files remain on the SD card after the app exits. The OS closes any still-open app file automatically when the app exits.

## Line Paint BMP files

Line Paint now draws on an off-screen 320x176 RGB565 canvas and displays it below the toolbar. SAVE writes `/DATA/LINEPAINT.BMP`; OPEN reloads that file. The BMP is standard uncompressed 24-bit Windows BMP, 320x176 pixels. The importer accepts 24-bit BI_RGB BMP files with a 320x176 image (top-down or bottom-up). Other sizes, bit depths, or compression formats are rejected. Transfer or retrieve drawings over USB serial with the PC tool, for example:

```bat
py tools\\cydos_pc.py --port COM4 get /DATA/LINEPAINT.BMP
py tools\\cydos_pc.py --port COM4 put my_picture.bmp /DATA/LINEPAINT.BMP
```

The CYA2 canvas operations are `canvasclear COLOR`, `canvasline` (five stack arguments: x0,y0,x1,y1,color), and `canvasdraw`. `bmpsave "/path.bmp"` and `bmpopen "/path.bmp"` operate on the 320x176 canvas and push 1 on success or 0 on failure.



## Bluetooth gamepad input

The `gamepad SLOT FIELD` instruction pushes one signed 32-bit value. Slot 0
is the first connected controller. Field values:

| Field | Meaning |
|---:|---|
| 0 | Connected (1/0) |
| 1, 2 | Left stick X/Y (-511..512) |
| 3, 4 | Right stick X/Y (-511..512) |
| 5, 6 | Throttle/brake (0..1023) |
| 7 | Button bitmask |
| 8 | D-pad bitmask |
| 9 | Miscellaneous button bitmask |
| 10 | Battery (0..255; 0 unknown) |
| 11–14 | A, B, X, Y (1 pressed) |
| 15–16 | LB, RB |
| 17–18 | Start, Select/View |

The runtime polls Bluepad32 during the normal OS loop and during CYA2 app
frames, so controller input continues updating while an SD app is running.


## Mode 7 Racer

The racer is an ordinary SD-hosted CYA app. Its rendering and map operations are
small reusable runtime primitives; the menu, track editor flow, controller
mapping, and game loop are in `apps/mode7_racer.asm`.

- Tracks are 128x128 RGB565 maps saved as `/DATA/RACER.TRK`.
- In the editor, draw a continuous thick road and include the red center marker
  as the starting point. Tap the bottom-left area to leave or bottom-right to save.
- In the driving view, the left stick steers, the right trigger accelerates, and
  the left trigger brakes. If no Bluetooth pad is connected, press and drag on
  the touchscreen: horizontal position steers; the lower half accelerates and
  the upper half brakes.
- Hold the app's top-left corner to return to CYD-OS. Press the controller's
  Start button to return to the game's menu.

The Mode 7 renderer projects the saved top-down map into a perspective ground
plane and uses the map's road pixels for basic off-road slowdown. It is a
software renderer, not a hardware 3D accelerator.
