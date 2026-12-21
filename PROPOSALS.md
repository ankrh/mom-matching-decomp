
Document: AGENTS.md
Section: Source layout
Change: addition
Text:
The hardware's and DOS's numbers (ports, interrupts and their functions) have their names in
`HARDWARE.INC`, which the assembly files include; those that inline assembly in C uses are
also in `HARDWARE.H` under the same names, since Borland's inline assembler cannot read a TASM
include.
