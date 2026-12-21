Document: TESTS.md
Section: new entry after the `link_dos.py mom131` entry
Change: addition
Text:
- `python tools/matching/link_dos.py mom131 --exe ITEMMAKE.EXE`: a relinked ITEMMAKE.EXE that
  differs from the game's in any byte: the files only it builds, its link order, the names its
  start-up and library look up, and its uninitialized data's layout, which MOM.H's one order of
  declarations must give all three executables at once.

Document: AGENTS.md
Section: Source layout, after the paragraph on headers split off MOM.H
Change: addition
Text:
Where such a header declares a global of a record type, the record layouts it needs, with those
they contain, move to a header of their own, guarded against a second inclusion, which `MOM.H`
includes where they stood and that file includes before its other headers (user, 2026-12-21).

Document: AGENTS.md
Section: Names, after the sentence naming a split-off header
Change: addition
Text:
A header of record layouts is named `T<lowest DS offset among its types' names>.H`.
