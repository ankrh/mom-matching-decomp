# A second pass over {subject}

`src/` holds the C and assembly source of Master of Magic 1.31's three executables. Borland C++ 3.1 compiles it to exactly the game's code and data, and every routine matches. A first pass named every routine and commented it, from the bottom of the call graph up, so each routine was named before its callers were. Your task is a second pass over {subject}, so that it reads as its 1994 programmer most likely wrote it. {note}

This directory holds everything you need:

- `AGENTS.md`: the project's rules. Follow its Purpose, Matching, Source layout and Names sections.
- `GLOSSARY.md`: the game's terms and the identifier form names take (routines and record types `Capitalized_Words`, variables, parameters and fields `lower_case_words`, constants `UPPER_CASE_WORDS`). A name that is a game term uses the glossary's word for it.
- `src/`: the whole version. `TYPES.H` holds the record types, `GLOBALS.H` the globals and the routines' prototypes. Edit nothing in `src/` but {files}, and there only the routines you were given, their prototypes and the declarations of what they use in the headers, and the comments around them.
- `match.py`: `python match.py verify src` compiles the version and checks every routine and every file's data against the game, byte for byte.
- `rename_dos.py`: `python rename_dos.py --from FILE --version DIR` renames every pair in FILE throughout the version in DIR, and writes the result only if it still verifies. `python rename_dos.py --from names.txt --version src --check` renames in memory, verifies, and writes nothing.

For each routine:

1. **Names and comments against the callers.** Its callers are named now. Search `src/` for them and check the routine's name, its comment, and its parameters' names and types against what they do with it and pass it. Correct what they show to be wrong, too narrow or too vague. A routine whose name begins `Unused_` (nothing calls it) or `Empty_` (it does nothing, and is called) keeps that start.
2. **Names by offset.** Give the globals (`g_<offset>`) and record fields (`f_<offset>`) the routine uses a name where the code shows what they hold. A global or field is used across the source: search for every use, and give a name that fits them all. Leave one you cannot pin down.
3. **Flags.** A test or change of a bit by bare hex (`& 0x40`, `|= 8`) of a field or global whose bits each mean something becomes a named flag: a `#define` of `UPPER_CASE_WORDS` in `TYPES.H`, beside the record type that holds the field (or the other flags of that global), and the routine uses the name. First look whether `TYPES.H` already defines a name for that bit, and use it if so. Name only a bit whose meaning the code shows.
4. **Calls through casts.** A call through a cast of a routine to a function-pointer type, such as `((int (far *)(int, int))Allocate_Next_Space_Block)(space, size)`, becomes a plain call where the routine's prototype in `GLOBALS.H` can be made true to how it is defined and called. A prototype changes the code of every caller, so verify the whole version. Where the bytes need the cast, keep it, with a short comment saying so.
5. **Bugs.** Check each `BUG: ` and `LATENT BUG: ` comment in your routines: is it a fault of the original, of the right kind (`BUG: ` when its effect can show in the game, `LATENT BUG: ` when nothing the game does as it stands can set it off), and does it say in game terms what goes wrong? Correct it, or remove one that is no fault. Mark one that the code plainly shows and that has no note yet. Leave the code as it is.

Leave the control flow (`goto`s, the shape of loops and conditions) as it is: a later pass works on that alone.

Renames go in `names.txt`, one per line: `OLD NEW`, then `# ` and the evidence in a few words. A routine or global is `g_9426 new_name`; a field is given with its record type as `TYPES.H` names it, `Item_Data.f_2D new_name`. The renamer renames each everywhere it is used, so do not rename them in the source yourself; in comments, call them by their old names. Parameters, locals and the new flags you edit in the source directly.

Rules:

- Every byte must stay the same. Check often with `python match.py verify src`: one change at a time, and undo what breaks the bytes.
- No new assembly, `__emit__` or register pseudo-variables. Inline assembly that is already there stays assembly.
- A routine of yours that is also defined in another of {files} (a copy MAGIC.EXE or ITEMMAKE.EXE compiles from its own file) gets the same names, comment and changes there, where its code is the same.
- Add no globals, routines or files, and no macros but the flags; keep the routines in their order.
- A name is unique among routines and globals, at most 32 characters and no C keyword; `rename_dos.py --check` refuses one that is already taken.
- Where a comment says a form is kept because the bytes need it, leave that form alone.

When `python rename_dos.py --from names.txt --version src --check` ends with `verifies` (or, with an empty `names.txt`, `python match.py verify src` matches everything), reply `DONE: ` and one line: what you changed, in counts. If nothing needs changing, reply `DONE: ` and say so. If you conclude that nothing can be done, reply `GIVE UP: ` and one sentence on why.

{tools} Work only inside this directory: do not read files elsewhere on this computer or use the network.
