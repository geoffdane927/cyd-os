.speed 12000
.option uncapped
; Mode 7 Racer - all game logic remains on the SD card.
; Draw a thick connected road around the red start marker, then save it.
; Xbox left stick steers; RT accelerates; LT brakes. Touch is the fallback.

menu:
 clear black
 text 8 8 "MODE 7 RACER"
 text 8 55 "DRAW / EDIT TRACK"
 text 8 83 "TAP LEFT HALF"
 text 8 128 "DRIVE"
 text 8 156 "TAP RIGHT HALF"
 text 8 210 "Start near the red center marker"
 wait 30
 touch
 store 3
 store 2
 store 1
 store 0
 load 3
 jz menu
 load 1
 push 120
 lt
 jz drive
 jmp editor

editor:
 mapload "/DATA/RACER.TRK"
 jz editorFresh
 drop
 jmp editorStart
editorFresh:
 mapreset
editorStart:
 push 0
 store 4
editorLoop:
 clear black
 text 8 5 "DRAW ROAD - INCLUDE THE CENTER"
 text 8 216 "BACK <             SAVE >"
 touch
 store 3
 store 2
 store 1
 store 0
 load 2
 jz editorLift
 load 1
 push 205
 lt
 jz editorButton
 load 0
 push 160
 lt
 jz menu
 mapsave "/DATA/RACER.TRK"
 drop
 jmp menu
editorButton:
 load 1
 push 45
 lt
 jz editorCheckX
 jmp editorOutside
editorCheckX:
 load 0
 push 80
 lt
 jz editorCheckRight
 jmp editorOutside
editorCheckRight:
 load 0
 push 240
 lt
 jz editorInside
 jmp editorOutside
editorInside:
 load 0
 push 80
 sub
 push 128
 mul
 push 160
 div
 store 6
 load 1
 push 45
 sub
 push 128
 mul
 push 160
 div
 store 7
 load 4
 jz editorStartPoint
 load 5
 load 8
 load 6
 load 7
 push 9
 mapline
 jmp editorRemember
editorStartPoint:
 load 6
 load 7
 load 6
 load 7
 push 9
 mapline
editorRemember:
 load 6
 store 5
 load 7
 store 8
 push 1
 store 4
 jmp editorMap
editorOutside:
 push 0
 store 4
 jmp editorMap
editorLift:
 push 0
 store 4
editorMap:
 push 80
 push 45
 push 160
 mapdraw
 wait 15
 jmp editorLoop

drive:
 mapload "/DATA/RACER.TRK"
 store 10
 load 10
 jz noTrack
 mode7reset
driveLoop:
 gamepad 0 17
 jz driveCheckPad
 jmp menu
driveCheckPad:
 gamepad 0 0
 store 11
 load 11
 jz touchDrive
 gamepad 0 1
 store 12
 gamepad 0 5
 store 13
 gamepad 0 6
 store 14
 jmp driveApply
touchDrive:
 touch
 store 3
 store 2
 store 1
 store 0
 load 2
 jz touchIdle
 load 0
 push 160
 sub
 push 3
 mul
 store 12
 load 1
 push 120
 gt
 jz touchBrake
 push 700
 store 13
 push 0
 store 14
 jmp driveApply
touchBrake:
 push 0
 store 13
 push 700
 store 14
 jmp driveApply
touchIdle:
 push 0
 store 12
 push 0
 store 13
 push 0
 store 14
driveApply:
 load 12
 load 13
 load 14
 mode7drive
 mode7
 wait 16
 jmp driveLoop

noTrack:
 clear black
 text 8 30 "NO SAVED TRACK"
 text 8 70 "DRAW A TRACK FIRST"
 text 8 110 "TAP TO RETURN"
 wait 100
 touch
 store 3
 store 2
 store 1
 store 0
 load 3
 jz noTrack
 jmp menu
