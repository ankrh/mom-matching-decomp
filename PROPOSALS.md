Document: AGENTS.md
Section: new section after Matching
Change: addition
Text:
## Source layout

A version's source has one file per code segment of the executable, with its routines in
address order. A routine that a matched routine calls in the same segment is defined there, as a
placeholder until it matches. Some resident segments hold several object files (the one at file
offset 0x2A00 does); split such a segment only on evidence from its code. Record layouts, global
declarations and routine prototypes live in one header per version, `MOM.H`, which every file
includes; each field keeps one type throughout (user, 2026-12-18).

Document: AGENTS.md
Section: Names
Change: deletion
Text:
Until every routine matches, routines are named `FUN_<file offset>`, globals `g_<DS offset>`
and record fields `f_<offset>`; local variables may be named for what the code does. Each
routine and global has its name in one place, the version's `symbols.json`. The names are the
project's own (user, 2026-12-18).

Document: AGENTS.md
Section: Names
Change: addition
Text:
Until every routine matches, routines are named `FUN_<file offset>`, globals `g_<DS offset>`,
record fields `f_<offset>`, struct types `s_<lowest known DS offset of the table>` and source
files `S<file offset of the segment's start>.C`; local variables may be named for what the code
does. Each routine and global has its name in one place, the version's `symbols.json`. The names
are the project's own (user, 2026-12-18).
