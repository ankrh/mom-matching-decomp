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
Section: Document tiers (the `mom131/ROUTINES.md` and `mom131/BUGS.md` rows)
Change: deletion
Text:
| `mom131/ROUTINES.md` | GENERATED: every routine with what it does, its addresses, callers and callees; `tools/matching/overview_dos.py` makes it from the source, nobody edits it |
| `mom131/BUGS.md` | GENERATED: every bug and latent bug the source's comments mark, with its routine; `tools/matching/overview_dos.py` makes it from the source, nobody edits it |

Document: AGENTS.md
Section: Document tiers
Change: addition
Text:
| `mom131/ROUTINES.html` | GENERATED: a page of every routine, file by file, with what it does, the bugs and latent bugs the source's comments mark, and what it calls and is called by; `tools/matching/overview_dos.py` makes it from the source, nobody edits it |

Document: AGENTS.md
Section: Source layout
Change: deletion
Text:
lists no routines. The version's `ROUTINES.md`, the overview of every routine, is made from
these comments (user, 2026-12-22).

Document: AGENTS.md
Section: Source layout
Change: addition
Text:
lists no routines. The version's `ROUTINES.html`, the overview of every routine, is made from
these comments (user, 2026-12-22).

Document: AGENTS.md
Section: Source layout
Change: deletion
Text:
says what goes wrong in the game's terms; the code stays as it is. The version's `BUGS.md` is
made from these comments (user, 2026-12-22).

Document: AGENTS.md
Section: Source layout
Change: addition
Text:
says what goes wrong in the game's terms; the code stays as it is. The version's
`ROUTINES.html` lists these comments (user, 2026-12-22).

Document: AGENTS.md
Section: Source layout
Change: deletion
Text:
file where the version names one: `Fixed in CP 1.60 (W143FIX) and CoM.` The version's `BUGS.md`
lists them with the bug (user, 2026-12-23).

Document: AGENTS.md
Section: Source layout
Change: addition
Text:
file where the version names one: `Fixed in CP 1.60 (W143FIX) and CoM.` The version's
`ROUTINES.html` shows them with the bug (user, 2026-12-23).
