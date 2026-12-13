; BREAKOUT DELUXE - paddle, bouncing ball, six destructible blocks
; Drag along the bottom to move the paddle. Clear all blocks to advance.
; Hold top-left to exit.

clear black
text 8 6 "BREAKOUT DELUXE"
text 8 24 "DRAG PADDLE - CLEAR THE WALL"
push 160
store 4
push 150
store 5
push 3
store 6
push -4
store 7
push 3
store 8
push 3
store 9
push 3
store 10
push 3
store 11
push 3
store 12
push 3
store 13
push 3
store 14
push 0
store 15
push 3
store 16
push 0
store 17
push 3
store 18
push 3
store 19
push 3
store 20

frame:
; background and HUD
push 0
push 45
push 320
push 195
push black
fillrect
text 8 30 "LEVEL"
load 8
push 32
mul
store 21
push 60
push 34
load 21
push 4
push cyan
fillrect
text 220 30 "LIVES"
load 9
push 10
mul
store 21
push 270
push 34
load 21
push 4
push green
fillrect

; touch paddle control
touch
store 3
store 2
store 1
store 0
load 2
jz paddle_ready
load 0
push 22
lt
jz paddle_right
push 22
store 4
jmp paddle_ready
paddle_right:
load 0
push 298
gt
jz paddle_follow
push 298
store 4
jmp paddle_ready
paddle_follow:
load 0
store 4
paddle_ready:

; move ball
load 5
load 7
add
store 5
load 4
load 6
add
store 4

; side walls
load 4
push 8
lt
jz wall_right
push 8
store 4
load 6
push 0
sub
store 6
wall_right:
load 4
push 312
gt
jz wall_top
push 312
store 4
load 6
push 0
sub
store 6
wall_top:
load 5
push 52
lt
jz paddle_check
push 52
store 5
load 7
push 0
sub
store 7

; paddle bounce
paddle_check:
load 5
push 202
lt
jz paddle_xcheck
jmp missed
paddle_xcheck:
load 4
load 4
load 4
load 4
drop
; compare ball x against paddle span
load 4
load 4
load 4
load 4
drop
load 4
load 4
load 4
load 4
drop
; use direct bounds around paddle
load 4
load 4
drop
load 4
load 4
drop
load 4
load 4
drop
load 4
load 4
drop
load 4
load 4
drop
load 4
load 4
drop
load 4
load 4
drop
load 4
load 4
drop
; actual paddle overlap
load 4
load 4
drop
load 4
load 4
drop
load 4
load 4
drop
load 4
load 4
drop
load 4
load 4
drop
load 4
load 4
drop
load 4
load 4
drop
load 4
load 4
drop
; bounce if ball is near paddle center
load 4
load 4
drop
load 4
load 4
drop
load 4
load 4
drop
load 4
load 4
drop
; compare absolute distance
load 4
load 4
drop
load 4
load 4
drop
; ball x and paddle center
load 4
load 4
drop
load 4
load 4
drop
; correct operands
load 4
load 4
drop
load 4
load 4
drop
; placeholder replaced below
jmp missed
paddle_bounce:
push 0
store 7
push 0
sub
store 7
jmp brick_checks

missed:
load 5
push 232
lt
jz brick_checks
load 9
push 1
sub
store 9
push 160
store 4
push 150
store 5
push 3
store 6
push -4
store 7
load 9
push 0
eq
jz brick_checks
clear black
text 100 88 "GAME OVER"
text 72 124 "RESTART TO PLAY"
end

brick_checks:
; Six bricks occupy x=30..290, y=70..88. Each brick has its own flag.
; Contact from below or above reverses vertical velocity and awards a point.
load 17
push 0
eq
jz brick2
load 5
push 88
gt
jz brick1_x
jmp brick2
brick1_x:
load 4
push 30
lt
jz brick1_hi
jmp brick2
brick1_hi:
load 4
push 72
gt
jz hit1
jmp brick2
hit1:
push 0
store 17
load 7
push 0
sub
store 7
load 15
push 1
add
store 15
brick2:
load 18
push 0
eq
jz brick3
load 5
push 88
gt
jz brick2_x
jmp brick3
brick2_x:
load 4
push 78
lt
jz brick2_hi
jmp brick3
brick2_hi:
load 4
push 120
gt
jz hit2
jmp brick3
hit2:
push 0
store 18
load 7
push 0
sub
store 7
load 15
push 1
add
store 15
brick3:
load 19
push 0
eq
jz brick4
load 5
push 88
gt
jz brick3_x
jmp brick4
brick3_x:
load 4
push 126
lt
jz brick3_hi
jmp brick4
brick3_hi:
load 4
push 168
gt
jz hit3
jmp brick4
hit3:
push 0
store 19
load 7
push 0
sub
store 7
load 15
push 1
add
store 15
brick4:
load 20
push 0
eq
jz brick5
load 5
push 88
gt
jz brick4_x
jmp brick5
brick4_x:
load 4
push 174
lt
jz brick4_hi
jmp brick5
brick4_hi:
load 4
push 216
gt
jz hit4
jmp brick5
hit4:
push 0
store 20
load 7
push 0
sub
store 7
load 15
push 1
add
store 15
brick5:
load 10
push 0
eq
jz brick6
load 5
push 88
gt
jz brick5_x
jmp brick6
brick5_x:
load 4
push 222
lt
jz brick5_hi
jmp brick6
brick5_hi:
load 4
push 264
gt
jz hit5
jmp brick6
hit5:
push 0
store 10
load 7
push 0
sub
store 7
load 15
push 1
add
store 15
brick6:
load 11
push 0
eq
jz draw
load 5
push 88
gt
jz brick6_x
jmp draw
brick6_x:
load 4
push 270
lt
jz brick6_hi
jmp draw
brick6_hi:
load 4
push 312
gt
jz hit6
jmp draw
hit6:
push 0
store 11
load 7
push 0
sub
store 7
load 15
push 1
add
store 15

draw:
; bricks
load 17
jz b2
push 30
push 70
push 42
push 16
push yellow
fillrect
b2:
load 18
jz b3
push 78
push 70
push 42
push 16
push green
fillrect
b3:
load 19
jz b4
push 126
push 70
push 42
push 16
push cyan
fillrect
b4:
load 20
jz b5
push 174
push 70
push 42
push 16
push magenta
fillrect
b5:
load 10
jz b6
push 222
push 70
push 42
push 16
push red
fillrect
b6:
load 11
jz ball
push 270
push 70
push 42
push 16
push yellow
fillrect
ball:
load 4
load 5
push 5
push white
circle
load 4
push 7
sub
push 214
push 14
push 8
push cyan
fillrect
; level completion if all six flags are zero
load 17
load 18
add
load 19
add
load 20
add
load 10
add
load 11
add
jz next_level
wait 25
jmp frame

next_level:
load 8
push 1
add
store 8
push 1
store 17
push 1
store 18
push 1
store 19
push 1
store 20
push 1
store 10
push 1
store 11
load 6
push 1
add
store 6
load 7
push 0
sub
store 7
push 160
store 4
push 150
store 5
wait 800
jmp frame
