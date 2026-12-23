
Document: AGENTS.md
Section: Names
Change: addition
Text:
A routine that nothing in the three executables calls has a name beginning `Unused_`; one that
does nothing and is called, `Empty_` (user, 2026-12-23).

Document: AGENTS.md
Section: Names (EXE-EQUAL, with the branch exe-equal)
Change: deletion
Text:
Until every routine of the version's three executables (WIZARDS.EXE, MAGIC.EXE and ITEMMAKE.EXE)
matches, routines are named `FUN_<file offset>`, globals `g_<DS offset>`, record fields
`f_<offset>`, struct types `s_<lowest known DS offset of the table>` and source files
`S<file offset of the segment's start>.C` or `.ASM`; local variables may be named for what the
code does. The offsets are WIZARDS.EXE's; what it lacks is named by its offsets in MAGIC.EXE,
else in ITEMMAKE.EXE, with M or I after the prefix (`FUN_M<file offset>`, `g_I<DS offset>`,
`s_M<DS offset>`, `M<file offset>.C`) (user, 2026-12-20).

Document: AGENTS.md
Section: Names (EXE-EQUAL, with the branch exe-equal)
Change: addition
Text:
Until every routine of the version's executables matches, routines are named
`FUN_<letter><file offset>`, globals `g_<letter><DS offset>`, record fields `f_<offset>`, struct
types `s_<letter><lowest known DS offset of the table>` and source files `<letter><file offset of
the segment's start>.C` or `.ASM`, by the offsets in any one executable that holds them and the
letter project.json gives it; local variables may be named for what the code does. No executable
is preferred (user, 2026-12-22). MoM 1.31's letters are S, M and I; its names of WIZARDS.EXE's
routines, globals and types have none (`FUN_<file offset>`, `g_<DS offset>`).

Document: TESTS.md
Section: `python tools/matching/link_dos.py mom131` (EXE-EQUAL, with the branch exe-equal)
Change: deletion
Text:
- `python tools/matching/link_dos.py mom131`: a relinked WIZARDS.EXE that differs from the game's

Document: TESTS.md
Section: `python tools/matching/link_dos.py mom131` (EXE-EQUAL, with the branch exe-equal)
Change: addition
Text:
- `python tools/matching/link_dos.py mom131 --exe WIZARDS.EXE`: a relinked WIZARDS.EXE that differs from the game's

