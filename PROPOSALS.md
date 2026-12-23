Document: AGENTS.md
Section: Source layout
Change: deletion
Text:
Global declarations and routine prototypes live in `MOM.H`, record layouts in `TYPES.H`, which
`MOM.H` includes first: one of each per version, and every file includes `MOM.H`; each field
keeps one type throughout (user, 2026-12-18). Where a file's uninitialized data shows its globals
first declared in an order that one order of `MOM.H` cannot give together with the other files'
(Borland lays a file's uninitialized data out in the reverse of the order its globals first
appear), that file includes `TYPES.H`, defines its uninitialized globals in the order the data
shows, and then includes `MOM.H` (user, 2026-12-21).

Document: AGENTS.md
Section: Source layout
Change: addition
Text:
Global declarations and routine prototypes live in `GLOBALS.H`, record layouts in `TYPES.H`, which
`GLOBALS.H` includes first: one of each per version, and every file includes `GLOBALS.H`; each field
keeps one type throughout (user, 2026-12-18). Where a file's uninitialized data shows its globals
first declared in an order that one order of `GLOBALS.H` cannot give together with the other files'
(Borland lays a file's uninitialized data out in the reverse of the order its globals first
appear), that file includes `TYPES.H`, defines its uninitialized globals in the order the data
shows, and then includes `GLOBALS.H` (user, 2026-12-21).

Document: TESTS.md
Section: the link_dos.py entries
Change: deletion
Text:
  start-up and library look up, and its uninitialized data's layout, which MOM.H's one order of

Document: TESTS.md
Section: the link_dos.py entries
Change: addition
Text:
  start-up and library look up, and its uninitialized data's layout, which GLOBALS.H's one order of

Document: TESTS.md
Section: the link_dos.py entries
Change: deletion
Text:
  stubs' thunks, which MOM.H's one order of prototypes must give together with WIZARDS.EXE's.

Document: TESTS.md
Section: the link_dos.py entries
Change: addition
Text:
  stubs' thunks, which GLOBALS.H's one order of prototypes must give together with WIZARDS.EXE's.

Document: AGENTS.md
Section: Document tiers (the `mom131/ROUTINES.md` row)
Change: deletion
Text:
| `mom131/ROUTINES.md` | GENERATED: every routine with what it does, its addresses, callers and callees; `tools/matching/overview_dos.py` makes it from the source, nobody edits it |

Document: AGENTS.md
Section: Document tiers (the `mom131/ROUTINES.md` row)
Change: addition
Text:
| `mom131/ROUTINES.md` | GENERATED: every routine, file by file in the source's folders, with what it does, its role in the game and its addresses; `tools/matching/overview_dos.py` makes it from the source, nobody edits it |

Document: AGENTS.md
Section: Source layout
Change: deletion
Text:
Each routine's comment begins with one sentence on what it does in the game's terms: in C
just above its definition, in assembly in the `;` comment above its `PROC`, after a line
giving its C prototype. A file's opening comment says what the file holds as a whole and
lists no routines. The version's `ROUTINES.md`, the overview of every routine, is made from
these comments (user, 2026-12-22).

Document: AGENTS.md
Section: Source layout
Change: addition
Text:
Each routine's comment begins with one sentence on what it does in the game's terms, then a
sentence or two on its role: when the game uses it and what for (user, 2026-12-23). In C it is
just above its definition, in assembly in the `;` comment above its `PROC`, after a line
giving its C prototype. A file's opening comment says what the file holds as a whole and
lists no routines. The version's `ROUTINES.md`, the overview of every routine, is made from
these comments (user, 2026-12-22).
