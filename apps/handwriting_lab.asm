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
text 12 38 "WRITE:"
push 82
push 32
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
lt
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
text 246 57 "FIND"
push 230
push 48
push 82
push 30
push green
fillrect
text 246 91 "ADD"
push 230
push 82
push 82
push 30
push green
fillrect
text 236 125 "SPACE"
push 230
push 116
push 82
push 30
push 33808
fillrect
text 246 159 "BACK"
push 230
push 150
push 82
push 30
push 33808
fillrect
text 242 193 "CLEAR"
push 230
push 184
push 82
push 30
push red
fillrect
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
lt
jz note_find_check
load 0
push 230
gt
jz note_find_check
push 0
store 6
inkclear
jmp train_draw
note_find_check:
load 1
push 48
gt
jz note_add_check
load 1
push 78
lt
jz note_add_check
load 0
push 230
gt
jz note_add_check
jmp word_search_start
note_add_check:
load 1
push 82
gt
jz note_space_check
load 1
push 112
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
push 116
gt
jz note_back_check
load 1
push 148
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
push 150
gt
jz note_clear_check
load 1
push 180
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
push 184
gt
jz note_idle
load 1
push 214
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
; ---------------- EMBEDDED WORD SEARCH ----------------
; Embedded common-word dictionary search. Words sorted alphabetically; strict score improvement preserves alphabetical tie-break.
word_search_start:
push 32767
store 9
wd0:
push 0
store 5
push 1
load 16
push 97
eq
sub
load 8
push 0
gt
mul
load 5
add
store 5
push 1
load 17
push 98
eq
sub
load 8
push 1
gt
mul
load 5
add
store 5
push 1
load 18
push 111
eq
sub
load 8
push 2
gt
mul
load 5
add
store 5
push 1
load 19
push 117
eq
sub
load 8
push 3
gt
mul
load 5
add
store 5
push 1
load 20
push 116
eq
sub
load 8
push 4
gt
mul
load 5
add
store 5
load 8
push 5
sub
store 6
load 6
push 0
lt
jz wd0_delta_positive
push 0
load 6
sub
store 6
wd0_delta_positive:
load 5
load 6
add
store 5
load 5
load 9
lt
jz wd0_next
load 5
store 9
push 5
store 8
push 97
store 16
push 98
store 17
push 111
store 18
push 117
store 19
push 116
store 20
wd0_next:
wd1:
push 0
store 5
push 1
load 16
push 97
eq
sub
load 8
push 0
gt
mul
load 5
add
store 5
push 1
load 17
push 102
eq
sub
load 8
push 1
gt
mul
load 5
add
store 5
push 1
load 18
push 116
eq
sub
load 8
push 2
gt
mul
load 5
add
store 5
push 1
load 19
push 101
eq
sub
load 8
push 3
gt
mul
load 5
add
store 5
push 1
load 20
push 114
eq
sub
load 8
push 4
gt
mul
load 5
add
store 5
load 8
push 5
sub
store 6
load 6
push 0
lt
jz wd1_delta_positive
push 0
load 6
sub
store 6
wd1_delta_positive:
load 5
load 6
add
store 5
load 5
load 9
lt
jz wd1_next
load 5
store 9
push 5
store 8
push 97
store 16
push 102
store 17
push 116
store 18
push 101
store 19
push 114
store 20
wd1_next:
wd2:
push 0
store 5
push 1
load 16
push 97
eq
sub
load 8
push 0
gt
mul
load 5
add
store 5
push 1
load 17
push 103
eq
sub
load 8
push 1
gt
mul
load 5
add
store 5
push 1
load 18
push 97
eq
sub
load 8
push 2
gt
mul
load 5
add
store 5
push 1
load 19
push 105
eq
sub
load 8
push 3
gt
mul
load 5
add
store 5
push 1
load 20
push 110
eq
sub
load 8
push 4
gt
mul
load 5
add
store 5
load 8
push 5
sub
store 6
load 6
push 0
lt
jz wd2_delta_positive
push 0
load 6
sub
store 6
wd2_delta_positive:
load 5
load 6
add
store 5
load 5
load 9
lt
jz wd2_next
load 5
store 9
push 5
store 8
push 97
store 16
push 103
store 17
push 97
store 18
push 105
store 19
push 110
store 20
wd2_next:
wd3:
push 0
store 5
push 1
load 16
push 97
eq
sub
load 8
push 0
gt
mul
load 5
add
store 5
push 1
load 17
push 108
eq
sub
load 8
push 1
gt
mul
load 5
add
store 5
push 1
load 18
push 108
eq
sub
load 8
push 2
gt
mul
load 5
add
store 5
load 8
push 3
sub
store 6
load 6
push 0
lt
jz wd3_delta_positive
push 0
load 6
sub
store 6
wd3_delta_positive:
load 5
load 6
add
store 5
load 5
load 9
lt
jz wd3_next
load 5
store 9
push 3
store 8
push 97
store 16
push 108
store 17
push 108
store 18
wd3_next:
wd4:
push 0
store 5
push 1
load 16
push 97
eq
sub
load 8
push 0
gt
mul
load 5
add
store 5
push 1
load 17
push 108
eq
sub
load 8
push 1
gt
mul
load 5
add
store 5
push 1
load 18
push 115
eq
sub
load 8
push 2
gt
mul
load 5
add
store 5
push 1
load 19
push 111
eq
sub
load 8
push 3
gt
mul
load 5
add
store 5
load 8
push 4
sub
store 6
load 6
push 0
lt
jz wd4_delta_positive
push 0
load 6
sub
store 6
wd4_delta_positive:
load 5
load 6
add
store 5
load 5
load 9
lt
jz wd4_next
load 5
store 9
push 4
store 8
push 97
store 16
push 108
store 17
push 115
store 18
push 111
store 19
wd4_next:
wd5:
push 0
store 5
push 1
load 16
push 97
eq
sub
load 8
push 0
gt
mul
load 5
add
store 5
push 1
load 17
push 110
eq
sub
load 8
push 1
gt
mul
load 5
add
store 5
load 8
push 2
sub
store 6
load 6
push 0
lt
jz wd5_delta_positive
push 0
load 6
sub
store 6
wd5_delta_positive:
load 5
load 6
add
store 5
load 5
load 9
lt
jz wd5_next
load 5
store 9
push 2
store 8
push 97
store 16
push 110
store 17
wd5_next:
wd6:
push 0
store 5
push 1
load 16
push 97
eq
sub
load 8
push 0
gt
mul
load 5
add
store 5
push 1
load 17
push 110
eq
sub
load 8
push 1
gt
mul
load 5
add
store 5
push 1
load 18
push 100
eq
sub
load 8
push 2
gt
mul
load 5
add
store 5
load 8
push 3
sub
store 6
load 6
push 0
lt
jz wd6_delta_positive
push 0
load 6
sub
store 6
wd6_delta_positive:
load 5
load 6
add
store 5
load 5
load 9
lt
jz wd6_next
load 5
store 9
push 3
store 8
push 97
store 16
push 110
store 17
push 100
store 18
wd6_next:
wd7:
push 0
store 5
push 1
load 16
push 97
eq
sub
load 8
push 0
gt
mul
load 5
add
store 5
push 1
load 17
push 110
eq
sub
load 8
push 1
gt
mul
load 5
add
store 5
push 1
load 18
push 121
eq
sub
load 8
push 2
gt
mul
load 5
add
store 5
load 8
push 3
sub
store 6
load 6
push 0
lt
jz wd7_delta_positive
push 0
load 6
sub
store 6
wd7_delta_positive:
load 5
load 6
add
store 5
load 5
load 9
lt
jz wd7_next
load 5
store 9
push 3
store 8
push 97
store 16
push 110
store 17
push 121
store 18
wd7_next:
wd8:
push 0
store 5
push 1
load 16
push 97
eq
sub
load 8
push 0
gt
mul
load 5
add
store 5
push 1
load 17
push 114
eq
sub
load 8
push 1
gt
mul
load 5
add
store 5
push 1
load 18
push 101
eq
sub
load 8
push 2
gt
mul
load 5
add
store 5
load 8
push 3
sub
store 6
load 6
push 0
lt
jz wd8_delta_positive
push 0
load 6
sub
store 6
wd8_delta_positive:
load 5
load 6
add
store 5
load 5
load 9
lt
jz wd8_next
load 5
store 9
push 3
store 8
push 97
store 16
push 114
store 17
push 101
store 18
wd8_next:
wd9:
push 0
store 5
push 1
load 16
push 98
eq
sub
load 8
push 0
gt
mul
load 5
add
store 5
push 1
load 17
push 97
eq
sub
load 8
push 1
gt
mul
load 5
add
store 5
push 1
load 18
push 99
eq
sub
load 8
push 2
gt
mul
load 5
add
store 5
push 1
load 19
push 107
eq
sub
load 8
push 3
gt
mul
load 5
add
store 5
load 8
push 4
sub
store 6
load 6
push 0
lt
jz wd9_delta_positive
push 0
load 6
sub
store 6
wd9_delta_positive:
load 5
load 6
add
store 5
load 5
load 9
lt
jz wd9_next
load 5
store 9
push 4
store 8
push 98
store 16
push 97
store 17
push 99
store 18
push 107
store 19
wd9_next:
wd10:
push 0
store 5
push 1
load 16
push 98
eq
sub
load 8
push 0
gt
mul
load 5
add
store 5
push 1
load 17
push 101
eq
sub
load 8
push 1
gt
mul
load 5
add
store 5
load 8
push 2
sub
store 6
load 6
push 0
lt
jz wd10_delta_positive
push 0
load 6
sub
store 6
wd10_delta_positive:
load 5
load 6
add
store 5
load 5
load 9
lt
jz wd10_next
load 5
store 9
push 2
store 8
push 98
store 16
push 101
store 17
wd10_next:
wd11:
push 0
store 5
push 1
load 16
push 98
eq
sub
load 8
push 0
gt
mul
load 5
add
store 5
push 1
load 17
push 101
eq
sub
load 8
push 1
gt
mul
load 5
add
store 5
push 1
load 18
push 99
eq
sub
load 8
push 2
gt
mul
load 5
add
store 5
push 1
load 19
push 97
eq
sub
load 8
push 3
gt
mul
load 5
add
store 5
push 1
load 20
push 117
eq
sub
load 8
push 4
gt
mul
load 5
add
store 5
push 1
load 21
push 115
eq
sub
load 8
push 5
gt
mul
load 5
add
store 5
push 1
load 22
push 101
eq
sub
load 8
push 6
gt
mul
load 5
add
store 5
load 8
push 7
sub
store 6
load 6
push 0
lt
jz wd11_delta_positive
push 0
load 6
sub
store 6
wd11_delta_positive:
load 5
load 6
add
store 5
load 5
load 9
lt
jz wd11_next
load 5
store 9
push 7
store 8
push 98
store 16
push 101
store 17
push 99
store 18
push 97
store 19
push 117
store 20
push 115
store 21
push 101
store 22
wd11_next:
wd12:
push 0
store 5
push 1
load 16
push 98
eq
sub
load 8
push 0
gt
mul
load 5
add
store 5
push 1
load 17
push 101
eq
sub
load 8
push 1
gt
mul
load 5
add
store 5
push 1
load 18
push 101
eq
sub
load 8
push 2
gt
mul
load 5
add
store 5
push 1
load 19
push 110
eq
sub
load 8
push 3
gt
mul
load 5
add
store 5
load 8
push 4
sub
store 6
load 6
push 0
lt
jz wd12_delta_positive
push 0
load 6
sub
store 6
wd12_delta_positive:
load 5
load 6
add
store 5
load 5
load 9
lt
jz wd12_next
load 5
store 9
push 4
store 8
push 98
store 16
push 101
store 17
push 101
store 18
push 110
store 19
wd12_next:
wd13:
push 0
store 5
push 1
load 16
push 98
eq
sub
load 8
push 0
gt
mul
load 5
add
store 5
push 1
load 17
push 101
eq
sub
load 8
push 1
gt
mul
load 5
add
store 5
push 1
load 18
push 102
eq
sub
load 8
push 2
gt
mul
load 5
add
store 5
push 1
load 19
push 111
eq
sub
load 8
push 3
gt
mul
load 5
add
store 5
push 1
load 20
push 114
eq
sub
load 8
push 4
gt
mul
load 5
add
store 5
push 1
load 21
push 101
eq
sub
load 8
push 5
gt
mul
load 5
add
store 5
load 8
push 6
sub
store 6
load 6
push 0
lt
jz wd13_delta_positive
push 0
load 6
sub
store 6
wd13_delta_positive:
load 5
load 6
add
store 5
load 5
load 9
lt
jz wd13_next
load 5
store 9
push 6
store 8
push 98
store 16
push 101
store 17
push 102
store 18
push 111
store 19
push 114
store 20
push 101
store 21
wd13_next:
wd14:
push 0
store 5
push 1
load 16
push 98
eq
sub
load 8
push 0
gt
mul
load 5
add
store 5
push 1
load 17
push 105
eq
sub
load 8
push 1
gt
mul
load 5
add
store 5
push 1
load 18
push 103
eq
sub
load 8
push 2
gt
mul
load 5
add
store 5
load 8
push 3
sub
store 6
load 6
push 0
lt
jz wd14_delta_positive
push 0
load 6
sub
store 6
wd14_delta_positive:
load 5
load 6
add
store 5
load 5
load 9
lt
jz wd14_next
load 5
store 9
push 3
store 8
push 98
store 16
push 105
store 17
push 103
store 18
wd14_next:
wd15:
push 0
store 5
push 1
load 16
push 98
eq
sub
load 8
push 0
gt
mul
load 5
add
store 5
push 1
load 17
push 111
eq
sub
load 8
push 1
gt
mul
load 5
add
store 5
push 1
load 18
push 111
eq
sub
load 8
push 2
gt
mul
load 5
add
store 5
push 1
load 19
push 107
eq
sub
load 8
push 3
gt
mul
load 5
add
store 5
load 8
push 4
sub
store 6
load 6
push 0
lt
jz wd15_delta_positive
push 0
load 6
sub
store 6
wd15_delta_positive:
load 5
load 6
add
store 5
load 5
load 9
lt
jz wd15_next
load 5
store 9
push 4
store 8
push 98
store 16
push 111
store 17
push 111
store 18
push 107
store 19
wd15_next:
wd16:
push 0
store 5
push 1
load 16
push 98
eq
sub
load 8
push 0
gt
mul
load 5
add
store 5
push 1
load 17
push 117
eq
sub
load 8
push 1
gt
mul
load 5
add
store 5
push 1
load 18
push 116
eq
sub
load 8
push 2
gt
mul
load 5
add
store 5
load 8
push 3
sub
store 6
load 6
push 0
lt
jz wd16_delta_positive
push 0
load 6
sub
store 6
wd16_delta_positive:
load 5
load 6
add
store 5
load 5
load 9
lt
jz wd16_next
load 5
store 9
push 3
store 8
push 98
store 16
push 117
store 17
push 116
store 18
wd16_next:
wd17:
push 0
store 5
push 1
load 16
push 98
eq
sub
load 8
push 0
gt
mul
load 5
add
store 5
push 1
load 17
push 121
eq
sub
load 8
push 1
gt
mul
load 5
add
store 5
load 8
push 2
sub
store 6
load 6
push 0
lt
jz wd17_delta_positive
push 0
load 6
sub
store 6
wd17_delta_positive:
load 5
load 6
add
store 5
load 5
load 9
lt
jz wd17_next
load 5
store 9
push 2
store 8
push 98
store 16
push 121
store 17
wd17_next:
wd18:
push 0
store 5
push 1
load 16
push 99
eq
sub
load 8
push 0
gt
mul
load 5
add
store 5
push 1
load 17
push 97
eq
sub
load 8
push 1
gt
mul
load 5
add
store 5
push 1
load 18
push 108
eq
sub
load 8
push 2
gt
mul
load 5
add
store 5
push 1
load 19
push 108
eq
sub
load 8
push 3
gt
mul
load 5
add
store 5
load 8
push 4
sub
store 6
load 6
push 0
lt
jz wd18_delta_positive
push 0
load 6
sub
store 6
wd18_delta_positive:
load 5
load 6
add
store 5
load 5
load 9
lt
jz wd18_next
load 5
store 9
push 4
store 8
push 99
store 16
push 97
store 17
push 108
store 18
push 108
store 19
wd18_next:
wd19:
push 0
store 5
push 1
load 16
push 99
eq
sub
load 8
push 0
gt
mul
load 5
add
store 5
push 1
load 17
push 97
eq
sub
load 8
push 1
gt
mul
load 5
add
store 5
push 1
load 18
push 110
eq
sub
load 8
push 2
gt
mul
load 5
add
store 5
load 8
push 3
sub
store 6
load 6
push 0
lt
jz wd19_delta_positive
push 0
load 6
sub
store 6
wd19_delta_positive:
load 5
load 6
add
store 5
load 5
load 9
lt
jz wd19_next
load 5
store 9
push 3
store 8
push 99
store 16
push 97
store 17
push 110
store 18
wd19_next:
wd20:
push 0
store 5
push 1
load 16
push 99
eq
sub
load 8
push 0
gt
mul
load 5
add
store 5
push 1
load 17
push 111
eq
sub
load 8
push 1
gt
mul
load 5
add
store 5
push 1
load 18
push 109
eq
sub
load 8
push 2
gt
mul
load 5
add
store 5
push 1
load 19
push 101
eq
sub
load 8
push 3
gt
mul
load 5
add
store 5
load 8
push 4
sub
store 6
load 6
push 0
lt
jz wd20_delta_positive
push 0
load 6
sub
store 6
wd20_delta_positive:
load 5
load 6
add
store 5
load 5
load 9
lt
jz wd20_next
load 5
store 9
push 4
store 8
push 99
store 16
push 111
store 17
push 109
store 18
push 101
store 19
wd20_next:
wd21:
push 0
store 5
push 1
load 16
push 100
eq
sub
load 8
push 0
gt
mul
load 5
add
store 5
push 1
load 17
push 97
eq
sub
load 8
push 1
gt
mul
load 5
add
store 5
push 1
load 18
push 121
eq
sub
load 8
push 2
gt
mul
load 5
add
store 5
load 8
push 3
sub
store 6
load 6
push 0
lt
jz wd21_delta_positive
push 0
load 6
sub
store 6
wd21_delta_positive:
load 5
load 6
add
store 5
load 5
load 9
lt
jz wd21_next
load 5
store 9
push 3
store 8
push 100
store 16
push 97
store 17
push 121
store 18
wd21_next:
wd22:
push 0
store 5
push 1
load 16
push 100
eq
sub
load 8
push 0
gt
mul
load 5
add
store 5
push 1
load 17
push 105
eq
sub
load 8
push 1
gt
mul
load 5
add
store 5
push 1
load 18
push 100
eq
sub
load 8
push 2
gt
mul
load 5
add
store 5
load 8
push 3
sub
store 6
load 6
push 0
lt
jz wd22_delta_positive
push 0
load 6
sub
store 6
wd22_delta_positive:
load 5
load 6
add
store 5
load 5
load 9
lt
jz wd22_next
load 5
store 9
push 3
store 8
push 100
store 16
push 105
store 17
push 100
store 18
wd22_next:
wd23:
push 0
store 5
push 1
load 16
push 100
eq
sub
load 8
push 0
gt
mul
load 5
add
store 5
push 1
load 17
push 111
eq
sub
load 8
push 1
gt
mul
load 5
add
store 5
load 8
push 2
sub
store 6
load 6
push 0
lt
jz wd23_delta_positive
push 0
load 6
sub
store 6
wd23_delta_positive:
load 5
load 6
add
store 5
load 5
load 9
lt
jz wd23_next
load 5
store 9
push 2
store 8
push 100
store 16
push 111
store 17
wd23_next:
wd24:
push 0
store 5
push 1
load 16
push 100
eq
sub
load 8
push 0
gt
mul
load 5
add
store 5
push 1
load 17
push 111
eq
sub
load 8
push 1
gt
mul
load 5
add
store 5
push 1
load 18
push 119
eq
sub
load 8
push 2
gt
mul
load 5
add
store 5
push 1
load 19
push 110
eq
sub
load 8
push 3
gt
mul
load 5
add
store 5
load 8
push 4
sub
store 6
load 6
push 0
lt
jz wd24_delta_positive
push 0
load 6
sub
store 6
wd24_delta_positive:
load 5
load 6
add
store 5
load 5
load 9
lt
jz wd24_next
load 5
store 9
push 4
store 8
push 100
store 16
push 111
store 17
push 119
store 18
push 110
store 19
wd24_next:
wd25:
push 0
store 5
push 1
load 16
push 101
eq
sub
load 8
push 0
gt
mul
load 5
add
store 5
push 1
load 17
push 97
eq
sub
load 8
push 1
gt
mul
load 5
add
store 5
push 1
load 18
push 99
eq
sub
load 8
push 2
gt
mul
load 5
add
store 5
push 1
load 19
push 104
eq
sub
load 8
push 3
gt
mul
load 5
add
store 5
load 8
push 4
sub
store 6
load 6
push 0
lt
jz wd25_delta_positive
push 0
load 6
sub
store 6
wd25_delta_positive:
load 5
load 6
add
store 5
load 5
load 9
lt
jz wd25_next
load 5
store 9
push 4
store 8
push 101
store 16
push 97
store 17
push 99
store 18
push 104
store 19
wd25_next:
wd26:
push 0
store 5
push 1
load 16
push 101
eq
sub
load 8
push 0
gt
mul
load 5
add
store 5
push 1
load 17
push 118
eq
sub
load 8
push 1
gt
mul
load 5
add
store 5
push 1
load 18
push 101
eq
sub
load 8
push 2
gt
mul
load 5
add
store 5
push 1
load 19
push 110
eq
sub
load 8
push 3
gt
mul
load 5
add
store 5
load 8
push 4
sub
store 6
load 6
push 0
lt
jz wd26_delta_positive
push 0
load 6
sub
store 6
wd26_delta_positive:
load 5
load 6
add
store 5
load 5
load 9
lt
jz wd26_next
load 5
store 9
push 4
store 8
push 101
store 16
push 118
store 17
push 101
store 18
push 110
store 19
wd26_next:
wd27:
push 0
store 5
push 1
load 16
push 102
eq
sub
load 8
push 0
gt
mul
load 5
add
store 5
push 1
load 17
push 105
eq
sub
load 8
push 1
gt
mul
load 5
add
store 5
push 1
load 18
push 110
eq
sub
load 8
push 2
gt
mul
load 5
add
store 5
push 1
load 19
push 100
eq
sub
load 8
push 3
gt
mul
load 5
add
store 5
load 8
push 4
sub
store 6
load 6
push 0
lt
jz wd27_delta_positive
push 0
load 6
sub
store 6
wd27_delta_positive:
load 5
load 6
add
store 5
load 5
load 9
lt
jz wd27_next
load 5
store 9
push 4
store 8
push 102
store 16
push 105
store 17
push 110
store 18
push 100
store 19
wd27_next:
wd28:
push 0
store 5
push 1
load 16
push 102
eq
sub
load 8
push 0
gt
mul
load 5
add
store 5
push 1
load 17
push 105
eq
sub
load 8
push 1
gt
mul
load 5
add
store 5
push 1
load 18
push 114
eq
sub
load 8
push 2
gt
mul
load 5
add
store 5
push 1
load 19
push 115
eq
sub
load 8
push 3
gt
mul
load 5
add
store 5
push 1
load 20
push 116
eq
sub
load 8
push 4
gt
mul
load 5
add
store 5
load 8
push 5
sub
store 6
load 6
push 0
lt
jz wd28_delta_positive
push 0
load 6
sub
store 6
wd28_delta_positive:
load 5
load 6
add
store 5
load 5
load 9
lt
jz wd28_next
load 5
store 9
push 5
store 8
push 102
store 16
push 105
store 17
push 114
store 18
push 115
store 19
push 116
store 20
wd28_next:
wd29:
push 0
store 5
push 1
load 16
push 102
eq
sub
load 8
push 0
gt
mul
load 5
add
store 5
push 1
load 17
push 111
eq
sub
load 8
push 1
gt
mul
load 5
add
store 5
push 1
load 18
push 114
eq
sub
load 8
push 2
gt
mul
load 5
add
store 5
load 8
push 3
sub
store 6
load 6
push 0
lt
jz wd29_delta_positive
push 0
load 6
sub
store 6
wd29_delta_positive:
load 5
load 6
add
store 5
load 5
load 9
lt
jz wd29_next
load 5
store 9
push 3
store 8
push 102
store 16
push 111
store 17
push 114
store 18
wd29_next:
wd30:
push 0
store 5
push 1
load 16
push 102
eq
sub
load 8
push 0
gt
mul
load 5
add
store 5
push 1
load 17
push 114
eq
sub
load 8
push 1
gt
mul
load 5
add
store 5
push 1
load 18
push 111
eq
sub
load 8
push 2
gt
mul
load 5
add
store 5
push 1
load 19
push 109
eq
sub
load 8
push 3
gt
mul
load 5
add
store 5
load 8
push 4
sub
store 6
load 6
push 0
lt
jz wd30_delta_positive
push 0
load 6
sub
store 6
wd30_delta_positive:
load 5
load 6
add
store 5
load 5
load 9
lt
jz wd30_next
load 5
store 9
push 4
store 8
push 102
store 16
push 114
store 17
push 111
store 18
push 109
store 19
wd30_next:
wd31:
push 0
store 5
push 1
load 16
push 103
eq
sub
load 8
push 0
gt
mul
load 5
add
store 5
push 1
load 17
push 101
eq
sub
load 8
push 1
gt
mul
load 5
add
store 5
push 1
load 18
push 116
eq
sub
load 8
push 2
gt
mul
load 5
add
store 5
load 8
push 3
sub
store 6
load 6
push 0
lt
jz wd31_delta_positive
push 0
load 6
sub
store 6
wd31_delta_positive:
load 5
load 6
add
store 5
load 5
load 9
lt
jz wd31_next
load 5
store 9
push 3
store 8
push 103
store 16
push 101
store 17
push 116
store 18
wd31_next:
wd32:
push 0
store 5
push 1
load 16
push 103
eq
sub
load 8
push 0
gt
mul
load 5
add
store 5
push 1
load 17
push 105
eq
sub
load 8
push 1
gt
mul
load 5
add
store 5
push 1
load 18
push 118
eq
sub
load 8
push 2
gt
mul
load 5
add
store 5
push 1
load 19
push 101
eq
sub
load 8
push 3
gt
mul
load 5
add
store 5
load 8
push 4
sub
store 6
load 6
push 0
lt
jz wd32_delta_positive
push 0
load 6
sub
store 6
wd32_delta_positive:
load 5
load 6
add
store 5
load 5
load 9
lt
jz wd32_next
load 5
store 9
push 4
store 8
push 103
store 16
push 105
store 17
push 118
store 18
push 101
store 19
wd32_next:
wd33:
push 0
store 5
push 1
load 16
push 103
eq
sub
load 8
push 0
gt
mul
load 5
add
store 5
push 1
load 17
push 111
eq
sub
load 8
push 1
gt
mul
load 5
add
store 5
load 8
push 2
sub
store 6
load 6
push 0
lt
jz wd33_delta_positive
push 0
load 6
sub
store 6
wd33_delta_positive:
load 5
load 6
add
store 5
load 5
load 9
lt
jz wd33_next
load 5
store 9
push 2
store 8
push 103
store 16
push 111
store 17
wd33_next:
wd34:
push 0
store 5
push 1
load 16
push 103
eq
sub
load 8
push 0
gt
mul
load 5
add
store 5
push 1
load 17
push 111
eq
sub
load 8
push 1
gt
mul
load 5
add
store 5
push 1
load 18
push 111
eq
sub
load 8
push 2
gt
mul
load 5
add
store 5
push 1
load 19
push 100
eq
sub
load 8
push 3
gt
mul
load 5
add
store 5
load 8
push 4
sub
store 6
load 6
push 0
lt
jz wd34_delta_positive
push 0
load 6
sub
store 6
wd34_delta_positive:
load 5
load 6
add
store 5
load 5
load 9
lt
jz wd34_next
load 5
store 9
push 4
store 8
push 103
store 16
push 111
store 17
push 111
store 18
push 100
store 19
wd34_next:
wd35:
push 0
store 5
push 1
load 16
push 103
eq
sub
load 8
push 0
gt
mul
load 5
add
store 5
push 1
load 17
push 114
eq
sub
load 8
push 1
gt
mul
load 5
add
store 5
push 1
load 18
push 101
eq
sub
load 8
push 2
gt
mul
load 5
add
store 5
push 1
load 19
push 97
eq
sub
load 8
push 3
gt
mul
load 5
add
store 5
push 1
load 20
push 116
eq
sub
load 8
push 4
gt
mul
load 5
add
store 5
load 8
push 5
sub
store 6
load 6
push 0
lt
jz wd35_delta_positive
push 0
load 6
sub
store 6
wd35_delta_positive:
load 5
load 6
add
store 5
load 5
load 9
lt
jz wd35_next
load 5
store 9
push 5
store 8
push 103
store 16
push 114
store 17
push 101
store 18
push 97
store 19
push 116
store 20
wd35_next:
wd36:
push 0
store 5
push 1
load 16
push 104
eq
sub
load 8
push 0
gt
mul
load 5
add
store 5
push 1
load 17
push 97
eq
sub
load 8
push 1
gt
mul
load 5
add
store 5
push 1
load 18
push 100
eq
sub
load 8
push 2
gt
mul
load 5
add
store 5
load 8
push 3
sub
store 6
load 6
push 0
lt
jz wd36_delta_positive
push 0
load 6
sub
store 6
wd36_delta_positive:
load 5
load 6
add
store 5
load 5
load 9
lt
jz wd36_next
load 5
store 9
push 3
store 8
push 104
store 16
push 97
store 17
push 100
store 18
wd36_next:
wd37:
push 0
store 5
push 1
load 16
push 104
eq
sub
load 8
push 0
gt
mul
load 5
add
store 5
push 1
load 17
push 97
eq
sub
load 8
push 1
gt
mul
load 5
add
store 5
push 1
load 18
push 115
eq
sub
load 8
push 2
gt
mul
load 5
add
store 5
load 8
push 3
sub
store 6
load 6
push 0
lt
jz wd37_delta_positive
push 0
load 6
sub
store 6
wd37_delta_positive:
load 5
load 6
add
store 5
load 5
load 9
lt
jz wd37_next
load 5
store 9
push 3
store 8
push 104
store 16
push 97
store 17
push 115
store 18
wd37_next:
wd38:
push 0
store 5
push 1
load 16
push 104
eq
sub
load 8
push 0
gt
mul
load 5
add
store 5
push 1
load 17
push 97
eq
sub
load 8
push 1
gt
mul
load 5
add
store 5
push 1
load 18
push 118
eq
sub
load 8
push 2
gt
mul
load 5
add
store 5
push 1
load 19
push 101
eq
sub
load 8
push 3
gt
mul
load 5
add
store 5
load 8
push 4
sub
store 6
load 6
push 0
lt
jz wd38_delta_positive
push 0
load 6
sub
store 6
wd38_delta_positive:
load 5
load 6
add
store 5
load 5
load 9
lt
jz wd38_next
load 5
store 9
push 4
store 8
push 104
store 16
push 97
store 17
push 118
store 18
push 101
store 19
wd38_next:
wd39:
push 0
store 5
push 1
load 16
push 104
eq
sub
load 8
push 0
gt
mul
load 5
add
store 5
push 1
load 17
push 101
eq
sub
load 8
push 1
gt
mul
load 5
add
store 5
load 8
push 2
sub
store 6
load 6
push 0
lt
jz wd39_delta_positive
push 0
load 6
sub
store 6
wd39_delta_positive:
load 5
load 6
add
store 5
load 5
load 9
lt
jz wd39_next
load 5
store 9
push 2
store 8
push 104
store 16
push 101
store 17
wd39_next:
wd40:
push 0
store 5
push 1
load 16
push 104
eq
sub
load 8
push 0
gt
mul
load 5
add
store 5
push 1
load 17
push 101
eq
sub
load 8
push 1
gt
mul
load 5
add
store 5
push 1
load 18
push 114
eq
sub
load 8
push 2
gt
mul
load 5
add
store 5
load 8
push 3
sub
store 6
load 6
push 0
lt
jz wd40_delta_positive
push 0
load 6
sub
store 6
wd40_delta_positive:
load 5
load 6
add
store 5
load 5
load 9
lt
jz wd40_next
load 5
store 9
push 3
store 8
push 104
store 16
push 101
store 17
push 114
store 18
wd40_next:
wd41:
push 0
store 5
push 1
load 16
push 104
eq
sub
load 8
push 0
gt
mul
load 5
add
store 5
push 1
load 17
push 101
eq
sub
load 8
push 1
gt
mul
load 5
add
store 5
push 1
load 18
push 114
eq
sub
load 8
push 2
gt
mul
load 5
add
store 5
push 1
load 19
push 101
eq
sub
load 8
push 3
gt
mul
load 5
add
store 5
load 8
push 4
sub
store 6
load 6
push 0
lt
jz wd41_delta_positive
push 0
load 6
sub
store 6
wd41_delta_positive:
load 5
load 6
add
store 5
load 5
load 9
lt
jz wd41_next
load 5
store 9
push 4
store 8
push 104
store 16
push 101
store 17
push 114
store 18
push 101
store 19
wd41_next:
wd42:
push 0
store 5
push 1
load 16
push 104
eq
sub
load 8
push 0
gt
mul
load 5
add
store 5
push 1
load 17
push 111
eq
sub
load 8
push 1
gt
mul
load 5
add
store 5
push 1
load 18
push 109
eq
sub
load 8
push 2
gt
mul
load 5
add
store 5
push 1
load 19
push 101
eq
sub
load 8
push 3
gt
mul
load 5
add
store 5
load 8
push 4
sub
store 6
load 6
push 0
lt
jz wd42_delta_positive
push 0
load 6
sub
store 6
wd42_delta_positive:
load 5
load 6
add
store 5
load 5
load 9
lt
jz wd42_next
load 5
store 9
push 4
store 8
push 104
store 16
push 111
store 17
push 109
store 18
push 101
store 19
wd42_next:
wd43:
push 0
store 5
push 1
load 16
push 104
eq
sub
load 8
push 0
gt
mul
load 5
add
store 5
push 1
load 17
push 111
eq
sub
load 8
push 1
gt
mul
load 5
add
store 5
push 1
load 18
push 119
eq
sub
load 8
push 2
gt
mul
load 5
add
store 5
load 8
push 3
sub
store 6
load 6
push 0
lt
jz wd43_delta_positive
push 0
load 6
sub
store 6
wd43_delta_positive:
load 5
load 6
add
store 5
load 5
load 9
lt
jz wd43_next
load 5
store 9
push 3
store 8
push 104
store 16
push 111
store 17
push 119
store 18
wd43_next:
wd44:
push 0
store 5
push 1
load 16
push 105
eq
sub
load 8
push 0
gt
mul
load 5
add
store 5
push 1
load 17
push 102
eq
sub
load 8
push 1
gt
mul
load 5
add
store 5
load 8
push 2
sub
store 6
load 6
push 0
lt
jz wd44_delta_positive
push 0
load 6
sub
store 6
wd44_delta_positive:
load 5
load 6
add
store 5
load 5
load 9
lt
jz wd44_next
load 5
store 9
push 2
store 8
push 105
store 16
push 102
store 17
wd44_next:
wd45:
push 0
store 5
push 1
load 16
push 105
eq
sub
load 8
push 0
gt
mul
load 5
add
store 5
push 1
load 17
push 110
eq
sub
load 8
push 1
gt
mul
load 5
add
store 5
load 8
push 2
sub
store 6
load 6
push 0
lt
jz wd45_delta_positive
push 0
load 6
sub
store 6
wd45_delta_positive:
load 5
load 6
add
store 5
load 5
load 9
lt
jz wd45_next
load 5
store 9
push 2
store 8
push 105
store 16
push 110
store 17
wd45_next:
wd46:
push 0
store 5
push 1
load 16
push 105
eq
sub
load 8
push 0
gt
mul
load 5
add
store 5
push 1
load 17
push 110
eq
sub
load 8
push 1
gt
mul
load 5
add
store 5
push 1
load 18
push 116
eq
sub
load 8
push 2
gt
mul
load 5
add
store 5
push 1
load 19
push 111
eq
sub
load 8
push 3
gt
mul
load 5
add
store 5
load 8
push 4
sub
store 6
load 6
push 0
lt
jz wd46_delta_positive
push 0
load 6
sub
store 6
wd46_delta_positive:
load 5
load 6
add
store 5
load 5
load 9
lt
jz wd46_next
load 5
store 9
push 4
store 8
push 105
store 16
push 110
store 17
push 116
store 18
push 111
store 19
wd46_next:
wd47:
push 0
store 5
push 1
load 16
push 105
eq
sub
load 8
push 0
gt
mul
load 5
add
store 5
push 1
load 17
push 115
eq
sub
load 8
push 1
gt
mul
load 5
add
store 5
load 8
push 2
sub
store 6
load 6
push 0
lt
jz wd47_delta_positive
push 0
load 6
sub
store 6
wd47_delta_positive:
load 5
load 6
add
store 5
load 5
load 9
lt
jz wd47_next
load 5
store 9
push 2
store 8
push 105
store 16
push 115
store 17
wd47_next:
wd48:
push 0
store 5
push 1
load 16
push 105
eq
sub
load 8
push 0
gt
mul
load 5
add
store 5
push 1
load 17
push 116
eq
sub
load 8
push 1
gt
mul
load 5
add
store 5
load 8
push 2
sub
store 6
load 6
push 0
lt
jz wd48_delta_positive
push 0
load 6
sub
store 6
wd48_delta_positive:
load 5
load 6
add
store 5
load 5
load 9
lt
jz wd48_next
load 5
store 9
push 2
store 8
push 105
store 16
push 116
store 17
wd48_next:
wd49:
push 0
store 5
push 1
load 16
push 106
eq
sub
load 8
push 0
gt
mul
load 5
add
store 5
push 1
load 17
push 117
eq
sub
load 8
push 1
gt
mul
load 5
add
store 5
push 1
load 18
push 115
eq
sub
load 8
push 2
gt
mul
load 5
add
store 5
push 1
load 19
push 116
eq
sub
load 8
push 3
gt
mul
load 5
add
store 5
load 8
push 4
sub
store 6
load 6
push 0
lt
jz wd49_delta_positive
push 0
load 6
sub
store 6
wd49_delta_positive:
load 5
load 6
add
store 5
load 5
load 9
lt
jz wd49_next
load 5
store 9
push 4
store 8
push 106
store 16
push 117
store 17
push 115
store 18
push 116
store 19
wd49_next:
wd50:
push 0
store 5
push 1
load 16
push 107
eq
sub
load 8
push 0
gt
mul
load 5
add
store 5
push 1
load 17
push 110
eq
sub
load 8
push 1
gt
mul
load 5
add
store 5
push 1
load 18
push 111
eq
sub
load 8
push 2
gt
mul
load 5
add
store 5
push 1
load 19
push 119
eq
sub
load 8
push 3
gt
mul
load 5
add
store 5
load 8
push 4
sub
store 6
load 6
push 0
lt
jz wd50_delta_positive
push 0
load 6
sub
store 6
wd50_delta_positive:
load 5
load 6
add
store 5
load 5
load 9
lt
jz wd50_next
load 5
store 9
push 4
store 8
push 107
store 16
push 110
store 17
push 111
store 18
push 119
store 19
wd50_next:
wd51:
push 0
store 5
push 1
load 16
push 108
eq
sub
load 8
push 0
gt
mul
load 5
add
store 5
push 1
load 17
push 105
eq
sub
load 8
push 1
gt
mul
load 5
add
store 5
push 1
load 18
push 107
eq
sub
load 8
push 2
gt
mul
load 5
add
store 5
push 1
load 19
push 101
eq
sub
load 8
push 3
gt
mul
load 5
add
store 5
load 8
push 4
sub
store 6
load 6
push 0
lt
jz wd51_delta_positive
push 0
load 6
sub
store 6
wd51_delta_positive:
load 5
load 6
add
store 5
load 5
load 9
lt
jz wd51_next
load 5
store 9
push 4
store 8
push 108
store 16
push 105
store 17
push 107
store 18
push 101
store 19
wd51_next:
wd52:
push 0
store 5
push 1
load 16
push 108
eq
sub
load 8
push 0
gt
mul
load 5
add
store 5
push 1
load 17
push 105
eq
sub
load 8
push 1
gt
mul
load 5
add
store 5
push 1
load 18
push 116
eq
sub
load 8
push 2
gt
mul
load 5
add
store 5
push 1
load 19
push 116
eq
sub
load 8
push 3
gt
mul
load 5
add
store 5
push 1
load 20
push 108
eq
sub
load 8
push 4
gt
mul
load 5
add
store 5
push 1
load 21
push 101
eq
sub
load 8
push 5
gt
mul
load 5
add
store 5
load 8
push 6
sub
store 6
load 6
push 0
lt
jz wd52_delta_positive
push 0
load 6
sub
store 6
wd52_delta_positive:
load 5
load 6
add
store 5
load 5
load 9
lt
jz wd52_next
load 5
store 9
push 6
store 8
push 108
store 16
push 105
store 17
push 116
store 18
push 116
store 19
push 108
store 20
push 101
store 21
wd52_next:
jmp note_draw
end
