# Tasks

Each starts when the one before it is done, unless it says otherwise.

## Readability (AGENTS.md: Names)

- **BUG-REVIEW** Check that each `BUG:` and `LATENT BUG:` note is real and rightly marked, and give
  their symptoms one consistent wording, in the game's terms (user, 2026-12-23).
- **ASM-GAME** Comment the rest of the assembly as the hardware and DOS assembly is: per routine
  a header (what it does, its inputs, what it returns, the registers it changes), a comment per
  block of instructions, and `ARG`/`LOCAL` names for its stack slots, using the names the C
  gives, with record fields by name through TASM `STRUC`s that a tool generates from `TYPES.H`.
- **README-FINAL** Bring `README.md` up to date with the finished project: how far it came,
  what the source and its documents now hold, and how to check it.
- **CLEANUP** Arrange the project folder for people who come for the reconstruction, not for the
  AI work behind it: the source, how to build and check it, `README.md` and `ROUTINES.html` up
  front, and the documents and tools written for the agents (contracts, tasks, proposals,
  prompts, sweep tooling) out of their way or out of the repository (user, 2026-12-23).
