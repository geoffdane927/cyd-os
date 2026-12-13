; DODGE DROP - drag your cyan paddle left/right to avoid red blocks
; Hold top-left to exit.

clear black
text 8 8 "DODGE DROP"
text 8 28 "Drag left/right to survive"
push 0
push 48
push 320
push 2
push white
fillrect
push 160
store 4
random 280
push 20
add
store 5
push 48
store 6
push 0
store 7
push 148
push 211
push 24
push 16
push cyan
fillrect

game_loop:
load 4
store 8
load 6
store 9
touch
store 3
store 2
store 1
store 0

load 2
jz erase_old
load 0
push 14
lt
jz check_right_edge
push 14
store 4
jmp erase_old

check_right_edge:
load 0
push 306
gt
jz use_touch_x
push 306
store 4
jmp erase_old

use_touch_x:
load 0
store 4

erase_old:
load 8
push 12
sub
push 211
push 24
push 16
push black
fillrect
load 5
push 8
sub
load 9
push 12
push 16
push 12
push black
fillrect

load 6
push 3
add
store 6
load 6
push 225
gt
jz check_collision

push 45
store 6
random 280
push 20
add
store 5
load 7
push 1
add
store 7

check_collision:
load 6
push 199
lt
jz collision_x_low
jmp draw_objects

collision_x_low:
load 4
load 5
push 20
sub
lt
jz collision_x_high
jmp draw_objects

collision_x_high:
load 4
load 5
push 20
add
gt
jz game_over
jmp draw_objects

draw_objects:
load 5
push 8
sub
load 6
push 16
push 12
push red
fillrect
load 4
push 12
sub
push 211
push 24
push 16
push cyan
fillrect
push 8
push 40
push 304
push 4
push black
fillrect
load 7
push 3
mul
push 8
push 40
load 7
push 3
mul
push 4
push green
fillrect
wait 25
jmp game_loop

game_over:
clear black
text 70 76 "GAME OVER"
text 34 112 "You got hit!"
text 18 150 "Hold top-left to exit"
wait 2500
end
