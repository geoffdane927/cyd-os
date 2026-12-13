; BREAKOUT DELUXE - six destructible bricks, bouncing ball, paddle and levels
; Drag along the bottom to move the paddle. Clear the wall to advance.
; Hold top-left to exit.

clear black
text 8 6 "BREAKOUT DELUXE"
text 8 24 "DRAG PADDLE - BREAK THE WALL"
push 160
store 4
push 150
store 5
push 174
store 6
push 3
store 7
push -4
store 8
push 3
store 9
push 1
store 10
push 1
store 11
push 1
store 12
push 1
store 13
push 1
store 14
push 1
store 15
push 0
store 16
push 1
store 17

frame:
; erase playfield and draw HUD
push 0
push 45
push 320
push 195
push black
fillrect
text 8 30 "LEVEL"
load 17
push 28
mul
store 18
push 60
push 34
load 18
push 4
push cyan
fillrect
text 220 30 "LIVES"
load 9
push 10
mul
store 18
push 270
push 34
load 18
push 4
push green
fillrect

; paddle follows finger
touch
store 3
store 2
store 1
store 0
load 2
jz move_ball
load 0
push 22
lt
jz paddle_max
push 22
store 4
jmp move_ball
paddle_max:
load 0
push 298
gt
jz paddle_follow
push 298
store 4
jmp move_ball
paddle_follow:
load 0
store 4

move_ball:
load 5
load 7
add
store 5
load 6
load 8
add
store 6

; bounce off left/right walls
load 5
push 8
lt
jz right_wall
push 8
store 5
load 7
push 0
sub
store 7
right_wall:
load 5
push 312
gt
jz top_wall
push 312
store 5
load 7
push 0
sub
store 7
top_wall:
load 6
push 52
lt
jz paddle_check
push 52
store 6
load 8
push 0
sub
store 8

; paddle collision: ball y at/under paddle and x within +/- 30
paddle_check:
load 6
push 202
lt
jz paddle_left_test
jmp brick_collision
paddle_left_test:
load 5
load 4
push 30
sub
lt
jz paddle_right_test
jmp missed
paddle_right_test:
load 5
load 4
push 30
add
gt
jz paddle_bounce
jmp missed
paddle_bounce:
load 8
push 0
sub
store 8
; steer according to which side of paddle center was hit
load 5
load 4
lt
jz paddle_right_steer
push -1
store 7
jmp brick_collision
paddle_right_steer:
load 5
load 4
gt
jz brick_collision
push 1
store 7

brick_collision:
; Six bricks are checked independently. Flags 10..15 are 1 while intact.
; All bricks occupy y=70..88, with separate horizontal spans.
load 10
jz brick_two
load 6
push 90
gt
jz brick_one_x
jmp brick_two
brick_one_x:
load 5
push 30
lt
jz brick_one_hi
jmp brick_two
brick_one_hi:
load 5
push 72
gt
jz hit_one
jmp brick_two
hit_one:
push 0
store 10
jmp brick_award
brick_two:
load 11
jz brick_three
load 6
push 90
gt
jz brick_two_x
jmp brick_three
brick_two_x:
load 5
push 78
lt
jz brick_two_hi
jmp brick_three
brick_two_hi:
load 5
push 120
gt
jz hit_two
jmp brick_three
hit_two:
push 0
store 11
jmp brick_award
brick_three:
load 12
jz brick_four
load 6
push 90
gt
jz brick_three_x
jmp brick_four
brick_three_x:
load 5
push 126
lt
jz brick_three_hi
jmp brick_four
brick_three_hi:
load 5
push 168
gt
jz hit_three
jmp brick_four
hit_three:
push 0
store 12
jmp brick_award
brick_four:
load 13
jz brick_five
load 6
push 90
gt
jz brick_four_x
jmp brick_five
brick_four_x:
load 5
push 174
lt
jz brick_four_hi
jmp brick_five
brick_four_hi:
load 5
push 216
gt
jz hit_four
jmp brick_five
hit_four:
push 0
store 13
jmp brick_award
brick_five:
load 14
jz brick_six
load 6
push 90
gt
jz brick_five_x
jmp brick_six
brick_five_x:
load 5
push 222
lt
jz brick_five_hi
jmp brick_six
brick_five_hi:
load 5
push 264
gt
jz hit_five
jmp brick_six
hit_five:
push 0
store 14
jmp brick_award
brick_six:
load 15
jz draw
load 6
push 90
gt
jz brick_six_x
jmp draw
brick_six_x:
load 5
push 270
lt
jz brick_six_hi
jmp draw
brick_six_hi:
load 5
push 312
gt
jz hit_six
jmp draw
hit_six:
push 0
store 15
brick_award:
load 16
push 10
add
store 16
load 8
push 0
sub
store 8

draw:
; draw remaining bricks
load 10
jz draw_two
push 30
push 70
push 42
push 16
push yellow
fillrect
draw_two:
load 11
jz draw_three
push 78
push 70
push 42
push 16
push green
fillrect
draw_three:
load 12
jz draw_four
push 126
push 70
push 42
push 16
push cyan
fillrect
draw_four:
load 13
jz draw_five
push 174
push 70
push 42
push 16
push magenta
fillrect
draw_five:
load 14
jz draw_six
push 222
push 70
push 42
push 16
push red
fillrect
draw_six:
load 15
jz draw_ball
push 270
push 70
push 42
push 16
push yellow
fillrect
draw_ball:
load 5
load 6
push 5
push white
circle
load 4
push 16
sub
push 214
push 32
push 8
push cyan
fillrect

; no lives left?
load 9
push 0
gt
jz game_over
; all six bricks destroyed?
load 10
load 11
add
load 12
add
load 13
add
load 14
add
load 15
add
jz next_level
wait 25
jmp frame

missed:
load 9
push 1
sub
store 9
load 9
push 0
gt
jz game_over
push 160
store 4
push 150
store 5
push 174
store 6
push 3
store 7
push -4
store 8
jmp frame

next_level:
load 17
push 1
add
store 17
push 1
store 10
push 1
store 11
push 1
store 12
push 1
store 13
push 1
store 14
push 1
store 15
load 8
push 1
sub
store 8
push 160
store 4
push 150
store 5
push 174
store 6
wait 800
jmp frame

game_over:
clear black
text 104 76 "GAME OVER"
text 72 110 "FINAL SCORE"
load 16
push 2
mul
store 18
push 60
push 145
load 18
push 8
push yellow
fillrect
text 60 188 "HOLD TOP LEFT TO EXIT"
end
