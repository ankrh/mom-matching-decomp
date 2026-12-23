# Match one routine of Master of Magic 1.31

Write C source that Borland C++ 3.1 (BCC, 16-bit DOS, medium memory model) compiles to exactly the
code of one routine in the game's executable, `{exe}`, which has no symbol table.

Target: the routine at file offset `{target}`, named `{routine}`, in the code segment whose source
is `src/{segfile}`.

This directory holds everything you need:

- `AGENTS.md`: the project's rules. Follow its Matching, Source layout and Names sections.
- `ASSEMBLY.md`: the kinds of assembly found so far in this version's source, with the evidence.
- `target.txt`: the target's disassembly. Offsets are from the routine's start. `-> FUN_XXXXX`
  marks a call and the file offset of the routine it reaches; `reloc` marks a segment word the
  loader relocates. `[0x1234]` with no segment register is an offset in the data group (DS).
- `src/`: the whole of this version's source, which you build and check as one, with its
  `MAKEFILE`, link files (`WIZARDS.LNK` and the like) and `symbols.json` (the names of known
  addresses: where it names an address, use that name). An address inside a global that GLOBALS.H
  declares, which `target.txt` shows as `g_9ECA +0x2E`, is a field of that global: write it as
  one (`g_9ECA[i].f_2E`), never as a new global. Edit only `src/{segfile}`,
  `src/GLOBALS.H` and `src/TYPES.H`; the other files are there so that the check covers every file your changes reach.
- `src/{segfile}`: the segment's source so far: every routine of the segment in address order,
  matched or a placeholder. A placeholder ends in `__emit__` statements of zero bytes (GLOBALS.H's
  PAD16 and PAD256) that make it exactly as long as its routine, so that every routine compiles at
  its address: word alignment (-a) puts a pad byte before a switch table or not by where the table
  falls. Replace `{routine}`'s placeholder, filler included, with `{routine}` as a public far
  function, and leave the other placeholders as they are. Until `{routine}` has its exact length,
  the routines after it are out of place, and one with a switch table may not match for that
  reason alone. A call written `push cs; call` (no `nop` before it) reaches a routine defined
  earlier in this file; `nop; push cs; call` is a far call the linker shortened, to a routine
  defined later in this file or in another file.
- `src/GLOBALS.H`: the declarations every file shares, after the record layouts of `src/TYPES.H`,
  which it includes first. Add what `{routine}` needs there, reusing what is already declared:
  prototypes, `extern` globals, struct fields in `TYPES.H` (split a padding array to add one). A field keeps one type in every routine, and a struct keeps its size: it is the size of
  one record of its table, so an offset past it is a field of a later record (`g_912C[n].f_X`).
  Every other file uses GLOBALS.H too, so a change to a declaration they use must still suit them.
  Declare a routine there as its code shows it (parameters read at `[bp+6]` on, a value left in
  AX), never in `{segfile}`, even when it is still a placeholder in another file: the check builds
  every placeholder as GLOBALS.H declares it, as the version will once your routine is merged.
- `match.py`: `python match.py` builds `src/` (only the files that changed since the last build
  are compiled again) and checks it in one go. First `{routine}`, in full: `MATCH`,
  `COMPILE ERROR` with the compiler's messages, `MISSING`, `MISPLACED` (it compiles at another
  offset than its target's: a placeholder before it is not as long as its routine), or
  `MISMATCH` with its problems, how many of the target's instructions are in place, and a diff
  (`-` target, `+` your build; where the code shifts, it says where). Bytes must agree exactly, except fields the linker fills in (calls, data
  addresses, segments), which are compared by the name you put there. Once `{routine}` uses the
  file's initialized data (a string literal, say), that data is compared too, all of it, placed
  where `{routine}` puts it. Then every routine matched before, every file's code length and
  data: any that no longer match are listed (`python match.py --show FUN_X` shows one in full).
  The last line, `RESULT:`, says whether everything matches. `python match.py --data 0x5BCC 0x40`
  prints the executable's data at ds:0x5BCC.
{others}
BCC puts a file's initialized data first, in source order (globals and statics with initializers,
initializers of local arrays and structs), then its string literals, in order of first use, each
stored once. Write `{routine}`'s literals and data exactly as the executable has them. Data of
routines not yet matched holds its place there: a placeholder keeps its routine's literals as
statements (`"text";`, which make no code), and other data is an array of the executable's bytes,
`char g_XXXX[N] = {{ 0x.., ... }};`, at its ds offset XXXX. When `{routine}` replaces its
placeholder, its literals replace those statements.

BCC merges identical tails: where the branches of a test differ only in a value loaded and then
jump to one shared sequence (indexing, pushes, a call), the original very likely repeated the
whole statement in each branch (`if (m) f(a[i]); else f(b[i]);`), not chose the value first
(`f((m ? a : b)[i])`).

When the check reports `PAD ONLY`, every instruction is right and only the pad byte that word
alignment puts before a switch table is not: BCC places it before it settles the size of each
jump, so the original wrote some jump in another form that compiles to the same bytes (`if (c)
continue;` against `if (!c) {{ ... }}`, `break` against `return`, how a loop tests). Rewrite the
jumps the way the segment's matched routines write them rather than hunting for the cause.

The build uses `BCC -c {bcc}`. Write C. Use `asm` statements or pseudo-registers (`_AX` and the
like) only as AGENTS.md's Matching section allows: where the code shows that the original was very
likely written in assembly, and then only for the smallest part that needs it. Beside it put a
one-line comment naming its kind in `ASSEMBLY.md`, or, for a kind not there, the evidence. In
`asm` statements the assembler's reserved words (`seg`, `offset`, `ptr`, `type`, `length`,
`size`, `short`, `near`, `far`) cannot name a variable, and a memory operand with no register
of its size needs `byte ptr` or `word ptr`.
{asm_evidence} Never write code as bytes (`__emit__`, `asm db`/`dw`) other than a placeholder's
filler. Do not change the code of matched routines, and change a declaration they use only if they
still match. Do not edit `match.py` or the `.json` files; the result is checked with the original
copies. A file you create by mistake does no harm: the build ignores files that are not
sources (.C, .H, .ASM, .INC), and the check ignores them too.

{tools} Work only inside this directory: do not read files elsewhere on this computer or use the
network.

When `python match.py` ends with `RESULT: MATCH`, add one line on what `{routine}` does to the
comment at the top of `src/{segfile}`, run `python match.py` once more, and reply `MATCH`. If you conclude that you cannot make it match, reply `GIVE UP: ` and one
sentence on why.
