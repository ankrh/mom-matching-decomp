# Tasks

- **README** A README at the root for fans: what the project is and how far it has come, that it
  holds no game files and needs the reader's own copy of the game (Steam's Master of Magic
  Classic) and Borland C++ 3.1, how to check the work (SETUP.md), and the project's licence and
  legal notice, which the user decides. May start any time.

The rest in this order: each starts when the one before it is done, unless it says otherwise.

## Matching

- **MATCH-W** Match every routine of MoM 1.31's WIZARDS.EXE, in `tools/matching/batch_dos.py`
  batches. Under way.
- **DATA** Make WIZARDS.EXE's data segment come from the source: every byte of its initialized
  data (strings and tables), most of which no source file places yet, defined in the object that
  owns it, in link order, and the uninitialized data laid out to match; Borland's library data is
  linked. May start before MATCH-W is done.
- **RELINK-W** Relink WIZARDS.EXE from the version's source with Borland C++ 3.1's TLINK, overlays
  included, and check that it equals the original byte for byte.
- **MULTI** Make the tools serve the three executables as AGENTS.md lays them out: `matches.json`
  and `symbols.json` per executable, `verify` checking all three, and the inventory, layout and
  batch driver taking an executable. May start before RELINK-W; MATCH-I waits for both.
- **MATCH-I** Match ITEMMAKE.EXE, whose game code `tools/shared_dos.py` finds 93% of in
  WIZARDS.EXE: first the segments it builds from WIZARDS.EXE's files, then its own code (about
  9 KB). Code MAGIC.EXE also holds takes its MAGIC.EXE name (AGENTS.md: Names).
- **RELINK-I** Relink ITEMMAKE.EXE (it has no overlays) and check it byte for byte.
- **MATCH-M** Match MAGIC.EXE: 63% of its game code is in WIZARDS.EXE, about 83 KB is its own.
- **RELINK-M** Relink MAGIC.EXE, overlays included, and check it byte for byte.

## Readability (AGENTS.md: Names)

- **GLOSSARY** Collect the game's terms (wizards, cities, units and their figures, heroes, spells
  and realms, items, combat) from the game's strings and MoMwiki into one glossary, each with the
  identifier form names use. Propose its home and tier for AGENTS.md first. May start any time.
- **RENAMER** A tool that renames a routine, global, type or field in `symbols.json` and every
  source file at once and verifies the result, and an instrument counting the placeholder names
  left in each file. May start any time.
- **NAMES-DATA** Name the data before the code: `MOM.H`'s record types and fields and the globals,
  from evidence outside the code first (the save-file layout as MoMwiki and the save editors give
  it, the LBX file and strings a table is loaded from or printed with), and give fields the types
  the code shows. Combat records first.
- **NAMES-CODE** Name the routines from the leaves up the call graph, so that a routine is named
  when its callees are: the engine shared by the three executables first, then the game's
  subsystems, combat first. A name rests on evidence (a string the routine prints, a file it
  loads, the data it touches, what its callers use it for); each routine gets a one-line comment
  saying what it does in game terms, its parameters and locals their names and types. Batches as
  in matching, one agent per source file, each change verified.
- **NAMES-FILES** Name each source file (8.3) for what its routines do, once they are named.
- **ASM-HW** Comment the assembly that works the hardware and DOS (video, sound, files,
  interrupt handlers), in the .ASM files and inline: per routine a header (what it does, where
  its inputs come from, what it returns, the registers it changes), a comment per block of
  instructions, named constants for ports and DOS and BIOS functions, and `ARG`/`LOCAL` names
  for its stack slots, every change byte-neutral and verified. May start any time.
- **ASM-GAME** The same for the rest of the assembly, using the names NAMES-DATA and NAMES-CODE
  gave, with record fields by name through TASM `STRUC`s that a tool generates from `MOM.H`.
- **ELEGANCE** Improve each routine's structure where that makes it more readable (no `goto`
  where a loop, `break`, early return or `switch` says it better; clearer conditions and
  expressions), in a harness like matching's whose target is the routine's present bytes, with a
  second agent judging whether the result reads better. A form the compiler needs for the bytes
  keeps a comment saying so. Combat first, then by size.
