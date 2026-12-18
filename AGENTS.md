# Project: mom-matching-decomp

## Document tiers

| Document | Tier |
|---|---|
| `AGENTS.md` | CONTRACT |
| `TASKS.md` | TASKS |
| `PROPOSALS.md` | channel: agents append, only the user merges, edits or deletes |

## Purpose

A byte-matching C reconstruction of Master of Magic: C source that Borland C++ 3.1 compiles to
exactly the code of the game's executables. MoM 1.31 comes first, the whole game in the end,
the combat routines (battle-unit stats and attack resolution) first.

Each version is a separate source tree, in its own directory: `mom131/` for MoM 1.31. A later
version, such as CP 1.60, may hold only the files it changes (user, 2026-12-18).

Game files are not part of the repository.

## Matching

A version's `matches.json` lists its matched routines and the compiler options each file was
compiled with; `python tools/matching/match_dos.py verify mom131 WIZARDS.EXE` re-checks every
routine it lists. A routine counts as reconstructed only when it matches. Matching agents are
Claude Opus 5.5 on high effort (user, 2026-12-18).

A matched source uses assembly, inline or as a module, only where the user has permitted it for
that routine (user, 2026-12-18). Permitted: `FUN_0FFA8` (user, 2026-12-18).

## Names

Until every routine matches, routines are named `FUN_<file offset>`, globals `g_<DS offset>`
and record fields `f_<offset>`; local variables may be named for what the code does. Each
routine and global has its name in one place, the version's `symbols.json`. The names are the
project's own (user, 2026-12-18).

Once every routine matches, passes over the whole source give names, improve readability, add
comments and remove `goto`s, each change still matching. Names then follow a glossary of game
terms, taken from MoMwiki and the game's own strings; in those passes agents may look terms up
on MoMwiki in a browser (user, 2026-12-18).
