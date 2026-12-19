# Tasks

- **SEGCHECK** Segment check: compile a version's whole source file and compare it with its
  segment's bytes, alignment, padding and routine order included, so that a routine can no longer
  match only because the placeholder before it has the wrong size (FUN_D3A4A's switch-table pad
  does today).
- **SUITES** Once SEGCHECK exists, propose its check as a permanent suite in `TESTS.md`.
- **TOOLCHAIN** Reproducible toolchain: a setup script that downloads a pinned DOSBox-X release,
  SHA-256 hashes of the Borland C++ 3.1 files the tools use (checked before a build), the
  compiler, DOSBox-X and game paths from the environment or an untracked settings file instead of
  constants in `match_dos.py`, and a short setup guide with one command that checks it all.
- **RELINK** After every routine of MoM 1.31 matches: relink WIZARDS.EXE from the version's source
  with Borland C++ 3.1's TLINK, overlays included, and check that it equals the original byte for
  byte.
- **EXES** After RELINK: match MoM 1.31's MAGIC.EXE and ITEMMAKE.EXE, sharing the engine's source
  with WIZARDS.EXE where `tools/shared_dos.py` shows the same code.
