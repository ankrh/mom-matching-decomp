# Tests

Run from the repository's root.

- `python tools/match.py verify`: a routine whose code, or whose place in its segment, differs
  from that of an executable whose link file names its file; a source file whose initialized data
  differs, or whose code is not as long as its segment; a routine defined twice; a C name bound
  to an address that symbols.json does not name, other than that address's FUN_ or g_ name; a
  global declared, or a name bound, inside another global's bytes; an .ASM segment whose bytes
  outside its routines differ; a source file outside the folder of the programs whose link files
  name it; a MAKEFILE that does not build each source file from where it lies, or whose list of
  an executable's objects is not its link file's.
- `python tools/link.py --exe WIZARDS.EXE`: a relinked WIZARDS.EXE that differs from the game's in
  any byte: the link order in WIZARDS.LNK, the MAKEFILE's link options and date, overlay stubs and
  the order of their thunks, the segment table, the order of relocations (BCC's object records,
  which a fixup the source lacks moves), and the library modules TLINK pulls in.
- `python tools/link.py --exe ITEMMAKE.EXE`: a relinked ITEMMAKE.EXE that differs from the game's
  in any byte: the files only it builds, ITEMMAKE.LNK, the names its start-up and library look up,
  and its uninitialized data's layout, which GLOBALS.H's one order of declarations must give all
  three executables at once.
- `python tools/link.py --exe MAGIC.EXE`: a relinked MAGIC.EXE that differs from the game's in any
  byte: what the ITEMMAKE.EXE relink checks, and the order of its overlay stubs' thunks, which
  GLOBALS.H's one order of prototypes must give together with WIZARDS.EXE's.
