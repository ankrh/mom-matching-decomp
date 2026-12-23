# Undo forms written only to make the bytes match: {subject}

`src/` holds the C and assembly source of Master of Magic 1.31's three executables. Borland C++ 3.1 (BCC, 16-bit DOS, medium memory model) compiles it to exactly the game's code and data. It was reconstructed routine by routine, and some of it is written in forms chosen only because they gave the right bytes, not as the game's 1994 programmer most likely wrote it. Your task is the forms that concern **{subject}**: rewrite each as that programmer most likely wrote it, so that the source still compiles to the same bytes.

This directory holds everything you need:

- `AGENTS.md`: the project's rules. Follow its Purpose, Matching, Source layout and Names sections. Names stay placeholders (`g_<DS offset>`, `s_<lowest DS offset>`, `f_<field offset>`) for now.
- `candidates.txt`: the candidate forms of this subject, each with its kind, file and line, and what each kind usually means. A candidate is a pattern, not a verdict.
- `src/`: the whole version. You may edit any `.C` or `.ASM` file, `TYPES.H` (the record layouts) and `GLOBALS.H` (globals and prototypes), and `symbols.json` where a global's address changes (for example when a table really starts earlier than the global named now). Do not add or remove files, and do not edit the `MAKEFILE` or the link files.
- `match.py`: `python match.py verify src` builds the whole version and checks every routine of every executable, its code and each file's data. It lists any problem and ends with `N of N match` for each executable.

What the forms usually hide:

- A global declared too small or with the wrong type, then reached through casts, byte offsets or negative subscripts: declare it as what it is (an array of records, a far pointer, a table that starts earlier) and write its uses plainly.
- A record passed or read as another record type: give the routine or the field the type its uses show, or a generic pointer where it really takes several.
- A string literal written as a bare statement, `"text";`, so that it sits in the string pool at the right place: find the code that used it (another routine of the file may name the same string through a global or an offset) and write the literal there.
- A local named only to keep a stack slot: find the use the original likely had.

Rules:

- Every candidate ends in one of three states: rewritten; kept, with a one-line comment beside it saying why BCC needs that form; or judged natural as it is (a 1994 programmer would write it so), changed in no way.
- Change what the subject needs and nothing else: no reformatting, no renaming, no restructuring of code beyond these forms.
- Each field and global keeps one type throughout (AGENTS.md). Uninitialized globals keep the declaration order the data needs (AGENTS.md: Source layout).
- No assembly that is not there already, and no code written as bytes (`__emit__`, `asm db`).

{tools} Work only inside this directory: do not read files elsewhere on this computer or use the network.

Run `python match.py verify src` after each change. When it passes and every candidate is in one of the three states, reply `DONE: ` and one line per candidate: its file and line, then rewritten, kept (why) or natural (why). If you conclude that nothing can be done, reply `GIVE UP: ` and one sentence on why.
