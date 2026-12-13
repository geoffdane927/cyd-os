; PONG CLASSIC - first to five. Drag on the left side to move.
; Paddle impact position controls vertical angle; ball accelerates on rallies.
; CPU has limited movement speed and can miss fast angled shots.
; Hold top-left for one second to exit.
clear black
text 112 6 "PONG"
text 8 28 "YOU"
text 268 28 "CPU"
push 158
push 48
push 4
push 8
push 8421
fillrect
push 158
push 88
push 4
push 8
push 8421
fillrect
push 158
push 128
push 4
push 8
push 8421
fillrect
push 158
push 168
push 4
push 8
push 8421
fillrect
push 120
store 4
push 160
store 5
push 120
store 6
push 160
store 8
push 0
store 9
push 0
store 10
push 4
store 11
push 2
store 12
pong_frame:
; Erase old sprites only. Keep the court divider stable.
push 12
load 4
push 20
sub
push 8
push 40
push black
fillrect
push 300
load 8
push 20
sub
push 8
push 40
push black
fillrect
load 5
push 6
sub
load 6
push 6
sub
push 12
push 12
push black
fillrect
push 158
push 48
push 4
push 8
push 8421
fillrect
push 158
push 88
push 4
push 8
push 8421
fillrect
push 158
push 128
push 4
push 8
push 8421
fillrect
push 158
push 168
push 4
push 8
push 8421
fillrect
touch
store 3
store 2
store 1
store 0
load 2
jz cpu_move
load 1
push 70
lt
jz player_hi
push 70
store 4
jmp cpu_move
player_hi:
load 1
push 210
gt
jz player_set
push 210
store 4
jmp cpu_move
player_set:
load 1
store 4
cpu_move:
; Predict where the ball will reach the CPU side, including wall bounces.
; When the ball is moving away, recover toward the center.
load 11
push 0
gt
jz cpu_recenter
push 286
load 5
sub
load 11
div
store 13
load 6
load 12
load 13
mul
add
push 50
sub
push 360
mod
store 14
; Normalize negative modulo into 0..359.
load 14
push 0
lt
jz cpu_fold
load 14
push 360
add
store 14
cpu_fold:
; Reflect the predicted point across top/bottom walls.
load 14
push 180
gt
jz cpu_target
push 360
load 14
sub
store 14
cpu_target:
load 14
push 50
add
store 16
jmp cpu_track
cpu_recenter:
push 120
store 16
cpu_track:
; 1 px/frame with a 12 px dead zone: deliberately beatable.
load 16
load 8
push 12
add
gt
jz cpu_track_up
load 8
push 1
add
store 8
jmp cpu_clamp_low
cpu_track_up:
load 16
load 8
push 12
sub
lt
jz cpu_clamp_low
load 8
push 1
sub
store 8
cpu_clamp_low:
load 8
push 70
lt
jz cpu_clamp_high
push 70
store 8
cpu_clamp_high:
load 8
push 210
gt
jz move_ball
push 210
store 8
move_ball:
load 5
load 11
add
store 5
load 6
load 12
add
store 6
; Top and bottom wall reflections.
load 6
push 50
lt
jz wall_bottom
push 50
store 6
push 0
load 12
sub
store 12
wall_bottom:
load 6
push 230
gt
jz left_hit_test
push 230
store 6
push 0
load 12
sub
store 12
; Left paddle collision: only while travelling left.
left_hit_test:
load 11
push 0
lt
jz right_hit_test
load 5
push 34
gt
jz left_y1
jmp right_hit_test
left_y1:
load 6
load 4
push 23
sub
lt
jz left_y2
jmp right_hit_test
left_y2:
load 6
load 4
push 23
add
gt
jz left_bounce
jmp right_hit_test
left_bounce:
; Reverse and accelerate horizontal speed up to 7 px/frame.
push 0
load 11
sub
store 11
load 11
push 7
lt
jz left_angle
load 11
push 1
add
store 11
left_angle:
; Vertical velocity is selected from impact offset (-5..+5).
load 6
load 4
sub
push -13
lt
jz left_check2
jmp left_v1
left_check2:
load 6
load 4
sub
push -7
lt
jz left_check_v2
jmp left_v2
left_check_v2:
load 6
load 4
sub
push -2
lt
jz left_check_v3
jmp left_v3
left_check_v3:
load 6
load 4
sub
push 13
gt
jz left_check5
jmp left_v4
left_check5:
load 6
load 4
sub
push 7
gt
jz left_check6
jmp left_v5
left_check6:
load 6
load 4
sub
push 2
gt
jz left_center
jmp left_v6
left_center:
load 12
push 0
lt
jz left_center_up
push -1
store 12
jmp left_randomize
left_center_up:
push 1
store 12
jmp left_randomize
left_v1:
push -5
store 12
jmp left_randomize
left_v2:
push -4
store 12
jmp left_randomize
left_v3:
push -2
store 12
jmp left_randomize
left_v4:
push 5
store 12
jmp left_randomize
left_v5:
push 4
store 12
jmp left_randomize
left_v6:
push 2
store 12
jmp left_randomize

left_randomize:
; Add a small random vertical nudge to keep rallies less predictable.
random 3
jz left_nudge_down
push 1
eq
jz left_nudge_up
jmp right_hit_test
left_nudge_down:
load 12
push 1
sub
store 12
jmp right_hit_test
left_nudge_up:
load 12
push 1
add
store 12
jmp right_hit_test
; Right paddle collision: only while travelling right.
right_hit_test:
load 11
push 0
gt
jz score_test
load 5
push 286
lt
jz right_y1
jmp score_test
right_y1:
load 6
load 8
push 23
sub
lt
jz right_y2
jmp score_test
right_y2:
load 6
load 8
push 23
add
gt
jz right_bounce
jmp score_test
right_bounce:
; Reverse and accelerate horizontal speed up to 7 px/frame.
push 0
load 11
sub
store 11
load 11
push -7
gt
jz right_angle
load 11
push 1
sub
store 11
right_angle:
load 6
load 8
sub
push -13
lt
jz right_check2
jmp right_v1
right_check2:
load 6
load 8
sub
push -7
lt
jz right_check_v2
jmp right_v2
right_check_v2:
load 6
load 8
sub
push -2
lt
jz right_check_v3
jmp right_v3
right_check_v3:
load 6
load 8
sub
push 13
gt
jz right_check5
jmp right_v4
right_check5:
load 6
load 8
sub
push 7
gt
jz right_check6
jmp right_v5
right_check6:
load 6
load 8
sub
push 2
gt
jz right_center
jmp right_v6
right_center:
load 12
push 0
lt
jz right_center_up
push -1
store 12
jmp right_randomize
right_center_up:
push 1
store 12
jmp right_randomize
right_v1:
push -5
store 12
jmp right_randomize
right_v2:
push -4
store 12
jmp right_randomize
right_v3:
push -2
store 12
jmp right_randomize
right_v4:
push 5
store 12
jmp right_randomize
right_v5:
push 4
store 12
jmp right_randomize
right_v6:
push 2
store 12
jmp right_randomize
right_randomize:
; Independent random vertical nudge on the CPU's paddle hits too.
random 3
jz right_nudge_down
push 1
eq
jz right_nudge_up
jmp score_test
right_nudge_down:
load 12
push 1
sub
store 12
jmp score_test
right_nudge_up:
load 12
push 1
add
store 12
jmp score_test

score_test:
; A missed paddle lets the ball leave the screen and awards a point.
load 5
push 0
gt
jz cpu_point
load 5
push 320
lt
jz player_point
jmp draw_game
cpu_point:
load 10
push 1
add
store 10
push 160
store 5
push 120
store 6
push -4
store 11
push 2
store 12
jmp draw_game
player_point:
load 9
push 1
add
store 9
push 160
store 5
push 120
store 6
push 4
store 11
push 2
store 12
draw_game:
push 12
load 4
push 18
sub
push 8
push 36
push cyan
fillrect
push 300
load 8
push 18
sub
push 8
push 36
push magenta
fillrect
load 5
load 6
push 5
push white
circle
push 8
push 34
load 9
push 12
mul
push 5
push green
fillrect
push 304
push 34
load 10
push 12
mul
push 5
push red
fillrect
load 9
push 5
lt
jz player_wins
load 10
push 5
lt
jz cpu_wins
wait 20
jmp pong_frame
player_wins:
clear black
text 92 80 "YOU WIN!"
text 72 116 "PONG CHAMPION"
text 60 184 "HOLD TOP LEFT TO EXIT"
end
cpu_wins:
clear black
text 92 80 "CPU WINS"
text 72 116 "TRY AGAIN!"
text 60 184 "HOLD TOP LEFT TO EXIT"
end
