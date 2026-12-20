# Tasks

- **RELINK** After every routine of MoM 1.31's WIZARDS.EXE matches: relink it from the version's
  source with Borland C++ 3.1's TLINK, overlays included, and check that it equals the original
  byte for byte.
- **EXES** After RELINK: match MoM 1.31's MAGIC.EXE and ITEMMAKE.EXE, sharing the engine's source
  with WIZARDS.EXE where `tools/shared_dos.py` shows the same code.
