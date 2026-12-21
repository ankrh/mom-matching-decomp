Document: TESTS.md
Section: new entry after the `link_dos.py mom131` entry
Change: addition
Text:
- `python tools/matching/link_dos.py mom131 --exe ITEMMAKE.EXE`: a relinked ITEMMAKE.EXE that
  differs from the game's in any byte: the files only it builds, its link order, the names its
  start-up and library look up, and its uninitialized data's layout, which MOM.H's one order of
  declarations must give all three executables at once.
- `python tools/matching/link_dos.py mom131 --exe MAGIC.EXE`: a relinked MAGIC.EXE that differs
  from the game's in any byte: what the ITEMMAKE.EXE relink checks, and the order of its overlay
  stubs' thunks, which MOM.H's one order of prototypes must give together with WIZARDS.EXE's.
