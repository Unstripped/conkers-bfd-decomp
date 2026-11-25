# Naming-agent brief template

One naming agent per segment, after the matching rounds (it may run while a last agent works
on one file if it skips that agent's functions). Fill `<...>`, write it to
`local://namer-brief.md`, and give the task `context` "Read `local://namer-brief.md` FIRST
and follow it exactly". Afterwards run the checks in SKILL.md §4.

````
# Goal
Name matched functions of segment <seg> in the Conker decomp, repo <repo root> (ALWAYS absolute
paths). Read AGENTS.md first; run build tools only via `tools/dk <cmd>`. Never commit, never
edit ok-fine or `knowledge/ido/`. The matching agents' reports, with proposed names: `local://all-reports.md`.

# Rules
- Name only matched-C functions whose behaviour you confirmed from the code:
  `name = 0xADDR; // type:func` in <symbol file: `config/symbols/us.txt` (main, debugger) or
  `config/symbols/game-us.txt` (game)>. Reject names that encode addresses, offsets or
  parameter numbers: leave those `func_`.
- Rename the old `func_` name in EVERY `src/` and `include/` file that uses it (names are
  globally unique; game prototypes live in `include/game_functions.h`). Never add `#pragma weak`
  aliases. Also grep every renamed address as `D_<ADDR>` in all of `src/` and `include/`: code
  taking a function's address as data stops resolving once the address gets a name.
- Naming a parked/`GLOBAL_ASM` function: point its pragma at the new `.s` name
  (`python3 tools/project.py asm-path <src> <newname>`) and `git mv` its draft
  (`drafts/<seg>/<newname>.c`), else the build fails with `missing <name> in generated us <seg> reference`.
- Rename agent-prefixed types to plain names in the unit's files.
- Token renames only: never reformat, re-indent, join lines or delete code.
- A function prototyped by an SDK header (`lib/ultralib/include`): renaming it drops that
  prototype at -O2 callers (missing `andi`): declare the new name with the old prototype in each
  caller file.
- Never edit `tools/`, `Makefile`, other segments' symbol files.
- Check: only when the orchestrator says no matching agent runs, `tools/dk make split` then
  `tools/dk make -j4` (exit 0 and both `build/game-integrated/us/conker.game.us.integrated.bin: OK`
  and `build/us/original-assets/conker.us.z64: OK`); otherwise leave both to the orchestrator
  (`make split` deletes running agents' `.s` files). Renamed functions differ from `expected/`
  by name only; the orchestrator's full build is the final check.
<functions to skip: those a still-running agent owns>

# Report (final message)
Names given (`func_X -> name` + one-line reason), names rejected and why, files touched.
````
