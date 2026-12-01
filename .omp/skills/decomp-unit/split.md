# Pick and split a unit (SKILL.md §1–2)

Commands below run on the host unless prefixed `tools/dk`. `tools/unit_check.py` and
`tools/rodata_owners.py` read the all-asm reference split (`reference/game/us/asm` for game,
`reference/us/asm` for main and debugger; files named by segment offset), which
`tools/dk make split` regenerates whole: they describe the original however much of a range
is C already, so no throwaway worktree is needed. A `<file>` argument is a C unit (its
`GLOBAL_ASM` `.s` files) or an asm file (reference split or splat `asm/`).

## Pick

- Order (ROADMAP `## Remaining functions`): every game range and most main and debugger
  ranges are C units; a unit is matching rounds on the `GLOBAL_ASM` functions of one file
  group or subsystem (`python3 tools/unit_check.py left <src>...`,
  `python3 tools/ledger.py rank --file <src>...`). Revisits of old stage-1–4 drafts pay off
  once many units of new findings have landed: rank them.
- The asm ranges still to convert are the `[0xOFF, asm]` entries of `config/profiles/us.yaml`
  (main, debugger) not registered in `handwritten_asm.json`.
- A subsystem is a set of files. Find them from what the already-named functions call and
  from the globals a file references most
  (`grep -oE '%hi\(D_[0-9A-F]+\)' <asm file> | sort | uniq -c`).
- Size: `python3 tools/unit_check.py count <seg>` (every C unit of the segment still holding
  `GLOBAL_ASM` functions) or `count <seg> <file>...`.
- Hand-written asm is not IDO C: `python3 tools/unit_check.py handasm <seg> <file>...` must
  print 0 (64-bit ops, `$k0`/`$k1`), yet 64-bit ops alone do not qualify: IDO `-mips3` C reproduces them (ledger `blocked: mips3 TU
  candidate`); register only instructions `-mips2` cannot emit (trapping add/sub/addi/neg, syscall). It misses 64-bit-free hand asm: entries without a
  prologue using unsaved `$s`/`$f` state and `j` into `alabel`s, or one function falling
  into the next. Such a range stays asm: register its asm file in `handwritten_asm.json`
  (`{path: reason}`, the reason naming the evidence).
- `python3 tools/unit_check.py boundaries <seg> <file>...` before the split: `falls into` is
  hand-written fall-through or a spimdisasm split at a continuation label (the "function"
  starts mid-body, e.g. in a `jal` delay slot: give the real function `size:` in the
  segment's symbol file); `trailing nops` after a `jr` is TU padding, a hidden TU at the next
  function.
- A `.word` run splat labels `func_` (a table in `.text`) gets its own `[0xOFF, asm]`
  subsegment.
- Compiler: every C unit builds with IDO 5.3 `-O2 -g3 -mips2`; the only per-file variant is
  a `/* CONKER_COMPILE_WITHOUT: -g3 */` line (`scripts/compile_c.py`). When several agents
  report the same "no source form changes it" code-generation pattern, send one agent to
  test that directive on the file instead of more source variants.

## TU boundaries (before round 1)

Hidden TUs found only after round 1 cost a re-split while agents run; settle them now.
TU starts are 16-byte aligned in game and main, 8-byte aligned in debugger.
- `python3 tools/rodata_owners.py <seg>` lists each run of data/rodata labels with its owning
  text file and kinds. Inside one file, a string/word run after doubles/jump tables, or a
  `(TU end pad after <label> ...)` flag, marks a TU end: IDO pads every object's rodata to
  16 bytes. Grep the reference split for the padded label to find its owner function.
- Game rodata and data sit outside the code image (`D_800…` labels of the separately linked
  game data), so `rodata_owners.py game` sees almost none: for game, compare per function
  the min/max `D_800…` address it references; monotonic, non-straddling ranges mean real TUs.
- Not every pad flag is a TU end: a flag where the file's late_rodata (floats, jump tables)
  starts after its own const tables is the `.rodata`/late_rodata edge inside one TU when
  functions on both sides use labels on both sides. Check with the same per-function
  min/max rodata-address listing.
- Place the text boundary at an aligned function start between the owners' functions
  (nop padding only at file ends). When several aligned starts qualify, narrow in order:
  1. BSS clusters the functions touch;
  2. an aligned `.data` object whose users all lie in the later TU (an upper bound: the
     TU starts at or before its first user);
  3. rodata/data users or padding between the candidates.
  If nothing separates them, the choice is layout-neutral: take the first aligned start after
  the last first-TU data/rodata user and say so in the yaml comment.
- Shared globals only rank candidates; they are not proof. Neither are callers passing a narrow
  parameter unnarrowed when it travels on the stack: callers never narrow stack arguments (Q2011;
  the 2026-11-29b game_1CFE10 split cited that, Q1837 corrected 2026-11-30).
- A data pad after one nonzero float and two zero words may be a 3-float struct or a scalar
  plus 8-byte TU padding: record the choice as tentative in ROADMAP and re-check when a
  function in that range matches.
- Unreferenced strings ending exactly where a file's first rodata label starts belong to
  that file's TU.
- Hidden TUs found only by matching: a function ending in an endless loop whose count is off
  by tail nops (IDO's `.align 5` is relative to the .o start), or a text-identical match whose
  `.rodata` refs all sit 4 bytes off. Split it like any other TU (below), mid-unit: under one
  lease with `tools/restore_split_asm.sh` (SKILL.md §4).
- Own `.data`/`.bss`/`.rodata`: a single-`lui` u64 store, one `lui at` shared by stores to
  `sym`/`sym+2`, an extern f64 that must be a hoisted literal, or an old note "needs TU
  BSS/data" means the TU defines that object. That is data-unit work ([data.md](data.md));
  record the function `blocked` with the object in its note.
- Before another scheduling search, inspect data relocations referencing the target function
  and include its owned callback initializers in the whole-TU comparison (Q0552).
- An interior `.data` carve is not a TU boundary: preserve both fragment lengths and linker
  subalignment, then gate the full ROM rather than importing unrelated asset bytes.

## Hidden empty functions

`python3 tools/unit_check.py empty-funcs <seg> <file>...` prints `owner func_ADDR` for each
unsymbolised `jr $ra; nop` merged into a preceding function (owner == address: already
symbolised). At a file start write them as `void func_ADDR(void) {\n}` in the seeded stub;
after another function, first add `func_ADDR = 0xADDR; // type:func` to the segment's symbol
file (`config/symbols/us.txt` main/debugger, `config/symbols/game-us.txt` game) so the split
gives each its own `.s`, then replace that pragma with the same C body at split time. List
them in the brief.

## Split

1. Settle every TU range of the asm range (above).
2. In the segment's splat yaml (`config/profiles/us.yaml` for main and debugger,
   `config/game/us.yaml` for game) replace `[0xOFF, asm]` with one `[0xOFF, c, <dir>/<name>]`
   per TU start (a hidden TU inside a C unit: a new `c` entry at its start). Name it like
   its yaml neighbours (`main/init_<OFF>`).
3. Per new file:
   `python3 tools/unit_check.py skeleton --seg <seg> --src src/<dir>/<name>.c --start 0xVRAM --end 0xVRAM`
   lists the reference functions in `[start, end)` and writes the `GLOBAL_ASM` skeleton
   (`#include "types.h"`, plus `game_functions.h` for game) when the file does not exist.
   A hidden TU leaving an existing unit: move that range's matched C, its drafts' notes and
   declarations with it; delete its pragmas from the old file.
4. `tools/dk make split` (splat output, references and every `GLOBAL_ASM` body), then
   `find src -name '*.c' -exec touch {} +`.
5. The gate (SKILL.md). A main range that fails it as mixed C stays asm: revert its yaml
   line, `tools/dk make split`, and record `<unit>: kept asm: <first failing line>` in
   ROADMAP. Precedent: `main/init_3C40`, `init_A420`, `init_B1B0` and `init_EB00` went from
   asm to mixed C units and passed both gates.
6. `tools/dk make expected`; commit `<Seg>: split <files> as C units (GLOBAL_ASM baseline)`
   alone, before any matching.

- An unreferenced late_rodata float (owner `-` in `rodata_owners.py`) that splat emitted as
  `.rodata`: fix in the symbol file (`type:f32 force_migration:True function_owner:<func>`;
  `python3 tools/quirks.py search late_rodata force_migration`).
- After any symbol fix: delete the still-unedited skeletons, re-split, re-run `skeleton`,
  then touch (make does not rebuild objects whose asm changed).

## Tiny blocks

asm-processor rejects a `GLOBAL_ASM` block below its minimum instruction count for these
flags (`too short .text block`) and asm-only data blocks (`.text block without an initial
glabel`). Before the first build:
- a `jr $ra; nop; jr $ra; nop` tail after a non-void leaf is that leaf's dead tail: delete
  the symbol, give the leaf its full `size:`;
- genuinely tiny functions: write them as C at split time;
- `.word` runs with RSP opcodes (`mtc0`, `jal` into IMEM) are microcode: carve them into
  their own `asm` subsegment.

## Seed the stubs

In every new or still mostly `GLOBAL_ASM` file, below its includes: the file family's hot
externs with ONE agreed type, including hot array/struct globals with a full struct.
Unseeded, every round-1 copy declares them with its own type and each merge after the first
clashes. Commit the seeded stubs, then snapshot. Skip seeding only when each file gets
exactly one agent. Two files sharing a command/state struct or a dispatch table: move the
struct into `include/<subsystem>.h` before round 1 and list the table's entries with their
signature in the brief. Game prototypes live in `include/game_functions.h`.
