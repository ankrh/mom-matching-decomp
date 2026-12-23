# Name and tidy {subject}

`src/` holds the C and assembly source of Master of Magic 1.31's three executables. Borland C++ 3.1 compiles it to exactly the game's code and data, and every routine matches. The data has its names; many routines are still placeholders, `FUN_<offset>`. Your task is to make {subject} readable. {note}

This directory holds everything you need:

- `AGENTS.md`: the project's rules. Follow its Purpose, Matching and Names sections: the source is arranged as a 1994 programmer most likely wrote it.
- `GLOSSARY.md`: the game's terms and the identifier form names take (routines and record types `Capitalized_Words`, variables, parameters and fields `lower_case_words`). A name that is a game term uses the glossary's word for it.
- `src/`: the whole version. `TYPES.H` holds the record types, `GLOBALS.H` the globals and the routines' prototypes. Edit nothing in `src/` but {files}, and there only the routines you were given, their prototypes in `GLOBALS.H`, and the comments around them.
- `match.py`: `python match.py verify src` compiles the version and checks every routine and every file's data against the game, byte for byte.
- `rename_dos.py`: `python rename_dos.py --from FILE --version DIR` renames every pair in FILE throughout the version in DIR, and writes the result only if it still verifies. `python rename_dos.py --from names.txt --version src --check` renames in memory, verifies, and writes nothing.

The routines a routine calls are, as far as possible, already named. Work out what each of your routines does from that, from the data it touches, the strings it prints, the files it loads, and what its callers do with it.

For each routine:

1. **Name.** In `names.txt`, one rename per line, `FUN_1F2A3 Draw_Unit_Figure`, then `# ` and the evidence in a few words. A name says what the routine does in the game's words. Name only what the evidence supports: a routine whose purpose you cannot pin down keeps its placeholder; give it a comment line in `names.txt` saying what you know. A routine already named (such as `main` or a library routine) keeps its name. The renamer renames each one everywhere it is used, so do not rename routines in the source yourself.
2. **Comment.** One line, or two, just above the routine says what it does in game terms, and, where the names do not already say so, what its parameters and return value mean. Replace any earlier comment there that describes the code line by line. Keep a comment that gives evidence, the hardware or a quirk of the original. A file's opening comment says what the file holds as a whole and lists no routines.
3. **Parameters and locals.** Name them by editing the source directly, `lower_case_words`, and give them the types the code shows (signed or unsigned, a pointer to a record type, an array). A parameter's type changes in the routine's prototype in `GLOBALS.H` too; prototypes keep no parameter names there.
4. **Structure.** Improve the code where that reads better and compiles to the same bytes: a loop, `break`, early `return` or `switch` instead of a `goto`; clearer conditions and expressions; record fields by name instead of offsets and casts; the record types' names instead of raw pointers. Keep what does not read better as it is. A form the compiler needs for the bytes, which a reader would otherwise "fix", keeps or gets a short comment saying so.
5. **Bugs.** Where the code does what its author cannot have meant (a test that can never be true, a wrong field, variable or index, a value read before it is set, a count off by one, a write past a table's end), mark the place with a comment that begins `BUG: ` when its effect can show in the game, or `LATENT BUG: ` when nothing the game does can set it off as the game stands. Say in game terms what goes wrong, or for a latent bug what would set it off. Leave the code as it is. A quirk its author may have meant is no bug. An earlier comment that already notes a bug of the original gets the marker. In an assembly file the comment is `; BUG: ` or `; LATENT BUG: `.

Rules:

- Every byte must stay the same. Check often with `python match.py verify src`: one change at a time, and undo what breaks the bytes.
- No new assembly, `__emit__` or register pseudo-variables. Inline assembly that is already there stays assembly; you may rename the variables it uses and add comments. In an assembly file (`.ASM`), give names and comments only, and change no code; a routine's comment goes just above its `PROC`, after a `;` line giving its C prototype.
- A routine of yours that is also defined in another of {files} (a copy MAGIC.EXE or ITEMMAKE.EXE compiles from its own file) gets the same names, comment and structure there, where its code is the same.
- Add no globals, routines, files or macros; keep the routines in their order.
- Each routine name is unique among routines and globals, at most 32 characters and no C keyword; `rename_dos.py --check` refuses one that is already taken.
- In comments, call a routine you rename by its old `FUN_` name: the renamer changes it there too, and refuses a new name that the source already uses.

When `python rename_dos.py --from names.txt --version src --check` ends with `verifies`, reply `DONE: ` and one line: how many routines you named and how many you left unnamed. If you conclude that nothing can be done, reply `GIVE UP: ` and one sentence on why.

{tools} Work only inside this directory: do not read files elsewhere on this computer or use the network.
