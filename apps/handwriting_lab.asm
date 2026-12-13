; SD-backed notepad using the shared CYD-OS on-screen keyboard.
clear black
text 8 8 "CYD-OS NOTEPAD"
text 8 36 "Your note is saved on the SD card."
push 8
push 82
push 304
push 52
push green
fillrect
text 104 101 "EDIT NOTE"
text 8 158 "File: /DATA/NOTEPAD.TXT"
text 8 184 "Tap EDIT NOTE to type or change it."
loop:
touch
store 3
store 2
store 1
store 0
load 3
jz idle
load 1
push 82
lt
jz idle
load 1
push 134
gt
jz idle
load 0
push 8
lt
jz idle
load 0
push 312
gt
jz idle
keyboard "/DATA/NOTEPAD.TXT"
store 7
clear black
text 8 8 "CYD-OS NOTEPAD"
load 7
jz cancelled
text 8 96 "Note saved to SD."
jmp release
cancelled:
text 8 96 "Edit cancelled."
release:
touch
store 3
store 2
store 1
store 0
load 2
jz loop
wait 16
jmp release
idle:
wait 16
jmp loop
end
