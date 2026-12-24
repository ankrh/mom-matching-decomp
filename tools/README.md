# Tools

Tools for a byte-matching C reconstruction of a DOS game built with Borland C++ 3.1. Those in
this folder check the source against the game's executables: `setup_toolchain.py` sets up
Borland C++, DOSBox-X and the game's files, `match.py verify` compiles the source in DOSBox-X and
compares every routine and each file's data with the game's, `link.py` relinks each executable
and compares it byte for byte, and `overview.py` writes the routines page (`index.html`).
`version.py`, `layout.py`, `inventory.py`, `libmatch.py` and `overlays.py` serve them.
`agents/` holds the tools that matched, named and commented the source through AI agents, with
the agents' instructions; checking the source needs nothing in it. Each tool's docstring says
what it does and how to run it.

## What they assume

- MZ executables built with Borland C++ 3.1 (BCC, TASM, TLINK, its C0 start-up and libraries),
  medium model, overlaid segments if any through Borland's VROOMM overlay manager.
- The version's source in a tree, `src/` at the repository's root (`version.py` gives its
  layout): a C or assembly file per code segment, two headers (one of record layouts, one of
  globals and prototypes that every file includes) and any others beside them, and the build: a `MAKEFILE` whose `CFLAGS`,
  `AFLAGS` and `LFLAGS` give the compiler's, assembler's and linker's options, whose rule for
  an assembly file may add options of its own (`$(AS) /m $**`) and whose rule for
  each executable may set DOS's date before linking (`date MM/DD/YYYY`), and a link response file
  per executable (`WIZARDS.LNK`) naming its objects in link order. A file's routines are those it
  defines that `symbols.json` gives an address in the executable; a `PROC` that holds a public
  code `LABEL` counts as that label's; one that `symbols.json` does not name is
  checked among the bytes of its file that lie outside its routines. `verify` also checks that the MAKEFILE builds each file
  from where it lies and lists each executable's objects as its link file does.
- `symbols.json`, beside `project.json`, giving each routine's and global's address in each
  executable that holds it (`version.py` gives its format). Source file names are unique; the
  tools find a file by its name, at any depth below its program's folder.
- The assembly reaches the records through TASM STRUCs that `agents/structs.py` writes from the
  record layouts into an include beside them (`TYPES.INC` for `TYPES.H`), to be run again after
  any change to that header; its `--check` says whether the include is out of date.
- Placeholder names by address, which the matching tools in `agents/` look for: routines
  `FUN_<prefix><file offset>`, globals `g_<prefix><DS offset>`, segment files
  `<prefix><file offset>.C`, the prefix being the letter `project.json` gives one executable that
  holds them.
- For `agents/fixes.py`, which maps a later release's changes to the version's routines: the
  later release's executables keep the version's file offsets, but for overlaid segments whose
  bodies change length, and its patch files are in the Community Patch's format (a `;` title,
  then lines of file offset, old byte and new byte, in hex; W or M in the name for WIZARDS.EXE or
  MAGIC.EXE).
- The paths of Borland C++ 3.1, DOSBox-X and the game in an untracked `toolchain.json` beside
  `project.json`, which `setup_toolchain.py` writes.

## Adapting them to another game

Copy `tools/` and write its `project.json`:

| Key | What it gives |
|---|---|
| `game` | the game's name |
| `version` | the version's name, such as `mom131` |
| `root` | the version's directory, relative to `tools/` (`..`, the repository's root) |
| `release` | optional: the game's own name for that version (`1.31`), which titles its overview page |
| `executables` | each executable, with its prefix (its own letter from G to Z, which its placeholder names take after `FUN_`, `g_` or `s_` and its segment files begin with) and the SHA-256 of the game's file; the tools prefer none of them |
| `source` | `dir`: the folder of the version's directory that holds its source; `shared`: the folder in it of the files built into more than one executable (each other file's folder is its executable's name in lower case) |
| `headers` | `declarations` (globals and prototypes) and `types` (record layouts, from which `agents/structs.py` writes the assembly's include of the same name ending .INC) |
| `env_prefix` | the prefix of the environment variables the tools read (`<prefix>_BORLAND`, `_DOSBOX`, `_GAME`, `_OBJCACHE`) |
| `overview` | optional: the name of the overview page that `overview.py` writes in the version's directory (default `index.html`) |
| `prompts` | the agents' task prompts: `routine` and `data` for matching, and one per kind of sweep over the matched source (`agents/batch.py sweep`), and `KIND_review` for the agent that reviews a run of `names_code`, `readable` or `control_flow` |

The prompts, `agents/bench/` (a benchmark of models on this game's routines) and the tools'
examples in their docstrings are this project's own. The matching tools (`agents/batch.py`,
`seed.py`, `share.py`, `translate.py`) date from before every routine matched; they no longer
add a new file to the MAKEFILE and the link files, which is done by hand.
