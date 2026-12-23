# Master of Magic, reconstructed

Master of Magic (Simtex, 1994) is a fantasy strategy game for DOS. This project rebuilds its
source code: C, with a little assembly, that the compiler the game was made with, Borland C++
3.1, turns back into exactly the game's own program files, byte for byte.

The aim is a source a reader can follow: how combat works out a hit, how the AI picks a target
for a spell, what each field of a saved game holds. It is arranged as a programmer of 1994 most
likely wrote it, not just in whatever form happens to match.

## How far it has come

The project reconstructs Master of Magic 1.31, the version sold today as Master of Magic Classic.

- **Matching: done.** Every routine of the game's three programs compiles to the game's own
  code: MAGIC.EXE, the program players start (the main menu, loading a game and setting up a new
  one, 796 routines), which hands over to WIZARDS.EXE, the game itself (the map, cities, combat,
  2,080), and ITEMMAKE.EXE, the item editor (695). Linked, the source gives back all three files
  byte for byte.
- **Naming: first pass done.** The data, record fields and types have names in the game's own
  terms (`GLOSSARY.md`), and the routines are named and commented, from the bottom of the call
  graph up, by AI agents whose every change is checked against the game's bytes. Routines that
  nothing calls are named `Unused_`, and empty ones that something calls, `Empty_`.
- **Later:** comments for the rest of the assembly, and a review of the bug notes. Later versions, such as the Community Patch, are not reconstructed: the notes
  name the patch that fixes each bug, and a readable source with those fixes would be a project
  of its own.

[`mom131/ROUTINES.html`](https://ankrh.github.io/mom-matching-decomp/mom131/ROUTINES.html) lists every routine, file by file, with what it
does, the bugs of the original that the source marks (including latent ones that the game never
sets off, and the Community Patch 1.60 patch that fixes each one it fixes), what each Community
Patch 1.60 patch changes in it for other reasons, and what each routine calls and is called by; it can be searched and narrowed to the
bugs.

## What is here

- `mom131/src/`: the source of version 1.31, one file per code segment of the programs, in a
  folder by the programs that build it (`engine/` for code that two or three share, else
  `wizards/`, `magic/` or `itemmake/`) and within it by subsystem, such as `wizards/combat/`, each
  named for what its routines do. `GLOBALS.H` declares the globals and routines, `TYPES.H` the
  game's records (units, cities, wizards, spells and so on). `mom131/ASSEMBLY.md` gives the
  evidence for each piece of assembly.
- `GLOSSARY.md`: the game's terms, from the game's own text and MoMwiki, and the names they
  give in the source.
- `tools/`: the tools that compile, compare and link the source (Python), and those that ran the
  agents.

## What you need

The repository holds none of the game's files. To check the work you need:

- your own copy of Master of Magic 1.31, from any source, whose MAGIC.EXE, WIZARDS.EXE and
  ITEMMAKE.EXE are the same files as Steam's Master of Magic Classic ships: the setup's check
  tells you whether yours are;
- Borland C++ 3.1, which the project does not supply;
- Python 3.9 or later, and DOSBox-X, which the setup fetches on 64-bit Windows.

`SETUP.md` gives the steps. In short:

```
python tools/setup_toolchain.py setup --borland PATH/TO/BORLANDC --game PATH/TO/GAME
python tools/matching/match_dos.py verify mom131
python tools/matching/link_dos.py mom131 --exe MAGIC.EXE
python tools/matching/link_dos.py mom131 --exe WIZARDS.EXE
python tools/matching/link_dos.py mom131 --exe ITEMMAKE.EXE
```

The second command checks every routine against the game; the last three relink each program
from the source and compare it with the game's file byte for byte.

## Legal notice

This is a fan project, not affiliated with or endorsed by the holders of the rights to Master of
Magic, whose name and trademarks belong to them. The repository holds none of the game's files,
art or sound; checking the work needs a copy of the game you own. It exists for study and
preservation.
