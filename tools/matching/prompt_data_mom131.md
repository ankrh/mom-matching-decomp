# Correct the initialized data of one source file of Master of Magic 1.31

`src/{segfile}` holds the routines of one code segment of the game's executable, `WIZARDS.EXE`. Borland C++ 3.1 (BCC, 16-bit DOS, medium memory model) compiles the matched ones to exactly the game's code. The file's initialized data does not match the executable's, though: some string literals are wrong, or data is missing where routines not yet matched have theirs. Make the data match without changing the code of any routine.

This directory holds everything you need:

- `AGENTS.md`: the project's rules. Follow its Matching, Source layout and Names sections.
- `data.txt`: what the check finds, the executable's data around this file's, and the routines of the segment with the data offsets their code names.
- `src/`: the whole of this version's source, with `matches.json` and `symbols.json` (the names of known addresses). Edit only `src/{segfile}` and `src/MOM.H`, which every file includes.
- `match.py`: `python match.py` builds `src/` and checks every matched routine of the version, its code and, for each file, the whole of its data placed where its routines put it. The matched routines of this file are {names}. Problems are listed; `python match.py --show FUN_X` shows one routine in full, and `python match.py --data 0x5BCC 0x40` prints the executable's data at ds:0x5BCC.

How BCC lays out a file's data (its `_DATA` segment):

1. First comes the initialized data, in source order: globals and statics with initializers, and the initializers of local arrays and structs.
2. Then come the string literals, in order of first use in the file, each stored once however often it is used.

All routines of a file must agree on where its data starts, so every literal and every piece of initialized data has to sit at its place. Data of routines that are not matched yet must hold the place that data has in the executable:

- A matched routine's literals are written exactly as the executable has them. Use C escapes for bytes that are not printable.
- A placeholder routine holds the literals of its routine as statements, `"text";`, in the order the executable has them. Such a statement keeps the literal and makes no code. Put each literal in the placeholder whose routine names its offset in `data.txt`. If that routine has no placeholder in the file yet, add one at its place in address order (`void far FUN_XXXXX(void) {{ ... }}`).
- Initialized data that no matched routine defines is held by an array of the executable's bytes, `char g_XXXX[N] = {{ 0x.., ... }};`, at its place in source order. XXXX is its ds offset, and the check confirms that offset. If MOM.H already declares that global with another type, define it with that type, and keep the declaration only if it still compiles.

Hold only what the file's data needs, from its start up to its last literal. Do not change the code of matched routines, and do not use assembly or write code as bytes (`__emit__`, `asm db`). Do not edit `match.py` or the `.json` files; the result is checked with the original copies.

Write and change files only with your file tools (such as Write and Edit), never through the shell. The shell runs `python match.py` and refuses other commands. Work only inside this directory: do not read files elsewhere on this computer or use the network.

When `python match.py` lists no problem for this file (it ends `N of N match` with no `DATA MISMATCH` or `LENGTH` line for it), reply `MATCH`. If you conclude that it cannot be done, reply `GIVE UP: ` and one sentence on why.
