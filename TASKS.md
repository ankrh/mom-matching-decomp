# Tasks

The rest in this order: each starts when the one before it is done, unless it says otherwise.

## Readability (AGENTS.md: Names)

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
- **ASM-GAME** The same for the rest of the assembly, using the names NAMES-DATA and NAMES-CODE
  gave, with record fields by name through TASM `STRUC`s that a tool generates from `TYPES.H`.
- **README-FINAL** Bring `README.md` up to date with the finished project: how far it came,
  what the source and its documents now hold, and how to check it.
