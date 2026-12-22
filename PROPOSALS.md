
Document: AGENTS.md
Section: Source layout
Change: addition
Text:
A version's source lies in `src/` of its directory, beside its documents and data: the headers at
its top, each .C and .ASM file in a folder by the programs that build it, `engine/` for two or
three, else `wizards/`, `magic/` or `itemmake/` (user, 2026-12-22). Its file names are unique in
the version.

Document: TESTS.md
Section: `python tools/matching/match_dos.py verify mom131`
Change: addition
Text:
(at the end of the entry, before its final full stop) ; a source file outside the folder of the
programs matches.json builds it into
