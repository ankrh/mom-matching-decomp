# Bugs CP 1.60 fixes in {subject}

`src/` holds the C and assembly source of Master of Magic 1.31's three executables. Borland C++ 3.1 compiles it to exactly the game's code and data, and every routine matches, named and commented. Where the code does what its author cannot have meant, a comment beside it begins `BUG:` or `LATENT BUG:`. The Community Patch (CP 1.60) patches 1.31's executables byte by byte, and some of its patches fix bugs that the source has no note for yet. Your task is to check the candidates below for {subject} and write a note for each that is a real bug. {note}

This directory holds everything you need:

- `AGENTS.md`: the project's rules. Follow its Purpose, Source layout and Names sections; its paragraphs on `BUG:` and `LATENT BUG:` and on the versions that fix them are the rule these notes follow.
- `GLOSSARY.md`: the game's terms, in which the notes speak of what the player sees.
- `src/`: the whole version. Edit nothing in `src/` but {files}, and there only comments.
- `match.py`: `python match.py verify src` compiles the version and checks every routine and every file's data against the game, byte for byte.

For each candidate, read the 1.31 code it is about, what calls it and what it calls, as far as you need to be sure, and compare it with CP's change above:

1. **Is it a bug?** The 1.31 code must do what its author cannot have meant: not a rule of the game, a balance choice or a deliberate shortcut that CP merely changes. A candidate is the drafting agent's judgement, and some are wrong; skip those.
2. **Is it already noted?** If a `BUG:` or `LATENT BUG:` note there already says it, add nothing (but see 4).
3. **The note.** Put it beside the faulty code, in the routine whose code is wrong: a comment just above the statement, as the other notes in the file are. If the faulty code is in a file not yours, skip the candidate and say where it is. The note takes this form:
   - First, what goes wrong in the game, as the player would meet it, in the game's terms and present tense; for a `LATENT BUG:`, what would go wrong (`would`), if nothing the game does can set it off.
   - Then why, in the code's terms, naming the routines, variables and values; for a latent bug, also why nothing sets it off.
   - Last, `Fixed in CP 1.60 (PATCH).` with the patch's name, only if CP's change fixes the bug as a whole. If it fixes it only in part, leave that sentence out.
   Keep a note as short as says this.
4. **A note that exists** for a bug a candidate's patch fixes as a whole, and lacks the `Fixed in` sentence: add it at its end.

Rules:

- Change no code, and no comments but the notes you add or end. Move nothing.
- Every byte must stay the same; check with `python match.py verify src` when you are done.
- A routine of yours that is also defined in another of {files} (a copy that another executable compiles from its own file) gets the same notes there.

When `python match.py verify src` matches everything, reply `DONE: ` and one line: for each candidate, its patch and `noted`, `noted, partly fixed`, `already noted`, `elsewhere: FILE`, or `not a bug` with a few words on why. If none is a bug, reply `DONE: ` and say so.

{tools} Work only inside this directory: do not read files elsewhere on this computer or use the network.
