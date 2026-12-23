# The bug notes in {subject}

`src/` holds the C and assembly source of Master of Magic 1.31's three executables. Borland C++ 3.1 compiles it to exactly the game's code and data, and every routine matches, named and commented. Where the code does what its author cannot have meant, a comment beside it begins `BUG:` or `LATENT BUG:`. Your task is to review every such note in {subject}: check that it is real and rightly marked, and word it in the one form below. {note}

This directory holds everything you need:

- `AGENTS.md`: the project's rules. Follow its Purpose, Source layout and Names sections; its paragraphs on `BUG:` and `LATENT BUG:` are the rule these notes follow.
- `GLOSSARY.md`: the game's terms, in which the notes speak of what the player sees.
- `src/`: the whole version. Edit nothing in `src/` but {files}, and there only the `BUG:` and `LATENT BUG:` notes.
- `match.py`: `python match.py verify src` compiles the version and checks every routine and every file's data against the game, byte for byte.

For each note, read the code it is about, and what calls it, as far as you need to be sure:

1. **Is it real?** The code must do what its author cannot have meant, and the note must say rightly what it does. If the code does what was meant (a rule of the game, a deliberate shortcut), remove the note, or keep its true part as a plain comment without `BUG:`. If the note gets what goes wrong wrong, correct it.
2. **Is it rightly marked?** `BUG:` if its effect can show in the game; `LATENT BUG:` if nothing the game does can set it off (no caller passes the value, the routine is never called, the case cannot arise). Change the mark where the code shows the other.
3. **The wording.** Every note takes this form:
   - First, what goes wrong in the game, as the player would meet it, in the game's terms and present tense: `BUG: a Charismatic wizard is offered no mercenaries it could afford only at the halved price.` For a latent bug, what would go wrong: `LATENT BUG: a text of more than 21 characters would overrun the buffer.`
   - Then why, in the code's terms, naming the routines, variables and values: `The gold is compared with the cost before Charismatic halves it.` For a latent bug, also why nothing sets it off.
   - Last, unchanged, the `Fixed in CP 1.60 (...)` sentence if the note has one.
   Keep a note as short as says this; one that is already in this form and right stays as it is.

Rules:

- Change no code, and no comments but these notes. Add no new notes, and move none.
- Every byte must stay the same; check with `python match.py verify src` when you are done.
- A routine of yours that is also defined in another of {files} (a copy MAGIC.EXE or ITEMMAKE.EXE compiles from its own file) gets the same notes there.

When `python match.py verify src` matches everything, reply `DONE: ` and one line, in counts: notes reworded, corrected, remarked (BUG to LATENT BUG or back) and removed. If nothing needs changing, reply `DONE: ` and say so.

{tools} Work only inside this directory: do not read files elsewhere on this computer or use the network.
