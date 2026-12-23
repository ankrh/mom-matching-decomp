# Assembly in the MoM 1.31 source

The reconstruction is C, compiled by Borland C++ 3.1 to the executable's exact bytes, and the
segments written wholly in assembly, assembled by Turbo Assembler 3.1. A few C routines contain
inline assembly. Each piece is there because the executable holds instructions that no C source
compiles to, not because C was harder to write. This file gives the evidence for each kind; a
short comment beside each piece of assembly, or at the top of an .ASM file, names its kind here.

## TASM segments

22 segments have no routine that Borland C++ compiled and no inline assembly, so each is an .ASM
file (`tools/matching/translate_dos.py` writes it from the executable and checks every line):
0x7240, 0x7310, 0x74B0, 0x7900, 0x7980, 0x8130, 0x9490, 0xB980, 0xB9C0, 0xDE20, 0xF7E0, 0x113F0,
0x117D0, 0x12770, 0x12A60, 0x16440, 0x16970, 0x16F90, 0x17A00, 0x18190, 0x22610 and 0xCDC60.

- **No compiled routine.** All 1614 routines matched in C files start with Borland's prologue:
  `push bp; mov bp, sp`, an optional `sub sp, N`, then at most `push si; push di` (eight follow it
  with a `push cs` for a call; three that push ES or DS there do it in inline assembly at the
  routine's start). In these segments the routines have no frame, or save ES and DS
  as well (`push es; push ds; push si; push di` and other orders), which compiled code never does.
  The few routines with Borland's prologue (one each in 0x113F0, 0x12A60 and 0x18190, two in
  0x7900, which use string instructions and `int`, and ten in 0x22610) lie between such routines,
  so they are not a C object linked into the segment beside an assembly one.
- **No inline assembler.** Borland's inline assembler encodes register-to-register instructions as
  89/01 (Draw_Map_Terrain below), its code generator and TASM as 8B/03. No instruction in these segments
  has the 89/01 form, and TASM assembles every one to the executable's bytes.
- **TASM's far call.** TASM assembles in one pass: a far call to a routine later in its own
  segment, for which it reserved five bytes, comes out as `push cs; call near; nop`, and one to an
  earlier routine as `push cs; call near`. The form with the `nop` last is in 8 of these segments
  (0xDE20, 0x113F0, 0x117D0, 0x12770, 0x12A60, 0x16970, 0x16F90, 0x18190) and in no segment of C,
  where TLINK's rewrite of a far call puts the `nop` first.

Segments 0x7550, 0xC540, 0xF190, 0xFED0, 0x10E60, 0x13120 and 0xD24E0 hold assembly in the 89/01
encodings inside routines with Borland's prologue: C with inline assembly, like the kinds below.

## Why not another compiler

A segment of the executable is one object file, compiled from one source file by one compiler.
Every C routine with assembly sits in a file whose other routines match Borland C++ 3.1 byte for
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
gives the bytes only where the variable would not be kept in a register anyway (Add_Far_Slider_Control keeps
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
in Draw_Clipped_Char) for the length of a loop. C cannot change DS safely, and `_DS = x` compiles to
`mov ds, x`, not through AX. The same blocks zero-extend with `xor ah, ah` (30 E4), where Borland's
code generator emits `mov ah, 0` (B4 00).

**DOS call.** DOS_Open_File opens a file with `mov ax, 3D00h; mov dx, [bp+6]; int 21h` and stores AX,
in each of three branches. Written with pseudo-registers (`_AX = 0x3D00; _DX = (unsigned)name;
geninterrupt(0x21);`), Borland C++ 3.1 keeps `name` in DI and loads it with `mov dx, di`, and
compiles `_CX = 0` to `xor cx, cx` (33 C9). The executable reloads `name` from the stack each
time, as Borland does for a variable that inline assembly names, and zeroes CX with `mov cx, 0`
(B9 00 00). DOS_Print_String (0xB090) prints a string with `mov ah, 9; int 21h` after loading its
argument into both SI, which it never uses, and DX: `push si; mov si, [bp+6]; mov dx, [bp+6]`.
Borland saves SI like that when inline assembly names it; a register variable holding the
argument goes to BX in a routine with inline assembly, and C cannot load a register it never
reads.

**String and register work in drawing code.** Draw_Map_Terrain multiplies with `mov bx, ax; shl ax, 1;
add ax, bx` in the 89 and 01 encodings, where Borland's code generator emits 8B and 03 for the same
register-to-register instructions; Borland's inline assembler picks 89/01. None of the 1566
routines matched as plain C (no inline assembly or pseudo-registers) has a register-to-register `add`, `or`, `adc`, `sbb`, `and`, `sub`,
`xor`, `cmp` or `mov` with the direction bit clear, so the inventory takes one as a sign of
assembly (`asm encodings`). Build_Cartographer_Map does the
same and saves ES, DS and DI on the stack around blocks that use `stosb`.

**32-bit shift register.** Roll_Die, the dice roll, runs nine steps of a 32-bit linear feedback
shift register in SI:DI with `shr dx, 1; rcr bx, 1` chains, and saves SI and DI with `push`/`pop`
in the middle of the routine, where Borland saves the registers it uses only in the prologue.

**Fixed-point step.** Get_Wrapped_Line_Path (0x10900) steps along a line in 16.16 fixed point. It divides with
`mov dx, a; mov ax, 0; mov bx, b; div bx`, a 32-by-16 divide, where Borland C++ 3.1 compiles
`((unsigned long)a << 16) / b` to a call of the library's F_LUDIV@. It steps with
`mov ax, frac; add ax, step; jae`, branching on the add's carry, where C's `frac += step; if (frac
< step)` compiles to an add followed by `cmp`.

**String moves.** Near_Copy to Far_Copy, Near_Test_Bit, Near_Set_Bit, Unused_Near_Toggle_Bit and Copy_Screen_To_Bitmap (0xFED0)
copy, fill, compare and swap bytes, and set and toggle bits in a byte array, with `rep movsb`,
`rep stosb`, `lodsb`/`stosb` loops and `loop`, which no routine
matched as C contains. The blocks push SI and DI again (most also ES, some DS) although the
prologue has saved them, load ES and DS through AX or BX, and use the inline assembler's encodings
(`mov di, ax` as 89 C7, `mov al, ah` as 88 E0, `and cx, 7` as 81 E1 07 00). The C around them
checks the count and fills in a segment of 0 with DS.

## Pseudo-registers

Borland's pseudo-registers (`_AX`, `_DS` and the like) and `geninterrupt` are compiled by the C
compiler, but they set registers directly, so the source holds them to the same rule as assembly.
Unused_Reload_LBX_To_EMM calls the EMS driver with them (`_AH = 0x4C; _DX = handle; geninterrupt(0x67);
pages = _BX;`): the executable loads the registers and runs `int 67h` in the routine itself, where
the library's `int86` would be a call.

Far_Delete_Record keeps its row argument in BX (`_BX = row`): its compiled code reads it with
`mov ax, bx` and `imul bx`, and Borland puts register variables only in SI and DI.

## Why Simtex wrote it this way (our interpretation)

The code does not say why; this is a reading of it. The engine dates from Master of Orion, written
for 386 and 486 machines by programmers at home in assembly. Where C cannot reach (segment
registers, DS switched for a fast loop), assembly was necessary. Where it could, assembly was
probably habit and speed: a multiply by shifts in a drawing loop, a random number generator whose
32-bit arithmetic is slow in 16-bit C, and small macros (the DS copy, the far access saving ES)
written once and used wherever a routine needed them. Saving ES suggests the engine's own
assembly expected ES to keep its value between calls, as drawing code often does with the screen
segment.
