# Merge, gate, commit (SKILL.md §3)

## Merge + gate

```sh
python3 tools/drafts.py collect && git diff drafts/      # restore any draft collect replaced
tools/merge_gate.sh --commit "<Seg>: match N/T <file> functions" [--stage <path>]... .scratch/<A> <its base commit> <src> ...
```

- It runs `merge_drafts.py merge --base` per file here, then builds in its gate worktree (`.scratch/gate`, own dkd
  container): HEAD + exactly the given src files + `--stage` paths, `tools/dk make -j4` (`GATE_OK`: exit 0 and both
  gate lines), each file's `NON_MATCHING` side; after `GATE_OK` it deletes the newly matched functions' drafts and
  commits exactly the src files, their functions' drafts (`unit_check.py drafts`) and each `--stage` path. Gates
  serialise on the gate tree's lease, never on agents. This checkout's `build/` is not refreshed: `tools/dk make
  -j4` at unit end. Read the output for `GATE_OK` / `COMMITTED`.
- First use builds the gate tree (worktree, submodules, ROM copy, `tools/dk make setup
  BASEROM=roms/baserom.us.z64`: ~15 min, log `.scratch/gate/.scratch/setup.log`). It re-splits
  itself after a splat config or symbol file change; a modified `config/roms.json` fails the gate.
- `--stage` every file outside the given `src` files the merged build depends on (a header a unify
  agent extended, a symbol file, a splat config, a rodata placement): the gate tree has only HEAD
  plus what you pass, so a missing one fails the gate instead of the later commit.
- The copy argument is a DIRECTORY holding `<f>.c`. An agent's HEAD-based file (`<f>_head.c`, built
  against current `src`) goes to `.scratch/<A>H/<f>.c` with its base, or, when `src` is unchanged
  since, `cp` it over `src` and gate `- - <src>`.
- Several reports' matches without placement work: one batch gate. Per file `merge_drafts.py merge --base <its copy's
  base> <src> <copy>` (exit 0, 3, or 1 with only `FAILED: Relocations mismatch`), then `uv run tools/protos.py gen`
  from the MERGED src (a header made from a copy on an older base drops the prototypes merged since: game_B4080.h,
  9b59b897 → b71477ac), then one `merge_gate.sh --commit MSG --stage <their headers> - - <srcs>`; record each task.
- Track full and shape scores: keep structural gains despite a worse full score, reject backend-scan
  gains from deleting required definitions; count instructions apart from relocations (`deadsweep`'s `n`
  is no code-length check; its score 0 still needs whole-file `fdiff.sh`, Q1651). After a reduced-TU zero
  or explained symbol/addend-only differences, confirm the C is UNPARKED, whole-file `fdiff.sh`, then gate
  (reduced TUs omit later data definitions). `vanished` counts both park branches: compare old/new object
  text symbols before treating a drop as deletion.
- Never pipe a merge or gate into `tail`/`grep` and chain `&& git commit`: the pipe hides the exit status, so a
  conflict (src untouched) or a red build gets committed. Without `--commit`, commit only after reading `GATE_OK`;
  `--stage` is parsed only after `--commit MSG`. A bare `merge_drafts.py merge --base REV <src> .scratch/<A>/<f>.c`
  (the copy's FILE path) goes inside `sh -c '...; echo "exit $?"'` (`set -e` otherwise aborts silently after merge
  wrote `src`). Gates run as gate-lock scripts (continue-unit §4: detached, no deadline), never from the eval kernel.
- `--base` is the commit the copy started from. A second pass in the SAME copy merges with the commit
  that merged its first pass; a copy rebuilt from a later `src` uses the commit whose file differs
  least from it (`git show <c>:<file> | diff - copy`). A wrong base reverts everything committed
  since or gives blank-line-only conflicts (take `src` for blank lines/pragmas, the copy for its new
  function). The blank line before a pragma matters at the file tail (`unit_check.py pragma-tail`);
  mid-file pragmas right after `}` build fine.
- Never run the gate on a file another agent (the namer) edits in place: merge rewrites `src` (pruning).
- The gate is the final check, not proof that C was unparked: check the active branch and its fdiff
  first. Per-file TEXT OK alone can hide a `.rodata` shift or swapped externs.
- A zero-yield copy is merged only for its parks: when one moved up a stage, replaced a
  non-equivalent park, or its declarations live only in the copy (drafts hold the function alone).
  Merge prunes unused declarations; a DIRECT-mode file needs a manual `git diff` look.
- Merge a match only when it lowers debt: each kept FAKE/goto costs 20 (LAYOUT, proto-type 10) against 100
  per function matched; a match whose steers cost that much or more (func_1507E2B0: six FAKEs) stays a stage-6 draft.
- An agent that made `void f(void);` unprototyped (`void f();`, allowed by the brief) must leave
  every C caller in the file matching: the gate checks it.
- `drafts/` is the only place in-progress C survives a session; collect before every gate. `git diff
  drafts/` after collect: restore only a note that an OLDER `.scratch/*_best.c` replaced; a draft an
  agent saved with `drafts.py save` is newer, keep it.
- An agent asking for a shared prototype change (`s32` → `u8` param so a constant is not shared,
  `s16` → `s32` so a register arg is not re-extended): apply it in `src` yourself,
  `tools/objdiff.sh` the file, gate, then message every running agent on that file.
- A file created by a mid-unit TU split has no `expected/` object: `snapshot` it, gate with `touch` +
  `tools/dk make -j4`, commit by hand, then `tools/dk make expected`.
- A match owning `.rodata`/`.data` (C literals, a `switch` table, an initialised function-local static) needs a
  reviewed INFO placement in `config/<seg>/us-rodata.ld` (evidence note in `docs/evidence/data-layout/`), its owner in
  `config/data/us.json` and, for a discontiguous pool, a `scripts/split_game_rodata.py` `LAYOUTS` range + Makefile
  `GAME_SPLIT_RODATA_OBJS` (shifted ranges: `tests/test_data_boundaries.py`). A window worker (no src edits) writes it as
  `c<file>_cfg.py` and dry-runs it on a scratch tree; the match's gate script applies it, merges src by hand, gates with
  `--stage` per edited file, records the task after `COMMITTED` (before, it reads `attempted`), restores on failure.

## When a merge fails

- `merge` writes `src` even when the result does not compile (only textual conflicts leave it untouched). Never
  re-merge the same copy and never `git checkout` the file to retry: fix the printed clash in `src`, then
  `tools/merge_gate.sh - - <src>` (merge with no copies: re-prunes, re-checks, gates). To restart a failed merge,
  restore the pre-merge state you verified (your own `cp`, or HEAD only when `git diff` shows no uncommitted work); a
  gate-lock script does that itself on any non-zero exit, so the next queued gate starts from HEAD.
- A gate line missing after a merge whose objdiff passed means some bytes differ (a bare unparked C
  function, or a non-match such as swapped `mul.s` operands in a "reloc-only" paste);
  `python3 tools/datadiff.py <seg>` names the first differing range, object and symbol. Check the
  merged file for a function that lost its `#ifdef NON_MATCHING` block. Before restoring, `git diff`
  the file and `cp` it aside; then restore and take only real matches (`drafts.py paste`).
- A multi-file gate stops at the first failing file: the later files' copies were never merged.
  After fixing, re-gate those files WITH the copy and its base (`- -` merges nothing: their matches
  get silently dropped and found only via `left`).
- Declaration clashes (cfe "redeclaration", "prototype and non-prototype"):
  - keep the declaration that already matches in `src` (or the definition), delete the other, cast
    at the newer call sites; never change a prototype a matched caller relies on. If the kept
    prototype changes the other agent's code, adapt that function's local types (`u8 sel` not `s32 sel`);
  - one global with two struct types: keep the wider struct (indexed with the right stride),
    `typedef` the other name to it or delete it and adapt users; scalar vs array: keep the array;
    one agent's `extern void *G;` above another's `extern T *G;`: make the first `extern struct T *G;`
    and give `T`'s typedef that tag;
  - two callers with different prototypes for one cross-file callee: pick the one consistent with
    the callee's asm (an int `a3` is homed with `sw`, an f32 goes through `mtc1`); keep a needed
    extra argument via an unprototyped declaration (`void f();`);
  - K&R caller vs prototyped callee in one TU: revert one side to its `GLOBAL_ASM` line, save its
    draft with the clash in the note, give both to one next-round agent;
  - move a declaration above its first user when a pasted function needs it earlier;
  - an early prototype (another agent's range) disagreeing with a later definition (the most common
    clash): give the prototype the definition's types; a typedef'd struct param needs a forward
    `struct Tag;` line before the prototype.
  Name every unified type in later tasks' `context` (and `local://findings.md`).
- Conflict with an empty `src` side and a copy side starting with a stale pragma (a sibling matched
  the function above): take the copy side minus that pragma, `cp` it to `src`, gate `- -`.
- Per-agent types on a fresh unseeded file: one unify agent per file right after round 1 (PRIVATE
  COPY, merged like a round): one struct per object in a shared header (additive only), one top
  declaration block. Two files on one header: serialize their unify agents, start round 2 of the
  first at once. File-local clash: copy the merged (non-compiling) `src` to `.scratch/Unify<F>/`,
  `git checkout` the src file, give the agent that copy; `cp` its result into `src` if unchanged
  since. A clashing agent still running keeps working from ITS OWN copy and merges with `--base`.
- `include/` is live: a unify agent adding an `extern` there breaks running copies that declare that
  global; message each affected agent (one by one) with the new type names.
- A merge whose check prints `FAILED` although the agent's copy passed: the unified declarations
  changed another function's code; `objdump -dr` both objects and diff first.
- A merged object without the file's `GLOBAL_ASM` functions (`FAILED: Relocations mismatch`, then
  link errors for every asm function): `touch` the file and rebuild before reading anything into it.
- Undefined reference to a function of a just-merged file: `python3 tools/unit_check.py pragma-tail
  <src>` (a last pragma directly after `}` or a missing trailing newline dropped that function).

## Parked NON_MATCHING blocks

- Declarations inside a parked block vanish from the matching build: matched code below then gets
  K&R promotion (f32 args passed as doubles). Keep one declaration outside the blocks and cast at
  parked call sites; the gate's `--non-matching` compile catches clashes. A function matched after a
  park declaring the same globals with other types fails only that compile: hoist the matched code's
  declarations above the park, delete the park's copies, cast inside it (the park's agent does it).
- A parked definition with a prototype rejects parked callers passing extra args: write it K&R-style
  (`void f(a, b) T *a; s32 b; {`) so the file's `void f();` accepts both. A park calling a matched
  ANSI callee with extra args (stale `a2`/`a3` in the asm): drop them.
- A stray prototype of X inside another function's parked block makes `permute.py`/`uopt_trace.sh`
  treat X as parked. Park stage-6 drafts yourself when an agent did not: paste into the parked form,
  `tools/fdiff.sh --non-matching <src> <src>`, `tools/objdiff.sh <src>`, gate.

## "Reloc-only" and paste candidates

Treat every "text-identical, reloc only" report or parked claim as a paste candidate: `python3 tools/drafts.py
paste <seg> FUNC` (replaces its pragma or park with the draft), then `tools/merge_gate.sh - - <src>` (prunes
duplicated declarations) lets the gate decide. Usual harmless causes: raw address constants vs `D_` symbols, own
late_rodata as `.rodata+off`, jump-table relocations, `D_x+4` vs splat's `D_x4` label, a loop bound as `D_x+0x80` vs
splat's next label, a split label of a real object (`D_800CC2E8` = `actors+0x18`; `fdiff --reloc-ok` RELOC-EQUIV), a
`%hi/%lo` pair for a plain constant (`.text content mismatch` in fdiff although the image matches); a reference to a
fake symbol (`D_80004000`: no object there) is not harmless: keep it a draft. On a failed gate it was not reloc-only:
`python3 tools/datadiff.py <seg>`, objdump the function (found: a store two slots early, swapped delay-slot constants,
a short view struct, a spill slot 4 bytes off, an `extern f64` that must be a literal). Fix or revert and correct the
draft note. A draft saved with its own head (`#include`, externs typed unlike the file's) pastes clashing
declarations: replace the function with the agent copy's body instead. A text-identical draft needing declarations
reconciled across the file goes to a short integration agent. Code matching but rodata padding differing = hidden TU
([split.md](split.md)). Before accepting dead-read codegen hints, prove every evaluated access is initialized in C
(short-circuit paths too), then smoke the input boundaries; a gate match alone proves nothing here.
