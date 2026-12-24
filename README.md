# Master of Magic, reconstructed

Master of Magic (Simtex, 1994) is a fantasy strategy game for DOS. This project rebuilds its
source code: C, with a little assembly, that the compiler the game was made with, Borland C++
3.1, turns back into exactly the game's own program files, byte for byte.

The aim is a source a reader can follow and build on. It is arranged as a programmer of 1994 most
likely wrote it, not just in whatever form happens to match. It is not Simtex's own source,
which is lost: the names, comments and structure are the project's.

The version reconstructed is Master of Magic 1.31, sold today as Master of Magic Classic. Every
routine of its three programs is in the source, named and commented, and compiles to the game's
own code:

- MAGIC.EXE, the program players start: the main menu, loading a game and setting up a new one
  (790 routines);
- WIZARDS.EXE, the game itself: the map, cities, combat, spells, diplomacy and the AI (2,074);
- ITEMMAKE.EXE, the item editor (689).

All but one file is reconstructed. The three programs' sound library, the Audio Interface Library
(AIL) 2.14 by John Miles, is his own source, unchanged: `src/engine/sound/AIL.ASM`, with
`src/AIL.INC` and `src/AIL.MAC`. It assembles to the game's bytes.

Where the original does what its programmers cannot have meant, the source says so in a `BUG:`
comment, or `LATENT BUG:` where nothing in the game can set it off, and names the Community
Patch 1.60 patch that fixes it, where applicable.

Some code takes a longer way than it needs: `x = x + 1` for `x++`, two tests for one with `||`, an
`else` after a `return`, an empty branch, a `goto` for a loop, a parameter copied into a variable.
The shorter way compiles to other code than the game's, so this is how its programmers wrote it, and
it is left without a comment.

AI agents did the work, under one person's direction. The compiler proves the code: every
routine compiles to the game's bytes. It proves nothing about the names, comments and bug notes,
which the agents wrote and checked against the code. Some will be wrong. Please report what you
find as an issue.

## The routines page

[The routines page](https://ankrh.github.io/mom-matching-decomp/) (`index.html`) lists every
routine, file by file, with what it does, the bugs it holds, what Community Patch 1.60 changes in
it, and what it calls and is called by. It can be searched and narrowed to the bugs.

## What is here

- `src/`: the source, one file per code segment of the programs, in a folder by the programs
  that build it (`engine/` for code that two or three share, else `wizards/`, `magic/` or
  `itemmake/`) and within it by subsystem, such as `wizards/combat/`. `GLOBALS.H` declares the
  globals and routines, `TYPES.H` the game's records (units, cities, wizards, spells and so on).
  The globals that the programs share are defined in eight headers by subject (`GAMEDEF.H`,
  `MAPDEF.H`, `SPELLDEF.H` and so on), which each program's main file includes.
  The `MAKEFILE` and the link files (`WIZARDS.LNK` and the others) build the programs.
- `ASSEMBLY.md`: why the parts written in assembly are in assembly.
- `tools/`: Python tools that check every routine against the game and relink the programs.
  `tools/agents/` holds the AI agents' instructions and tooling that did the work; a reader
  needs nothing in it.

## Building the game

You need Borland C++ 3.1, which the project does not supply, and DOS or DOSBox to run it in. In
`src/MAKEFILE`, set `BC` to where Borland C++ is installed (`C:\BORLANDC` by default), put its
`BIN` folder on the path, and run `MAKE` in `src/`. In DOSBox, with Borland C++ in
`C:\BORLANDC` and the repository mounted as D:

```
set PATH=C:\BORLANDC\BIN
d:
cd src
make
```

This writes WIZARDS.EXE, MAGIC.EXE and ITEMMAKE.EXE into a folder `build/` beside `src/`, the
same files as the game's, byte for byte (`fc /b` compares them). The compiler prints thousands of warnings on the way,
most of them calls to routines that `GLOBALS.H` declares without their parameters: they are
expected. The linker writes the date into the overlaid programs, so the MAKEFILE first sets
DOS's date to the game's, 3 March 1995. If you're using a real DOS machine rather than DOSBox,
set the date back afterwards.

## Checking it routine by routine

The tools compile the source in DOSBox-X and compare each routine with the game's programs,
reporting any difference by routine. You need:

- your own copy of Master of Magic 1.31, from any source, whose MAGIC.EXE, WIZARDS.EXE and
  ITEMMAKE.EXE are the same files as Steam's Master of Magic Classic ships;
- Borland C++ 3.1: the folder holding its `BIN`, `INCLUDE` and `LIB`, usually `BORLANDC`;
- Python 3.9 or later, with `pip install capstone`;
- DOSBox-X 2026.12.01, which the setup fetches on 64-bit Windows; elsewhere, install it and pass
  its executable with `--dosbox`.

From the repository's root:

```
python tools/setup_toolchain.py setup --borland PATH/TO/BORLANDC --game PATH/TO/GAME
python tools/match.py verify
python tools/link.py
```

The setup writes the paths to `tools/toolchain.json` and checks that the compiler and the game's
files are the expected ones and that a probe compiles to the expected bytes; `python
tools/setup_toolchain.py check` runs the check again, and the environment variables
`MOM_BORLAND`, `MOM_DOSBOX` and `MOM_GAME` take the place of the file's paths. `verify` checks
every routine against the game, and `link.py` relinks the three programs from the source and
compares each with the game's file byte for byte (`--exe MAGIC.EXE` for one of them).

## Legal notice

This is a fan project, not affiliated with or endorsed by the holders of the rights to Master of
Magic, whose name and trademarks belong to them. The repository holds none of the game's files,
art or sound; checking the work needs a copy of the game you own. It exists for study and
preservation.

The Audio Interface Library is copyright 1991, 1992 Miles Design, Inc. John Miles released its
source in 2000 as open-source freeware, for anyone to use for any purpose. The copy here comes
from [Tronix286/AIL2](https://github.com/Tronix286/AIL2), which holds his notice, by way of
[mom131-source-map](https://github.com/binaryalgorithm/mom131-source-map), whose authors found
that the game was built with it. Some of the bugs noted in the source were found through that
project's list of bugs.
