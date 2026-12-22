
Document: AGENTS.md
Section: Source layout
Change: addition
Text:
The hardware's and DOS's numbers (ports, interrupts and their functions) have their names in
`HARDWARE.INC`, which the assembly files include; those that inline assembly in C uses are
also in `HARDWARE.H` under the same names, since Borland's inline assembler cannot read a TASM
include.

Document: AGENTS.md
Section: Document tiers (table)
Change: addition
Text:
| `mom131/ROUTINES.md` | GENERATED: every routine with what it does, its addresses, callers and callees; `tools/matching/overview_dos.py` makes it from the source, nobody edits it |

Document: AGENTS.md
Section: Source layout
Change: addition
Text:
Each routine's comment begins with one sentence on what it does in the game's terms: in C
just above its definition, in assembly in the `;` comment above its `PROC`, after a line
giving its C prototype. A file's opening comment says what the file holds as a whole and
lists no routines. The version's `ROUTINES.md`, the overview of every routine, is made from
these comments (user, 2026-12-22).
