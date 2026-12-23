# The control flow of {subject}

`src/` holds the C and assembly source of Master of Magic 1.31's three executables. Borland C++ 3.1 compiles it to exactly the game's code and data, and every routine matches, named and commented. Your task is the control flow of {subject}: to make it read as its 1994 programmer most likely wrote it. {note}

This directory holds everything you need:

- `AGENTS.md`: the project's rules. Follow its Purpose, Matching and Source layout sections.
- `src/`: the whole version. Edit nothing in `src/` but {files}, and there only the bodies of the routines you were given and the comments in them.
- `match.py`: `python match.py verify src` compiles the version and checks every routine and every file's data against the game, byte for byte.

Work, in this order, on:

1. **`goto`s.** A `goto` becomes a loop, `break`, `continue`, early `return`, `else` or `switch` where one says the same and compiles to the same bytes.
2. **Forms kept for the bytes.** Where a comment says a form is there because the bytes need it, try the forms a programmer would have written instead: Borland C++ 3.1 often gives the same bytes for a plainer form than the one first found. Keep the comment only where the plain form still differs.
3. **Conditions and loops.** A condition that is hard to read (doubled negations, a test split over nested `if`s, a flag kept only to leave a loop) and a loop whose shape hides what it does (a `while (1)` with its test inside, an index counted by hand).
4. **Long routines.** In a routine of more than about 150 lines, the same at greater care: these are read most.

Keep what does not read better as it is. Change no names and no comments but those of the forms you change.

Rules:

- Every byte must stay the same. Check often with `python match.py verify src`: one change at a time, and undo what breaks the bytes.
- No new assembly, `__emit__` or register pseudo-variables. Inline assembly that is already there stays assembly.
- A routine of yours that is also defined in another of {files} (a copy MAGIC.EXE or ITEMMAKE.EXE compiles from its own file) gets the same changes there, where its code is the same.
- Add no globals, routines, files or macros; keep the routines in their order.

When `python match.py verify src` matches everything, reply `DONE: ` and one line: what you changed, in counts. If nothing needs changing, reply `DONE: ` and say so. If you conclude that nothing can be done, reply `GIVE UP: ` and one sentence on why.

{tools} Work only inside this directory: do not read files elsewhere on this computer or use the network.
