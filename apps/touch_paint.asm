; Tiny touch-paint app. Hold the top-left corner to exit.
clear black
text 4 4 "Touch to paint"
loop:
touch
store 3
store 2
store 1
store 0
load 2
jz idle
load 0
load 1
push cyan
pixel
idle:
wait 12
jmp loop
