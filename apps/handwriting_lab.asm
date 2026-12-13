; HANDWRITING LAB 2 - sequential lowercase tutor and word notepad.
; Train a-z twice each. The notepad recognizes one character per stroke and
; appends it to a multi-character word; space/backspace/clear are supported.
clear black
push 97
store 4
push 0
store 8
push 0
store 6
inkclear
jmp train_draw

; ---------------- TRAINING SCREEN ----------------
train_draw:
clear black
text 8 8 "LETTER TRAINING"
text 232 8 "NOTEPAD"
text 12 38 "Write this lowercase letter twice:"
push 112
push 35
load 4
glyphtext
text 232 48 "SAMPLE"
load 4
inkcount
store 5
load 5
push 2
lt
jz train_advance
push 280
push 68
load 5
push 49
add
glyphtext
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
text 232 190 "SAMPLES 2"
text 232 208 "THEN NEXT"
train_loop:
touch
store 3
store 2
store 1
store 0
inkmark
load 3
jz train_idle
; NOTEPAD button
load 1
push 30
gt
jz train_save_check
load 0
push 230
gt
jz train_save_check
push 1
store 6
inkclear
jmp note_draw
train_save_check:
load 1
push 82
gt
jz train_clear_check
load 1
push 124
lt
jz train_clear_check
load 0
push 230
gt
jz train_clear_check
load 4
inksave
store 7
load 4
inkcount
store 5
inkclear
load 5
push 2
lt
jz train_advance
jmp train_draw
train_advance:
load 4
push 122
eq
jz train_next_letter
clear black
text 24 90 "TRAINING COMPLETE!"
text 20 128 "All lowercase letters saved."
text 36 184 "Tap NOTEPAD to practice."
jmp train_loop
train_next_letter:
load 4
push 1
add
store 4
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
load 0
push 230
gt
jz train_idle
inkclear
push 8
push 54
push 212
push 166
push black
fillrect
push 8
push 54
push 212
push 166
push cyan
rect
jmp train_loop
train_idle:
inkrender
wait 16
jmp train_loop

; ---------------- NOTEPAD SCREEN ----------------
note_draw:
clear black
text 8 8 "WORD NOTEPAD"
text 232 8 "TRAIN"
text 8 36 "WORD:"
push 8
push 54
push 212
push 166
push cyan
rect
text 232 48 "A-Z"
push 230
push 68
push 82
push 34
push green
fillrect
text 250 80 "ADD"
push 230
push 108
push 82
push 34
push 33808
fillrect
text 246 120 "SPACE"
push 230
push 148
push 82
push 34
push 33808
fillrect
text 246 160 "BACK"
push 230
push 188
push 82
push 34
push red
fillrect
text 248 200 "CLEAR"
; Draw current word, at most ten characters.
note_word_draw:
push 8
push 32
push 218
push 22
push black
fillrect
load 8
push 0
gt
jz nw1
push 8
push 32
load 16
glyphtext
nw1:
load 8
push 1
gt
jz nw2
push 22
push 32
load 17
glyphtext
nw2:
load 8
push 2
gt
jz nw3
push 36
push 32
load 18
glyphtext
nw3:
load 8
push 3
gt
jz nw4
push 50
push 32
load 19
glyphtext
nw4:
load 8
push 4
gt
jz nw5
push 64
push 32
load 20
glyphtext
nw5:
load 8
push 5
gt
jz nw6
push 78
push 32
load 21
glyphtext
nw6:
load 8
push 6
gt
jz nw7
push 92
push 32
load 22
glyphtext
nw7:
load 8
push 7
gt
jz nw8
push 106
push 32
load 23
glyphtext
nw8:
load 8
push 8
gt
jz nw9
push 120
push 32
load 24
glyphtext
nw9:
load 8
push 9
gt
jz note_loop
push 134
push 32
load 25
glyphtext
note_loop:
touch
store 3
store 2
store 1
store 0
inkmark
load 3
jz note_idle
; Return to training.
load 1
push 30
gt
jz note_add_check
load 0
push 230
gt
jz note_add_check
push 0
store 6
inkclear
jmp train_draw
note_add_check:
load 1
push 68
gt
jz note_space_check
load 1
push 102
lt
jz note_space_check
load 0
push 230
gt
jz note_space_check
inkmatch
store 7
load 7
push 32
gt
jz note_clear_stroke
load 8
push 10
lt
jz note_append
jmp note_clear_stroke
note_append:
load 8
push 0
eq
jz na1
load 7
store 16
jmp note_appended
na1:
load 8
push 1
eq
jz na2
load 7
store 17
jmp note_appended
na2:
load 8
push 2
eq
jz na3
load 7
store 18
jmp note_appended
na3:
load 8
push 3
eq
jz na4
load 7
store 19
jmp note_appended
na4:
load 8
push 4
eq
jz na5
load 7
store 20
jmp note_appended
na5:
load 8
push 5
eq
jz na6
load 7
store 21
jmp note_appended
na6:
load 8
push 6
eq
jz na7
load 7
store 22
jmp note_appended
na7:
load 8
push 7
eq
jz na8
load 7
store 23
jmp note_appended
na8:
load 8
push 8
eq
jz na9
load 7
store 24
jmp note_appended
na9:
load 7
store 25
note_appended:
load 8
push 1
add
store 8
note_clear_stroke:
inkclear
jmp note_draw
note_space_check:
load 1
push 108
gt
jz note_back_check
load 1
push 142
lt
jz note_back_check
load 0
push 230
gt
jz note_back_check
load 8
push 10
lt
jz note_loop
push 32
store 7
; append a space using the same length dispatch
load 8
push 0
eq
jz ns1
load 7
store 16
jmp nsdone
ns1:
load 8
push 1
eq
jz ns2
load 7
store 17
jmp nsdone
ns2:
load 8
push 2
eq
jz ns3
load 7
store 18
jmp nsdone
ns3:
load 8
push 3
eq
jz ns4
load 7
store 19
jmp nsdone
ns4:
load 8
push 4
eq
jz ns5
load 7
store 20
jmp nsdone
ns5:
load 8
push 5
eq
jz ns6
load 7
store 21
jmp nsdone
ns6:
load 8
push 6
eq
jz ns7
load 7
store 22
jmp nsdone
ns7:
load 8
push 7
eq
jz ns8
load 7
store 23
jmp nsdone
ns8:
load 8
push 8
eq
jz ns9
load 7
store 24
jmp nsdone
ns9:
load 7
store 25
nsdone:
load 8
push 1
add
store 8
inkclear
jmp note_draw
note_back_check:
load 1
push 148
gt
jz note_clear_check
load 1
push 182
lt
jz note_clear_check
load 0
push 230
gt
jz note_clear_check
load 8
push 0
eq
jz note_do_back
jmp note_loop
note_do_back:
load 8
push 1
sub
store 8
inkclear
jmp note_draw
note_clear_check:
load 1
push 188
gt
jz note_idle
load 1
push 222
lt
jz note_idle
load 0
push 230
gt
jz note_idle
push 0
store 8
inkclear
jmp note_draw
note_idle:
inkrender
wait 16
jmp note_loop
end
