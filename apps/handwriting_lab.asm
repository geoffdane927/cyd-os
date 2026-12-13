; Whole-word handwriting notepad and persistent alphabet tutor.
; Training samples append to the shared HWR1 file; retaking training never
; replaces earlier samples. Notepad recognizes separately printed letters.
clear black
push 97
store 4
push 0
store 5
inkclear
wordclear
jmp note_draw

train_draw:
clear black
text 8 8 "LETTER TRAINING"
text 232 8 "NOTEPAD"
text 12 38 "WRITE THIS LETTER:"
push 82
push 32
load 4
glyphtext
text 232 48 "SAMPLE"
push 8
push 54
push 212
push 166
push cyan
rect
push 230
push 82
push 82
push 42
push green
fillrect
text 242 96 "SAVE"
push 230
push 132
push 82
push 42
push 33808
fillrect
text 246 146 "CLEAR"
text 232 190 "TWO SAMPLES"
train_release:
touch
store 3
store 2
store 1
store 0
load 2
jz train_loop
wait 16
jmp train_release
train_loop:
touch
store 3
store 2
store 1
store 0
inkmark
load 3
jz train_idle
load 0
push 230
gt
jz train_buttons
load 1
push 30
lt
jz train_buttons
jmp note_draw
train_buttons:
load 0
push 230
gt
jz train_idle
load 1
push 82
gt
jz train_clear_check
load 1
push 124
lt
jz train_clear_check
load 4
inksave
store 7
load 5
push 1
add
store 5
inkclear
wait 16
load 5
push 2
lt
jz train_advance
jmp train_draw
train_clear_check:
load 1
push 132
gt
jz train_idle
load 1
push 174
lt
jz train_idle
inkclear
jmp train_draw
train_advance:
load 4
push 122
eq
jz train_next
clear black
text 24 82 "TRAINING COMPLETE"
text 16 112 "Samples were added to SD."
text 16 142 "Retake anytime to improve."
text 16 190 "Tap NOTEPAD to continue."
train_complete_loop:
touch
store 3
store 2
store 1
store 0
load 3
jz train_complete_idle
load 0
push 230
gt
jz train_complete_idle
jmp note_draw
train_complete_idle:
wait 16
jmp train_complete_loop
train_next:
load 4
push 1
add
store 4
push 0
store 5
jmp train_draw
train_idle:
inkrender
wait 16
jmp train_loop

note_draw:
clear black
text 8 8 "WORD NOTEPAD"
text 232 8 "TRAIN"
text 8 34 "WORD:"
push 8
push 54
push 212
push 166
push cyan
rect
wordrender
push 230
push 52
push 82
push 40
push green
fillrect
text 246 66 "ADD"
push 230
push 102
push 82
push 40
push 33808
fillrect
text 240 116 "DELETE"
push 230
push 152
push 82
push 40
push blue
fillrect
text 246 166 "READ"
push 230
push 198
push 82
push 36
push magenta
fillrect
text 246 210 "FAST"
note_release:
touch
store 3
store 2
store 1
store 0
load 2
jz note_loop
wait 16
jmp note_release
note_loop:
touch
store 3
store 2
store 1
store 0
wordmark
load 3
jz note_idle
load 0
push 230
gt
jz note_add_check
load 1
push 32
lt
jz note_add_check
jmp train_draw
note_add_check:
load 0
push 230
gt
jz note_delete_check
load 1
push 52
gt
jz note_delete_check
load 1
push 92
lt
jz note_delete_check
wordmatch
store 7
load 7
push 0
gt
jz note_no_match
jmp choose_draw
note_no_match:
text 62 34 "No match - train letters"
jmp note_idle
note_delete_check:
load 0
push 230
gt
jz note_read_check
load 1
push 102
gt
jz note_read_check
load 1
push 142
lt
jz note_read_check
wordclear
jmp note_draw
note_read_check:
load 0
push 230
gt
jz note_idle
load 1
push 152
gt
jz note_idle
load 1
push 192
lt
jz note_fast_check
jmp read_view
note_fast_check:
load 0
push 230
gt
jz note_idle
load 1
push 197
gt
jz note_idle
load 1
push 236
lt
jz note_idle
jmp fast_draw

choose_draw:
clear black
text 8 8 "CHOOSE THE WORD"
text 8 32 "Tap the best match:"
push 8
push 58
push 304
push 44
push cyan
rect
push 0
push 24
push 72
wordcandidate
push 8
push 112
push 304
push 44
push cyan
rect
push 1
push 24
push 126
wordcandidate
push 8
push 166
push 304
push 44
push cyan
rect
push 2
push 24
push 180
wordcandidate
choose_release:
touch
store 3
store 2
store 1
store 0
load 2
jz choose_loop
wait 16
jmp choose_release
choose_loop:
touch
store 3
store 2
store 1
store 0
load 3
jz choose_idle
; First row: y 58..101
load 1
push 58
lt
jz choose_row1
jmp choose_idle
choose_row1:
load 1
push 102
lt
jz choose_row1_end
push 0
wordpick
store 6
jmp choose_save
choose_row1_end:
; Second row: y 112..155
load 1
push 112
lt
jz choose_row2
jmp choose_idle
choose_row2:
load 1
push 156
lt
jz choose_row2_end
push 1
wordpick
store 6
jmp choose_save
choose_row2_end:
; Third row: y 166..209
load 1
push 166
lt
jz choose_row3
jmp choose_idle
choose_row3:
load 1
push 210
lt
jz choose_idle
push 2
wordpick
store 6
jmp choose_save
choose_idle:
wait 16
jmp choose_loop
choose_save:
load 6
jz choose_draw
push 0
notepad
store 6
wordclear
jmp note_draw
note_idle:
wordrender
wait 16
jmp note_loop


fast_draw:
clear black
text 8 8 "FAST HANDWRITING"
text 8 28 "TEXT:"
push 58
push 28
fasttext
push 8
push 44
push 304
push 100
push cyan
rect
fastrender
push 8
push 150
push 96
push 38
push cyan
rect
push 0
push 18
push 160
wordcandidate
push 112
push 150
push 96
push 38
push cyan
rect
push 1
push 122
push 160
wordcandidate
push 216
push 150
push 96
push 38
push cyan
rect
push 2
push 226
push 160
wordcandidate
push 8
push 198
push 72
push 36
push green
fillrect
text 18 210 "LETTER"
push 88
push 198
push 72
push 36
push blue
fillrect
text 102 210 "SPACE"
push 168
push 198
push 72
push 36
push 33808
fillrect
text 184 210 "UNDO"
push 248
push 198
push 64
push 36
push magenta
fillrect
text 258 210 "SAVE"
fast_release:
touch
store 3
store 2
store 1
store 0
load 2
jz fast_loop
wait 16
jmp fast_release
fast_loop:
touch
store 3
store 2
store 1
store 0
fastmark
load 3
jz fast_idle
load 1
push 147
gt
jz fast_button_check
load 1
push 188
lt
jz fast_button_check
load 0
push 104
lt
jz fast_x_ge104
push 0
fastpick
jmp fast_draw
fast_x_ge104:
load 0
push 208
lt
jz fast_pick2
push 1
fastpick
jmp fast_draw
fast_pick2:
push 2
fastpick
jmp fast_draw
fast_button_check:
load 1
push 194
gt
jz fast_idle
load 1
push 236
lt
jz fast_idle
load 0
push 80
lt
jz fast_space_check
fastadd
store 7
jmp fast_draw
fast_space_check:
load 0
push 160
lt
jz fast_undo_check
fastspace
jmp fast_draw
fast_undo_check:
load 0
push 240
lt
jz fast_save_action
fastback
jmp fast_draw
fast_save_action:
fastsave
store 7
jmp note_draw
fast_idle:
fastrender
wait 16
jmp fast_loop

read_view:
push 2
notepad
jz read_wait
jmp note_draw
read_wait:
touch
store 3
store 2
store 1
store 0
wait 16
jmp read_view
end
