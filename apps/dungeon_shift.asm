; DUNGEON SHIFT - turn-based mini dungeon crawler
; Tap the four large direction pads to move. Collect the gold key,
; defeat/chase the slime, then reach the exit. Potions restore health.
; Hold top-left to exit.

clear black
text 8 6 "DUNGEON SHIFT"
text 8 25 "FIND KEY - REACH THE GATE"
push 1
store 4
push 1
store 5
push 3
store 6
push 3
store 7
push 0
store 8
push 3
store 9
push 0
store 10
push 3
store 11
push 0
store 12
push 0
store 13
push 3
store 14
push 0
store 15
push 0
store 16

draw_room:
push 0
push 42
push 320
push 198
push black
fillrect
; room border
push 12
push 52
push 296
push 4
push 8421
fillrect
push 12
push 202
push 296
push 4
push 8421
fillrect
push 12
push 52
push 4
push 154
push 8421
fillrect
push 304
push 52
push 4
push 154
push 8421
fillrect
; central pillars
push 104
push 92
push 24
push 24
push 33808
fillrect
push 192
push 142
push 24
push 24
push 33808
fillrect
; key until collected
load 8
jz no_key
push 6
push 4
push 10
push yellow
circle
no_key:
; potion until used
load 10
jz no_potion
push 9
push 4
push 7
push cyan
circle
no_potion:
; exit gate
push 13
push 4
push 12
push green
circle
; slime
load 6
load 7
push 10
push magenta
circle
; player
load 4
load 5
push 8
push cyan
circle
; movement pads
push 135
push 211
push 50
push 25
push 10565
fillrect
push 135
push 211
push 50
push 25
push 10565
rect
text 155 216 "UP"
push 75
push 211
push 50
push 25
push 10565
fillrect
text 91 216 "LEFT"
push 195
push 211
push 50
push 25
push 10565
fillrect
text 207 216 "RIGHT"
push 135
push 181
push 50
push 25
push 10565
fillrect
text 154 188 "DOWN"
text 12 42 "HP"
load 9
push 8
mul
store 17
push 42
push 43
load 17
push 4
push red
fillrect
text 228 42 "KEY"
load 8
jz key_status
text 260 42 "NO"
jmp room_input
key_status:
text 260 42 "YES"
room_input:
touch
store 3
store 2
store 1
store 0
load 3
jz room_wait
; identify one of four controls
load 1
push 210
lt
jz check_down
load 0
push 135
lt
jz move_left
load 0
push 185
gt
jz move_right
jmp room_wait
check_down:
load 1
push 180
lt
jz room_wait
load 0
push 135
lt
jz move_left
load 0
push 185
gt
jz move_right
jmp move_up
move_left:
load 4
push 1
gt
jz player_turn
load 4
push 1
sub
store 4
jmp player_turn
move_right:
load 4
push 8
lt
jz player_turn
load 4
push 1
add
store 4
jmp player_turn
move_up:
load 5
push 1
gt
jz player_turn
load 5
push 1
sub
store 5
jmp player_turn
move_down:
load 5
push 5
lt
jz player_turn
load 5
push 1
add
store 5
player_turn:
; key tile at (6,4)
load 4
push 6
eq
jz potion_check
load 5
push 4
eq
jz potion_check
push 0
store 8
potion_check:
load 4
push 9
eq
jz enemy_turn
load 5
push 4
eq
jz enemy_turn
load 10
jz enemy_turn
push 0
store 10
load 9
push 1
add
store 9
enemy_turn:
; slime moves one tile toward player on each move
load 6
load 4
lt
jz slime_left
load 6
push 1
sub
store 6
jmp slime_y
slime_left:
load 6
load 4
gt
jz slime_y
load 6
push 1
add
store 6
slime_y:
load 7
load 5
lt
jz slime_y_down
load 7
push 1
sub
store 7
jmp enemy_hit
slime_y_down:
load 7
load 5
gt
jz enemy_hit
load 7
push 1
add
store 7
enemy_hit:
; if slime reaches player, lose one HP and reset slime
load 6
load 4
eq
jz gate_check
load 7
load 5
eq
jz gate_check
load 9
push 1
sub
store 9
push 7
store 6
push 3
store 7
gate_check:
load 4
push 13
eq
jz room_wait
load 5
push 4
eq
jz room_wait
load 8
jz victory
jmp room_wait
victory:
clear black
text 92 74 "DUNGEON CLEARED"
text 62 110 "THE KEY FITS!"
text 60 178 "HOLD TOP LEFT TO EXIT"
end
room_wait:
load 9
push 0
gt
jz defeated
wait 100
jmp draw_room
defeated:
clear black
text 112 82 "FALLEN"
text 64 118 "THE DUNGEON WINS"
text 60 178 "HOLD TOP LEFT TO EXIT"
end
