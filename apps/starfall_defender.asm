; STARFALL DEFENDER - touch-controlled arcade shooter
; Move the ship by dragging. The cannon fires automatically.
; Survive waves, shoot drones, and avoid collisions. Hold top-left to exit.

clear black
text 8 6 "STARFALL DEFENDER"
text 8 24 "DRAG SHIP - AUTO FIRE"
push 150
store 4
random 270
push 25
add
store 5
push 45
store 6
random 270
push 25
add
store 7
push 82
store 8
push -1
store 9
push 0
store 10
push 0
store 11
push 3
store 12
push 0
store 13
push 0
store 14

frame:
; erase playfield, redraw HUD
push 0
push 48
push 320
push 176
push black
fillrect
text 8 30 "SCORE"
load 10
push 3
mul
store 15
push 80
push 34
load 15
push 4
push green
fillrect
text 220 30 "HULL"
load 12
push 8
mul
store 15
push 270
push 34
load 15
push 4
push red
fillrect

; read drag input
touch
store 3
store 2
store 1
store 0
load 2
jz keep_ship
load 0
push 12
lt
jz ship_right_limit
push 12
store 4
jmp keep_ship
ship_right_limit:
load 0
push 308
gt
jz ship_follow
push 308
store 4
jmp keep_ship
ship_follow:
load 0
store 4
keep_ship:

; update bullet, spawn when inactive
load 9
push 0
lt
jz move_bullet
load 4
store 9
push 190
store 13
move_bullet:
load 13
push 8
sub
store 13
load 13
push 48
lt
jz bullet_active
push -1
store 9
bullet_active:

; enemy 1 descends, then respawns
load 6
push 2
add
store 6
load 6
push 218
gt
jz enemy2_update
random 270
push 25
add
store 5
push 48
store 6
enemy2_update:
load 8
push 3
add
store 8
load 8
push 218
gt
jz enemy_shot_check
random 270
push 25
add
store 7
push 48
store 8

; bullet hits enemy 1
enemy_shot_check:
load 13
load 6
push 8
sub
lt
jz e1_y_high
jmp bullet_e2
e1_y_high:
load 13
load 6
push 8
add
gt
jz e1_x_low
jmp bullet_e2
e1_x_low:
load 9
load 5
push 12
sub
lt
jz e1_x_high
jmp bullet_e2
e1_x_high:
load 9
load 5
push 12
add
gt
jz hit_enemy1
jmp bullet_e2
hit_enemy1:
load 10
push 1
add
store 10
random 270
push 25
add
store 5
push 48
store 6
push -1
store 9
push 0
store 13

; bullet hits enemy 2
bullet_e2:
load 13
load 8
push 8
sub
lt
jz e2_y_high
jmp player_collision
e2_y_high:
load 13
load 8
push 8
add
gt
jz e2_x_low
jmp player_collision
e2_x_low:
load 9
load 7
push 12
sub
lt
jz e2_x_high
jmp player_collision
e2_x_high:
load 9
load 7
push 12
add
gt
jz hit_enemy2
jmp player_collision
hit_enemy2:
load 10
push 1
add
store 10
random 270
push 25
add
store 7
push 48
store 8
push -1
store 9
push 0
store 13

; enemy collision with ship
player_collision:
load 6
push 194
lt
jz e1_player_x
jmp check_e2_player
e1_player_x:
load 5
load 4
push 15
sub
lt
jz e1_player_x2
jmp check_e2_player
e1_player_x2:
load 5
load 4
push 15
add
gt
jz lose_hull
jmp check_e2_player
check_e2_player:
load 8
push 194
lt
jz e2_player_x
jmp draw_scene
e2_player_x:
load 7
load 4
push 15
sub
lt
jz e2_player_x2
jmp draw_scene
e2_player_x2:
load 7
load 4
push 15
add
gt
jz lose_hull
jmp draw_scene
lose_hull:
load 12
push 1
sub
store 12
push 48
store 6
random 270
push 25
add
store 5
push 48
store 8
random 270
push 25
add
store 7

draw_scene:
; stars
push 30
push 68
push 2
push white
circle
push 180
push 92
push 2
push white
circle
push 270
push 130
push 2
push white
circle
; enemies and player
load 5
load 6
push 10
push red
circle
load 7
load 8
push 10
push magenta
circle
load 9
load 13
push 3
push yellow
circle
load 4
push 205
push 11
push cyan
circle
load 4
push 205
push 3
push white
circle
load 12
push 0
eq
jz continue_game
clear black
text 92 82 "SHIP DESTROYED"
text 70 112 "FINAL SCORE"
load 10
store 15
; score represented by progress bar on end screen
load 10
push 5
mul
store 15
push 40
push 145
load 15
push 8
push yellow
fillrect
text 60 188 "HOLD TOP LEFT TO EXIT"
end
continue_game:
wait 30
jmp frame
