# Cleaning up a matching reconstruction of one DOS C routine

`TASK.md` in this directory describes a matching task: C source that Borland C++ 3.1 compiles to
exactly the code of one routine in `WIZARDS.EXE`. Its rules still apply, except its last paragraph:
this time you do not stop at the first `MATCH`.

`src/` already holds a source for which `python match.py` prints `MATCH`. It was written by someone
whose only aim was the match, so it may contain things the game's original programmers would not
have written: `goto` where structured control flow would do, expressions in odd forms written to
coax the compiler, casts and pointer arithmetic where a declared structure or variable would do,
data addresses written as bare numbers, or unnecessary `register` declarations.

Make the source read as the original programmers plausibly wrote it, while it still matches.
Which changes are worth making is your judgement. Where nothing cleaner matches, keep what is
there. Names that are not known may stay as they are.

Run `python match.py` after your last change. When it prints `MATCH` and you are done, reply
`DONE`. If a change of yours stops it matching and you cannot fix it, undo that change.
