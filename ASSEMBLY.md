# Assembly in the source

Most of the source is C, which Borland C++ 3.1 compiles to the game's exact bytes. The rest is
assembly: 22 files written wholly in it, assembled by Turbo Assembler (TASM), and 71 C routines
with a few lines of inline assembly or Borland's pseudo-registers. Each piece is assembly
because the game's program holds instructions that no C compiles to, not because C would have
been harder to write. This page gives the evidence for each kind; a comment beside each piece,
or at the top of each .ASM file, names its kind here.

## Files written in assembly

These 22 files hold code that Borland C++ did not compile:

- the engine's DOS layer: `TIMER.ASM`, `DOSDISK.ASM`, `DOSFIND.ASM`, `DOSEXIT.ASM`;
- its memory and files: `FARMEM.ASM`, `LBXFILE.ASM`, `EMS.ASM`;
- its graphics: `VGAMODE.ASM`, `VGADRAW.ASM`, `VGAPAL.ASM`, `FONT.ASM`, `EMMANIM.ASM`,
  `TRANSIT.ASM`, `PAGES.ASM`, `FRAME.ASM`, `CLIPFRM.ASM`, `EMMFRM.ASM`, `BITMAP.ASM`, `TRIG.ASM`;
- its mouse and sound: `MOUSE.ASM`, and `AIL.ASM`, the Audio Interface Library's runtime;
- one file of the game itself: `PATHGRID.ASM`, the grid search behind the map's movement paths.

Three things show it.

- **Their routines are not compiled code.** All 2,124 C routines start with Borland's prologue,
  `push bp; mov bp, sp`, then perhaps `sub sp, N` and `push si; push di`. Of the 262 routines in
  these files, 258 have no frame at all, or save ES or DS too (`push es; push ds; push si;
  push di`, and other orders), which compiled code never does. The other four lie in the same
  segments as such routines, and a segment is one object file, from one source file.
- **They lack the inline assembler's encodings.** Many instructions have two encodings. Borland's
  inline assembler writes a register-to-register `mov`, `add`, `or` and the like with the 89/01
  form; its code generator and TASM write 8B/03. Not one of the 2,053 C routines without inline
  assembly has the 89/01 form, and no instruction in these files has it. So their assembly is
  not inline assembly in a C file, and TASM assembles every line of them to the game's bytes.
- **TASM's far call.** TASM assembles in one pass. A far call to a routine later in its own
  segment, for which it has kept five bytes, comes out as `push cs; call near; nop`. Eight of
  these files have that form (`FONT.ASM`, `EMMANIM.ASM`, `TRANSIT.ASM`, `PAGES.ASM`,
  `FRAME.ASM`, `EMMFRM.ASM`, `BITMAP.ASM`, `MOUSE.ASM`). No C file has it, since where the
  linker shortens a C file's far call it puts the `nop` first.

## Assembly inside C routines

A segment's routines all come from one compiler. Every C routine that holds assembly sits in a
file whose other routines match Borland C++ 3.1 byte for byte, and the code around the assembly
in the same routine is Borland's own: its prologue, its choice of registers, and constants such
as `mov ax, 1; xor dx, dx; push ax; push dx` for a long argument (Turbo C 2.x pushes it as
`mov dx, 1; xor ax, ax; push dx; push ax`). Another compiler would have produced the whole
routine, not a few instructions inside it, so those instructions were written by hand in the C
source.

Seven C files hold inline assembly in the 89/01 encodings: `QUIT.C`, `TEXT.C`, `PALETTE.C`,
`UTIL.C`, `DEBUG.C`, `PICTURE.C` and `MAPDRAW.C`. The others with assembly are known by what
their assembly does, as the kinds below describe.

The same engine code, byte for byte, is in Master of Orion (1993), which Borland C++ 3.1 also
linked: these routines belong to the engine library that Simtex's two games share.

## The kinds

**DS copy.** `mov ax, ds; mov [bp+N], ax` stores the data segment in a variable through AX.
Every Borland compiler from Turbo C++ 1.00 to Borland C++ 3.1 (Turbo C++ 1.00, 1.01 and 3.0,
Borland C++ 2.0, 3.0 and 3.1) compiles `x = _DS`, `FP_SEG` of a near or far pointer, and casts
through `_seg` or `long` to a direct `mov [bp+N], ds`, under every option tried. `_AX = _DS;
x = _AX;` gives the bytes only where the compiler would not keep the variable in a register
anyway (Add_Far_Slider_Control, in `INPUT.C`, keeps it in CX). `asm mov ax, ds` and
`asm mov x, ax` give them everywhere, because Borland keeps a variable that inline assembly
names out of registers. Turbo C 2.0 and 2.01, with register variables off, do copy DS through
AX, but compile the rest of these routines differently (the long argument above). The C
routines copy DS through AX 16 times, and store it the compiler's way, `mov [bp+N], ds`,
6 times.

**ES saved around a far access.** `push es; mov cx, seg; mov bx, off; mov es, cx;
mov ax, es:[bx]; pop es` reads, or writes, a word through a far address held as two ints.
Borland's compiled code never saves ES, which it treats as free to change, and loads a segment
with `les` or `mov es, mem`, never through CX: `MK_FP`, `_seg` pointers and `peek` and `poke`
all compile to `les bx, ...`.

**DS switched.** `push ds; mov ax, seg; mov ds, ax ... pop ds` points DS at another segment for
the length of a loop: a font's, in Draw_Clipped_Char (`TEXT.C`), or a buffer's for a DOS read
or write. C cannot change DS safely, and `_DS = x` compiles to `mov ds, x`, not through AX. The
same blocks zero-extend with `xor ah, ah` (30 E4), where Borland's code generator writes
`mov ah, 0` (B4 00).

**DOS and BIOS calls.** DOS_Open_File (`DOSFILE.C`) opens a file with `mov ax, 3D00h;
mov dx, [bp+6]; int 21h` and stores AX, in each of three branches. Written with
pseudo-registers (`_AX = 0x3D00; _DX = (unsigned)name; geninterrupt(0x21);`), Borland C++ 3.1
keeps `name` in DI and loads it with `mov dx, di`, and compiles `_CX = 0` to `xor cx, cx`
(33 C9). The game reloads `name` from the stack each time, as Borland does for a variable that
inline assembly names, and zeroes CX with `mov cx, 0` (B9 00 00). DOS_Print_String
(`SCREEN.C`) prints a string with `mov ah, 9; int 21h` after loading its argument into both SI,
which it never uses, and DX: `push si; mov si, [bp+6]; mov dx, [bp+6]`. Borland saves SI like
that when inline assembly names it, and C cannot load a register it never reads.
Unused_Beep and Unused_Read_Key (`UTIL.C`) call the BIOS with `int 10h` and `int 16h` in the
routine itself, where C would call the library's `int86`; Unused_Beep zeroes BX with
`xor bx, bx` in the inline assembler's encoding, and Unused_Read_Key returns the key the BIOS
leaves in AX with no return statement.

**Register work in drawing code.** Draw_Map_Terrain (`MAPDRAW.C`) multiplies with
`mov bx, ax; shl ax, 1; add ax, bx` in the 89 and 01 encodings, the inline assembler's (see
above). Build_Cartographer_Map, in the same file, does the same, and saves ES, DS and DI on the
stack around blocks that use `stosb`.

**32-bit shift register.** Roll_Die (`UTIL.C`), the dice roll, runs nine steps of a 32-bit
linear feedback shift register in SI:DI with `shr dx, 1; rcr bx, 1` chains, and saves SI and DI
with `push` and `pop` in the middle of the routine, where Borland saves the registers it uses
only in the prologue.

**Fixed-point step.** Get_Wrapped_Line_Path (`DISTANCE.C`) steps along a line in 16.16 fixed
point. It divides with `mov dx, a; mov ax, 0; mov bx, b; div bx`, a 32-by-16 divide, where
Borland C++ 3.1 compiles `((unsigned long)a << 16) / b` to a call of the library's F_LUDIV@. It
steps with `mov ax, frac; add ax, step; jae`, branching on the add's carry, where C's
`frac += step; if (frac < step)` compiles to an add followed by `cmp`.

**String moves.** Near_Copy, Far_Copy and the routines beside them in `UTIL.C`, the bit tests
and sets there, Copy_Screen_To_Bitmap, and the bitmap routines of `PICTURE.C` copy, fill,
compare and swap bytes, and set and toggle bits in a byte array, with `rep movsb`, `rep stosb`,
`lodsb` and `stosb` loops and `loop`, which no routine of plain C contains. The blocks push SI
and DI again (most also ES, some DS) although the prologue has saved them, load ES and DS
through AX or BX, and use the inline assembler's encodings (`mov di, ax` as 89 C7, `mov al, ah`
as 88 E0, `and cx, 7` as 81 E1 07 00). The C around them checks the count, and takes DS as the
segment where a caller gives 0.

## Pseudo-registers

Borland's pseudo-registers (`_AX`, `_DS` and the like) and `geninterrupt` are compiled by the C
compiler, but they set registers directly, so the source holds them to the same rule as
assembly. Unused_Reload_LBX_To_EMM (`EMMLOAD.C`) and the game's start-up in `GAME.C` call the
EMS driver with them (`_AH = 0x4C; _DX = handle; geninterrupt(0x67); pages = _BX;`): the game
loads the registers and runs `int 67h` in the routine itself, where the library's `int86` would
be a call. Far_Delete_Record (`UTIL.C`) keeps its row argument in BX (`_BX = row`): its code
reads it with `mov ax, bx` and `imul bx`, and Borland puts register variables only in SI and DI.

## Why Simtex wrote it this way

The code does not say why; this is a reading of it. The engine dates from Master of Orion,
written for 386 and 486 machines by programmers at home in assembly. Where C cannot reach
(segment registers, DS switched for a fast loop), assembly was necessary. Where it could,
assembly was probably habit and speed: a multiply by shifts in a drawing loop, and a random
number generator whose 32-bit arithmetic is slow in 16-bit C.

Short pieces that recur in the same shape, such as the DS copy and the far access that saves ES,
may have been macros in the original. Borland C++ 3.1 accepts inline assembly in a macro, as
`asm` statements separated by semicolons or as an `asm { }` block, and compiles it to the same
bytes as the lines written out, so the program cannot tell. Where every use of a piece is
alike, as the far reads and writes of `INPUT.C` are, this source makes it a macro
(`READ_FAR_WORD`, `WRITE_FAR_WORD`); the read in Draw_Controls loads the segment through AX
instead, which a macro would not give, so it is written out. The DS copy, two instructions, is
written out too.

Why so much of the engine saves ES the code does not show. Its drawing routines keep ES on the
draw page across calls to their own helpers, but those helpers leave ES alone rather than save
it. C routines such as Draw_Controls save ES around one far access while their compiled code
reloads ES many times elsewhere. The saves protect nothing that the code shows; they read as a
habit of the engine's authors.
