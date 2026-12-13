; FRUIT SLICE - three-item swipe groups
; Swipe through large fruit to score. Missing any item costs one life.
; A bomb appears in some groups; slicing it ends the game immediately.
; A cyan line shows the current swipe. Hold top-left to exit.

clear black
text 86 6 "FRUIT SLICE"
text 8 26 "SWIPE THROUGH FRUIT"
push 3
store 4
push 0
store 5
; Object variables: x,y,vy,type,active
push 60
store 6
push 226
store 7
push -12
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
push 1
store 15
push 260
store 16
push 226
store 17
push -11
store 18
push 0
store 19
push 1
store 20
push 0
store 21
push 0
store 22
push 0
store 23

fruit_frame:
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
; Visible swipe trail
load 2
jz no_trail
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
no_trail:

; Object 1
load 10
jz object2
load 7
load 8
add
store 7
load 8
push 1
add
store 8
load 2
jz object1_miss
load 21
load 0
lt
jz object1_xrev
load 21
push 24
sub
load 6
gt
jz object1_miss
load 0
push 24
add
load 6
lt
jz object1_miss
jmp object1_ytest
object1_xrev:
load 0
push 24
sub
load 6
gt
jz object1_miss
load 21
push 24
add
load 6
lt
jz object1_miss
object1_ytest:
load 22
load 1
lt
jz object1_yrev
load 22
push 24
sub
load 7
gt
jz object1_miss
load 1
push 24
add
load 7
lt
jz object1_miss
jmp object1_hit
object1_yrev:
load 1
push 24
sub
load 7
gt
jz object1_miss
load 22
push 24
add
load 7
lt
jz object1_miss
object1_hit:
load 9
push 1
eq
jz object1_fruit
push 0
store 4
jmp game_over
object1_fruit:
load 5
push 1
add
store 5
push 0
store 10
jmp object2
object1_miss:
load 7
push 244
gt
jz draw_object1
push 0
store 10
load 4
push 1
sub
store 4
jmp object2
draw_object1:
load 9
push 1
eq
jz draw_fruit1
load 6
load 7
push 20
push red
circle
load 6
push 5
add
load 7
push 20
sub
push 5
push yellow
circle
jmp object2
draw_fruit1:
load 6
load 7
push 20
push 65000
circle
load 6
push 4
add
load 7
push 5
sub
push 5
push green
circle

; Object 2
object2:
load 15
jz object3
load 12
load 13
add
store 12
load 13
push 1
add
store 13
load 2
jz object2_miss
load 21
load 0
lt
jz object2_xrev
load 21
push 24
sub
load 11
gt
jz object2_miss
load 0
push 24
add
load 11
lt
jz object2_miss
jmp object2_ytest
object2_xrev:
load 0
push 24
sub
load 11
gt
jz object2_miss
load 21
push 24
add
load 11
lt
jz object2_miss
object2_ytest:
load 22
load 1
lt
jz object2_yrev
load 22
push 24
sub
load 12
gt
jz object2_miss
load 1
push 24
add
load 12
lt
jz object2_miss
jmp object2_hit
object2_yrev:
load 1
push 24
sub
load 12
gt
jz object2_miss
load 22
push 24
add
load 12
lt
jz object2_miss
object2_hit:
load 14
push 1
eq
jz object2_fruit
push 0
store 4
jmp game_over
object2_fruit:
load 5
push 1
add
store 5
push 0
store 15
jmp object3
object2_miss:
load 12
push 244
gt
jz draw_object2
push 0
store 15
load 4
push 1
sub
store 4
jmp object3
draw_object2:
load 14
push 1
eq
jz draw_fruit2
load 11
load 12
push 20
push red
circle
load 11
push 5
add
load 12
push 20
sub
push 5
push yellow
circle
jmp object3
draw_fruit2:
load 11
load 12
push 20
push 65000
circle
load 11
push 4
add
load 12
push 5
sub
push 5
push green
circle

; Object 3
object3:
load 20
jz finish_objects
load 17
load 18
add
store 17
load 18
push 1
add
store 18
load 2
jz object3_miss
load 21
load 0
lt
jz object3_xrev
load 21
push 24
sub
load 16
gt
jz object3_miss
load 0
push 24
add
load 16
lt
jz object3_miss
jmp object3_ytest
object3_xrev:
load 0
push 24
sub
load 16
gt
jz object3_miss
load 21
push 24
add
load 16
lt
jz object3_miss
object3_ytest:
load 22
load 1
lt
jz object3_yrev
load 22
push 24
sub
load 17
gt
jz object3_miss
load 1
push 24
add
load 17
lt
jz object3_miss
jmp object3_hit
object3_yrev:
load 1
push 24
sub
load 17
gt
jz object3_miss
load 22
push 24
add
load 17
lt
jz object3_miss
object3_hit:
load 19
push 1
eq
jz object3_fruit
push 0
store 4
jmp game_over
object3_fruit:
load 5
push 1
add
store 5
push 0
store 20
jmp finish_objects
object3_miss:
load 17
push 244
gt
jz draw_object3
push 0
store 20
load 4
push 1
sub
store 4
jmp finish_objects
draw_object3:
load 19
push 1
eq
jz draw_fruit3
load 16
load 17
push 20
push red
circle
load 16
push 5
add
load 17
push 20
sub
push 5
push yellow
circle
jmp finish_objects
draw_fruit3:
load 16
load 17
push 20
push 65000
circle
load 16
push 4
add
load 17
push 5
sub
push 5
push green
circle

finish_objects:
load 0
store 21
load 1
store 22
load 10
load 15
add
load 20
add
jz group_finished
load 4
push 0
gt
jz game_over
wait 25
jmp fruit_frame

group_finished:
load 4
push 0
gt
jz game_over
jmp spawn_group

spawn_group:
push 60
store 6
push 226
store 7
push -12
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
push 1
store 15
push 260
store 16
push 226
store 17
push -11
store 18
push 0
store 19
push 1
store 20
random 3
jz group_bomb
wait 25
jmp fruit_frame
group_bomb:
push 1
store 19
wait 25
jmp fruit_frame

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
