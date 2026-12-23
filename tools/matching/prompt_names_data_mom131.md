# Name {subject}

`src/` holds the C and assembly source of Master of Magic 1.31's three executables. Borland C++ 3.1 compiles it to exactly the game's code and data, and every routine matches. Names are still placeholders: routines `FUN_<offset>`, globals `g_<offset>`, record types `s_<offset>`, fields `f_<offset>`. Your task is to give real names to {subject}. {note}

This directory holds everything you need:

- `AGENTS.md`: the project's rules. Follow its Purpose and Names sections.
- `GLOSSARY.md`: the game's terms and the identifier form names take (record types `Capitalized_Words`, globals and fields `lower_case_words`). A name that is a game term uses the glossary's word for it.
- `src/`: the whole version. `TYPES.H` holds the record types, `GLOBALS.H` the globals' declarations. Edit nothing in `src/` but {files}, and there only what you name, as the rules below allow.
- `rename_dos.py`: `python rename_dos.py --from FILE --version DIR` renames every pair in FILE throughout the version in DIR and writes the result only if it still compiles to the same bytes. Check your names with `python rename_dos.py --from names.txt --version src --check`, which renames in memory, verifies, and writes nothing.

Work out what each field and global holds from how the code uses it: the strings the code prints beside it, the values it is compared with or set to, the game rules a routine carries out (`GLOSSARY.md` and what you know of the game's rules), and the names already given to what it is copied from or to. A routine's name is still a placeholder, so read what it does.

Write `names.txt`, one rename per line: `s_922A Battle_Unit` for a record type, `g_922A battle_units` for a global, `s_922A.f_1C melee` for a field (the record type's old name before the dot, whatever its new name). After each pair, a comment from `#` on that line gives the evidence in a few words (`# compared with the figure count in FUN_7B7xx; printed as "Hits"`). A line that is only a comment is allowed.

Rules:

- Name only what the evidence supports. A field whose use you cannot pin down keeps its placeholder: list it as a comment line saying what you know (`# f_5E: set to 0 at combat start, read in FUN_9E5xx; unknown`).
- A name says what the value is, in the game's words: `hit_points`, not `hp_val` or `field_hp`. Use a C programmer's short forms only for generic words (`num`, `max`, `cur`, `idx`).
- Each name is unique within its record, at most 32 characters, and no C keyword. A global's name must not collide with any other routine's or global's.
- A field that is an array or a set of flags is named for the whole; flag bits are a later task.
- In {files}, and only for what you name, you may give a field or global the type the code shows (signed or unsigned, an array, a pointer; a global's in its definition and its `extern` in `GLOBALS.H` alike) and add a short comment after a field's or global's definition where its name does not say its units or the meaning of its values (`/* 0 in play, 1 recalled, 2 fled */`). Keep the old names there: `names.txt` renames them afterwards. A comment names what is already named by its new name. Run `python match.py verify src` after changing a type.

When `python rename_dos.py --from names.txt --version src --check` ends with `verifies`, reply `DONE: ` and one line: how many names you gave and how many fields you left unnamed. If you conclude that nothing can be done, reply `GIVE UP: ` and one sentence on why.

{tools} Work only inside this directory: do not read files elsewhere on this computer or use the network.
