# Project: mom-matching-decomp

## Document tiers

Paths are from the repository's root. Agents work in `tools/agents/`, which holds everything
only they use; a reader of the source needs nothing in it.

| Document | Tier |
|---|---|
| `README.md` | REFERENCE: the project for fans: what it is, how to build and check it, and its legal notice; agents keep it current |
| `tools/agents/AGENTS.md` | CONTRACT |
| `tools/agents/TESTS.md` | CONTRACT: the test list |
| `tools/agents/TASKS.md` | TASKS, when there are any |
| `tools/agents/GLOSSARY.md` | REFERENCE: the game's terms, from MoMwiki and the game's own strings, each with the identifier form names use; agents keep it current |
| `tools/README.md` | REFERENCE: what the tools assume and how another project adapts them (`project.json`); agents keep it current |
| `ASSEMBLY.md` | REFERENCE: the evidence for each kind of assembly in the source, for its readers; agents keep it current |
| `index.html` | GENERATED: a page of every routine, file by file, with what it does, the bugs and latent bugs the source's comments mark, and what it calls and is called by; `tools/overview.py` makes it from the source, nobody edits it |
| `tools/agents/PROPOSALS.md` | channel: agents append, only the user merges, edits or deletes |

## Purpose

A byte-matching C reconstruction of Master of Magic 1.31: C source that Borland C++ 3.1 compiles
to exactly the code of its executables.

The source is arranged as a 1994 programmer most likely wrote it, not in a form whose only
reason is that it makes the bytes match: its code, data, headers and files, in matching and in
the naming and code-structure passes alike (user, 2026-12-21).

The source tree is `src/`. Later versions, such as CP 1.60, are not reconstructed: their
fixes are noted at the bugs they fix. A readable source with their fixes, which could not be
matched, belongs to a project of its own (user, 2026-12-23).

Game files are not part of the repository.

## Matching

`src/MAKEFILE` gives the options every file is compiled with, and each executable's link response
file (`src/WIZARDS.LNK`, `MAGIC.LNK`, `ITEMMAKE.LNK`) the files it links, in order; `MAKE` in
`src/` builds the three executables with Borland C++ 3.1 alone, so that a reader who only wants
to build the game needs nothing in `tools/` (user, 2026-12-23). `python tools/match.py verify`
re-checks every routine the source defines, at its place in its segment of each executable, and
each source file's initialized data and code length. A routine counts as reconstructed only when
it matches and its file's initialized data matches the executable's (user, 2026-12-19).
Borland C++ 3.1's own library code (C0M.OBJ, CM.LIB, OVERLAY.LIB and the like), as
`tools/libmatch.py` finds it, is linked, not reconstructed (user, 2026-12-18). Matching agents
are Claude Opus 5.5 or GPT-6.1 Terra, each on high effort (user, 2026-12-20).

A matched source uses assembly, inline or as a module, only where the code shows that the
original was very likely written in assembly, and then only for the smallest part of the routine
that needs it (user, 2026-12-18). `ASSEMBLY.md` gives the evidence for each kind of
assembly in its source, for readers of the source as well as agents; a one-line comment beside
each piece names its kind there, and a new kind is added there with its evidence (user,
2026-12-19).

## Source layout

The source has one file per code segment of its executables, with its routines in address
order: a C file, or an assembly file for a segment whose code shows that it was written in assembly
(user, 2026-12-18). A file builds, from the same text and options, into every executable that holds
its code: MAGIC.EXE and ITEMMAKE.EXE use WIZARDS.EXE's files where they share its code, and where
their code differs, even slightly, each has its own file (user, 2026-12-20). Every routine of the
segment is defined there, as a placeholder until it matches, and `tools/layout.py` pads
each placeholder to its routine's exact length, so that every routine compiles at its address: word
alignment (-a), which the game was compiled with, puts a pad byte before a switch table by where the
table falls (user, 2026-12-19). Some resident segments hold several object files (the one at file
offset 0x2A00 does); split such a segment only on evidence from its code, such as another executable
holding part of it alone.
The headers, the `MAKEFILE` and the link files lie at the top of `src/`, each .C and .ASM file in
a folder by the programs that build it, `engine/` for two or three, else `wizards/`, `magic/` or
`itemmake/` (user, 2026-12-22). Its file names are unique.
Global declarations and routine prototypes live in `GLOBALS.H`, record layouts in `TYPES.H`, which
`GLOBALS.H` includes first: one of each per version, and every file includes `GLOBALS.H`; each field
keeps one type throughout (user, 2026-12-18). Where a file's uninitialized data shows its globals
first declared in an order that one order of `GLOBALS.H` cannot give together with the other files'
(Borland lays a file's uninitialized data out in the reverse of the order its globals first
appear), that file includes `TYPES.H`, defines its uninitialized globals in the order the data
shows, and then includes `GLOBALS.H` (user, 2026-12-21).
The globals that the programs share are defined in headers by subject (`GAMEDEF.H`, `WORLDDEF.H`,
`MAPDEF.H`, `SCRNDEF.H`, `CITYDEF.H`, `CMBTDEF.H`, `SPELLDEF.H` and `AIDEF.H`), which `GAME.C` and
`MAINMENU.C` include between `TYPES.H` and `GLOBALS.H`, each in the order its program's data shows.
`ITEMEDIT.C` includes only `GAMEDEF.H`, as ITEMMAKE.EXE has an older version of the rest (user,
2026-12-24).
The hardware's and DOS's numbers (ports, interrupts and their functions) have their names in
`HARDWARE.INC`, which the assembly files include; those that inline assembly in C uses are
also in `HARDWARE.H` under the same names, since Borland's inline assembler cannot read a TASM
include.
Each routine's comment begins with one sentence on what it does in the game's terms: in C
just above its definition, in assembly in the `;` comment above its `PROC`, after a line
giving its C prototype. A file's opening comment says what the file holds as a whole and
lists no routines. `index.html`, the overview of every routine, is made from
these comments (user, 2026-12-22).
Where the code does what its author cannot have meant, a comment beside it begins `BUG:` if
its effect can show in the game, or `LATENT BUG:` if nothing the game does can set it off, and
says what goes wrong in the game's terms; the code stays as it is. `index.html`
lists these comments (user, 2026-12-22).
A bug that a later version fixes ends its note with the versions that fix it, and the patch
file where the version names one: `Fixed in CP 1.60 (W143FIX).` `index.html`
shows them with the bug (user, 2026-12-23).
Where a Community Patch file live in CP 1.60 changes a routine or a global for a reason other
than a bug, the routine's comment, or the comment beside the global's definition, ends with a
sentence on what CP 1.60 does instead, in the game's terms: `Changed in CP 1.60 (W512FEAT): a
city at its maximum population builds Trade Goods instead of Housing.` One such sentence per
patch per routine or global; a patch that fixes an earlier patch goes into the sentence of the
patch it fixes; changes without a patch file, and Caster of Magic's, are left out.
`index.html` shows them with the routine (user, 2026-12-23).
`AIL.ASM`, `AIL.INC` and `AIL.MAC` are John Miles' released source of the Audio Interface Library
2.14, kept as he published them: the rules on names and comments do not apply to them, and its
routines keep his names wherever the game's code calls them.

## Names

Until every routine of the version's executables matches, routines are named
`FUN_<letter><file offset>`, globals `g_<letter><DS offset>`, record fields `f_<offset>`, struct
types `s_<letter><lowest known DS offset of the table>` and source files `<letter><file offset of
the segment's start>.C` or `.ASM`, by the offsets in any one executable that holds them and the
letter project.json gives it; local variables may be named for what the code does. No executable
is preferred (user, 2026-12-22). MoM 1.31's letters are S, M and I; its names of WIZARDS.EXE's
routines, globals and types have none (`FUN_<file offset>`, `g_<DS offset>`).
Each routine and global has its name in one place, `tools/symbols.json`, which gives its
address in each executable that holds it. The names are the project's own (user, 2026-12-18).
Names that Borland C++ 3.1's library defines or looks up are the library's, since TLINK binds
them by name: `main`, the library routines the game calls (`strcpy`, `farmalloc`, `_OvrInitEms`
and the like) and `_ovrbuffer` (user, 2026-12-21).
A routine that nothing in the three executables calls has a name beginning `Unused_`; one that
does nothing and is called, `Empty_` (user, 2026-12-23).
A global or record field that nothing in the three executables reads, and a local variable or
parameter that its routine never reads, has a name beginning `unused_`: `unused_` and what it
holds, or for one still named by its offset, `unused_<letter><DS offset>` for a global and
`unused_<offset>` for a field (user, 2026-12-23).
A number that stands for one of the game's things (a building, race, realm, enchantment, unit
type, order, treaty, owner and the like) is written as its constant in `TYPES.H`, with the prefix
`GLOSSARY.md` gives. Other numbers are decimal; hexadecimal is for bit masks, palette colors,
terrain tiles, character and key codes, ports, addresses and memory sizes (user, 2026-12-24).

Once every routine of the three executables matches (user, 2026-12-20), passes over the whole
source make it readable, each change still matching: first one undoes the forms written only to
make the bytes match; then, routine by routine, they give names and the types that go with them,
add comments and improve the code's structure wherever that makes it more readable, removing
`goto`s being one example of many (user, 2026-12-19; 2026-12-21).
Names then follow `tools/agents/GLOSSARY.md`; in those passes agents may look terms up on MoMwiki
in a browser (user, 2026-12-18).
