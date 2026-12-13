; FRUIT SLICE - random waves of 1, 2 or 3 items
; Filled, randomly colored fruit; black bombs are harmless if they fall.
; Missed fruit costs one life; slicing a bomb ends the game.
; Hold top-left to exit.
clear black
text 86 6 "FRUIT SLICE"
text 8 26 "SWIPE TO SLICE"
push 3
store 4
push 0
store 5
push 0
store 21
push 0
store 22
push 0
store 23
jmp spawn
frame:
push 0
push 48
push 320
push 192
push black
fillrect
text 8 30 "SCORE"
load 5
push 4
mul
store 24
push 70
push 34
load 24
push 4
push green
fillrect
text 220 30 "LIVES"
load 4
push 12
mul
store 24
push 270
push 34
load 24
push 5
push red
fillrect
touch
store 3
store 2
store 1
store 0
; Keep the previous point only across continuous contact.
load 2
jz finger_up
load 23
jz finger_start
jmp finger_ready
finger_start:
load 0
store 21
load 1
store 22
push 1
store 23
jmp finger_ready
finger_up:
push 0
store 23
finger_ready:
load 2
jz no_line
load 21
load 22
load 0
load 1
push cyan
line
load 0
load 1
push 5
push white
circle
no_line:

; Fruit A
load 10
jz fruit_b
load 7
load 8
add
store 7
load 8
push 1
add
store 8
load 2
jz miss_a
; Current point
load 0
load 6
sub
push -38
gt
jz prev_a
load 0
load 6
sub
push 38
lt
jz prev_a
load 1
load 7
sub
push -38
gt
jz prev_a
load 1
load 7
sub
push 38
lt
jz prev_a
jmp hit_a
prev_a:
load 21
load 6
sub
push -38
gt
jz mid_a
load 21
load 6
sub
push 38
lt
jz mid_a
load 22
load 7
sub
push -38
gt
jz mid_a
load 22
load 7
sub
push 38
lt
jz mid_a
jmp hit_a
mid_a:
load 21
load 0
add
push 2
div
store 25
load 22
load 1
add
push 2
div
store 26
load 25
load 6
sub
push -38
gt
jz miss_a
load 25
load 6
sub
push 38
lt
jz miss_a
load 26
load 7
sub
push -38
gt
jz miss_a
load 26
load 7
sub
push 38
lt
jz miss_a
hit_a:
load 9
push 1
eq
jz score_a
jmp game_over
score_a:
load 5
push 1
add
store 5
push 0
store 10
jmp fruit_b
miss_a:
load 7
push 246
gt
jz draw_a
push 0
store 10
load 9
push 1
eq
jz lose_a
jmp fruit_b
lose_a:
load 4
push 1
sub
store 4
jmp fruit_b
draw_a:
load 9
push 1
eq
jz draw_a_fruit
load 6
load 7
push 22
push 0
circle
load 6
load 7
push 21
push 0
circle
load 6
load 7
push 20
push 0
circle
load 6
load 7
push 19
push 0
circle
load 6
load 7
push 18
push 0
circle
load 6
load 7
push 17
push 0
circle
load 6
load 7
push 16
push 0
circle
load 6
load 7
push 15
push 0
circle
load 6
load 7
push 14
push 0
circle
load 6
load 7
push 13
push 0
circle
load 6
load 7
push 12
push 0
circle
load 6
load 7
push 11
push 0
circle
load 6
load 7
push 10
push 0
circle
load 6
load 7
push 9
push 0
circle
load 6
load 7
push 8
push 0
circle
load 6
load 7
push 7
push 0
circle
load 6
load 7
push 6
push 0
circle
load 6
load 7
push 5
push 0
circle
load 6
load 7
push 4
push 0
circle
load 6
load 7
push 3
push 0
circle
load 6
load 7
push 2
push 0
circle
load 6
load 7
push 1
push 0
circle
load 6
load 7
push 22
push 33808
circle
jmp fruit_b
draw_a_fruit:
load 6
load 7
push 22
load 27
circle
load 6
load 7
push 21
load 27
circle
load 6
load 7
push 20
load 27
circle
load 6
load 7
push 19
load 27
circle
load 6
load 7
push 18
load 27
circle
load 6
load 7
push 17
load 27
circle
load 6
load 7
push 16
load 27
circle
load 6
load 7
push 15
load 27
circle
load 6
load 7
push 14
load 27
circle
load 6
load 7
push 13
load 27
circle
load 6
load 7
push 12
load 27
circle
load 6
load 7
push 11
load 27
circle
load 6
load 7
push 10
load 27
circle
load 6
load 7
push 9
load 27
circle
load 6
load 7
push 8
load 27
circle
load 6
load 7
push 7
load 27
circle
load 6
load 7
push 6
load 27
circle
load 6
load 7
push 5
load 27
circle
load 6
load 7
push 4
load 27
circle
load 6
load 7
push 3
load 27
circle
load 6
load 7
push 2
load 27
circle
load 6
load 7
push 1
load 27
circle
load 6
load 7
push 5
push 65535
circle

; Fruit B
fruit_b:
load 15
jz fruit_c
load 12
load 13
add
store 12
load 13
push 1
add
store 13
load 2
jz miss_b
load 0
load 11
sub
push -38
gt
jz prev_b
load 0
load 11
sub
push 38
lt
jz prev_b
load 1
load 12
sub
push -38
gt
jz prev_b
load 1
load 12
sub
push 38
lt
jz prev_b
jmp hit_b
prev_b:
load 21
load 11
sub
push -38
gt
jz mid_b
load 21
load 11
sub
push 38
lt
jz mid_b
load 22
load 12
sub
push -38
gt
jz mid_b
load 22
load 12
sub
push 38
lt
jz mid_b
jmp hit_b
mid_b:
load 21
load 0
add
push 2
div
store 25
load 22
load 1
add
push 2
div
store 26
load 25
load 11
sub
push -38
gt
jz miss_b
load 25
load 11
sub
push 38
lt
jz miss_b
load 26
load 12
sub
push -38
gt
jz miss_b
load 26
load 12
sub
push 38
lt
jz miss_b
hit_b:
load 14
push 1
eq
jz score_b
jmp game_over
score_b:
load 5
push 1
add
store 5
push 0
store 15
jmp fruit_c
miss_b:
load 12
push 246
gt
jz draw_b
push 0
store 15
load 14
push 1
eq
jz lose_b
jmp fruit_c
lose_b:
load 4
push 1
sub
store 4
jmp fruit_c
draw_b:
load 14
push 1
eq
jz draw_b_fruit
load 11
load 12
push 22
push 0
circle
load 11
load 12
push 21
push 0
circle
load 11
load 12
push 20
push 0
circle
load 11
load 12
push 19
push 0
circle
load 11
load 12
push 18
push 0
circle
load 11
load 12
push 17
push 0
circle
load 11
load 12
push 16
push 0
circle
load 11
load 12
push 15
push 0
circle
load 11
load 12
push 14
push 0
circle
load 11
load 12
push 13
push 0
circle
load 11
load 12
push 12
push 0
circle
load 11
load 12
push 11
push 0
circle
load 11
load 12
push 10
push 0
circle
load 11
load 12
push 9
push 0
circle
load 11
load 12
push 8
push 0
circle
load 11
load 12
push 7
push 0
circle
load 11
load 12
push 6
push 0
circle
load 11
load 12
push 5
push 0
circle
load 11
load 12
push 4
push 0
circle
load 11
load 12
push 3
push 0
circle
load 11
load 12
push 2
push 0
circle
load 11
load 12
push 1
push 0
circle
load 11
load 12
push 22
push 33808
circle
jmp fruit_c
draw_b_fruit:
load 11
load 12
push 22
load 28
circle
load 11
load 12
push 21
load 28
circle
load 11
load 12
push 20
load 28
circle
load 11
load 12
push 19
load 28
circle
load 11
load 12
push 18
load 28
circle
load 11
load 12
push 17
load 28
circle
load 11
load 12
push 16
load 28
circle
load 11
load 12
push 15
load 28
circle
load 11
load 12
push 14
load 28
circle
load 11
load 12
push 13
load 28
circle
load 11
load 12
push 12
load 28
circle
load 11
load 12
push 11
load 28
circle
load 11
load 12
push 10
load 28
circle
load 11
load 12
push 9
load 28
circle
load 11
load 12
push 8
load 28
circle
load 11
load 12
push 7
load 28
circle
load 11
load 12
push 6
load 28
circle
load 11
load 12
push 5
load 28
circle
load 11
load 12
push 4
load 28
circle
load 11
load 12
push 3
load 28
circle
load 11
load 12
push 2
load 28
circle
load 11
load 12
push 1
load 28
circle
load 11
load 12
push 5
push 65535
circle

; Fruit C
fruit_c:
load 20
jz finish
load 17
load 18
add
store 17
load 18
push 1
add
store 18
load 2
jz miss_c
load 0
load 16
sub
push -38
gt
jz prev_c
load 0
load 16
sub
push 38
lt
jz prev_c
load 1
load 17
sub
push -38
gt
jz prev_c
load 1
load 17
sub
push 38
lt
jz prev_c
jmp hit_c
prev_c:
load 21
load 16
sub
push -38
gt
jz mid_c
load 21
load 16
sub
push 38
lt
jz mid_c
load 22
load 17
sub
push -38
gt
jz mid_c
load 22
load 17
sub
push 38
lt
jz mid_c
jmp hit_c
mid_c:
load 21
load 0
add
push 2
div
store 25
load 22
load 1
add
push 2
div
store 26
load 25
load 16
sub
push -38
gt
jz miss_c
load 25
load 16
sub
push 38
lt
jz miss_c
load 26
load 17
sub
push -38
gt
jz miss_c
load 26
load 17
sub
push 38
lt
jz miss_c
hit_c:
load 19
push 1
eq
jz score_c
jmp game_over
score_c:
load 5
push 1
add
store 5
push 0
store 20
jmp finish
miss_c:
load 17
push 246
gt
jz draw_c
push 0
store 20
load 19
push 1
eq
jz lose_c
jmp finish
lose_c:
load 4
push 1
sub
store 4
jmp finish
draw_c:
load 19
push 1
eq
jz draw_c_fruit
load 16
load 17
push 22
push 0
circle
load 16
load 17
push 21
push 0
circle
load 16
load 17
push 20
push 0
circle
load 16
load 17
push 19
push 0
circle
load 16
load 17
push 18
push 0
circle
load 16
load 17
push 17
push 0
circle
load 16
load 17
push 16
push 0
circle
load 16
load 17
push 15
push 0
circle
load 16
load 17
push 14
push 0
circle
load 16
load 17
push 13
push 0
circle
load 16
load 17
push 12
push 0
circle
load 16
load 17
push 11
push 0
circle
load 16
load 17
push 10
push 0
circle
load 16
load 17
push 9
push 0
circle
load 16
load 17
push 8
push 0
circle
load 16
load 17
push 7
push 0
circle
load 16
load 17
push 6
push 0
circle
load 16
load 17
push 5
push 0
circle
load 16
load 17
push 4
push 0
circle
load 16
load 17
push 3
push 0
circle
load 16
load 17
push 2
push 0
circle
load 16
load 17
push 1
push 0
circle
load 16
load 17
push 22
push 33808
circle
jmp finish
draw_c_fruit:
load 16
load 17
push 22
load 29
circle
load 16
load 17
push 21
load 29
circle
load 16
load 17
push 20
load 29
circle
load 16
load 17
push 19
load 29
circle
load 16
load 17
push 18
load 29
circle
load 16
load 17
push 17
load 29
circle
load 16
load 17
push 16
load 29
circle
load 16
load 17
push 15
load 29
circle
load 16
load 17
push 14
load 29
circle
load 16
load 17
push 13
load 29
circle
load 16
load 17
push 12
load 29
circle
load 16
load 17
push 11
load 29
circle
load 16
load 17
push 10
load 29
circle
load 16
load 17
push 9
load 29
circle
load 16
load 17
push 8
load 29
circle
load 16
load 17
push 7
load 29
circle
load 16
load 17
push 6
load 29
circle
load 16
load 17
push 5
load 29
circle
load 16
load 17
push 4
load 29
circle
load 16
load 17
push 3
load 29
circle
load 16
load 17
push 2
load 29
circle
load 16
load 17
push 1
load 29
circle
load 16
load 17
push 5
push 65535
circle

finish:
load 2
jz release
load 0
store 21
load 1
store 22
jmp life_check
release:
push 0
store 23
life_check:
load 4
push 0
gt
jz game_over
load 10
load 15
add
load 20
add
jz spawn
wait 25
jmp frame

spawn:
; Each wave starts with one fruit. Independent random chances add B and C.
push 60
store 6
push 226
store 7
push -13
store 8
push 0
store 9
push 1
store 10
push 160
store 11
push 226
store 12
push -14
store 13
push 0
store 14
push 0
store 15
push 260
store 16
push 226
store 17
push -12
store 18
push 0
store 19
push 0
store 20
random 6
dup
push 0
eq
jz fruit_a_check_1
drop
push 63488
store 27
jmp fruit_a_color_done
fruit_a_check_1:
dup
push 1
eq
jz fruit_a_check_2
drop
push 64768
store 27
jmp fruit_a_color_done
fruit_a_check_2:
dup
push 2
eq
jz fruit_a_check_3
drop
push 65504
store 27
jmp fruit_a_color_done
fruit_a_check_3:
dup
push 3
eq
jz fruit_a_check_4
drop
push 2016
store 27
jmp fruit_a_color_done
fruit_a_check_4:
dup
push 4
eq
jz fruit_a_check_5
drop
push 2047
store 27
jmp fruit_a_color_done
fruit_a_check_5:
drop
push 63519
store 27
fruit_a_color_done:
random 6
dup
push 0
eq
jz fruit_b_check_1
drop
push 63488
store 28
jmp fruit_b_color_done
fruit_b_check_1:
dup
push 1
eq
jz fruit_b_check_2
drop
push 64768
store 28
jmp fruit_b_color_done
fruit_b_check_2:
dup
push 2
eq
jz fruit_b_check_3
drop
push 65504
store 28
jmp fruit_b_color_done
fruit_b_check_3:
dup
push 3
eq
jz fruit_b_check_4
drop
push 2016
store 28
jmp fruit_b_color_done
fruit_b_check_4:
dup
push 4
eq
jz fruit_b_check_5
drop
push 2047
store 28
jmp fruit_b_color_done
fruit_b_check_5:
drop
push 63519
store 28
fruit_b_color_done:
random 6
dup
push 0
eq
jz fruit_c_check_1
drop
push 63488
store 29
jmp fruit_c_color_done
fruit_c_check_1:
dup
push 1
eq
jz fruit_c_check_2
drop
push 64768
store 29
jmp fruit_c_color_done
fruit_c_check_2:
dup
push 2
eq
jz fruit_c_check_3
drop
push 65504
store 29
jmp fruit_c_color_done
fruit_c_check_3:
dup
push 3
eq
jz fruit_c_check_4
drop
push 2016
store 29
jmp fruit_c_color_done
fruit_c_check_4:
dup
push 4
eq
jz fruit_c_check_5
drop
push 2047
store 29
jmp fruit_c_color_done
fruit_c_check_5:
drop
push 63519
store 29
fruit_c_color_done:
random 3
jz single
push 1
store 15
random 2
jz wave_ready
push 1
store 20
wave_ready:
; Randomly place a bomb among active objects.
random 5
jz bomb_a
random 3
jz bomb_b
random 3
jz bomb_c
wait 25
jmp frame
bomb_a:
push 1
store 9
wait 25
jmp frame
bomb_b:
push 1
store 14
wait 25
jmp frame
bomb_c:
load 20
jz bomb_b
push 1
store 19
wait 25
jmp frame
single:
random 7
jz bomb_a
wait 25
jmp frame

game_over:
clear black
text 104 76 "GAME OVER"
text 70 108 "FRUIT SLICED"
text 70 136 "FINAL SCORE"
load 5
push 4
mul
store 24
push 70
push 164
load 24
push 8
push yellow
fillrect
text 60 208 "HOLD TOP LEFT TO EXIT"
end
