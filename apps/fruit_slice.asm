; FRUIT SLICE - swipe through fruit to score
; Swipe across fruit to slice it. A missed fruit costs one life.
; Slicing a bomb ends the game immediately. You have three lives.
; Hold top-left to exit.

clear black
text 86 6 "FRUIT SLICE"
text 8 26 "SWIPE FRUIT - AVOID BOMBS"
push 3
store 4
push 0
store 5
push 160
store 6
push 222
store 7
push -10
store 8
push 0
store 9
push 0
store 10
push 160
store 11
push 222
store 12
push 0
store 13
push 0
store 14
push 0
store 15

fruit_frame:
; erase playfield, keep top HUD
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
store 16
push 70
push 34
load 16
push 4
push green
fillrect
text 220 30 "LIVES"
load 4
push 12
mul
store 16
push 270
push 34
load 16
push 5
push red
fillrect

; read touch; retain previous coordinate for swipe segment
touch
store 3
store 2
store 1
store 0

; fruit rises then falls under gravity
load 7
load 8
add
store 7
load 8
push 1
add
store 8

; spawn another item when previous item has left screen
load 7
push 244
gt
jz swipe_test
load 7
push 244
gt
jz swipe_test
; a fruit/bomb that falls below screen costs a life
load 4
push 1
sub
store 4
jmp spawn_item

swipe_test:
; only test a swipe while finger is down
load 2
jz save_touch
; Check x range of segment (previous x to current x), expanded by 12px.
load 10
load 0
lt
jz swipe_x_reverse
load 10
push 12
sub
load 6
gt
jz save_touch
load 0
push 12
add
load 6
lt
jz save_touch
jmp swipe_y_test
swipe_x_reverse:
load 0
push 12
sub
load 6
gt
jz save_touch
load 10
push 12
add
load 6
lt
jz save_touch

swipe_y_test:
; y range of segment, expanded by 12px
load 12
load 1
lt
jz swipe_y_reverse
load 12
push 12
sub
load 7
gt
jz save_touch
load 1
push 12
add
load 7
lt
jz save_touch
jmp item_sliced
swipe_y_reverse:
load 1
push 12
sub
load 7
gt
jz save_touch
load 12
push 12
add
load 7
lt
jz save_touch

item_sliced:
; item type 1 = bomb, 0 = fruit
load 9
push 1
eq
jz fruit_sliced
jmp bomb_sliced
fruit_sliced:
load 5
push 1
add
store 5
jmp spawn_item

bomb_sliced:
push 0
store 4
jmp game_over

save_touch:
load 2
jz clear_touch_history
load 0
store 10
load 1
store 12
jmp draw_item
clear_touch_history:
load 0
store 10
load 1
store 12

draw_item:
; fruit is orange/yellow; bomb is black with red center and fuse
load 9
push 1
eq
jz draw_fruit
load 6
load 7
push 13
push red
circle
load 6
push 4
add
load 7
push 4
sub
push 3
push yellow
circle
jmp frame_wait
draw_fruit:
load 6
load 7
push 14
push 65000
circle
load 6
push 3
add
load 7
push 4
sub
push 4
push green
circle
; swipe trail marker
load 2
jz frame_wait
load 0
load 1
push 3
push cyan
circle

frame_wait:
wait 25
jmp fruit_frame

spawn_item:
; random horizontal lane, new launch from bottom with upward velocity
random 270
push 25
add
store 6
push 226
store 7
push -11
store 8
; roughly one bomb in five spawns
random 5
jz spawn_bomb
push 0
store 9
jmp spawn_continue
spawn_bomb:
push 1
store 9
spawn_continue:
; reset swipe history to current touch location
load 0
store 10
load 1
store 12
load 4
push 0
gt
jz game_over
jmp fruit_frame

game_over:
clear black
text 104 76 "GAME OVER"
text 70 108 "FRUIT SLICED"
text 70 136 "FINAL SCORE"
load 5
push 4
mul
store 16
push 70
push 164
load 16
push 8
push yellow
fillrect
text 60 208 "HOLD TOP LEFT TO EXIT"
end
