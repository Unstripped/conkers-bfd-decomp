# Data units (SKILL.md §1, every function matched)

A data unit moves one segment's static data from splat asm to C without changing a ROM byte.
It replaces §2–3; §0, §4 (ROADMAP, knowledge) and §5 apply. Order: ROADMAP `## Static data`.

Where Conker's data lives:
- **game**: its initialised data and rodata (`D_800…`) are a separately linked image that
  `scripts/link_game_data.py` composes from the integrated link: reviewed unit and SDK
  placements (`config/game/us-rodata.ld`, `config/game/us-sdk.ld`) are linked, every other byte
  is preserved from the ROM. The only asm data object in the `0x15…` code image is
  `D_150A9C40` (a `{type: data, linker_section_order: .text}` entry in `config/game/us.yaml`).
  Data units therefore start with main.
- **main**: asm `[0xOFF, data]`/`[0xOFF, rodata]` subsegments and `bss` pieces in
  `config/profiles/us.yaml`. Existing C units keep their reviewed private data
  (`config/main/private-data.json`, `docs/main-private-data.md`; `scripts/main_private_data.py`
  verifies it in the build) and rodata placements (`config/main/us-rodata.ld`).
- **debugger**: its C units' `.data`/`.rodata` are already carved in `config/profiles/us.yaml`
  (the `{start, type: .data, name}` entries are the precedent for main carves).
- `GLOBAL_ASM` bodies hold functions only: there are no data pragmas to convert.

## 1. Pick

The first unchecked line of ROADMAP `## Static data`. main and debugger share one yaml: one
carve agent at a time on `config/profiles/us.yaml`; game's yaml is independent.

## 2. Owners

`python3 tools/data_owners.py <seg> --range 0xLO-0xHI` (yaml file offsets or VRAMs) on a fresh
`tools/dk make -j4`. Each object prints owners from relocations (`via <label>`: reached only
through another data object); `RUN` lines group objects by owner set.
- `-`: unreferenced. Assign it to the run it pads or sits inside (strings ending exactly where
  a TU's first label starts belong to that TU), else to the previous run's TU.
- `PAD16`: 4+ zero bytes ending 16-aligned, a TU-end candidate. IDO 16-aligns each TU's
  `.data`/`.rodata` start (Q1228) and 4-aligns objects (Q0395, Q0913).
- `ORDER?`: owner earlier in text order than the previous run's. Data order equals text order
  across TUs; an object used by a later TU still belongs to the TU whose range it sits in. Give
  the run to the earliest owner in text order that keeps every TU contiguous; if none can, the
  TU whose run starts first defines it all.
- A user in another segment (debugger or game code reading main data) keeps the name and its
  symbol-file line.
Resolve every `-` and `ORDER?` before carving; write the TU ranges into the task.

## 3. Recipes

**Single-TU carve**: `[0xOFF, data]` → `[0xOFF, .data, <dir>/<name>]` (`rodata` → `.rodata`),
named like the owner's `c` entry; an adjacent subsegment of the same file and section merges
into one starting at the lower offset. Define every object in address order, at the position
in the `.c` that keeps definition order equal to address order (function-local statics sit at
their function's position: Q0838, Q0947, Q1137). Natural sizes (Q1468; `Vtx` 8-aligns, Q1472);
zero objects need `= 0` to stay in `.data`. `.rodata` objects: strings `const char X[N] = "...";`
(`const u8` when read through a `const u8 *`), scripts and tables `const u8 X[N]`, floats
`const f32 X[N]`, an existing struct type when the C already has one; an aggregate-copy blob
takes the struct type of the local that copies it; a const scalar lands in `.data`: write a
1-element array (Q1469). Make users `const` (extern, locals, parameters). Splat labels made by
address arithmetic (field offsets, loop ends, constant index offsets) vanish with the parent in
C (Q1471); an address-named label (`D_<ADDR>`) losing its definition is defined from its name by
`scripts/create_bootstrap_symbols.py`, a named one must still resolve at link. Splat false
symbols become casts (`(void *)0x…`). Function pointers use the callees' declared prototypes.

**Multi-TU carve**: one subsegment per TU at its 16-aligned start, each defined as above. A
carve can change a same-TU function's code (function-pointer initialisers, Q0552): retry with
every entry naming its function exactly as the asm does (no casts); if the text still differs,
keep that TU's run as its own asm `data` subsegment and list it blocked in ROADMAP
`## Static data` with the function and diff. A carve that changes a TU's `.bss` order or text
even with byte-identical data points to another TU: a hidden one (12-byte 16-align gaps in
both `.data` and `.bss`) or a data-only TU linked ahead (`.bss` is ordered by symbol number mod
256, Q1470).

**Game TU `.bss`** (a match needs a shared `lui` into objects the TU defines, Q1855): define the
objects at file scope in address order above every function and every extern of them (an earlier
extern reorders `.bss`), then place the object in `config/game/us-rodata.ld`:
`.game_bss_<tu> 0xADDR (NOLOAD) : SUBALIGN(16) { *<tu>.o(.bss) }` plus
`ASSERT(SIZEOF(.game_bss_<tu>) == N)`; interior labels resolve by the link's PROVIDE lines. Extent
proof in `docs/evidence/data-layout/<tu>_bss.md` (precedents game_20ae20, game_33990): previous TU's
last object end, next TU's first reference, every 16-aligned candidate start inside the run (a TU's
`.bss` is 16-aligned and size-padded to 16), then gate, `make expected`, `datadiff.py game`.

**Data inside `.text`** (a data subsegment between C text files, like `D_150A9C40`): a
data-only TU whose `.data` the linker script places at that text position:
`{ start: 0xOFF, type: .data, name: <dir>/<name>, linker_section_order: .text }`. The image
check covers bytes only; IDO's 16-aligned `.data` start and end pad must fit the neighbouring
text boundaries.

**Asset include** (pixel pools, compressed blobs; bytes stay out of git): a row
`seg name vram size width file` in `data_inc.us.txt`, `python3 tools/data_inc.py gen`
(`tools/dk make split` runs it), and in the owning `.c`:
`const u8 <name>[<size>] = {\n#include "<seg>/<name>.inc.c"\n};` (`u16`/`u32` for width 2/4;
drop `const` when the object is in `.data`). Never hand-convert asset bytes; a cfe size limit
means one include per object (already the default).

**Handwritten registration**: data whose only users are registered handwritten asm gets a
`handwritten_asm.json` key, its splat data file (`asm/us/data/<OFF>.data.s`), with a reason
naming the user. Check `data_owners.py` first: any C owner makes it a carve instead.

## 4. Gates

- Carves: the gate (SKILL.md). Neither objdiff nor fdiff gates `.data`; after a failed build,
  `python3 tools/datadiff.py <seg>` names the first differing object, symbol and bytes.
- C edits outside the yaml: `python3 tools/cwarn.py list --as <src> <copy>` adds no warning
  versus `python3 tools/cwarn.py list <src>`.
- Every landing: `tools/dk make expected` after it.

## 5. Parallelism

Carve agents: one per yaml file at a time, each in its own worktree (data-brief.md setup, its
own `.dkd`); they may run make/split there. A worker manages about four ranges. A read-only
scout can map the next range of a busy yaml. Brief: fill [data-brief.md](data-brief.md) into
`local://data-brief.md`.

## 6. Landing

`git cherry-pick` the worktree commit, then one lease:
`tools/dk --hold sh -c 'tools/dk make split && tools/restore_split_asm.sh <oldest base>'`,
`find src -name '*.c' -exec touch {} +`, the gate, `tools/dk make expected`. Parallel carves all
append to `data_inc.us.txt`: on a cherry-pick conflict keep both sides' rows. While other gates
run, land in ONE lease script (pick, split, restore, gate, `make expected`, revert on failure) run
as `tools/dk --hold <script path>`: never `--hold bash x.sh` (Windows `bash` is the WSL launcher,
drops `CONKER_LEASE`, and the script deadlocks on its own lease).

## 7. Close

Tick the ROADMAP `## Static data` line (blocked items with address, function and diff stay
listed), `tools/dk python3 tools/progress.py --readme` (the segment's Data % must rise), commit,
then a [run-log.md](run-log.md) row (SKILL.md §5).
