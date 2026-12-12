# SD-hosted applications

Apps are binary CYA2 packages stored in /APPS on the FAT32 card. App code and
assets are not linked into the firmware.

Build and transfer an app on Windows:

    py tools/cya_pack.py apps/hello.asm hello.cya
    py tools/cydos_pc.py --port COM4 put hello.cya /APPS/hello.cya

## Package format (CYA2 version 2)

All fields are little-endian. The 28-byte header is:
- magic: 4 bytes, ASCII CYA2
- version: u16 (2)
- header_size: u16 (28)
- code_offset, code_size, strings_offset, strings_size, stack_words: u32 each

Instructions are fixed 8-byte records: opcode u8, a u8, b u16, immediate i32.
The string pool is NUL-terminated UTF-8. Code is capped at 32 KiB, strings at
8 KiB, stack at 128 32-bit words, and each frame executes at most 1,600
instructions. The packer defaults to a 64-word stack. The VM loads code and
strings into RAM, never writes them into internal flash.

## Assembly operations

push N; load V; store V; add; sub; mul; div; mod; eq; lt; gt; jmp LABEL;
jz LABEL; dup; drop; clear COLOR; pixel; line; fillrect; rect; circle;
text X Y "message"; touch; wait MS; tone; random MAX; time; end.

Drawing arguments are pushed in natural order and popped in reverse:
pixel(x,y,color), line(x0,y0,x1,y1,color),
fillrect/rect(x,y,width,height,color), circle(x,y,radius,color).
tone consumes frequency then duration_ms. touch pushes x,y,down,pressed;
store these in reverse order to variables 0,1,2,3. A text instruction
encodes its string in the package string pool and emits its x/y operands.

Hold the top-left corner for about one second to exit an app.

## Design limits and next runtime APIs

CYA2 is a compact bytecode VM, not a native C/C++ loader. It supports
interactive 2D apps and games. Bluetooth A2DP, MP3 decoding, sprite/tilemap
loading, floating-point math, and 3D helpers are not implemented yet. These
belong in shared OS runtime APIs so app packages remain small. The original
ESP32 cannot execute arbitrary SD files directly; loading arbitrary native
code would consume scarce RAM and require a much more complex loader.
