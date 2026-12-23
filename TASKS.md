# Tasks

Each starts when the one before it is done, unless it says otherwise.

## Readability (AGENTS.md: Names)

- **READABLE-2** A second pass over the routines where the source still
  shows forms no 1994 programmer would write: names and comments checked against what the callers,
  named after them, turned out to do; flag tests against bare hex as named flags in `TYPES.H`;
  calls through function-pointer casts as plain calls with real prototypes; then one agent per file
  on control flow alone, `goto`s, the longest routines and the forms commented as kept for the
  bytes first.
- **NAMES-FILES** Name each source file (8.3) for what its routines do, once they are named, and
  the headers `MOM.H` and `TYPES.H` for what they hold, each name first given one home in the tools;
  subsystem folders within the program folders where they help a reader.
- **NAMES-OFFSETS** Name the globals and record fields still named by offset (`g_`, `f_`), by
  global rather than by file: each agent reads every use of its batch across the version.
- **SPELL-NAMES** Spell numbers compared or passed as bare numbers (`spell == 0x63`) as named
  constants, named by `GLOSSARY.md`.
- **ROUTINES-PROSE** Each routine's comment gains a sentence or two on its role in the game (when
  it runs, what uses it and what for), and `ROUTINES.md` shows that prose, grouped by the source's
  folders, without its lists of callers and callees (user, 2026-12-23).
- **BUG-FIXES** Find where CP 1.60 (Steam's Community Patch) and Caster of Magic (Steam's DOS
  DLC) fix 1.31's bugs, and mark each fix at its bug in the 1.31 source and in `BUGS.md`. A tool
  maps each changed byte of their executables to its 1.31 routine: the CP's patch files
  (`Patches/Patches.zip`, each with its title, kind and 1.31 offsets) first, a binary compare for
  the rest, aligned where Caster of Magic moves code (user, 2026-12-23).
- **BUG-REVIEW** Check that each `BUG:` and `LATENT BUG:` note is real and rightly marked, and give
  their symptoms one consistent wording, in the game's terms (user, 2026-12-23).
- **ASM-GAME** Comment the rest of the assembly as the hardware and DOS assembly is: per routine
  a header (what it does, its inputs, what it returns, the registers it changes), a comment per
  block of instructions, and `ARG`/`LOCAL` names for its stack slots, using the names the C
  gives, with record fields by name through TASM `STRUC`s that a tool generates from `TYPES.H`.
- **README-FINAL** Bring `README.md` up to date with the finished project: how far it came,
  what the source and its documents now hold, and how to check it.
