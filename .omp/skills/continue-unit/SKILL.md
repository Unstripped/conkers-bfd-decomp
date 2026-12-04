---
name: continue-unit
description: Run the next Conker "continue unit": one session that retires whatever decompilation or cleanup debt is cheapest next (unmatched functions, asm data, FAKE/goto/LAYOUT hacks, reviews, warnings, prototypes, func_/D_/unkXX names, magic case values), scored by the weighted debt of autoresearch.sh. Use when asked to continue, run the next unit, or drive the remaining work down.
---

# Conker continue unit

One unit = measure the debt, keep up to 6 subagent slots busy on the streams with the most debt,
merge each report the moment it lands, apply the queued names in one window at the close. AGENTS.md rules
always apply (matching build, no game data, build tools only via `tools/dk`). The gate: `tools/dk make -j4`
exits 0 and prints `build/game-integrated/us/conker.game.us.integrated.bin: OK`, then
`build/us/original-assets/conker.us.z64: OK`. This skill only allocates work; each stream's procedure
lives in its own skill and is followed unchanged:

|Stream|Debt (`tools/debt.py`)|Procedure|Worker|
|---|---|---|---|
|decomp|unmatched functions ×100, asm data bytes ×0.25|`skill://decomp-unit` §1–3 (`data.md` for data)|matching agents, `brief.md`|
|hack|FAKE ×20, goto ×20, LAYOUT ×10, proto-type ×10, open sites ×5|`skill://cleanup-unit` §2–5|`brief-hack.md`|
|polish|unreviewed ×5, cfe warnings ×5, protos mismatch ×5, uninit ×2|`skill://cleanup-unit` §2–5|`brief-polish.md`|
|types|blocked header items in `drafts/cleanup/pending.md`|`cleanup-unit/types-stream.md`|`TypesOwner`|
|names|func_ ×2, m2c names ×2, unkXX field refs ×1, D_ refs ×1, magic cases ×1|[names.md](names.md)|[names-brief.md](names-brief.md)|

Weights are the benchmark's (`autoresearch.sh`); `tools/debt.py` mirrors them. Read each referenced
file when its stream first gets a slot, and again after a context compaction.

## 0. Model

Use the model the user named for every worker spawn (none named: ask once, with the stream mix); fallback checks and
`--model` selectors: `skill://cleanup-unit` §0. A fast-model lead hits its per-turn request budget every ~3–10 files:
brief it for one batch per turn (one bundle, review set or window step, then report).

## 1. Measure

1. `git status` + `git log -3` (unexpected changes are the user's: never stage them). ok-fine:
   `list_projects` (repository = `git remote get-url origin`; project `conkers-bfd-decomp`),
   `search_concepts` for the files the ranking below names.
2. `bash autoresearch.sh` (full rebuild gate + both reports). It must exit 0: a non-matching
   tree is fixed first, nothing else runs. Note `METRIC debt=` as the unit's start.
3. `tools/dk make expected`; `uv run tools/clint.py compdb`; `uv run tools/protos.py gen --check`.
4. `uv run tools/debt.py --from .scratch/autoresearch/quality.json --progress .scratch/autoresearch/progress.json`
   prints the stream totals and the files holding the most debt; `--stream <s>` ranks one stream.
   Queues per stream: decomp `python3 tools/ledger.py rank`; hack `uv run tools/quality.py rank
   --limit 40`; polish `rank --polish`; types `drafts/cleanup/pending.md`; names `uv run tools/debt.py
   names` ([names.md](names.md)).

## 2. Names window (once per unit, at the close)

Renames touch many files and their carry is slow (3.5-5.6 h per window under contention), so a unit applies
names in ONE window at the close (§5 step 1), with no worker copy and no open types batch; until then
proposals are only checked and queued (§4), and lines a previous unit left in the queue wait too.

## 3. Slots (rolling, harness cap 6)

Allocate by debt, re-checked at every refill (a merge changes the numbers; `debt.py` on the stream's
own report is enough between full runs):
- decomp: unmatched functions or asm data > 0 → up to 4 slots, before everything else (decomp-unit §3 rounds, stop
  rule included). Alternate first passes and near-miss lever passes: after a file's first pass, run a near-miss pass
  (`uopt_trace`/`as1probe` diagnosis first; the lead applies every identified declaration/placement lever, then one
  agent per file group). 2026-12-02: near-miss passes matched 72 per 194 function slots, first passes 37/109; a
  function's 1st attempt in the unit matched 38%, its 2nd 29%; 34 of 111 matches needed a lead placement (30 windows).
  Re-tries without new diagnosis yield ~0: stop a file at its stop rule.
- types: 1 slot while `pending.md` has an unheld item or a names worker wrote a header request
  (mixed-meaning fields: union carve keeping the dominant old name, the dominant rename then goes
  through the close names window so the ledger carries).
- the rest split hack / names / polish in proportion to stream debt, at least 1 slot each for a
  stream with debt > 0 and an unexhausted queue item; a stream whose queue is all EXHAUSTED, held or
  blocked gets none, whatever its debt (names slots: one worker per record, per 3-7 neighbouring
  files' `D_`, or per file of `func_`).
- one src file in one slot at a time (types batches list theirs in `files.txt`): a lead takes a file only when no line
  of `.scratch/unit-<date>/holds.txt` names it, appends `<lead> <src> <agent>` (LF) before the copy is made and deletes
  it when the merge lands or the copy is dropped; names workers check out nothing. The decomp lead may run one
  hack-stream agent in its own pool (brief-hack.md, merge_record), sharing the holds. A lead without the task tool
  writes briefs; the director spawns them as sibling sessions and relays the reports.
Refill a slot the moment its worker reports and its merge lands; nothing waits for the slowest worker. Round reports
count matches from git (`GLOBAL_ASM` pragmas removed since the unit start), never by adding to an earlier report's
total (2026-12-03: 55 reported, 48 landed). Names yield ends once every file has had a reader (leftovers: held items, macro uses, rulings).
- hack: first every open `uv run tools/fakehunt.py hits` line (one apply item per function: the worker
  diffs the hit against src, merges through `merge_record`, records `diagnose fixed note="fakehunt
  <recipe|remove|plain> hit <path>"`; a ZERO-PERMUTE dir goes to a worker that rewrites the permuter
  output into readable C), then `rank` top to bottom (`next=retry` included). Run `uv run tools/fakehunt.py
  run` (`--parallel 3 -j 2`) only while no merge is expected: a `--stages recipes` pass at unit start, `--stages
  as1,permute` between units; never during merges (its scans hold shared dk locks that stall each merge's
  `make expected`). A pure respelling lever still goes into `tools/variants.py` as a recipe, not into a
  dispatch. Check a lever's precondition on the target asm before dispatch (Q1594/Q1595/Q1597/Q1598/
  Q1599/Q1602 list why transferred levers fail). `// LAYOUT:` lines are not sites.
- knowledge filing reopens the named functions' OTHER sites (rungs from earlier units go stale). File
  the queue while the workers that produced it are idle, run `quality.py status | grep OPEN`, and send
  each reopened site to the worker that already holds its function's traces (`write agent://<id>`):
  ledger-only follow-up with `new="re-checked against Q...: ..."`. Do it mid-unit, not only at the
  close: findings filed at the close stale functions no slot can re-measure any more.
- polish: uninit reads are almost all original control flow; no slots for them without a
  function-specific reason. While hack is EXHAUSTED, `drafts/cleanup/pending.md`'s polish follow-ups (cast
  drops, file-local macros, view/type retypes) are the cheap remaining work: one bundle each, its brief
  re-checked against the tree first; before any retype the worker simulates reach and staleness
  (`quality.py` `Scope.closure` plus carry's carve logic) and stops when the stale cost buys no debt.

## 4. Merge and record

Per stream, exactly as its skill says: decomp `skill://decomp-unit/merge.md` + `ledger.py record`;
hack/polish/types `skill://cleanup-unit` §5 (`tools/merge_record.py`, `MERGE_RECORD_OK`); names
proposals are not merged: check each against [names.md](names.md) "Check" and append accepted ones to
the queue as reports land; `tools/names_window.py` applies the whole queue once, in the close window
(§2). A types batch whose sites move to new members stales those functions' reviews (carry: `not a pure rename`):
one ledger-only re-review worker records them before the next window. Every commit passes the gate; a merged file's
net hacks and cfe warnings never rise. Gate lock: every merge_gate, merge_record, config window, carry, knowledge filing,
queue-file and build-input commit runs as one script of the lead's ONE serial queue under `.scratch/gate.lock` (`mkdir`,
plus an `owner` line). A lead waiting for it holds `.scratch/gate.wait/<lead>`, deleted once it has the lock; after each
script the holder releases when another lead's wait file exists and re-queues only once that file is gone (never wait on it
while your own exists: deadlock). `tools/gate_queue.sh <lead> <queue>` does this detached (async bash, `timeout: 0`; a
deadline killed merge_record mid-sweep); each script restores its src/config on failure, and the queue stops on build inputs
left modified or a new `gen --check` header (a polling waiter without wait files lost the lock for 2-7 h per item).
Workers' shared dk jobs (variants, permute, as1probe) stall `make expected`: expected, never kill them; one permuter run
per worker. The close window needs no worker copy anywhere and no open types batch (a copy before a rename conflicts).
`[type]`/`[local]` queue lines have no names_window mode: snapshot, edit, `protos.py gen`,
`merge_gate.sh --commit ... --stage <headers> - - <srcs>`, then `carry` (typedef and record renames
carry). A carry gap is a worker-sized tooling fix (patch handed over, applied by the lead in a quiet
window), not a lead re-review. `carry` compares REV with the LIVE tree and restamps to it: run it only
while no merge lands in the carried files, over a run of window commits earliest REV first, and never
switch carry tools inside such a span (ok-fine `notes/quality-carry-gotchas`).
Uncommitted placement/carve edits (`config/game/us-rodata.ld`, `config/data/us.json`, `scripts/split_game_rodata.py`,
`Makefile`) break every concurrent `make expected`: each lever is a script (decomp-unit merge.md) that runs only inside
its match's gate-lock script, which commits it with the match or restores it.

## 5. Close (user asks to stop, or every stream's queue is empty/exhausted/held)

1. No new dispatches; merge what lands. Once every worker is idle and the types slot has reported "types done" (a types
   batch restales the reviews a carry stamps), each lead runs its part in this order, each step a gate-lock script: the
   placement windows and carves the rounds left; `quality.py carry --rev <unit start>` over every file a match merge
   touched (a match stales every review in its file; carry pairs functions by address; `tools/restore_split_asm.sh
   <unit start>` first; a TU merge adds `--merged-from OLD.c` per old file; a split's new file reports `not at HEAD under
   its address`, harmless without a prior review), plus `--rev <merge>` for cleanup reviews a later match in the same file
   staled; ledger-only re-review workers (no copies) for stale reviews the carry skips, `review nohit` only (a view queued
   in `pending.md`: `views=<n> left` citing it; a needed edit leaves the function stale and its finding in `pending.md`;
   `blocked` is for another stream's deliverable); the knowledge queue (drafting workers per finding range write manifest,
   bodies and an `entries.py` that resolves merge commits from worker tags at filing, validated in a scratch store after
   the previous range's `apply.sh`; filed in order); a ledger check (every function whose pragma left `src/` since the
   start has a `matched` record); the drafts/ledger commit. Then, with no copy held, the single names window (§2: the whole
   queue, in 2–3 detached runs if large), then cleanup-unit §6 steps 2, 4, 5 (carry, ROADMAP `## Code quality` row, `sessions.md` row).
2. `bash autoresearch.sh` again: start → end debt and each stream's delta in one [run-log.md](run-log.md) row (last ~10
   kept); FAKE rises when matches keep honest tags and cleanup tags pre-existing steers: read hack from sites open.
3. Fold procedure lessons into their owning file (this skill for allocation, stream skills for their procedure) within
   the size caps (SKILL.md and references ≤ 150 lines, briefs ≤ 180); commit `continue-unit skill: <what changed>`.

## Invariants

- `src/` and `include/` change only through the gates (merge_gate / merge_record, the names window).
- Never trade one stream's debt for another's: a rename that adds a cast, a hack fix that adds a
  warning, a carve that unreviews 100 functions without measuring (types-stream.md) all count.
- Never game the score: names describe confirmed behaviour (no `field_0x10`, `padXX`, `data_XXXX`),
  a `// FAKE` tag goes only with its steer, counters and weights are not edited to move the number.
