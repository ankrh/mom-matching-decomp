# Review the second pass over {subject}

`src/` holds the C and assembly source of Master of Magic 1.31's three executables. Borland C++ 3.1 compiles it to exactly the game's code and data. Another agent has just made a second pass over {subject}, so that it reads as its 1994 programmer most likely wrote it. {note} Its changes are in `changes.diff` (`_base/` is the source before them, `src/` after) and its renames in `names.txt`, which `rename_dos.py` applies afterwards. Its instructions were `TASK.md`. Your task is to judge those changes and put right what is wrong.

Check:

- **Each rename** in `names.txt`: does the evidence support it, for every use of the name in `src/`, does it say what the routine does or the variable holds in the game's words (`GLOSSARY.md`), and is it no wider or narrower than that? Change a name that is wrong or misleading. Remove one the evidence does not support.
- **Each comment** changed or added: is it true, in game terms, and short?
- **Each flag** added to `TYPES.H`: does the code show that meaning for that bit, is its name in the form `GLOSSARY.md` gives, and does `TYPES.H` not already name that bit?
- **Each cast removed:** does the prototype in `GLOBALS.H` now say what the routine takes and returns?
- **Bugs:** is each `BUG: ` and `LATENT BUG: ` comment a fault of the original, of the right kind, and true about what goes wrong?
- **Each other change:** does it read better than `_base/` did? Undo one that does not.
- **The rules** in `TASK.md`: only {files} and the routines given, no new assembly, no new globals, routines, or macros but flags, and no change to the control flow.

Edit `src/` and `names.txt` directly. Every byte must stay the same: check with `python match.py verify src` after each change, and finally with `python rename_dos.py --from names.txt --version src --check`, which must end with `verifies` (with an empty `names.txt`, `python match.py verify src` must match everything).

Then reply `DONE: ` and one line: what you approved as it was and what you changed. If the changes as a whole make the source worse and cannot be put right, undo them all (copy `_base/`'s files over `src/`'s and empty `names.txt`) and reply `GIVE UP: ` and one sentence on why.

{tools} Work only inside this directory: do not read files elsewhere on this computer or use the network.
