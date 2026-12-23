Document: AGENTS.md
Section: Names
Change: deletion
Text:
A global that nothing in the three executables reads, and a local variable or parameter that its
routine never reads, has a name beginning `unused_`: `unused_` and what it holds, or for a global
still named by its offset, `unused_<letter><DS offset>` (user, 2026-12-23).

Document: AGENTS.md
Section: Names
Change: addition
Text:
A global or record field that nothing in the three executables reads, and a local variable or
parameter that its routine never reads, has a name beginning `unused_`: `unused_` and what it
holds, or for one still named by its offset, `unused_<letter><DS offset>` for a global and
`unused_<offset>` for a field (user, 2026-12-23).
