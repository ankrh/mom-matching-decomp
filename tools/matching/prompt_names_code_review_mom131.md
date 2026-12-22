# Review the naming of {subject}

`src/` holds the C and assembly source of Master of Magic 1.31's three executables. Borland C++ 3.1 compiles it to exactly the game's code and data. Another agent has just named and tidied {subject} to make it readable. {note} Its changes are in `changes.diff` (`_base/` is the source before them, `src/` after) and its routine names in `names.txt`, which `rename_dos.py` applies afterwards. Its instructions were `TASK.md`. Your task is to judge those changes and put right what is wrong.

For each routine, check:

- **The name** in `names.txt`: does the evidence in the code support it, does it say what the routine does in the game's words (`GLOSSARY.md`), and is it no wider or narrower than what the routine does? Change a name that is wrong or misleading. Remove one the evidence does not support, leaving a comment line instead.
- **The comment** above it: is it true, in game terms, and short?
- **The names and types of parameters and locals:** true to how the code uses them?
- **The structure:** does each change read better than `_base/` did? Undo one that does not: one that adds indirection, hides what the code does, or gives a form whose only reason is the bytes without a comment saying so. Where a clearly better form was missed, you may make it.
- **Bugs:** is each `BUG: ` and `LATENT BUG: ` comment a fault of the original, of the right kind, and true about what goes wrong? Mark one that the code plainly shows and was missed.
- **The rules** in `TASK.md`: only {files} and the routines given, no new assembly, no new globals, routines or macros.

Edit `src/` and `names.txt` directly. Every byte must stay the same: check with `python match.py verify src` after each change, and finally with `python rename_dos.py --from names.txt --version src --check`, which must end with `verifies`.

Then reply `DONE: ` and one line: how many routines you approved as they were and what you changed. If the changes as a whole make the source worse and cannot be put right, undo them all (copy `_base/`'s files over `src/`'s and empty `names.txt`) and reply `GIVE UP: ` and one sentence on why.

{tools} Work only inside this directory: do not read files elsewhere on this computer or use the network.
