# Review the control flow of {subject}

`src/` holds the C and assembly source of Master of Magic 1.31's three executables. Borland C++ 3.1 compiles it to exactly the game's code and data. Another agent has just reworked the control flow of {subject}, so that it reads as its 1994 programmer most likely wrote it. {note} Its changes are in `changes.diff` (`_base/` is the source before them, `src/` after). Its instructions were `TASK.md`. Your task is to judge those changes and put right what is wrong.

For each change, check: does it read better than `_base/` did, and does it do the same as it did? Undo one that does not: one that adds indirection or nesting, hides what the code does, or gives a form whose only reason is the bytes without a comment saying so. Where a comment about a form kept for the bytes was removed, the plain form must be there now. Where a clearly better form was missed, you may make it. Check too the rules in `TASK.md`: only {files} and the routines given, no new assembly, globals, routines or macros, and no renames.

Edit `src/` directly. Every byte must stay the same: check with `python match.py verify src` after each change.

Then reply `DONE: ` and one line: what you approved as it was and what you changed. If the changes as a whole make the source worse and cannot be put right, undo them all (copy `_base/`'s files over `src/`'s) and reply `GIVE UP: ` and one sentence on why.

{tools} Work only inside this directory: do not read files elsewhere on this computer or use the network.
