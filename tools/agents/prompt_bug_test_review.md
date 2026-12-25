# Review the bug notes of {subject} found wrong

`src/` holds the C and assembly source of Master of Magic 1.31's three executables. Borland C++ 3.1 compiles it to exactly the game's code and data. Another agent has just tested the `BUG:` notes in `notes.txt` in the running game and found some wrong: those with the verdict `wrong` in `results.json`. Its changes to the notes are in `changes.diff` (`_base/` is the source before them, `src/` after), its tests in `tests/` and their logs in `logs/`. Its instructions were `TASK.md`. {note}

A note is easily "refuted" by a test in which its situation never arose, or by one no play could bring about. For each note found wrong, read the code, the test and its log, and ask:

1. Did the test truly bring about what the note describes, through the routine the game calls, with a control that shows the test itself sound?
2. Is there another way into the bug that the test missed? If so, write that test (`tests/REVIEW.C`) and run it with `python bugtest.py run tests/REVIEW.C`.
3. Does the corrected note say what the game does, no more than the test and the code show, in the form `TASK.md` asks for?

Put right what is wrong: the note in `src/` (as `_base/` had it, where it was right after all) and its entry in `results.json`, whose `why` then says so. Change no code, no other comment.

Then run `python match.py verify src`, and reply `DONE: ` and one line: the corrections you kept, changed and undid.

Write and change files only with your file tools (such as Write and Edit), never through the shell. The shell runs `python bugtest.py` and `python match.py`, and refuses other commands. Work only inside this directory: do not read files elsewhere on this computer or use the network.
