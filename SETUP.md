# Setup

The tools compile C with Borland C++ 3.1, run in DOSBox-X, and compare the result with the game's
executable. You need:

- Python 3.9 or later, with `pip install capstone`.
- Borland C++ 3.1, installed: the folder holding its `BIN`, `INCLUDE` and `LIB`, usually
  `BORLANDC`. The repository does not supply it.
- Master of Magic 1.31 as Steam's Master of Magic Classic ships it: the folder holding
  `WIZARDS.EXE`, `MAGIC.EXE` and `ITEMMAKE.EXE`. Another copy passes the check only if those three
  are the same files.
- DOSBox-X 2026.12.01. On 64-bit Windows, setup downloads it; elsewhere, install it and pass its
  executable with `--dosbox`.

From the repository's root:

```
python tools/setup_toolchain.py setup --borland PATH/TO/BORLANDC --game PATH/TO/GAME
```

This downloads DOSBox-X beside the repository, writes the paths to `toolchain.json` (untracked),
and checks that the compiler and game files are the expected ones and that a probe compiles to
the expected bytes. Run the check again at any time with:

```
python tools/setup_toolchain.py check
```

The environment variables `MOM_BORLAND`, `MOM_DOSBOX` and `MOM_GAME` override `toolchain.json`.
Then `python tools/matching/match_dos.py verify mom131` re-checks every matched routine, and
`python tools/matching/link_dos.py mom131` relinks WIZARDS.EXE from the source and compares it
with the game's byte for byte (`--exe ITEMMAKE.EXE` or `--exe MAGIC.EXE` for the others).
