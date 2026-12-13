# SD-hosted applications

Apps are binary CYA2 packages stored in `/APPS` on the FAT32 card. App code
and assets are not linked into the firmware.

## Included apps

| Source | App | Description |
|---|---|---|
| `hello.asm` | Hello | Basic runtime example. |
| `touch_paint.asm` | Touch Paint | Simple touch drawing example. |
| `line_paint.asm` | Line Paint | Continuous line strokes, 9 ink colors, a white eraser, and clear-canvas button. |
| `tap_rush.asm` | Tap Rush | 30-second target-tapping score game. |
| `dodge_drop.asm` | Dodge Drop | Drag the paddle horizontally to dodge falling blocks. |

## Build and transfer on Windows

Run these commands from the repository root (replace COM4 with your CYD's port):

```bat
py tools\cya_pack.py apps\line_paint.asm line_paint.cya
py tools\cydos_pc.py --port COM4 put line_paint.cya /APPS/line_paint.cya

py tools\cya_pack.py apps\tap_rush.asm tap_rush.cya
py tools\cydos_pc.py --port COM4 put tap_rush.cya /APPS/tap_rush.cya

py tools\cya_pack.py apps\dodge_drop.asm dodge_drop.cya
py tools\cydos_pc.py --port COM4 put dodge_drop.cya /APPS/dodge_drop.cya
```

Open the CYD-OS Apps browser and tap the app to launch it. Hold the top-left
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
`random`, `time`, and `end`.

Drawing arguments are pushed in natural order and popped in reverse:
`pixel(x,y,color)`, `line(x0,y0,x1,y1,color)`,
`fillrect/rect(x,y,width,height,color)`, and `circle(x,y,radius,color)).
The `touch` instruction pushes x, y, down, pressed; store these in reverse
order into variables 0, 1, 2, 3.
