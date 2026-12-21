# Comment the hardware and DOS assembly of {subject}

`src/` holds the C and assembly source of Master of Magic 1.31's three executables. Borland C++ 3.1 and Turbo Assembler build it to exactly the game's code and data. Your file, `src/{subject}`, is assembly translated straight from the executable: correct, but bare. Your task is to make it readable to a programmer who knows DOS and the VGA, without changing a single byte it assembles to.

This directory holds everything you need:

- `AGENTS.md`: the project's rules. Follow its Purpose, Matching and Names sections. Routine and global names stay placeholders (`FUN_<offset>`, `g_<offset>`) for now; do not rename them.
- `ASSEMBLY.md`: why these segments are assembly, and the kinds of assembly in the source.
- `GLOSSARY.md`: the game's terms and the identifier form names use (constants: upper case with a prefix).
- `src/`: the whole version. Edit only `src/{subject}` and `src/HARDWARE.INC`.
- `src/HARDWARE.INC`: the hardware's and DOS's numbers, one name each: interrupts, VGA ports, the video segment. Include it in your file (`INCLUDE HARDWARE.INC`) and add any number you name there, in its section, with a short comment. Use a name that is already there rather than adding a second one for the same number.
- `match.py`: `python match.py verify src` builds the whole version and checks every routine of every executable. It lists any problem and ends with `N of N match` for each executable.

What to add, for every routine that works the hardware or DOS (video, palette, sound, timer, keyboard, mouse, files, memory, interrupt handlers):

- A header comment: what it does, where its inputs come from (registers or stack, by offset), what it returns, and the registers it changes.
- A comment for each block of instructions that does one thing ("wait for vertical retrace", "select plane 2 for writing").
- Names from `HARDWARE.INC` for port numbers, interrupt numbers, DOS, BIOS and driver function numbers (`mov ah, DOS_OPEN_FILE` rather than `mov ah, 3Dh`), and names for a register's bits where they make the code clearer.
- Names for stack slots, where TASM can give them without changing the code: `EQU` names for `[bp+6]` and the like (`ARG` and `LOCAL` only if the routine's bytes stay the same with them).

A routine of your file that is the game's own logic rather than hardware or DOS (it only moves data between globals, computes) gets its header comment only; the rest of it is a later task. {note}

Rules:

- Every byte must stay the same: comments, `EQU` names and directives that assemble to the same code only. Do not reorder, add or remove instructions.
- Change nothing but comments and names in your file, and additions to `HARDWARE.INC`.
- A comment says what the code does and why, in a few words; do not restate an instruction.

{tools} Work only inside this directory: do not read files elsewhere on this computer or use the network.

Run `python match.py verify src` after each round of changes. When it passes and every routine has its header, reply `DONE: ` and one line saying which routines you found to be hardware or DOS and which game logic. If you conclude that nothing can be done, reply `GIVE UP: ` and one sentence on why.
