# Naming (polish phase 2 and session close)

The rules of `skill://decomp-unit/namer-brief.md`, as `tools/rename.py` subcommands. Every
subcommand takes `--dry-run` (prints `file:line:col old→new`, writes nothing); run it first.

## Who renames what

|What|Command|Who|
|---|---|---|
|local or parameter of FUNC|`uv run tools/rename.py local <copy.c> <FUNC> <old> <new>`|agent, on its copy|
|field of a struct defined in the agent's `.c` file|`uv run tools/rename.py field <copy.c> <Struct> <field> <new>`|agent, on its copy|
|field of a struct in `include/`|`uv run tools/rename.py field include/<h>.h <Struct> <field> <new>`|orchestrator, session close|
|`func_XXXXXXXX` or other function name|`uv run tools/rename.py func <seg> <old> <new>`|orchestrator, session close|
|`D_XXXXXXXX` or other global|`uv run tools/rename.py global <seg> <old> <new>`|orchestrator, session close|
|C file (TU)|`uv run tools/rename.py file <seg> <unit path> <new>` / `files <batch>`|orchestrator, session close|
|enum for a value domain / `// NUMERIC:` tag|`uv run tools/rename.py enums\|numeric <batch>`|orchestrator, session close (names window)|

Agents propose cross-file names in their report (`old -> new` + one line of evidence: what
the code does with it, from the code they read). The orchestrator applies them only once
every agent of the session is idle (a rename touches other agents' files).

## Rules (rename.py enforces the starred ones; exit 1, nothing written)

- * No name that encodes an address, offset or parameter number: `new` must not contain
  `[0-9A-F]{3,}` nor match `^(func|D|unk|sp|var|temp|arg)_?[0-9A-Fa-f]*[0-9]`.
- * `new` must not already name a symbol, macro or field in scope.
- * No reference inside a macro expansion (rename the macro instead, by hand, through the gate;
  `func|global --in-macros` only after reading the `#define`: it names this one symbol).
- * A function declared in the SDK headers (`lib/ultralib/include`) is not renamed
  (`header-prototyped: <header>`): its header prototype steers -O2 callers.
- Name only what the code confirms; an uncertain behaviour keeps its splat name.
- Conker names are unique across segments: `func`/`global`/`fold` edit every C unit of the
  build plus `include/*.h`, and also rename `D_<VRAM>` references of the same address.
- `func`/`global` also update the segment's symbol file (`config/symbols/us.txt` for main and
  debugger, `config/symbols/game-us.txt` for game; keeping `= 0x...;` and the comment), point
  `#pragma GLOBAL_ASM` paths at `<new>.s`, `git mv` the draft (`func`), rename `data_inc.us.txt`
  rows, and run `protos.py gen`.
- Token renames only: never reformat, re-indent, join lines or delete code.
- Never `#pragma weak` aliases; never edit a symbol file other than the segment's.
- Local names: describe the role (`count`, `slot`, `player`), not the register or stack slot
  (`sp34`, `var_s1`, `temp_v0`, `arg0` are what polish phase 2 removes). A local kept only for frame
  size is `pad` / `padN`.
- File renames: `<new>` is `<old stem>_<snake_case>` (the `game_<HEX>`/`init_<HEX>` stem stays) in
  the same directory (completed units stay put: `src/done/` files stay in `src/done/`); `file`
  refuses files with `GLOBAL_ASM` pragmas and files the build names beyond their splat entry.
  Afterwards `tools/dk make split` and `quality.py carry --rev <commit before> --unit U --file-renames`.
- Session close: a shared `include/` field is renamed only when every file the dry-run touches was read
  by the proposer(s) (two agreeing reviews count); otherwise it stays proposed. A reference inside a
  macro makes `func`/`global` refuse everything: rename every dry-run position by hand and add the
  symbol-file line (`gX = 0xADDR;`, address order). Naming a `func_` adds it to the generated proto
  header: a file-local data-style extern of it (`extern u8 func_X[];`) then clashes; drop that line.
  A FAKE/ORIG line whose code text a rename changes gets a new site key; `carry` maps it.

## Session-close check

After the renames: `tools/dk make split`, `find src -name '*.c' -exec touch {} +`,
`tools/dk make -j4` (exit 0, both gate lines), `tools/dk make expected`, `python3 tools/unit_check.py
vanished` must print `vanished OK`, `git diff --stat` vs `git diff -w --stat` per file (a reformatted
file shows as a large difference). Commit `<seg>: name N symbols`.
