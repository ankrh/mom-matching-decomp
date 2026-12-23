Document: AGENTS.md
Section: Names (after "A routine that nothing in the three executables calls has a name beginning `Unused_`; one that does nothing and is called, `Empty_` (user, 2026-12-23).")
Change: addition
Text:
A global that nothing in the three executables reads, and a local variable or parameter that its
routine never reads, has a name beginning `unused_`: `unused_` and what it holds, or for a global
still named by its offset, `unused_<letter><DS offset>` (user, 2026-12-23).
