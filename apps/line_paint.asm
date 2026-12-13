; LINE PAINT for CYD-OS
; Smooth continuous strokes, RGB565 palette, white eraser, clear-canvas button.
; Hold the top-left corner for about one second to exit.

clear white
canvasclear white
canvasdraw
filemkdir "/DATA"
drop

; Header
push 0
push 0
push 320
push 30
push black
fillrect
text 36 8 "LINE PAINT"
text 220 8 "SAVE"
text 270 8 "OPEN"

; Palette strip
push 0
push 32
push 320
push 30
push 0x4208
fillrect

; Red
push 34
push 36
push 22
push 22
push red
fillrect
; Orange
push 60
push 36
push 22
push 22
push 0xFD20
fillrect
; Yellow
push 86
push 36
push 22
push 22
push yellow
fillrect
; Green
push 112
push 36
push 22
push 22
push green
fillrect
; Cyan
push 138
push 36
push 22
push 22
push cyan
fillrect
; Blue
push 164
push 36
push 22
push 22
push blue
fillrect
; Purple
push 190
push 36
push 22
push 22
push 0x780F
fillrect
; Magenta
push 216
push 36
push 22
push 22
push magenta
fillrect
; Black
push 242
push 36
push 22
push 22
push black
fillrect
; Eraser swatch (white)
push 270
push 36
push 22
push 22
push white
fillrect
push 270
push 36
push 22
push 22
push black
rect
; Clear button
push 296
push 36
push 20
push 22
push 0x8410
fillrect
push 299
push 39
push 313
push 55
push red
line
push 313
push 39
push 299
push 55
push red
line

; Start with black ink
push black
store 7
push 0
store 6

loop:
touch
store 3
store 2
store 1
store 0

; Handle a new press on the toolbar.
load 3
jz held_check
; Header buttons: save/open the drawing as a standard 320x176 BMP.
load 1
push 30
lt
jz palette_selection
load 0
push 210
lt
jz palette_selection
load 0
push 260
lt
jz save_bmp
load 0
push 270
lt
jz held_check
bmpopen "/DATA/LINEPAINT.BMP"
jz bmp_open_failed
canvasdraw
jmp held_check
save_bmp:
bmpsave "/DATA/LINEPAINT.BMP"
jz bmp_save_failed
jmp held_check
bmp_open_failed:
text 90 8 "OPEN FAILED"
jmp held_check
bmp_save_failed:
text 90 8 "SAVE FAILED"
jmp held_check

palette_selection:
load 1
push 64
lt
jz held_check

load 0
push 58
lt
jz choose_orange
push red
store 7
jmp held_check

choose_orange:
load 0
push 84
lt
jz choose_yellow
push 0xFD20
store 7
jmp held_check

choose_yellow:
load 0
push 110
lt
jz choose_green
push yellow
store 7
jmp held_check

choose_green:
load 0
push 136
lt
jz choose_cyan
push green
store 7
jmp held_check

choose_cyan:
load 0
push 162
lt
jz choose_blue
push cyan
store 7
jmp held_check

choose_blue:
load 0
push 188
lt
jz choose_purple
push blue
store 7
jmp held_check

choose_purple:
load 0
push 214
lt
jz choose_magenta
push 0x780F
store 7
jmp held_check

choose_magenta:
load 0
push 240
lt
jz choose_black
push magenta
store 7
jmp held_check

choose_black:
load 0
push 266
lt
jz choose_eraser
push black
store 7
jmp held_check

choose_eraser:
load 0
push 292
lt
jz clear_canvas
push white
store 7
jmp held_check

clear_canvas:
; Clear the off-screen drawing and redraw it below the toolbar.
canvasclear white
canvasdraw
jmp held_check

held_check:
load 2
jz touch_released
load 1
push 63
gt
jz outside_canvas

; If this is a continuing stroke, connect the last point to this one.
load 6
jz stroke_start
load 5
push 63
gt
jz stroke_start
load 4
load 5
load 0
load 1
load 7
canvasline
canvasdraw

stroke_start:
load 0
store 4
load 1
store 5
push 1
store 6
jmp frame_end

outside_canvas:
push 0
store 6
jmp frame_end

touch_released:
push 0
store 6

frame_end:
wait 16
jmp loop
