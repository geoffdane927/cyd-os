; DUNGEON SHIFT - turn-based dungeon adventure
; Tap the four direction pads. Find the key, take the potion, avoid the slime,
; and reach the green gate. Each move gives the slime a turn.
; Hold top-left to exit.

clear black
text 8 6 "DUNGEON SHIFT"
text 8 25 "FIND KEY - REACH THE GATE"
push 2
store 4
push 2
store 5
push 7
store 6
push 4
store 7
push 1
store 8
push 3
store 9
push 1
store 10

draw_room:
push 0
push 42
push 320
push 198
push black
fillrect
; grid and room boundary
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
push 44
push 52
push 2
push 150
push 33808
fillrect
push 80
push 52
push 2
push 150
push 33808
fillrect
push 116
push 52
push 2
push 150
push 33808
fillrect
push 152
push 52
push 2
push 150
push 33808
fillrect
push 188
push 52
push 2
push 150
push 33808
fillrect
push 224
push 52
push 2
push 150
push 33808
fillrect
push 260
push 52
push 2
push 150
push 33808
fillrect
push 12
push 82
push 292
push 2
push 33808
fillrect
push 12
push 112
push 292
push 2
push 33808
fillrect
push 12
push 142
push 292
push 2
push 33808
fillrect
push 12
push 172
push 292
push 2
push 33808
fillrect

; key at grid cell 6,4
load 8
jz hide_key
push 206
push 157
push 7
push yellow
circle
hide_key:
; potion at grid cell 3,4
load 10
jz hide_potion
push 98
push 157
push 7
push cyan
circle
hide_potion:
; gate at grid cell 8,5
push 278
push 187
push 10
push green
circle
; slime position: convert grid to screen
load 6
push 36
mul
push 10
sub
store 17
load 7
push 30
mul
push 37
add
store 18
load 17
load 18
push 9
push magenta
circle
; player position
load 4
push 36
mul
push 10
sub
store 17
load 5
push 30
mul
push 37
add
store 18
load 17
load 18
push 8
push cyan
circle

; direction pads
push 70
push 210
push 50
push 25
push 10565
fillrect
text 84 216 "LEFT"
push 135
push 210
push 50
push 25
push 10565
fillrect
text 151 216 "UP"
push 200
push 210
push 50
push 25
push 10565
fillrect
text 213 216 "RIGHT"
push 135
push 180
push 50
push 25
push 10565
fillrect
text 151 186 "DOWN"
; health bar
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
jz key_yes
text 260 42 "NO"
jmp get_input
key_yes:
text 260 42 "YES"

get_input:
touch
store 3
store 2
store 1
store 0
load 3
jz input_wait
; lower row selects left/up/right; upper row selects down
load 1
push 210
lt
jz lower_row
load 0
push 125
lt
jz move_left
load 0
push 195
gt
jz move_right
jmp move_up
lower_row:
load 1
push 180
lt
jz input_wait
load 0
push 125
lt
jz input_wait
load 0
push 195
gt
jz input_wait
jmp move_down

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
; collect gold key at (6,4)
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
; collect one healing potion at (3,4)
load 4
push 3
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
push 3
gt
jz heal_one
jmp enemy_turn
heal_one:
load 9
push 1
add
store 9

enemy_turn:
; Slime moves one tile toward the player on each turn.
; It closes the horizontal gap first, then the vertical gap.
load 6
load 4
eq
jz move_slime_x
jmp slime_y
move_slime_x:
load 6
load 4
lt
jz slime_x_greater
load 6
push 1
add
store 6
jmp slime_contact
slime_x_greater:
load 6
push 1
sub
store 6
jmp slime_contact
slime_y:
load 7
load 5
eq
jz move_slime_y
jmp slime_contact
move_slime_y:
load 7
load 5
lt
jz slime_y_greater
load 7
push 1
add
store 7
jmp slime_contact
slime_y_greater:
load 7
push 1
sub
store 7
slime_contact:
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
push 4
store 7
gate_check:
; gate only opens when key has been collected
load 4
push 8
eq
jz input_wait
load 5
push 5
eq
jz input_wait
load 8
jz victory
jmp input_wait

victory:
clear black
text 82 76 "DUNGEON CLEARED"
text 62 112 "YOU FOUND THE EXIT"
text 60 178 "HOLD TOP LEFT TO EXIT"
end
input_wait:
load 9
push 0
gt
jz defeated
wait 90
jmp draw_room
defeated:
clear black
text 112 82 "FALLEN"
text 64 118 "THE DUNGEON WINS"
text 60 178 "HOLD TOP LEFT TO EXIT"
end
