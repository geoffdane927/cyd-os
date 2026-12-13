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
filemkdir "/DATA"
drop
fileexists "/DATA/WORDS.TXT"
jz init_word_dictionary
jmp train_draw
init_word_dictionary:
fileopen "/DATA/WORDS.TXT" write
jz train_draw
push 97
filewrite
drop
push 98
filewrite
drop
push 111
filewrite
drop
push 117
filewrite
drop
push 116
filewrite
drop
push 10
filewrite
drop
push 97
filewrite
drop
push 102
filewrite
drop
push 116
filewrite
drop
push 101
filewrite
drop
push 114
filewrite
drop
push 10
filewrite
drop
push 97
filewrite
drop
push 103
filewrite
drop
push 97
filewrite
drop
push 105
filewrite
drop
push 110
filewrite
drop
push 10
filewrite
drop
push 97
filewrite
drop
push 108
filewrite
drop
push 108
filewrite
drop
push 10
filewrite
drop
push 97
filewrite
drop
push 108
filewrite
drop
push 115
filewrite
drop
push 111
filewrite
drop
push 10
filewrite
drop
push 97
filewrite
drop
push 110
filewrite
drop
push 10
filewrite
drop
push 97
filewrite
drop
push 110
filewrite
drop
push 100
filewrite
drop
push 10
filewrite
drop
push 97
filewrite
drop
push 110
filewrite
drop
push 121
filewrite
drop
push 10
filewrite
drop
push 97
filewrite
drop
push 114
filewrite
drop
push 101
filewrite
drop
push 10
filewrite
drop
push 98
filewrite
drop
push 97
filewrite
drop
push 99
filewrite
drop
push 107
filewrite
drop
push 10
filewrite
drop
push 98
filewrite
drop
push 101
filewrite
drop
push 10
filewrite
drop
push 98
filewrite
drop
push 101
filewrite
drop
push 101
filewrite
drop
push 110
filewrite
drop
push 10
filewrite
drop
push 98
filewrite
drop
push 105
filewrite
drop
push 103
filewrite
drop
push 10
filewrite
drop
push 98
filewrite
drop
push 111
filewrite
drop
push 111
filewrite
drop
push 107
filewrite
drop
push 10
filewrite
drop
push 98
filewrite
drop
push 117
filewrite
drop
push 116
filewrite
drop
push 10
filewrite
drop
push 98
filewrite
drop
push 121
filewrite
drop
push 10
filewrite
drop
push 99
filewrite
drop
push 97
filewrite
drop
push 108
filewrite
drop
push 108
filewrite
drop
push 10
filewrite
drop
push 99
filewrite
drop
push 97
filewrite
drop
push 110
filewrite
drop
push 10
filewrite
drop
push 99
filewrite
drop
push 111
filewrite
drop
push 109
filewrite
drop
push 101
filewrite
drop
push 10
filewrite
drop
push 100
filewrite
drop
push 97
filewrite
drop
push 121
filewrite
drop
push 10
filewrite
drop
push 100
filewrite
drop
push 105
filewrite
drop
push 100
filewrite
drop
push 10
filewrite
drop
push 100
filewrite
drop
push 111
filewrite
drop
push 10
filewrite
drop
push 100
filewrite
drop
push 111
filewrite
drop
push 119
filewrite
drop
push 110
filewrite
drop
push 10
filewrite
drop
push 102
filewrite
drop
push 111
filewrite
drop
push 114
filewrite
drop
push 10
filewrite
drop
push 102
filewrite
drop
push 114
filewrite
drop
push 111
filewrite
drop
push 109
filewrite
drop
push 10
filewrite
drop
push 103
filewrite
drop
push 101
filewrite
drop
push 116
filewrite
drop
push 10
filewrite
drop
push 103
filewrite
drop
push 111
filewrite
drop
push 10
filewrite
drop
push 103
filewrite
drop
push 111
filewrite
drop
push 111
filewrite
drop
push 100
filewrite
drop
push 10
filewrite
drop
push 104
filewrite
drop
push 97
filewrite
drop
push 100
filewrite
drop
push 10
filewrite
drop
push 104
filewrite
drop
push 97
filewrite
drop
push 115
filewrite
drop
push 10
filewrite
drop
push 104
filewrite
drop
push 97
filewrite
drop
push 118
filewrite
drop
push 101
filewrite
drop
push 10
filewrite
drop
push 104
filewrite
drop
push 101
filewrite
drop
push 10
filewrite
drop
push 104
filewrite
drop
push 101
filewrite
drop
push 114
filewrite
drop
push 10
filewrite
drop
push 104
filewrite
drop
push 101
filewrite
drop
push 114
filewrite
drop
push 101
filewrite
drop
push 10
filewrite
drop
push 104
filewrite
drop
push 111
filewrite
drop
push 109
filewrite
drop
push 101
filewrite
drop
push 10
filewrite
drop
push 105
filewrite
drop
push 102
filewrite
drop
push 10
filewrite
drop
push 105
filewrite
drop
push 110
filewrite
drop
push 10
filewrite
drop
push 105
filewrite
drop
push 110
filewrite
drop
push 116
filewrite
drop
push 111
filewrite
drop
push 10
filewrite
drop
push 105
filewrite
drop
push 115
filewrite
drop
push 10
filewrite
drop
push 105
filewrite
drop
push 116
filewrite
drop
push 10
filewrite
drop
push 106
filewrite
drop
push 117
filewrite
drop
push 115
filewrite
drop
push 116
filewrite
drop
push 10
filewrite
drop
push 107
filewrite
drop
push 110
filewrite
drop
push 111
filewrite
drop
push 119
filewrite
drop
push 10
filewrite
drop
push 108
filewrite
drop
push 105
filewrite
drop
push 107
filewrite
drop
push 101
filewrite
drop
push 10
filewrite
drop
fileclose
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
load 5
push 1
add
store 5
inkclear
; Yield so this same touchscreen press cannot trigger Save again.
wait 16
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
push 0
store 5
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
push 230
push 48
push 82
push 30
push green
fillrect
text 246 57 "FIND"
push 230
push 82
push 82
push 30
push green
fillrect
text 246 91 "ADD"
push 230
push 116
push 82
push 30
push 33808
fillrect
text 236 125 "SPACE"
push 230
push 150
push 82
push 30
push 33808
fillrect
text 246 159 "BACK"
push 230
push 184
push 82
push 30
push red
fillrect
text 242 193 "CLEAR"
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
load 8
push 0
gt
jz note_loop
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
; ---------------- SD-CARD WORD DICTIONARY ----------------
; One lowercase word per line in /DATA/WORDS.TXT. Alphabetical order breaks ties.
word_search_start:
load 8
push 0
gt
jz note_loop
load 8
store 6
push 32767
store 9
push 0
store 8
fileopen "/DATA/WORDS.TXT" read
jz word_file_error
push 0
store 5
push 0
store 30
push 0
store 31
word_read:
fileread
store 7
load 7
push -1
eq
jz word_got_byte
jmp word_finish_candidate
word_got_byte:
load 7
push 10
eq
jz word_check_cr
jmp word_finish_candidate
word_check_cr:
load 7
push 13
eq
jz word_store_char
jmp word_read
word_store_char:
load 30
push 10
lt
jz word_read
load 30
push 0
eq
jz word_char_0_next
load 6
push 0
gt
jz word_char_0_store
load 16
load 7
eq
jz word_char_0_mismatch
jmp word_char_0_store
word_char_0_mismatch:
load 31
push 1
add
store 31
word_char_0_store:
load 7
store 10
jmp word_char_done
word_char_0_next:
load 30
push 1
eq
jz word_char_1_next
load 6
push 1
gt
jz word_char_1_store
load 17
load 7
eq
jz word_char_1_mismatch
jmp word_char_1_store
word_char_1_mismatch:
load 31
push 1
add
store 31
word_char_1_store:
load 7
store 11
jmp word_char_done
word_char_1_next:
load 30
push 2
eq
jz word_char_2_next
load 6
push 2
gt
jz word_char_2_store
load 18
load 7
eq
jz word_char_2_mismatch
jmp word_char_2_store
word_char_2_mismatch:
load 31
push 1
add
store 31
word_char_2_store:
load 7
store 12
jmp word_char_done
word_char_2_next:
load 30
push 3
eq
jz word_char_3_next
load 6
push 3
gt
jz word_char_3_store
load 19
load 7
eq
jz word_char_3_mismatch
jmp word_char_3_store
word_char_3_mismatch:
load 31
push 1
add
store 31
word_char_3_store:
load 7
store 13
jmp word_char_done
word_char_3_next:
load 30
push 4
eq
jz word_char_4_next
load 6
push 4
gt
jz word_char_4_store
load 20
load 7
eq
jz word_char_4_mismatch
jmp word_char_4_store
word_char_4_mismatch:
load 31
push 1
add
store 31
word_char_4_store:
load 7
store 14
jmp word_char_done
word_char_4_next:
load 30
push 5
eq
jz word_char_5_next
load 6
push 5
gt
jz word_char_5_store
load 21
load 7
eq
jz word_char_5_mismatch
jmp word_char_5_store
word_char_5_mismatch:
load 31
push 1
add
store 31
word_char_5_store:
load 7
store 15
jmp word_char_done
word_char_5_next:
load 30
push 6
eq
jz word_char_6_next
load 6
push 6
gt
jz word_char_6_store
load 22
load 7
eq
jz word_char_6_mismatch
jmp word_char_6_store
word_char_6_mismatch:
load 31
push 1
add
store 31
word_char_6_store:
load 7
store 26
jmp word_char_done
word_char_6_next:
load 30
push 7
eq
jz word_char_7_next
load 6
push 7
gt
jz word_char_7_store
load 23
load 7
eq
jz word_char_7_mismatch
jmp word_char_7_store
word_char_7_mismatch:
load 31
push 1
add
store 31
word_char_7_store:
load 7
store 27
jmp word_char_done
word_char_7_next:
load 30
push 8
eq
jz word_char_8_next
load 6
push 8
gt
jz word_char_8_store
load 24
load 7
eq
jz word_char_8_mismatch
jmp word_char_8_store
word_char_8_mismatch:
load 31
push 1
add
store 31
word_char_8_store:
load 7
store 28
jmp word_char_done
word_char_8_next:
load 30
push 9
eq
jz word_char_9_next
load 6
push 9
gt
jz word_char_9_store
load 25
load 7
eq
jz word_char_9_mismatch
jmp word_char_9_store
word_char_9_mismatch:
load 31
push 1
add
store 31
word_char_9_store:
load 7
store 29
jmp word_char_done
word_char_9_next:
word_char_done:
load 30
push 1
add
store 30
load 5
push 1
add
store 5
jmp word_read
word_finish_candidate:
load 5
push 0
gt
jz word_candidate_done
load 5
load 6
sub
store 30
load 30
push 0
lt
jz word_delta_ready
push 0
load 30
sub
store 30
word_delta_ready:
load 31
load 30
add
store 31
load 31
load 9
lt
jz word_candidate_done
load 31
store 9
load 5
store 8
load 10
store 16
load 11
store 17
load 12
store 18
load 13
store 19
load 14
store 20
load 15
store 21
load 26
store 22
load 27
store 23
load 28
store 24
load 29
store 25
word_candidate_done:
push 0
store 5
push 0
store 30
push 0
store 31
load 7
push -1
eq
jz word_read
fileclose
jmp note_draw
word_file_error:
text 8 222 "WORD LIST ERROR"
jmp note_draw
end
