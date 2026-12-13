; Demonstrates creating, writing, closing, reopening, and reading an SD file.
clear black
text 12 10 "SD FILE TEST"
text 12 34 "Writes CYD! to /DATA/FILE_DEMO.TXT"
filemkdir "/DATA"
drop
fileopen "/DATA/FILE_DEMO.TXT" write
jz write_error
push 67
filewrite
drop
push 89
filewrite
drop
push 68
filewrite
drop
push 33
filewrite
drop
fileflush
drop
fileclose
fileopen "/DATA/FILE_DEMO.TXT" read
jz read_error
fileread
store 5
push 18
push 100
load 5
glyphtext
fileread
store 5
push 42
push 100
load 5
glyphtext
fileread
store 5
push 66
push 100
load 5
glyphtext
fileread
store 5
push 90
push 100
load 5
glyphtext
fileclose
text 12 145 "Read back four bytes."
text 12 170 "Hold top-left to exit."
end
write_error:
text 12 145 "Could not create file."
end
read_error:
text 12 145 "Could not reopen file."
end
