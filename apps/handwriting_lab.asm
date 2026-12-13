; HANDWRITING LAB - teach the shared SD handwriting dictionary.
; Draw inside the left box. Select a character, tap SAVE SAMPLE several times
; with different examples, then draw again and tap RECOGNIZE.
; Shared file: /DATA/HANDWRITING.HWR (HWR1, 16x16 1-bit records).
; Other CYA apps can call inkclear, inkmark, inkmatch, and glyphtext.
clear black
push 65
store 4
push -1
store 5
push 0
store 6
inkclear
frame:
clear black
text 8 8 "HANDWRITING LAB"
text 10 34 "Draw in the box, then teach it"
push 8
push 54
push 212
push 178
push cyan
rect
inkrender
text 232 34 "CHARACTER"
push 280
push 52
load 4
glyphtext
push 230
push 94
push 42
push 34
push 33808
fillrect
push 276
push 94
push 40
push 34
push 33808
fillrect
text 232 104 "< PREV"
text 278 104 "NEXT >"
push 230
push 136
push 86
push 30
push 2016
fillrect
text 244 144 "SAVE SAMPLE"
push 230
push 174
push 86
push 30
push 31
fillrect
text 244 182 "RECOGNIZE"
push 230
push 210
push 86
push 28
push 63488
fillrect
text 258 218 "CLEAR"
text 232 76 "MATCH:"
load 5
push 0
lt
jz show_match
text 276 76 "NONE"
jmp touch_frame
show_match:
push 286
push 76
load 5
glyphtext
touch_frame:
touch
store 3
store 2
store 1
store 0
inkmark
load 3
jz no_press
; Character selection row.
load 1
push 94
lt
jz char_row_low
jmp no_press
char_row_low:
load 1
push 128
gt
jz char_row
jmp no_press
char_row:
load 0
push 230
lt
jz char_x_ok
jmp no_press
char_x_ok:
load 0
push 274
lt
jz previous_char
load 4
push 57
eq
jz next_not_nine
push 65
store 4
jmp after_press
next_not_nine:
load 4
push 90
eq
jz next_regular
push 48
store 4
jmp after_press
next_regular:
load 4
push 1
add
store 4
jmp after_press
previous_char:
load 4
push 65
eq
jz prev_not_a
push 57
store 4
jmp after_press
prev_not_a:
load 4
push 48
eq
jz prev_regular
push 90
store 4
jmp after_press
prev_regular:
load 4
push 1
sub
store 4
jmp after_press
no_press:
load 3
jz no_press_save
load 1
push 136
lt
jz save_row
jmp no_press_save
save_row:
load 0
push 230
lt
jz save_x_ok
jmp no_press_save
save_x_ok:
load 1
push 166
gt
jz save_action
jmp no_press_save
save_action:
load 4
inksave
store 6
jmp after_press
no_press_save:
load 3
jz no_press_match
load 1
push 174
lt
jz match_row
jmp no_press_match
match_row:
load 0
push 230
lt
jz match_x_ok
jmp no_press_match
match_x_ok:
load 1
push 204
gt
jz match_action
jmp no_press_match
match_action:
inkmatch
store 5
jmp after_press
no_press_match:
load 3
jz after_press
load 1
push 210
lt
jz clear_row
jmp after_press
clear_row:
load 0
push 230
lt
jz clear_x_ok
jmp after_press
clear_x_ok:
load 1
push 238
gt
jz clear_action
jmp after_press
clear_action:
inkclear
push -1
store 5
push 0
store 6
after_press:
wait 20
jmp frame
end
