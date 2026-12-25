# Test the bug notes of {subject} in the running game

`src/` holds the C and assembly source of Master of Magic 1.31's three executables. Borland C++ 3.1 compiles it to exactly the game's code and data. Where the code does what its author cannot have meant, a comment beside it begins `BUG:`. These notes were written by reading the code, and some are wrong. Your task is to test each note listed in `notes.txt` in the running game: set up its situation, call the game's own routines, and see whether what the note says happens. {note}

This directory holds everything you need:

- `notes.txt`: the notes to test, numbered, of {files}.
- `AGENTS.md`: the project's rules; its paragraphs on `BUG:` and `LATENT BUG:` are the rule the notes follow. `GLOSSARY.md`: the game's terms.
- `src/`: the whole version. Edit nothing there but the listed notes, and those only as step 4 says.
- `bugtest.py`: builds a test file into the game and runs it. `python bugtest.py run tests/A.C` runs every test in it, each in a game of its own that has just loaded a saved game; `python bugtest.py run tests/A.C 2 3` runs some; `--timeout SECONDS` (default 40) bounds each. Its docstring says how.
- `bugtest/TRIAL.H`: the helpers a test has beside every routine and global of the game: the log, a screenshot of the game's screen (a PNG you can read), keys pushed for a routine that waits, and units, heroes, cities and battles set up. `bugtest/TRIAL.C` shows how they work.
- `match.py`: `python match.py verify src` checks the version against the game, byte for byte.

A test file, `tests/NAME.C` (up to 8 characters), looks like this:

```c
#include "GLOBALS.H"
#include "TRIAL.H"

void far Test_1(void)       /* note 3: a hero with Merging cannot merge; a Great Wyrm can */
{{
    int units[2], target;

    Find_Land(0, 1);
    units[0] = Place_Hero(UNIT_HERO_BARBARIAN, 0, 0, 0, POWER_MERGING, trial_x + 1, trial_y);
    units[1] = Place_Unit(UNIT_GREAT_WYRM, 0, trial_x + 1, trial_y);
    target = Place_Unit(UNIT_HIGH_MEN_SPEARMEN, 1, trial_x, trial_y);
    Start_Battle(0, 1, units, 2, target);
    Log_Value("hero", Get_Teleporting_Or_Merging(0));
    Log_Value("Great Wyrm", Get_Teleporting_Or_Merging(1));
    Log_End();
}}
```

It is Borland C++ 3.1: declarations first, `int` is 16 bits, `char` is signed, memory is tight (make big arrays `static ... far`).

For each note:

1. Read the code it is about and what calls it, until you can say what the note predicts, and what would happen were the note wrong.
2. Test it through the routine the game itself calls, as near to the player's action as can be done without the mouse, with a **control**: the same situation but for the one thing the note blames, which must come out right. Set up only what the game could bring about: a value no play could give proves nothing. Where chance decides, repeat enough to tell. To see inside a routine, copy its source file to `instrumented/`, add logging there (`#include "TRIAL.H"`), and change nothing else.
3. Judge it. A note is refuted only by a test in which its situation truly arose: before you call one wrong, look for another way in, and log what proves that the case was reached. Check every part of the note, its cause and its limits (when, how much, which units) too, not only its headline.
4. If the game does otherwise than the note says, correct the note in `src/`: first what goes wrong as the player meets it, in the game's terms and present tense, then why, in the code's terms, as short as says it. If only a detail is off, correct the detail. If nothing in the game can set it off, make it `LATENT BUG:` and say why; if the code does what was meant, remove the note or keep its true part as a plain comment. Leave a note that is right as it is. Change no code, no other comment.

After each note, write `results.json` anew, whole, with every note judged so far, by its number in `notes.txt`:

```json
{{"3": {{"verdict": "confirmed", "test": "logs/A-1.txt", "why": "hero 0, Great Wyrm 7: the hero cannot merge"}}}}
```

- `confirmed`: the game did what the note says. `why` gives the numbers seen, the control's too.
- `wrong`: it did otherwise, in the headline or in a detail, and you corrected the note. `why` says what was wrong.
- `untestable`: no test you can write decides it. `why` says what stands in the way. Do not call a note confirmed from reading the code alone; that is `untestable`.

`test` names the log that shows it (`logs/`, which bugtest.py writes; one log may serve several notes); an `untestable` note needs none. Give a note up as untestable rather than spend many rounds on it: about five test runs is plenty for most.

When every note in `notes.txt` has its result, run `python match.py verify src` if you changed a note, and reply `DONE: ` and one line of counts: confirmed, wrong, untestable.

Write and change files only with your file tools (such as Write and Edit), never through the shell. The shell runs `python bugtest.py` and `python match.py`, and refuses other commands. Work only inside this directory: do not read files elsewhere on this computer or use the network.
