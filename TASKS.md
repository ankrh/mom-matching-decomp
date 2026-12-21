# Tasks

- **README** A README at the root for fans: what the project is and how far it has come, that it
  holds no game files and needs the reader's own copy of the game (Steam's Master of Magic
  Classic) and Borland C++ 3.1, how to check the work (SETUP.md), and the project's licence and
  legal notice, which the user decides. May start any time.

The rest in this order: each starts when the one before it is done, unless it says otherwise.

## Readability (AGENTS.md: Names)

- **GLOSSARY** Collect the game's terms (wizards, cities, units and their figures, heroes, spells
  and realms, items, combat) from the game's strings and MoMwiki into one glossary, each with the
  identifier form names use. Propose its home and tier for AGENTS.md first. May start any time.
- **RENAMER** A tool that renames a routine, global, type or field in `symbols.json` and every
  source file at once and verifies the result, and an instrument counting the placeholder names
  left in each file. May start any time.
- **UNCONTORT** Undo the forms written only to make the bytes match (AGENTS.md: Purpose): a global
  reached through a base inside another one, a string named where a literal says it, a wrong or
  punned type, two names for one global, a bare expression statement and the like. An instrument
  lists the candidates in each file; each fix is verified, and a form the compiler needs for the
  bytes keeps a comment saying so. Before NAMES-DATA, since such forms shape declarations and types.
- **NAMES-DATA** Name the data before the code: `TYPES.H`'s record types and fields and the globals,
  from evidence outside the code first (the save-file layout as MoMwiki and the save editors give
  it, the LBX file and strings a table is loaded from or printed with), and give fields the types
  the code shows. Combat records first.
- **NAMES-CODE** Name and restructure the routines from the leaves up the call graph, so that a
  routine is named when its callees are: the engine shared by the three executables first, then
  the game's subsystems, combat first. A name rests on evidence (a string the routine prints, a
  file it loads, the data it touches, what its callers use it for); each routine gets a one-line
  comment saying what it does in game terms, its parameters and locals their names and types, and
  its structure improved where that reads better (no `goto` where a loop, `break`, early return or
  `switch` says it better; clearer conditions and expressions), a second agent judging whether it
  does. A form the compiler needs for the bytes keeps a comment saying so. Batches as in matching,
  one agent per source file, each change verified against the routine's present bytes.
- **NAMES-FILES** Name each source file (8.3) for what its routines do, once they are named, and
  the headers `MOM.H` and `TYPES.H` for what they hold, each name first given one home in the tools.
- **ASM-HW** Comment the assembly that works the hardware and DOS (video, sound, files,
  interrupt handlers), in the .ASM files and inline: per routine a header (what it does, where
  its inputs come from, what it returns, the registers it changes), a comment per block of
  instructions, named constants for ports and DOS and BIOS functions, and `ARG`/`LOCAL` names
  for its stack slots, every change byte-neutral and verified. May start any time.
- **ASM-GAME** The same for the rest of the assembly, using the names NAMES-DATA and NAMES-CODE
  gave, with record fields by name through TASM `STRUC`s that a tool generates from `TYPES.H`.
