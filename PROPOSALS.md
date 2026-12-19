Document: TESTS.md
Section: Tests
Change: deletion
Text:
- `python tools/matching/match_dos.py verify mom131`: a matched routine whose code, or whose place
  in its segment, differs from WIZARDS.EXE's; a source file whose initialized data differs, or
  whose code is not as long as its segment; a routine defined twice.

Document: TESTS.md
Section: Tests
Change: addition
Text:
- `python tools/matching/match_dos.py verify mom131`: a matched routine whose code, or whose place
  in its segment, differs from WIZARDS.EXE's; a source file whose initialized data differs, or
  whose code is not as long as its segment; a routine defined twice; a C name bound to an address
  that symbols.json does not name, other than that address's FUN_ or g_ name.
