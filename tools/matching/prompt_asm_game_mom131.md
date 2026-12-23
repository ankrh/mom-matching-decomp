# Comment the game's assembly in {subject}

`src/` holds the C and assembly source of Master of Magic 1.31's three executables. Borland C++ 3.1 and Turbo Assembler build it to exactly the game's code and data. Your file, {files}, is assembly translated straight from the executable. An earlier pass commented the routines that work the hardware or DOS in full, and gave the others, the game's own logic, a header comment only. Your task is to bring every routine of the file up to the standard of the hardware routines, so that a programmer who reads assembly can follow it, without changing a single byte it assembles to.

This directory holds everything you need:

- `AGENTS.md`: the project's rules. Follow its Purpose, Matching, Source layout and Names sections; the Source layout rules on a routine's comment and on `BUG:` and `LATENT BUG:` comments apply to assembly too.
- `ASSEMBLY.md`: why these segments are assembly, and the kinds of assembly in the source.
- `GLOSSARY.md`: the game's terms. Comments say what the code does in the game's terms.
- `src/`: the whole version. `src/GLOBALS.H` has each routine's C prototype with its parameter names; the C files show how the game calls your routines and what it does with the results.
- `src/TYPES.INC`: a TASM `STRUC` for each record of `src/TYPES.H`, each field named for its struct and its C name (`Mouse_Region_x1`, since MASM mode makes field names global), and an `EQU` for each of `TYPES.H`'s numeric `#define`s. A tool makes it from `TYPES.H`: do not edit it.
- `src/HARDWARE.INC`: the hardware's and DOS's numbers, one name each.
- `match.py`: `python match.py verify src` builds the whole version and checks every routine of every executable. It lists any problem and ends with `N of N match` for each executable.

What every routine of the file must have (look at the file's hardware routines for the form):

- A header comment, the `;` lines just above its `PROC`: first a line with its C prototype, as `GLOBALS.H` gives it (`; void far Copy_Bitmap_Part(unsigned dst_off, ...)`), then a line `;`, then one sentence on what it does in the game's terms, which the version's overview of routines shows; then its inputs (registers, or the stack by name), what it returns, the registers it changes and those it saves. Drop remarks such as "Game logic (no hardware)." that only said what the earlier pass left undone.
- A comment for each block of instructions that does one thing ("step to the next column of both bitmaps", "keep the cheaper of the two costs"), on its own line above the block, or beside an instruction where one line says it best. A comment says what the code does and why, in a few words; do not restate an instruction.
- Names for its stack slots. In a routine whose frame begins `push bp` then `mov bp, sp`, name its arguments with TASM's `ARG` on the line after `PROC` (`ARG dst_off:WORD, dst:WORD, ...`, `DWORD` for a far pointer or long) and its locals with `LOCAL` (`LOCAL count:WORD = LOCAL_SIZE`, then `sub sp, LOCAL_SIZE`), using the parameter names `GLOBALS.H` gives and names for what each local holds, and write the names for `[bp+6]`, `[bp-2]` and the like: `mov di, dst_off`, `mov ax, word ptr dst_far+2`. TASM counts `ARG` slots from `[bp+6]` in a far routine and `[bp+4]` in a near one. `LOCAL` gives every slot at least a word, from `[bp-2]` down, so a byte local takes a word; where the code's locals are laid out otherwise, name them with `EQU`. Where the frame is laid out otherwise (other registers pushed before BP, no BP frame), name the slots with `EQU` as the file's hardware routines do. Replace an `EQU` block of stack slots in the file with `ARG` and `LOCAL` wherever the routine's frame allows them, so the file names its stack slots one way.
- Record fields by name where the code reaches a record that `TYPES.H` describes: `INCLUDE TYPES.INC` after `INCLUDE HARDWARE.INC`, then `[bx].Mouse_Region_x1` for `[bx+4]`, `size Mouse_Region` for the record's size, and `TYPES.INC`'s constants (`BLOCK_EXIT_NORTH`) for the numbers they name. For a record that `TYPES.H` does not describe (a picture's header, a bitmap's), keep or add `EQU` names for its offsets in your file, as BITMAP.ASM does.
- You may give the file's local labels (`L17385`) and its variables in the code segment names that say where they lead or what they hold, where that makes the code clearer. Do not rename a routine, a `PUBLIC` or `EXTRN` name, or a global.
- Where the code does what its author cannot have meant, a `BUG:` or `LATENT BUG:` comment beside it, as `AGENTS.md` says.

{note}

Rules:

- Every byte must stay the same: comments, names and directives that assemble to the same code only. Do not reorder, add or remove instructions or data.
- Change nothing but your file. Use `src/HARDWARE.INC`'s names where they fit; it is not yours to change.
- Keep the file's opening comment: it says what the file holds as a whole and lists no routines.

{tools} Work only inside this directory: do not read files elsewhere on this computer or use the network.

Run `python match.py verify src` after each round of changes. When it passes and every routine of the file meets the standard above, reply `DONE: ` and one line saying what you did and anything you found that a reader should know (a bug, a slot you could not name with `ARG`). If you conclude that nothing can be done, reply `GIVE UP: ` and one sentence on why.
