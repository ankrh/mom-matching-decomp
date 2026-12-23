# Tasks

- **EXE-EQUAL** The tools treat every executable of a version alike: none is the main one whose
  offsets name the placeholders, whose segment files go without a prefix, or that the tools
  default to, and project.json's executables have no order of preference. AGENTS.md's placeholder
  rule changes with it. Done before the tools serve another version or game; the 1.31 work
  finishes with the tools as they are (user, 2026-12-22).

The rest in this order: each starts when the one before it is done, unless it says otherwise.

## Readability (AGENTS.md: Names)

- **READABLE-2** A second pass over the routines where the source still
  shows forms no 1994 programmer would write: names and comments checked against what the callers,
  named after them, turned out to do; flag tests against bare hex as named flags in `TYPES.H`;
  calls through function-pointer casts as plain calls with real prototypes; the fields and globals
  still named by offset given names; then one agent per file on control flow alone, `goto`s, the
  longest routines and the forms commented as kept for the bytes first.
- **NAMES-FILES** Name each source file (8.3) for what its routines do, once they are named, and
  the headers `MOM.H` and `TYPES.H` for what they hold, each name first given one home in the tools;
  subsystem folders within the program folders where they help a reader.
- **ASM-GAME** The same for the rest of the assembly, using the names NAMES-DATA and NAMES-CODE
  gave, with record fields by name through TASM `STRUC`s that a tool generates from `TYPES.H`.
- **README-FINAL** Bring `README.md` up to date with the finished project: how far it came,
  what the source and its documents now hold, and how to check it.
