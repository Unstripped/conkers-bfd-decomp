---
name: decomp-unit
description: Orchestrate one unit of Conker matching-decompilation work (prepare a unit as C, parallel matching rounds, naming, ROADMAP, ok-fine) with subagents. Use when asked to "orchestrate the next unit of work" on this decomp.
---

# Conker decompilation unit

One unit = pick the next file group or subsystem, make it C, match as many functions as the
rounds yield, name them, record status. AGENTS.md rules always apply (matching build, no game
data, build tools only via `tools/dk`). This skill is the procedure; IDO/compiler facts live in
`knowledge/ido/` (`python3 tools/quirks.py`), the matching method in AGENTS.md "Decompiling a function".
The gate: `tools/dk make -j4` exits 0 and prints `build/game-integrated/us/conker.game.us.integrated.bin: OK`,
then `build/us/original-assets/conker.us.z64: OK`. `<src>` = a C unit of `python3 tools/project.py
sources`; `<seg>` = `main`, `debugger` or `game` (`python3 tools/project.py seg <src>`).

Read each file when its phase starts (`skill://decomp-unit/<file>`), and again after a compaction:

|File|Read when|
|---|---|
|[split.md](split.md)|§1–2: choosing files, TU boundaries, empty functions, asm range → C, stub seeding|
|[dispatch.md](dispatch.md)|§3: before the first dispatch; list sizes, rolling dispatch, report checks, stop rule|
|[brief.md](brief.md)|§3: fill into `local://brief.md` for matching agents|
|[merge.md](merge.md)|§3: before the first merge and on every failed merge or gate|
|[namer-brief.md](namer-brief.md)|§4: fill for the naming agent|
|[troubleshooting.md](troubleshooting.md)|usage limits, crashes, missing `.s` files, gates failing in a row, Docker disk, tool quirks|
|[run-log.md](run-log.md)|sizing lists; §5 appends a row|
|[data.md](data.md), [data-brief.md](data-brief.md)|§1: a data unit (every function is matched): procedure; fill the brief into local://data-brief.md|

## 0. Ingest

1. ok-fine (architecture only): `list_projects` with `repository` = `git remote get-url origin`
   (project `conkers-bfd-decomp`); read `architecture/source-units` and the chosen subsystem's
   concept (`search_concepts`). IDO/compiler knowledge is not in ok-fine: run `python3 tools/quirks.py`
   (`func`, `search --symptom`) whenever you pick functions, write an agent's next step, fix a
   split symbol, or file quirks in §4.
2. `ROADMAP.md` `## Remaining functions`; `git status` (unexpected changes are the user's: never stage them).
3. `find src -name '*.c' -exec touch {} +`, then the gate (make has no header deps: an `include/`
   retype can leave stale objects hiding broken C); `tools/dk make progress` for the starting numbers.

## 1. Pick the unit ([split.md](split.md))

Every function is matched: a unit is a data unit ([data.md](data.md), replacing §2–3; §0, §4, §5
apply). A leftover-function unit: pick from `python3 tools/ledger.py rank` (attempt ledger
`drafts/attempts.jsonl`, which holds the retired Conker inventory as approximate `attempted` and
`blocked` events): never-attempted first, then most units (new findings) since the last attempt,
fewest attempts, unparked before parked; tier 3 = `blocked` (split/data work first). Group the
top by file/subsystem (`rank --file <src> ...`). Check an asm range to convert first (split.md):
- size `python3 tools/unit_check.py count <seg> <file>...` (`<file>`: C unit or asm file);
  `handasm <seg> <file>...` must print 0 for every file (else hand-written asm: keep it asm);
- hidden TUs `python3 tools/rodata_owners.py <seg>`; hidden empty functions `unit_check.py
  empty-funcs <seg> <file>...`; false splits, fall-through hand asm, TU padding `boundaries`;
- revisiting an early unit's leftovers: grep their drafts' notes for rodata/pad/"together" claims
  first (a text-identical function blocked by a pad between functions is a hidden TU); note-less
  old drafts get a stage in round 1.

## 2. Prepare the unit ([split.md](split.md))

A file already in `python3 tools/project.py sources` needs no split: its `GLOBAL_ASM` functions
are the work; settle its hidden TUs and seed shared externs (split.md) before round 1. An asm range
(`[0xOFF, asm]` in the segment's splat yaml) becomes C per split.md: split at every TU boundary
BEFORE round 1, seed shared externs, keep everything `GLOBAL_ASM`; gate, `tools/dk make expected`,
commit the split alone.

## 3. Matching rounds ([dispatch.md](dispatch.md), [merge.md](merge.md))

1. Per file: `python3 tools/merge_drafts.py snapshot <src>`.
2. Fill the WHOLE [brief.md](brief.md) into `local://brief.md`; start `local://findings.md` from the last session's (dispatch.md step 3).
3. Partition (dispatch.md); verify each file: `python3 tools/unit_check.py coverage <src> <Agent>=<funcs>...`.
4. Plan, then dispatch up to 6 agents, each in PRIVATE COPY mode from a named base commit.
   `python3 tools/ledger.py plan` sizes the work and picks a model per function by Thompson
   sampling over past attempts (arms, costs and capacities in `ARMS`); it holds functions with
   no new evidence, sends 6+-try or 400+-insn functions alone, packs the rest per model.
   Leftovers with 6+ tries: `--arms sonnet_xhigh,opus` (flash otherwise wins on cost alone).
   `plan --write <P>` writes one routed pool per model (`<P>_<arm>`, underscores only) and one task
   file per item in `.scratch/plan/<P>/`; run `workpool("task", name="<P>_<arm>")` and push one item
   per idle worker (never more items than free workers). An idle worker takes the next item with
   its whole context: past ~120 requests, copy the route (`jq '.agent="<P>F_<arm>"'` into
   `.scratch/routes/<P>F_<arm>.json`) and push to a fresh pool of that name. Check `drafts/spawns.jsonl`
   shows the pool's model before waiting. A single routed agent: `ledger.py route --agent <A> ...`, and only
   after it returns spawn it named `<A>` (in one parallel batch the spawn logs model null).
5. As each agent reports: check the report against its list and the stage of anything parked,
   and its section-3 knowledge IDs (an attempted function with none: put the lookups into its
   next task); append it to `.scratch/all-reports.md`. A zero-yield copy is merged only for parks
   (merge.md). `python3 tools/drafts.py collect`, `git diff drafts/` (restore any note it replaced), then
   `tools/merge_gate.sh --commit "<Seg>: match N/T <file> functions" [--stage include/<h>.h] .scratch/<A> <base> <src>`
   (`--stage` every file the merge depends on outside the given `src` files: headers a unify
   agent extended, symbol files, rodata placements). Continue only after `GATE_OK` and
   `COMMITTED`. Append new findings to `local://findings.md`; refill the slot from the new HEAD
   with a concrete next step per function, built from `python3 tools/quirks.py func <FUNC>` and
   a `search --symptom` on its reported diff, citing the IDs on its task line as `next: <step>`
   (the route fingerprint reads it). Then record every function of the task, matched or not (zero
   yield too, also when the copy is not merged):
   `cat local://tasks/<A>.md | python3 tools/ledger.py record --unit "<YYYY-MM-DD: unit>" --agent <A> --seg <seg> --task -`
   (pool items: `--agent <P>_<arm> --task .scratch/plan/<P>/<item>.md`, so the model comes from
   the pool's spawn; outcome and stage come from the tree after the merge; add `FUNC=skipped`
   for functions the report says it never reached). Your own probes: `--agent orchestrator FUNC`;
   a split/data blocker: `--unit - FUNC=blocked --note "..."`. Commit `drafts/spawns.jsonl` with
   `drafts/attempts.jsonl`.
6. Stop rule (dispatch.md): a round matching fewer than ~1 function per agent, or only near-misses
   and 500+-instruction functions left. First list what is left: `python3 tools/unit_check.py left <src> ...`.

Invariants: never a function in two agents' lists or in none; `src/` changes only through your
merges; every commit passes the gate (never commit a non-matching state); a parked `NON_MATCHING`
function is stage 4+ and counts as unmatched (no `NON_MATCHING=1` ROM build exists: parks
compile with `tools/fdiff.sh --non-matching`); matched units stay put (`src/done/` is historical).

## 4. Names, ROADMAP, knowledge

1. Copy `.scratch/all-reports.md` to `local://all-reports.md`. Naming agent per segment from
   [namer-brief.md](namer-brief.md). Check its diff before committing:
   - `git diff --stat` vs `git diff -w --stat` per file (a reformatted file shows up as a large
     difference; rebuild it from the pre-rename version by token renames);
   - `python3 tools/unit_check.py vanished` must print `vanished OK`;
   - no `#pragma weak` aliases, no edits under `tools/`, no names encoding offsets.
2. `tools/dk make split` (the WHOLE split: the references and every `GLOBAL_ASM` body take the new
   names), `find src -name '*.c' -exec touch {} +`, the gate, `tools/dk make expected`. If agents
   still run, split and restore as one lease (no other `tools/dk` call between them):
   `tools/dk --hold sh -c 'tools/dk make split && tools/restore_split_asm.sh <oldest running base>'`.
   A failing gate after the namer: troubleshooting.md "Namer broke the build". Named parked/
   `GLOBAL_ASM` functions: the build writes a pragma's `.s` from the reference by its file name
   (else `missing <name> in generated us <seg> reference`), so point those pragmas at the new names
   (`python3 tools/project.py asm-path <src> <name>`), split again, `git mv` their drafts to the new
   names. Gate the renamed files with `merge_gate.sh - -` (it needs a `snapshot` base for every
   caller file; its `--commit` fails on `git mv`'d draft paths: commit those by hand after
   `GATE_OK`). Files another session left dirty: rename only in clean files; to commit your hunk of
   a dirty file, stage HEAD + your edit as a blob (`git hash-object -w`, `git update-index --cacheinfo`).
3. ROADMAP `## Remaining functions`: per src file the unmatched names (`python3 tools/unit_check.py
   left <src>...`), near-misses incl. parked ones, unattempted large functions; check every cited
   name exists in the symbol file or `src/`. Then `tools/dk python3 tools/progress.py --readme`.
4. Commit `<A>/<b>: name N functions; ROADMAP + README: <unit> status`.
5. Knowledge (you, not agents): ok-fine: update `architecture/source-units` or the subsystem
   concept, sources at `git rev-parse HEAD`, `verify_concept`. IDO quirks from report section 3:
   `python3 tools/quirks.py search` each first. Extend a matching entry by editing its file (body,
   `functions`, `sources`), else `quirks.py add` with `--source <src path>@<HEAD>`; then
   `quirks.py check` and commit `knowledge/ido: <unit> quirks`.

## 5. Improve this skill (every run, before the final yield)

1. Fold what this run taught about the *procedure* into the file that owns the phase (a step
   that failed, a brief instruction agents misread, a better list size or stop threshold, a new
   tool flag). IDO/compiler facts go to `knowledge/ido/` (`quirks.py add`), never here.
2. Size caps: SKILL.md and each reference file ≤ 150 lines, brief.md ≤ 180 (every agent reads all
   of it). A new lesson replaces or merges existing text; over the cap, condense in the same
   commit. One rule per lesson, with at most one clause of why; the evidence stays in git history
   and the run log.
3. A manual check repeated across rounds becomes a `tools/` command (`tools/unit_check.py` or a
   flag on an existing tool) and its prose here becomes the command. Delete a pitfall once a tool
   rejects that exact failure.
4. Append one row to [run-log.md](run-log.md) (keep the last ~10).
5. Commit `decomp-unit skill: <what changed>` with or right after the unit's last commit.
