; TAP RUSH - hit the moving target for 30 seconds
; Tap the yellow target. Hold top-left to exit.

clear black
text 8 8 "TAP RUSH - 30 SECONDS"
text 8 30 "Tap the yellow target!"
push 0
store 6
time
push 30000
add
store 7

new_target:
push 0
push 64
push 320
push 176
push black
fillrect
load 6
push 3
mul
store 10
push 8
push 54
push 300
push 5
push black
fillrect
push 8
push 54
load 10
push 5
push green
fillrect
random 260
push 30
add
store 4
random 120
push 90
add
store 5
load 4
load 5
push 15
push yellow
circle
load 4
load 5
push 5
push red
circle

game_loop:
time
store 8
load 8
load 7
gt
jz check_touch
clear black
text 48 82 "TIME UP!"
text 35 118 "Thanks for playing"
end

check_touch:
touch
store 3
store 2
store 1
store 0
load 3
jz frame_wait

load 0
load 4
push 15
sub
lt
jz check_x_high
jmp frame_wait

check_x_high:
load 0
load 4
push 15
add
gt
jz check_y_low
jmp frame_wait

check_y_low:
load 1
load 5
push 15
sub
lt
jz check_y_high
jmp frame_wait

check_y_high:
load 1
load 5
push 15
add
gt
jz target_hit
jmp frame_wait

target_hit:
push 0
store 6
load 6
push 1
add
store 6
jmp new_target

frame_wait:
wait 16
jmp game_loop
