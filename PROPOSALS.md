Document: TESTS.md
Section: new entry after the `link_dos.py mom131` entry
Change: addition
Text:
- `python tools/matching/link_dos.py mom131 --exe ITEMMAKE.EXE`: a relinked ITEMMAKE.EXE that
  differs from the game's in any byte: the files only it builds, its link order, the names its
  start-up and library look up, and its uninitialized data's layout, which MOM.H's one order of
  declarations must give all three executables at once.

Document: AGENTS.md
Section: Source layout
Change: deletion
Text:
Record layouts, global declarations and routine prototypes live in `MOM.H`, one header per
version, which every file includes; each field keeps one type throughout (user, 2026-12-18).
Where a file's uninitialized data shows its globals first declared in an order that one run of
declarations cannot give together with the other files' (Borland lays a file's uninitialized
data out in the reverse of the order its globals first appear), the declarations whose order
differs move to headers of their own, which `MOM.H` and that file include in the orders the data
shows; each declaration still has one home (user, 2026-12-21).

Document: AGENTS.md
Section: Source layout
Change: addition
Text:
Global declarations and routine prototypes live in `MOM.H`, record layouts in `TYPES.H`, which
`MOM.H` includes first: one of each per version, and every file includes `MOM.H`; each field
keeps one type throughout (user, 2026-12-18). Where a file's uninitialized data shows its globals
first declared in an order that one order of `MOM.H` cannot give together with the other files'
(Borland lays a file's uninitialized data out in the reverse of the order its globals first
appear), that file includes `TYPES.H`, defines its uninitialized globals in the order the data
shows, and then includes `MOM.H` (user, 2026-12-21).

Document: AGENTS.md
Section: Names
Change: deletion
Text:
Such a header is named
`H<lowest DS offset of the globals it declares>.H`, by the same offsets as the globals' names.
