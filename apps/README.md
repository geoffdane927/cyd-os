# SD-hosted applications

Apps are binary CYA2 packages stored in `/APPS` on the FAT32 card. App code
and assets are not linked into the firmware. These games run inside the existing
CYA2 virtual machine; installing them does not require reflashing CYD-OS.

## Included apps

| Source | App | Description |
|---|---|---|
| `hello.asm` | Hello | Basic runtime example. |
| `file_demo.asm` | SD File Demo | Creates a text file on the SD card, writes four bytes, reopens it, and draws the bytes back on screen. |
| `handwriting_lab.asm` | Handwriting Lab | Word notepad with Add/Delete/Read, optional letter training, and FAST letter-by-letter mode with prefix autocomplete, SPACE, UNDO, and SAVE. Dictionary suggestions use `/DATA/WORDS.TXT`; handwriting samples use `/DATA/HANDWRITING.HWR`. |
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
- `inkmark`: add the current touch point/stroke to the bitmap.
- `inksave`: append the current bitmap as a labeled sample.
- `inkmatch`: return the nearest saved character sample.
- `inkrender`: draw the current training glyph.
- `glyphtext`: draw a training character.

The notepad recognizes separately printed letters using the saved handwriting
samples, then looks up the resulting spelling in `/DATA/WORDS.TXT`. The file
must contain one word per line, ordered from most-used at the top to least-used
at the bottom. It is read from the SD card each time a word is recognized.
Dictionary matching uses edit distance; if several words are equally close,
the earliest line wins. The app does not alphabetize or re-sort your list.
Keep words to 24 letters or fewer. If the file is absent or empty, the raw
character-by-character result is shown instead. The handwriting matcher is a
lightweight template recognizer, not a pretrained neural network.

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


## Neural handwriting model (EMNIST Letters)

The optional EMNIST model replaces nearest-template matching with a small
neural classifier for individual handwritten letters. Train it on a PC; the
CYD only loads the exported quantized model from SD. The model is approximately
18 KiB and uses a 256-input, 64-hidden-unit, 26-output network. It does not
require Python, NumPy, or the original dataset on the CYD.

Install the PC dependency:

```bat
py -m pip install numpy
```

Run from the repository root, substituting the exact filenames you downloaded:

```bat
py tools\train_emnist_cyd.py --images emnist-letters-train-images-idx3-ubyte.gz --labels emnist-letters-train-labels-idx1-ubyte.gz --output HANDWRITING.NN
```

Optional test-set evaluation:

```bat
py tools\train_emnist_cyd.py --images emnist-letters-train-images-idx3-ubyte.gz --labels emnist-letters-train-labels-idx1-ubyte.gz --test-images emnist-letters-test-images-idx3-ubyte.gz --test-labels emnist-letters-test-labels-idx1-ubyte.gz --output HANDWRITING.NN
```

The converter reads the gzip IDX files directly, validates the IDX headers and
26-class labels, corrects EMNIST's transposed image orientation, and normalizes
each glyph into the same 16x16 binary canvas used by the firmware. It trains
with NumPy only and exports HNN1: per-layer symmetric INT8 weights with
float32 biases and scales.

Transfer the result to the SD card:

```bat
py tools\cydos_pc.py --port COM4 put HANDWRITING.NN /DATA/HANDWRITING.NN
```

The firmware must include the HNN1 inference support for the model to be used.
After updating to that firmware, reboot the CYD and open Handwriting Lab.
When `/DATA/HANDWRITING.NN` is present and valid, it takes priority over the
older `/DATA/HANDWRITING.HWR` template samples. If the model is missing,
the existing template recognizer remains available. The neural model recognizes
single printed letters; the Notepad still segments a word into separate
characters and uses `/DATA/WORDS.TXT` for word-level correction. EMNIST
Letters merges uppercase and lowercase, so the CYD outputs lowercase letters.


## Handwriting Notepad: word suggestions

The Add button now recognizes the current handwriting and opens a choice
screen with the three closest dictionary matches from `/DATA/WORDS.TXT`.
Candidates are ranked by edit distance; ties preserve file order, so keep the
most frequent words at the top of the dictionary. Tap one candidate to append
it to `/DATA/NOTEPAD.TXT`. The Delete button now clears the current handwriting
canvas; it no longer deletes the last saved journal entry. The Train and Read
buttons have separate hit areas. Only the first three suggestions are displayed.


## Whole-word neural handwriting model (IAM + CTC)

The optional HNW1 model reads the complete word bitmap without splitting it into
individual letters. It is a tiny temporal convolution network trained with
Connectionist Temporal Classification (CTC), with blank/a-z outputs. Train on a
PC; the CYD loads the exported model from /DATA/HANDWRITING.WN. The model is
about 4.5 KiB. HNN1 and HWR1 remain available as fallbacks.

Register for the IAM Handwriting Database and download the word images (words.tgz)
and annotations (ascii.tgz, containing words.txt) from the official dataset page:
https://fki.tic.heia-fr.ch/databases/download-the-iam-handwriting-database. Extract it so the paths look like:

    iam/
      words.txt
      words/
        a01/
          a01-000u/
            a01-000u-00-00.png

Install dependencies:

    py -m pip install torch pillow numpy

Train (from the repository root):

    py tools/train_iam_words_cyd.py --words-txt iam/words.txt --images-root iam/words --output HANDWRITING.WN

The trainer prints training and validation CTC loss and exports the best
validation checkpoint. It trains on complete word images and their transcribed
spellings, not on isolated letters. IAM dataset access and license conditions
apply; obtain the data from the official IAM database.

Transfer the model:

    py tools/cydos_pc.py --port COM4 put HANDWRITING.WN /DATA/HANDWRITING.WN

Update the firmware and Handwriting Lab app. If HANDWRITING.WN is present and
valid, Add uses the whole-word model first. If it is absent, the older
segmented-letter recognizer remains the fallback. The network is trained for
lowercase English words up to 24 letters. Dictionary suggestions still offer
spelling correction after recognition.
