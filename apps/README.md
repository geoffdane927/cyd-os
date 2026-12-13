# SD-hosted applications

Apps are binary CYA2 packages stored in `/APPS` on the FAT32 card. App code
and assets are not linked into the firmware. These games run inside the existing
CYA2 virtual machine; installing them does not require reflashing CYD-OS.

## Included apps

| Source | App | Description |
|---|---|---|
| `hello.asm` | Hello | Basic runtime example. |
| `file_demo.asm` | SD File Demo | Creates a text file on the SD card, writes four bytes, reopens it, and draws the bytes back on screen. |
| `handwriting_lab.asm` | Handwriting Lab | Sequential lowercase tutor (two samples per letter) plus a word notepad with add, closest-word lookup, space, backspace, and clear. Loads its editable, alphabetically sorted word list from `/DATA/WORDS.TXT`, creating a 43-word starter list on first launch. Uses normalized handwriting templates in the shared SD-card dictionary. |
| `touch_paint.asm` | Touch Paint | Simple touch drawing example. |
| `line_paint.asm` | Line Paint | Continuous line strokes, 9 ink colors, a white eraser, and clear-canvas button. |
| `tap_rush.asm` | Tap Rush | 30-second target-tapping score game. |
| `dodge_drop.asm` | Dodge Drop | Drag the paddle horizontally to dodge falling blocks. |
| `starfall_defender.asm` | Starfall Defender | Auto-firing space shooter: steer your ship, destroy two descending drones, build a score, and survive with three hull points. |
| `breakout_deluxe.asm` | Breakout Deluxe | Paddle-and-ball brick breaker with six destructible blocks, lives, score, and progressively faster levels. |
| `dungeon_shift.asm` | Dungeon Shift | Turn-based dungeon crawler: navigate a grid, collect a key and healing potion, evade a pursuing slime, and reach the exit. |
| `pong_classic.asm` | Pong Classic | Touch-controlled Pong with randomized paddle-hit angles, a slower and deliberately beatable CPU, and a steady non-flashing court; first to five points wins. |
| `fruit_slice.asm` | Fruit Slice | Swipe through randomly sized waves of one to three hollow, randomly colored fruit outlines; bombs remain solid black, are harmless if they fall, and end the game if sliced. |

## Build and transfer on Windows

Run these commands from the repository root (replace COM4 with your CYD's port).
Each command builds a standalone `.cya` package and copies it to the SD card. Handwriting Lab is app-only on boards that already have the original handwriting operations (`inkclear` through `glyphtext`); it does not require a firmware rebuild or reflash.

```bat
py tools\cya_pack.py apps\line_paint.asm line_paint.cya
py tools\cydos_pc.py --port COM4 put line_paint.cya /APPS/line_paint.cya

py tools\cya_pack.py apps\file_demo.asm file_demo.cya
py tools\cydos_pc.py --port COM4 put file_demo.cya /APPS/file_demo.cya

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
`random`, `time`, `inkclear`, `inkmark`, `inksave`, `inkmatch`, `inkrender`, `glyphtext`, `inkcount`, `fileopen`, `fileread`, `filewrite`, `fileclose`, `filesize`, `fileseek`, `fileexists`, `filedelete`, `filemkdir`, `fileflush`, `canvasclear`, `canvasline`, `canvasdraw`, `bmpsave`, `bmpopen`, and `end`.

Drawing arguments are pushed in natural order and popped in reverse:
`pixel(x,y,color)`, `line(x0,y0,x1,y1,color)`,
`fillrect/rect(x,y,width,height,color)`, and `circle(x,y,radius,color)`.
The `touch` instruction pushes x, y, down, pressed; store these in reverse
order into variables 0, 1, 2, 3.


## Shared handwriting dictionary

Handwriting Lab stores trained examples in `/DATA/HANDWRITING.HWR`, not inside
its app package. The file begins with an 8-byte `HWR1` header:
magic `HWR1`, width 16, height 16, record size 33, format version 1.
Each record is one ASCII label byte followed by 32 bytes of 16x16, 1-bit
bitmap data. Up to 128 samples are supported. Multiple examples per character
are allowed.

The shared CYA2 handwriting operations are:
- `inkclear`: clear the current 16x16 input bitmap.
- `inkmark`: add the current touch point/stroke to the bitmap (input canvas x=12..216, y=58..226).
- `inksave`: pop an ASCII character code and append the current bitmap as a sample; pushes 1 on success or 0 on failure.
- `inkmatch`: push the ASCII label of the nearest stored sample, or -1 if the dictionary is empty/unavailable.
- `inkrender`: draw the current bitmap in the standard canvas area.
- `glyphtext`: pop character code, y, then x and draw that character at x,y.
- `inkcount`: pop an ASCII label and push its saved sample count.
- `inkcount`: pop an ASCII label and push the number of saved samples for it.

New samples and input strokes are normalized to a centered 16x16 glyph before matching. Recognition checks small one-pixel shifts to tolerate slight alignment differences. The notepad builds words by recognizing one separately written letter at a time; it is not continuous cursive word segmentation.

Samples and queries are centered and scaled into a 16x16 bitmap. Matching checks small one-pixel shifts, making it less sensitive to stroke placement. The notepad builds words by recognizing one separately written letter at a time; it does not segment continuous cursive writing. Its embedded starter dictionary contains 43 common words. Training progress is counted in app memory, so the app does not need the newer `inkcount` firmware opcode; it restarts the two-sample count when the app is relaunched. The FIND button ranks candidates by character substitutions plus length difference; ties keep the alphabetically first word. Handwriting Lab now loads `/DATA/WORDS.TXT` at lookup time using the generic SD file API. The first launch creates a 43-word starter file if it is missing. The file is plain text, one lowercase word per line, up to 10 characters per word; keep it alphabetically sorted so the first alphabetical word wins ties. You can edit `apps/word_dictionary.txt` on the PC and transfer it with `py tools\\cydos_pc.py --port COM4 put apps\\word_dictionary.txt /DATA/WORDS.TXT`. It is read from SD every time FIND runs, so edits take effect immediately. This is a lightweight template recognizer, not a pretrained neural network.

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
