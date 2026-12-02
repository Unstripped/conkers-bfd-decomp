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

Use the model the user named for every worker spawn (none named: ask once, with the stream mix).
Fallback checks and `--model` selectors: `skill://cleanup-unit` §0.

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
- decomp: unmatched functions or asm data > 0 → up to 4 slots, before everything else (decomp-unit
  §3 rounds, stop rule included). Alternate first passes and near-miss lever passes: after a file's
  first pass, run a near-miss pass (`uopt_trace`/`as1probe` diagnosis first; the lead applies every
  identified declaration/placement lever: prototypes, literal/jtbl placements, carves; then one
  agent per file group). Near-miss passes matched 11/18, 14/27, then 9/18 (2026-12-01, on the same unit's first-pass
  drafts); first passes on Conker-only files ~29/35, then 28/69 as the queue reached 100-160-insn functions; re-tries
  without that diagnosis yield ~0: stop a file at its stop rule.
- types: 1 slot while `pending.md` has an unheld item or a names worker wrote a header request
  (mixed-meaning fields: union carve keeping the dominant old name, the dominant rename then goes
  through the close names window so the ledger carries).
- the rest split hack / names / polish in proportion to stream debt, at least 1 slot each for a
  stream with debt > 0 and an unexhausted queue item; a stream whose queue is all EXHAUSTED, held or
  blocked gets none, whatever its debt (names slots: one worker per record, per 3-7 neighbouring
  files' `D_`, or per file of `func_`).
- one src file in one slot at a time (types batches list theirs in `files.txt`); concurrent leads announce their
  src files and wait for the director's ack before taking a new one; names workers check out nothing. The decomp
  lead may run one hack-stream agent in its own pool (brief-hack.md, merge_record), sharing the holds. A lead
  without the task tool writes briefs; the director spawns them as sibling sessions and relays the reports.
Refill a slot the moment its worker reports and its merge lands; nothing waits for the slowest worker.
Names yield ends once every file has had a reader (leftovers: held items, macro uses, rulings).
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
net hacks and cfe warnings never rise. One `merge_record` at a time (concurrent runs race on `git add
drafts/quality`): with two leads the director passes the token (`MR FREE` / `MR DONE`), each holder runs its
queued merge_records back to back, then releases. Workers' shared dk jobs (variants, permute, as1probe) stall
`make expected`: expected, never kill them; one permuter run per worker. The close window needs no worker
copy anywhere and no open types batch (a copy taken before a rename conflicts with it).
`[type]`/`[local]` queue lines have no names_window mode: snapshot, edit, `protos.py gen`,
`merge_gate.sh --commit ... --stage <headers> - - <srcs>`, then `carry` (typedef and record renames
carry). A carry gap is a worker-sized tooling fix (patch handed over, applied by the lead in a quiet
window), not a lead re-review. `carry` compares REV with the LIVE tree and restamps to it: run it only
while no merge lands in the carried files, over a run of window commits earliest REV first, and never
switch carry tools inside such a span (ok-fine `notes/quality-carry-gotchas`).
The lead commits build inputs (`include/proto` regenerations, headers, configs) only while no gate
runs: a build-input commit during a gate ends it `COMMIT_FAILED: HEAD moved during the gate`
(re-run that merge_record whole). Uncommitted placement/carve edits (`config/game/us-rodata.ld`,
`config/data/us.json`, `scripts/split_game_rodata.py`, `Makefile`) break every concurrent merge_record's
`make expected`: script each lever, batch a round's levers into one config window the director grants
between merge_records (one `merge_gate.sh` staging config + docs for all the matches, then `WINDOW DONE`).
The window script runs only on that explicit grant, its steps in sequence in one script: never let it detect
merge_records itself (`pgrep` waits fail on Windows/dk; the 2026-11-30b MR4 incident).

## 5. Close (user asks to stop, or every stream's queue is empty/exhausted/held)

1. No new dispatches; merge what lands. Once every worker is idle, in this order: carves the matching
   rounds left (TU/data splits re-split and touch yaml/symbol files), then `quality.py carry --rev <unit start>`
   over every file a match merge touched (a match changes its file's top level, so every review there goes
   stale; carry pairs functions by address since a0edbc0e; `asm/` must hold the start's pragmas:
   `tools/restore_split_asm.sh <unit start>` first; a TU merge adds `--merged-from OLD.c` per old file; a split's
   new file reports `not at HEAD under its address`, harmless when `quality.py status` shows no prior review),
   plus `--rev <merge>` for cleanup reviews a later match in the same file staled, then the unit's single names window
   (§2: the whole queue, split into 2–3 detached `names_window.py` runs if large), then cleanup-unit §6 steps 2–5 (carry, knowledge
   queue, ROADMAP `## Code quality` row from `quality.py report`, `sessions.md` row). Stale reviews the carry skips:
   ledger-only re-review workers (no copies) record `review nohit` only; a function whose fix needs an edit stays
   stale for polish (`blocked` is for another stream's deliverable). Knowledge: one drafting worker per finding range
   writes a manifest + bodies validated in a scratch store (`quirks.py --root`); the lead files them in order.
2. `bash autoresearch.sh` again: record start → end debt and each stream's delta in one row of
   [run-log.md](run-log.md) (keep the last ~10). FAKE rises when matches keep honest tags and cleanup tags
   pre-existing steers: read hack progress from sites open.
3. Fold procedure lessons into the file that owns them (this skill for allocation; the stream skills
   for their own procedure), within the size caps (SKILL.md and references ≤ 150 lines, briefs ≤ 180);
   commit `continue-unit skill: <what changed>`.

## Invariants

- `src/` and `include/` change only through the gates (merge_gate / merge_record, the names window).
- Never trade one stream's debt for another's: a rename that adds a cast, a hack fix that adds a
  warning, a carve that unreviews 100 functions without measuring (types-stream.md) all count.
- Never game the score: names describe confirmed behaviour (no `field_0x10`, `padXX`, `data_XXXX`),
  a `// FAKE` tag goes only with its steer, counters and weights are not edited to move the number.
