# Spell numbers in {subject}

`src/` holds the C and assembly source of Master of Magic 1.31's three executables. Borland C++ 3.1 compiles it to exactly the game's code and data, and every routine matches, named and commented. Your task is the spell numbers in {subject}: where the code compares, assigns, passes, indexes or switches on a spell number as a bare number (`spell == 0x63`, `Cast_Spell(0x2A)`, `spell_status[0xCC]`, `case 0x52:`), write the spell's constant instead. {note}

This directory holds everything you need:

- `AGENTS.md`: the project's rules. Follow its Purpose and Names sections.
- `GLOSSARY.md`: the game's terms; its Spells section gives each spell's identifier.
- `src/`: the whole version. `TYPES.H` defines a constant for each spell number, `SPELL_NONE` (0) through `SPELL_SPELL_OF_RETURN` (214), each the spell's index in `spell_data`. Edit nothing in `src/` but {files}.
- `match.py`: `python match.py verify src` compiles the version and checks every routine and every file's data against the game, byte for byte.

A number is a spell number only where the code shows it: the value of something that holds a spell (a spell index into `spell_data`, an item's or unit's spell, the spell being cast or researched, a spell list's entries), or an index into a table by spell (`spell_status`, `ai_spell_weights` and the like, where the table has one entry per spell). Many numbers beside the word "spell" are something else: a city's spell slot, a count of spells, a spell book page, a target mode, a realm, a colour. Leave those as they are. Where a number is a spell number but you cannot tell which spell the code means it as (an offset into a range, a loop bound), you may write it as an expression of constants (`SPELL_EARTH_TO_MUD + i`) or leave it; do what reads best.

Rules:

- Every byte must stay the same; a constant has the number's value, so it will, but check with `python match.py verify src` when you are done.
- Change nothing but these numbers, and a comment beside one only where the comment now only repeats the spell's name.
- Add no constants: every spell has one in `TYPES.H`. A routine of yours that is also defined in another of {files} (a copy MAGIC.EXE or ITEMMAKE.EXE compiles from its own file) gets the same changes there.

When `python match.py verify src` matches everything, reply `DONE: ` and one line: how many numbers you replaced. If there are none, reply `DONE: ` and say so.

{tools} Work only inside this directory: do not read files elsewhere on this computer or use the network.
