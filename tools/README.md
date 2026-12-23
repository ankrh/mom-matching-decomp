# Tools

Tools for a byte-matching C reconstruction of a DOS game built with Borland C++ 3.1: they
compile candidate source in DOSBox-X, compare it with the game's executables, lay out and fill
the source tree, place its data, and relink each executable for a byte-for-byte comparison.
Each tool's docstring says what it does and how to run it.

## What they assume

- MZ executables built with Borland C++ 3.1 (BCC, TASM, TLINK, its C0 start-up and libraries),
  medium model, overlaid segments if any through Borland's VROOMM overlay manager.
- One directory per version, `matches.json` and `symbols.json` in it (`matching/version_dos.py`
  gives their formats and the source tree's layout), and its source in a tree: a C or assembly
  file per code segment, and two headers: one of record layouts and one of globals and
  prototypes that every file includes. The assembly reaches the records through TASM STRUCs
  that `matching/structs_dos.py` writes from the record layouts into an include beside them
  (`TYPES.INC` for `TYPES.H`), to be run again after any change to that header; its `--check`
  says whether the include is out of date, and a sweep's integration runs it. Source file names
  are unique in a version; the tools find a file by its name with `version_dos.version_path`, at
  any depth below its program's folder.
- Placeholder names by address: routines `FUN_<prefix><file offset>`, globals
  `g_<prefix><DS offset>`, segment files `<prefix><file offset>.C`, the prefix being the letter
  project.json gives one executable that holds them. Checking and relinking take addresses from
  `symbols.json`, and a file's segment from the routines `matches.json` lists for it, so they work
  after `matching/rename_dos.py` has renamed routines, globals, fields and files; the tools that
  match routines (batch, layout, seed) find unmatched routines, their globals and a segment
  nothing of is matched in yet by these names.
- For `matching/fixes_dos.py`, which maps a later release's changes to the version's routines: the
  later release's executables keep the version's file offsets, but for overlaid segments whose
  bodies change length, and its patch files are in the Community Patch's format (a `;` title,
  then lines of file offset, old byte and new byte, in hex; W or M in the name for WIZARDS.EXE or
  MAGIC.EXE).
- `setup_toolchain.py` for the paths of Borland C++ 3.1, DOSBox-X and the game, kept in an
  untracked `toolchain.json` at the root.

## Adapting them to another game

Copy `tools/` and write a `project.json` at the repository's root:

| Key | What it gives |
|---|---|
| `game` | the game's name |
| `version` | the version directory the tools default to |
| `release` | optional: the game's own name for that version (`1.31`), which titles its overview page |
| `executables` | each executable, with its prefix (its own letter from G to Z, which its placeholder names take after `FUN_`, `g_` or `s_` and its segment files begin with) and the SHA-256 of the game's file; the tools prefer none of them |
| `source` | `dir`: the folder of a version's directory that holds its source; `shared`: the folder in it of the files built into more than one executable (each other file's folder is its executable's name in lower case) |
| `headers` | `declarations` (globals and prototypes) and `types` (record layouts, from which `matching/structs_dos.py` writes the assembly's include of the same name ending .INC) |
| `env_prefix` | the prefix of the environment variables the tools read (`<prefix>_BORLAND`, `_DOSBOX`, `_GAME`, `_OBJCACHE`) |
| `overview` | optional: the name of the overview page of routines and bugs in the version's directory that `matching/overview_dos.py` makes (default `ROUTINES.html`) |
| `prompts` | the agents' task prompts: `routine` and `data` for matching, and one per kind of sweep over the matched source (`batch_dos.py sweep`), and `KIND_review` for the agent that reviews a run of `names_code`, `readable` or `control_flow` |

The prompts, `matching/bench/` (a benchmark of models on this game's routines) and the tools'
examples in their docstrings are this project's own.
