; Bluetooth controller diagnostic. Uses gamepad SLOT FIELD.
start:
 clear black
 gamepad 0 0
 jz waiting
 text 8 8 "BLUETOOTH GAMEPAD CONNECTED"
 text 8 38 "LEFT STICK X"
 push 80
 push 70
 push 160
 push 10
 push white
 fillrect
 gamepad 0 1
 push 512
 add
 push 160
 mul
 push 1024
 div
 store 0
 push 80
 load 0
 add
 push 70
 push 5
 push 10
 push green
 fillrect
 text 8 100 "LEFT STICK Y"
 push 80
 push 132
 push 160
 push 10
 push white
 fillrect
 gamepad 0 2
 push 512
 add
 push 160
 mul
 push 1024
 div
 store 1
 push 80
 load 1
 add
 push 132
 push 5
 push 10
 push cyan
 fillrect
 text 8 165 "A B X Y / LB RB / START BACK"
 gamepad 0 11
 jz no_a
 text 8 190 "A"
no_a:
 gamepad 0 12
 jz no_b
 text 42 190 "B"
no_b:
 gamepad 0 13
 jz no_x
 text 76 190 "X"
no_x:
 gamepad 0 14
 jz no_y
 text 110 190 "Y"
no_y:
 wait 40
 jmp start
waiting:
 clear black
 text 8 25 "WAITING FOR CONTROLLER"
 text 8 58 "Open Settings > Bluetooth"
 text 8 82 "Hold the Xbox Pair button"
 text 8 106 "until the Xbox logo flashes."
 wait 120
 jmp start
