# Data-agent brief template

Fill every `<...>` and copy the whole brief into `local://data-brief.md`; each task names its
yaml, ranges, TU owners from `tools/data_owners.py` and its base commit.

# Goal

Move static data of Conker's Bad Fur Day (USA) from splat asm to C without changing a ROM byte.
Repository: `<repo root>` (AGENTS.md rules apply: no game data in git, build tools only via
`tools/dk`, never commit in the main checkout). Your task: `local://tasks/<Name>.md`.

# Knowledge lookups

`python3 tools/quirks.py search --symptom <tag> <words>` before any layout trick; data
order/alignment entries: Q0395, Q0552, Q0838, Q0913, Q0947, Q1137, Q1228, Q1468–Q1472
(`get <ID>`). Report the IDs you used.

# Setup (worktree)

```sh
git worktree add -f .scratch/wt-<Name> <base>; rm -rf .scratch/wt-<Name>/.dkd
git -C .scratch/wt-<Name> submodule update --init --recursive
mkdir -p .scratch/wt-<Name>/roms && cp roms/baserom.us.z64 .scratch/wt-<Name>/roms/
cd .scratch/wt-<Name> && tools/dk make setup BASEROM=roms/baserom.us.z64   # ~15 min; ends with both gate lines
```
Work, build and commit only inside the worktree (`git -C .scratch/wt-<Name> commit`); you may
run `tools/dk make split`/`tools/dk make -j4` there. Never touch the main checkout's `src/`,
`config/` or build.

# Recipes

Your task names the ranges. The full rules are in `skill://decomp-unit/data.md` §3; the essentials:

- **Carve:** in the yaml (`config/profiles/us.yaml` for main and debugger), `[0xOFF, data]` →
  `[0xOFF, .data, <dir>/<name>]` (`rodata` → `.rodata`) per TU start (16-aligned in main, 8 in
  debugger), named like the owner's `c` entry; merge with an adjacent subsegment of the same file
  and section. Define every object in address order in the owner `.c` (function-local statics
  sit at their function's position), natural sizes (IDO 4-aligns aggregates, Q1468), zero objects
  `= 0`. `.rodata`: strings `const char X[N]`, tables `const u8 X[N]`, floats `const f32 X[N]`,
  an existing struct type where the C already declares one; a const scalar is a 1-element array
  (Q1469); keep extern users `const` (headers: say which; the orchestrator stages them). Labels
  splat derived from address arithmetic vanish with their parent (Q1471); address-named
  `D_<ADDR>` users still resolve through `scripts/create_bootstrap_symbols.py`. False splat
  symbols become integer casts. Function pointers use the callees' declared prototypes.
- **Asset include:** a `data_inc.us.txt` row `seg name vram size width file`, then
  `python3 tools/data_inc.py gen` and `T X[N] = {\n#include "<seg>/<name>.inc.c"\n};`.
  Never paste asset bytes into a source file.

# Gates

- `tools/dk make -j4` in the worktree exits 0 and prints both
  `build/game-integrated/us/conker.game.us.integrated.bin: OK` and
  `build/us/original-assets/conker.us.z64: OK`. On a mismatch run `python3 tools/datadiff.py <seg>`
  (it names the first differing object, symbol and bytes) and fix that object; never edit
  `config/roms.json`.
- `python3 tools/cwarn.py list <owner .c>` in the worktree shows no warning it did not show
  before your edit.
- A same-TU function whose text changes after a carve (function-pointer data, Q0552): retry
  with each entry naming its function exactly as the asm does (no casts); if it still differs,
  keep that TU's run asm (`[0xOFF, data]`) and report it blocked.

# Rules

- No `// FAKE` steers to make data match; data needs none. Report instead.
- Keep `const` on rodata objects; keep names as splat or the symbol files give them (new names
  only through the symbol file, after the orchestrator agrees).
- Never stage or commit in the main checkout; never delete `asm/` or run `make split` there.
- A finding that contradicts the task's ranges or owners: stop that object and report it with
  addresses and `data_owners.py` output.

# Report (final message)

1. Objects converted: file, label → C definition (type, size), per file.
2. Gate output: the last lines of `tools/dk make -j4`, plus `datadiff.py` output if it was
   used; the worktree commit sha.
3. Blockers: address, label, the failing gate's output, what you tried.
4. Files outside your list that the change needs (headers, symbol files, `data_inc.us.txt`).
5. Knowledge IDs used; new layout facts with evidence (orchestrator files them).
