# Tasks

Each starts when the one before it is done, unless it says otherwise.

## Readability (AGENTS.md: Names)

- **SPELL-NAMES** Spell numbers compared or passed as bare numbers (`spell == 0x63`) as named
  constants, named by `GLOSSARY.md`.
- **CP-CHANGES** Give each routine and global that a live CP 1.60 patch file changes for a reason
  other than a bug its `Changed in CP 1.60` sentence (`AGENTS.md`), from `fixes_dos.py`'s map and
  each patch's diff, and have `overview_dos.py` show them (user, 2026-12-23).
- **BUG-REVIEW** Check that each `BUG:` and `LATENT BUG:` note is real and rightly marked, and give
  their symptoms one consistent wording, in the game's terms (user, 2026-12-23).
- **ASM-GAME** Comment the rest of the assembly as the hardware and DOS assembly is: per routine
  a header (what it does, its inputs, what it returns, the registers it changes), a comment per
  block of instructions, and `ARG`/`LOCAL` names for its stack slots, using the names the C
  gives, with record fields by name through TASM `STRUC`s that a tool generates from `TYPES.H`.
- **README-FINAL** Bring `README.md` up to date with the finished project: how far it came,
  what the source and its documents now hold, and how to check it.
