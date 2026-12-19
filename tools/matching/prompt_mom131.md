# Match one routine of Master of Magic 1.31

Write C source that Borland C++ 3.1 (BCC, 16-bit DOS, medium memory model) compiles to exactly the
code of one routine in the game's executable, `WIZARDS.EXE`, which has no symbol table.

Target: the routine at file offset `{target}`, named `{routine}`, in the code segment whose source
is `src/{segfile}`.

This directory holds everything you need:

- `AGENTS.md`: the project's rules. Follow its Matching, Source layout and Names sections.
- `ASSEMBLY.md`: the kinds of assembly found so far in this version's source, with the evidence.
- `target.txt`: the target's disassembly. Offsets are from the routine's start. `-> FUN_XXXXX`
  marks a call and the file offset of the routine it reaches; `reloc` marks a segment word the
  loader relocates. `[0x1234]` with no segment register is an offset in the data group (DS).
- `src/{segfile}`: the segment's source so far: every routine of the segment in address order,
  matched or a placeholder. A placeholder ends in `__emit__` statements of zero bytes (MOM.H's
  PAD16 and PAD256) that make it exactly as long as its routine, so that every routine compiles at
  its address: word alignment (-a) puts a pad byte before a switch table or not by where the table
  falls. Replace `{routine}`'s placeholder, filler included, with `{routine}` as a public far
  function, and leave the other placeholders as they are. Until `{routine}` has its exact length,
  the routines after it are out of place, and one with a switch table may not match for that
  reason alone. A call written `push cs; call` (no `nop` before it) reaches a routine defined
  earlier in this file; `nop; push cs; call` is a far call the linker shortened, to a routine
  defined later in this file or in another file.
- `src/MOM.H`: the declarations every file shares. Add what `{routine}` needs there, reusing what
  is already declared: prototypes, `extern` globals, struct fields (split a padding array to add
  one). A field keeps one type in every routine, and a struct keeps its size: it is the size of
  one record of its table, so an offset past it is a field of a later record (`g_912C[n].f_X`).
  MOM.H also declares the routines and globals of files that are not here; leave their
  prototypes and the types they use as they are, since a change that breaks another file is
  rejected.
- `symbols.json`: the names of known addresses. Where it names an address, use that name.
- `match.py`: `python match.py` compiles `src/` and compares `{routine}`. It prints `MATCH`,
  `COMPILE ERROR` with the compiler's messages, `MISSING`, or `MISMATCH` with its problems and a
  diff (`-` target, `+` your build). Bytes must agree exactly, except fields the linker fills in
  (calls, data addresses, segments), which are compared by the name you put there. Once
  `{routine}` uses the file's initialized data (a string literal, say), `match.py` compares that
  data too, all of it, placed where `{routine}` puts it. `python match.py --data 0x5BCC 0x40`
  prints the executable's data at ds:0x5BCC.
{others}
BCC puts a file's initialized data first, in source order (globals and statics with initializers,
initializers of local arrays and structs), then its string literals, in order of first use, each
stored once. Write `{routine}`'s literals and data exactly as the executable has them. Data of
routines not yet matched holds its place there: a placeholder keeps its routine's literals as
statements (`"text";`, which make no code), and other data is an array of the executable's bytes,
`char g_XXXX[N] = {{ 0x.., ... }};`, at its ds offset XXXX. When `{routine}` replaces its
placeholder, its literals replace those statements.

The build uses `BCC -c {bcc}`. Write C. Use `asm` statements or pseudo-registers (`_AX` and the
like) only as AGENTS.md's Matching section allows: where the code shows that the original was very
likely written in assembly, and then only for the smallest part that needs it. Beside it put a
one-line comment naming its kind in `ASSEMBLY.md`, or, for a kind not there, the evidence.
{asm_evidence} Never write code as bytes (`__emit__`, `asm db`/`dw`) other than a placeholder's
filler. Do not change the code of matched routines, and change a declaration they use only if they
still match. Do not edit `match.py` or the `.json` files; the result is checked with the original
copies.

Write and change files only with your file tools (such as Write and Edit), never through the
shell. The shell runs `python match.py` and refuses other commands. Work only inside this
directory: do not read files elsewhere on this computer or use the network.

When `{routine}` matches and every routine listed above still does, add one line on what
`{routine}` does to the comment at the top of `src/{segfile}`, run `python match.py` once more,
and reply `MATCH`. If you conclude that you cannot make it match, reply `GIVE UP: ` and one
sentence on why.
