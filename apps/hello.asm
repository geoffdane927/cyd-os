; Minimal SD app. Hold the top-left corner to exit.
clear black
text 12 12 "Hello from SD"
text 12 40 "Touch to draw"
loop:
touch
store 3
store 2
store 1
store 0
load 3
jz idle
load 0
load 1
push white
pixel
idle:
wait 16
jmp loop
