# Assembly in the MoM 1.31 source

The reconstruction is C, compiled by Borland C++ 3.1 to the executable's exact bytes. A few
routines contain inline assembly. Each is there because the executable holds instructions that no
C source compiles to, not because C was harder to write. This file gives the evidence for each
kind; a short comment beside each piece of assembly names its kind here.

## Why not another compiler

A segment of the executable is one object file, compiled from one source file by one compiler.
Every routine with assembly sits in a file whose other routines match Borland C++ 3.1 byte for
byte, and the code around the assembly in the same routine is Borland's own: its prologue,
register use, and constants such as `mov ax, 1; xor dx, dx; push ax; push dx` for a long argument
(Turbo C 2.x pushes it as `mov dx, 1; xor ax, ax; push dx; push ax`). Another compiler would have
produced the whole routine, not a few instructions inside it, so those instructions were written
by hand in the C source.

The same code, byte for byte, is in Master of Orion (1993), which Borland C++ 3.1 also linked
(`tools/shared_dos.py`). These routines belong to Simtex's engine library, which both games share.

## The kinds

**DS copy.** `mov ax, ds; mov [bp+N], ax` stores the data segment in a variable through AX. Every
Borland compiler from Turbo C++ 1.00 to Borland C++ 3.1 (Turbo C++ 1.00, 1.01 and 3.0, Borland
C++ 2.0, 3.0 and 3.1) compiles `x = _DS`, `FP_SEG` of a near or far pointer, and casts through
`_seg` or `long` to a direct `mov [bp+N], ds`, under every option tried. `_AX = _DS; x = _AX;`
gives the bytes only where the variable would not be kept in a register anyway (FUN_1E316 keeps
it in CX); `asm mov ax, ds` and `asm mov x, ax` give them everywhere, because Borland keeps a
variable that inline assembly names out of registers. Turbo C 2.0 and 2.01, with register
variables off, do copy DS through AX, but compile the rest of these routines differently (the long
argument above). WIZARDS.EXE copies DS through AX 20 times, and stores it the compiler's way,
`mov [bp+N], ds`, 6 times.

**ES saved around a far access.** `push es; mov cx, seg; mov bx, off; mov es, cx; mov ax, es:[bx];
pop es` reads (or writes) a word through a far address held as two ints. Borland's compiled code
never saves ES, which it treats as free to change, and loads a segment with `les` or
`mov es, mem`, never through CX: `MK_FP`, `_seg` pointers and `peek`/`poke` all compile to
`les bx, ...`.

**DS switched.** `push ds; mov ax, seg; mov ds, ax ... pop ds` points DS at another segment (a font,
in FUN_0D6D3) for the length of a loop. C cannot change DS safely, and `_DS = x` compiles to
`mov ds, x`, not through AX. The same blocks zero-extend with `xor ah, ah` (30 E4), where Borland's
code generator emits `mov ah, 0` (B4 00).

**String and register work in drawing code.** FUN_D266B multiplies with `mov bx, ax; shl ax, 1;
add ax, bx` in the 89 and 01 encodings, where Borland's code generator emits 8B and 03 for the same
register-to-register instructions; Borland's inline assembler picks 89/01. FUN_D3A4A, not matched
yet, does the same and saves ES, DS and DI on the stack around blocks that use `stosb`.

**32-bit shift register.** FUN_0FFA8, the dice roll, runs nine steps of a 32-bit linear feedback
shift register in SI:DI with `shr dx, 1; rcr bx, 1` chains, and saves SI and DI with `push`/`pop`
in the middle of the routine, where Borland saves the registers it uses only in the prologue.

## Pseudo-registers

Borland's pseudo-registers (`_AX`, `_DS` and the like) and `geninterrupt` are compiled by the C
compiler, but they set registers directly, so the source holds them to the same rule as assembly.
FUN_0AEDC calls the EMS driver with them (`_AH = 0x4C; _DX = handle; geninterrupt(0x67);
pages = _BX;`): the executable loads the registers and runs `int 67h` in the routine itself, where
the library's `int86` would be a call.

## Why Simtex wrote it this way (our interpretation)

The code does not say why; this is a reading of it. The engine dates from Master of Orion, written
for 386 and 486 machines by programmers at home in assembly. Where C cannot reach (segment
registers, DS switched for a fast loop), assembly was necessary. Where it could, assembly was
probably habit and speed: a multiply by shifts in a drawing loop, a random number generator whose
32-bit arithmetic is slow in 16-bit C, and small macros (the DS copy, the far access saving ES)
written once and used wherever a routine needed them. Saving ES suggests the engine's own
assembly expected ES to keep its value between calls, as drawing code often does with the screen
segment.
