; PONG CLASSIC - first to five points
; Touch and drag on the left half to move your paddle.
; The right paddle tracks the ball with limited speed.
; Hold top-left to exit.

clear black
text 112 6 "PONG"
text 8 28 "YOU"
text 268 28 "CPU"
push 160
store 4
push 120
store 5
push 120
store 6
push 160
store 7
push 120
store 8
push 0
store 9
push 0
store 10
push 4
store 11
push 3
store 12
push 1
store 13

pong_frame:
; clear arena
push 0
push 44
push 320
push 196
push black
fillrect
; center dashed line
push 158
push 48
push 4
push 8
push 8421
fillrect
push 158
push 68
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
push 108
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
push 148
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
push 158
push 188
push 4
push 8
push 8421
fillrect

; touch controls player paddle
touch
store 3
store 2
store 1
store 0
load 2
jz ai_move
load 1
push 60
lt
jz player_max
push 60
store 4
jmp ai_move
player_max:
load 1
push 180
gt
jz player_follow
push 180
store 4
jmp ai_move
player_follow:
load 1
store 4

; AI follows ball by at most 3 pixels per frame
ai_move:
load 8
load 6
lt
jz ai_lower
load 8
push 3
sub
store 8
jmp ball_move
ai_lower:
load 8
load 6
gt
jz ball_move
load 8
push 3
add
store 8

ball_move:
load 5
load 11
add
store 5
load 6
load 12
add
store 6
; top and bottom bounce
load 6
push 50
lt
jz bottom_check
push 50
store 6
push 0
load 12
sub
store 12
bottom_check:
load 6
push 230
gt
jz left_paddle_check
push 230
store 6
push 0
load 12
sub
store 12

; left paddle collision when ball moving left
left_paddle_check:
load 11
push 0
gt
jz right_paddle_check
load 5
push 24
lt
jz right_paddle_check
load 6
load 4
push 22
sub
lt
jz left_paddle_high
jmp right_paddle_check
left_paddle_high:
load 6
load 4
push 22
add
gt
jz left_bounce
jmp right_paddle_check
left_bounce:
push 0
load 11
sub
store 11
load 6
load 4
lt
jz left_steer_down
push -3
store 12
jmp right_paddle_check
left_steer_down:
load 6
load 4
gt
jz right_paddle_check
push 3
store 12

; right paddle collision
right_paddle_check:
load 11
push 0
lt
jz score_check
load 5
push 296
gt
jz score_check
load 6
load 8
push 22
sub
lt
jz right_paddle_high
jmp score_check
right_paddle_high:
load 6
load 8
push 22
add
gt
jz right_bounce
jmp score_check
right_bounce:
push 0
load 11
sub
store 11
load 6
load 8
lt
jz right_steer_down
push -3
store 12
jmp score_check
right_steer_down:
load 6
load 8
gt
jz score_check
push 3
store 12

score_check:
; ball passes left edge: CPU point
load 5
push 0
gt
jz cpu_point
; ball passes right edge: player point
load 5
push 320
lt
jz player_point
jmp draw_pong
cpu_point:
load 10
push 1
add
store 10
jmp serve
player_point:
load 9
push 1
add
store 9
serve:
push 160
store 5
push 120
store 6
; serve toward player if CPU scored, otherwise toward CPU
load 10
load 9
gt
jz serve_right
push -4
store 11
jmp serve_y
serve_right:
push 4
store 11
serve_y:
push 3
store 12

draw_pong:
; paddles and ball
push 12
load 4
push 22
sub
push 8
push 44
push cyan
fillrect
push 300
load 8
push 22
sub
push 8
push 44
push magenta
fillrect
load 5
load 6
push 5
push white
circle
; score indicators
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
; win / lose at five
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
