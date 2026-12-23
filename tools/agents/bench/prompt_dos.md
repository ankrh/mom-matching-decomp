# Matching reconstruction of one DOS C routine

Write C source that Borland C++ 3.1 (BCC, 16-bit DOS, medium memory model) compiles to exactly the
code of one routine in a game executable, `WIZARDS.EXE`, which has no symbol table.

Target: the routine at file offset `{target}`. Name it `{routine}`.

This directory holds everything you need:

- `target.txt`: the target's disassembly. Offsets are from the routine's start. `-> fn_XXXXX`
  marks a call and the file offset of the routine it reaches; `reloc` marks a segment word the
  loader relocates. `[0x1234]` with no segment register is an offset in the data group (DS).
- `src/`: your source. Write `.C` files, and `.H` files if you like, with 8.3 names. Define
  `{routine}` as a public (not `static`) far function. It is compared from its start up to the
  next public function in its file, or the file's end, so define it last in its file. Declare
  every routine it calls with a prototype and every variable it reads as `extern`; you may name
  them as you like, but use one name for one address. A call written `push cs; call` (no `nop`
  before it) was compiled in the same file as the target: define that routine earlier in the same
  file; its body does not matter. A call written `nop; push cs; call` is an ordinary far call the
  linker shortened.
- `match.py`: run `python match.py`, as a command on its own, to compile `src/` and compare. It
  prints `MATCH`, `COMPILE ERROR` with the compiler's messages, `MISSING`, or `MISMATCH` with its
  problems and a diff (`-` target, `+` your build). Bytes must agree exactly, except fields the
  linker fills in (calls, data addresses, segments), which are compared by which name you put
  there.

The build uses `BCC -c {switches}`. A `#pragma option` line in your source adds options. Write C
only: no `asm` statements, `__emit__` or pseudo-registers (`_AX` and the like); a source that uses
them does not count. Do not edit `match.py` or `match.json`; the result is verified with the
original copies.

Write and change files only with your file tools (such as Write and Edit), never through the
shell. The shell runs `python match.py` on its own and refuses other commands; a refused command
does not stop `python match.py` from running, so keep compiling with it.

Work only inside this directory. Do not read files elsewhere on this computer, use the network, or
look for an existing reconstruction of this game's source.

When `python match.py` prints `MATCH`, stop and reply `MATCH`. If you conclude that you cannot
make it match, stop and reply `GIVE UP: ` and one sentence on why.
