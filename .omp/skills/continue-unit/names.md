# Names stream

Names debt (`unkXX` field references, `D_` references, `func_` definitions, magic case labels: integer
`case` values) retires by reference count: one rename or enum retires every reference at once, so the
stream works by reference count, not by file.
Research runs in parallel (names workers read code, propose, edit nothing); renames land only in the
unit's one names window, at the close (no private copies checked out), because they touch many files.

## Queue

`uv run tools/debt.py names [--seg SEG] [--limit N]`: unkXX fields grouped by declaring record (with
its header), `D_` globals per segment (the segment `tools/project.py` `seg_of_func` gives the address,
else the referencing file's; renamed with `rename.py global <seg>`), `func_` definitions per segment,
highest reference count first. Totals equal the report's `unk fields` / `D_ refs` rows. Skip items
already in `drafts/cleanup/names-queue.md` or held there.

Give each worker one record (all its top unk fields), or 10–20 globals / `func_` functions of one
subsystem (same file or neighbouring files), so one reading of the code names several items.
A field used with different meanings by different object types or modes is not a names item: its worker
writes the union/view split as a header request for `TypesOwner` (types-stream.md) instead.

`debt.py names` then prints enum domains: magic case labels grouped by switch subject
(`clint.subject_key`: `field:<Record>.<field>`, `global:`, `local:<FUNC>.<name>`, `call:`, else `expr:`),
in total and per (domain, file) with the values seen.
- A subject with one meaning everywhere (`global:currentLevel`, a record's `kind`/`type`): one worker for all its files.
- A per-behaviour state field that each file's switch reads with its own states: one worker per file, one
  enum per behaviour with a function-list scope (`src/...c:FUNC,...`).
- `expr:` domains (casts of raw offsets) keep counting (weight 1) but wait for the record's types item; quantity
  switches there are `[numeric]` candidates for that file's worker.
- Shared enums (one domain switched on in several files): one owner each, named in every brief; other
  workers write reuse lines or send new constants to the owner.
- A shared domain whose global is declared per `.c` (`currentLevel`, `nextLevel`): its first batch first moves the
  extern into one `include/` header through the `[type]` gate (shared-globals rule), then the enum goes above it there.
- Record fields whose values look like one id space (Game64120Record.kind, Game1C1150Event.type, struct127.id, ...):
  one shared enum only after a worker confirms each value names the same object in every record; until then per record.

## Check (lead, each report)

Research intake: names research runs as a separate read-only worker (no copy, no gate; one batch file per pass). Re-check
each line's printed files against its evidence (a function's callers listed only in headers are fine; a global needs every
reader and writer); a name never outruns the evidence (one global, two uses: `held:`); when a batch is revised, replace the
researcher's whole queue block instead of patching lines; a ruling's holds go in as `held:` lines in the same commit.
`rename.py --dry-run` exits 0 on a refusal (`rename: refused:` on stdout): grep for `refus`, not the exit code.

Per proposal, before appending it to the queue:
- the rules of [naming.md](../cleanup-unit/naming.md) "Rules" (no offset/address-encoding names, no
  name in scope, no macro references, not prototyped by the SDK headers in `lib/ultralib/include`);
- `--dry-run` of the exact `rename.py` command prints only the positions the proposal lists
  (`field` lists every user: the worker's evidence must cover every file it prints);
- evidence is behaviour seen in the code (what is stored, compared, passed), never the address,
  the m2c type or a guess from one site; an unconfirmed item stays unnamed (`held: <why>`).
- `[enum]` lines: the enum/constant name rules (AGENTS.md "Conventions", value domains: CamelCase enum,
  UPPER_CASE constants with one `_`-terminated prefix, no segment spelling the value, no `UNK`); the
  `rename.py enums <line> --dry-run` output lists exactly the positions the proposal cites, and its
  `UNMAPPED` values are ones the evidence leaves unconfirmed; each constant's evidence is what that case
  body or compare does, never the number. A number in a constant name needs the game's own index (a
  table position, a debug name); a value the SDK spells keeps the SDK macro (rename.py refuses SDK subjects).
- `[numeric]` lines name where the value is computed (loop counter, `func_151EF610() % n` roll, `frame & 3`).

## Queue file (`drafts/cleanup/names-queue.md`, tracked)

One line per accepted proposal, appended by the lead, deleted by the close window that applies it:
`- [field|global|func] <seg or include/h.h> <Record|-> <old> -> <new> | <evidence, file:line> | <worker>`
`- [enum] <enums batch line> | <evidence per constant, file:line> | <worker>`
`- [numeric] <file>:<line> <reason> | <evidence> | <worker>`
`held:` lines keep an item out of the queue until new evidence arrives. They pile up (279 at the 2026-12-05 close, most of
the queue): every few units run one triage pass that re-checks each held line against the tree (queue it, drop it, or keep
it with a dated reason).

## Apply (names window)

1. Once per unit, in the close window (SKILL.md §2): no worker copy, no open types batch (`.scratch/TypesOwner/batch_*/files.txt`). Names workers check out nothing, so their research may run during the unit; their accepted proposals wait in the queue for the close window. Prepare the window inputs (fields file, `SEG:F.tsv` per run, dry-run logs) during the unit in a clean temp worktree at HEAD; at the close re-run every `--dry-run` at the new HEAD: polish merges add locals that clash with queued names (2026-12-01: `savedLevel` in game_A9D90 vs a queued global).
   `names_window.py` refuses to start, even with `--dry-run`, while src/, include/ or config/ have uncommitted changes
   (another lead's work): run the dry-runs in a worktree (`git worktree add --detach .scratch/nw-wt HEAD`, copy in the
   untracked `asm/` and the contents of `lib/ultralib`/`lib/libultrare` without their `.git` files, `git -C .scratch/nw-wt
   checkout --detach HEAD` after every commit, `git worktree remove --force` at the end); the window itself runs in the
   main tree, clean, under the gate lock (it does not release the lock: release it after the ledger and queue commits).
2. `base=$(git rev-parse HEAD)`. Fields: all lines in one batch file, `rename.py fields <batch> --dry-run`
   (seconds; refused lines print `REFUSE`), snapshot, then without `--dry-run`. Globals/functions: per line
   `rename.py global|func --dry-run <seg> <old> <new>`, `python3 tools/merge_drafts.py snapshot <every src
   file listed>` (the gate needs a base for each), then the command (it also renames `data_inc.us.txt`
   rows and regenerates their `assets/inc` file). Two workers naming one symbol: the first applied wins
   (the second prints `not found`). A refusal stays in the queue with the reason.
3. All of steps 2-4 in one command: `python3 tools/names_window.py --unit "<unit>" --message MSG
   [--fields F]... [--globals SEG:F.tsv]... [--funcs SEG:F.tsv]... [--enums F.txt]... [--numeric F.txt]...
   [--macro-arg FILE:LINE:COL]... [--in-macros D_X]...` (enums/numeric F: the bare batch lines, the queue line
   without `- [enum] `/`- [numeric] ` and the `| ...` tail; dry-run first with `--dry-run`; keep func and global
   tsv names distinct so one glob never swallows the other's files). It snapshots, renames, splits, builds, gates, then
   runs one `carry --rev <gate>^` over every touched file (aliasing renamed `assets/inc` and function `asm/nonmatchings`
   files for REV's text; carry works in chunks of 25 files and appends each finished chunk to the ledger; a failure prints
   the command, exit code and stderr tail, the files of no finished chunk and a `retry:` command) and `carry --header-carve`
   when a header changed: without it every function reaching a
   renamed field loses its automatic rungs. Read `NAMES_WINDOW_OK`; commit `drafts/quality` (and any draft rename the gate
   left staged), then delete the applied queue lines. A window prints nothing between its dry-run line and the carry results and
   runs 1-3 h on a busy host (~1.3-1.5 h per 250-400 renames): detach it with the tool's async bash (`timeout: 0`), never `nohup`
   (its shell loses `uv` from PATH), and watch the log for `NAMES_WINDOW_OK|FAIL`; split a large
   queue (fields + globals, functions, then very wide functions such as the RNG pair alone) and weigh a 200-file window against its debt.
   Scripted windows (2026-12-05: three windows, 0 refused, 237/926/2123 carried events, 0 skips): wrap `names_window.py` in one gate-lock script that dry-runs first, stops unless the summary says `0 refused` and no line starts `REFUSE`/`rename: refused` (the summary line itself contains the word `refused`: never `grep -i refus`), runs the window, deletes the applied queue lines by old name from the tsv inputs and commits `drafts/quality` + the queue; a function rename leaves the old `drafts/<seg>/func_X.c` deletions staged (the new file is in the gate commit): commit them before the next window (it refuses a dirty tree).
4. Macro uses: a field spelled as a macro argument at the call site (`MIN(p->unkD, x)`) or a global in
   a `#define` body is renamed only after reading that line: `--macro-arg` with the exact column,
   `--in-macros` per global. A field used inside a macro's own body stays unnamed (rename the macro).
5. Check carry's skip lines: `not a pure rename` on functions whose bodies only changed by renames
   means a carry gap (fix `tools/quality.py`, e.g. renamed callees), not a re-review; a union carve's
   moved sites are real re-reviews (one ledger-only worker). Carry pairs a literal with a same-value enum
   constant or macro (bodies and reached declarations; a character literal `0x20` -> `' '` is not paired): an enum
   window's `not a pure rename` is a gap too. After the carries, `quality.py rank`: a window
   that edits a FAKE line stales its automatic rungs; `sweep <file> --record --unit U --func F` every
   `next=plain|remove` function.
6. A renamed data global (`D_` → name) gets its linker definition from its symbol-file line: both links read both
   `config/symbols/<profile>.txt` and `game-<profile>.txt` and `PROVIDE` every referenced named data entry
   (`scripts/create_bootstrap_symbols.py --symbol-file`; a name bound to two addresses fails the build). A failed window leaves
   its renames applied and uncommitted: `git restore --staged --worktree` only the paths `git status` lists for it (the tree was
   clean at the start), then `tools/dk make split`, touch src, `make expected` and a build (the window re-split and rebuilt with
   the new names), then re-run without the refused items. A private copy of an SDK libc function (debugger_1AD0.c carries xprintf/xldtob/xlitob/string) must not take the SDK symbol: libultrare.a defines it for main, so the link gets `multiple definition` and main's calls rebind (`relocation truncated`); neither `rename.py --dry-run` nor `names_window.py --dry-run` links, so grep `lib/libultrare/src` for every SDK-like proposed name before queueing, hold or prefix it. Hand-written functions (`handwritten_asm.json`, keyed by pragma path)
   rename since d7d3e30d: rename.py moves the key and names_window stages the file (before it, `vanished` failed the window).
   A game symbol that a main/debugger file references by its address name (`D_150AD770` for `func_150AD770`, auto-defined by the
   `us` profile) is renamed there too, but only `game-us.txt` gets the new name, so the `us` link fails (no dry-run sees it): grep
   the address in `src/main` and `src/done/debugger` first and hold the line or add the `us.txt` definition in the same window.
7. Extending a landed enum (more constants) is a hand edit through the `[type]` route of SKILL.md §4
   (snapshot, edit, `merge_gate.sh --commit --stage <header>`, carry), gated BEFORE the window whose reuse
   lines need the new constants; the window's reuse mode only reapplies an identical enum (byte-identical
   constant set).
   A private enum that becomes shared moves into its header by a `[type]` gate first (then plain `carry --rev <base>` over
   the owner files: the header-carve run carries 0 once file-scope text changed); regenerate the reuse line from the
   landed constant set. Reuse mode skips only the creation-only checks (a0a58521), and the enum name is validated before
   it reaches any regex (6d382c11: a `[` in a name aborted the batch).

## Value batches (`[enum]` / `[numeric]`)

- `names_window` applies numeric, then enums, then fields and symbol renames (scopes keep the old function
  names), and fails when an apply differs from its dry run.
- Workers keep a generator script per batch under `.scratch/<worker>/` and the lead regenerates at the close
  HEAD: every merge moves `@` columns and line numbers. A generator reads the landed constant set plus its
  extension and tolerates positions a `[type]` gate already respelled.
- One enum name per window: merge duplicate reuse lines from several batches into one (same target and constant
  set; union of subjects, scope and `@` positions); the merged dry run's edit count must equal the sum of the
  per-batch dry runs.
- `rename.py enums` anchors a new enum above the record of the first listed `field:` subject; a scope
  `FILE:FUNC` must name a defined function (a position-only line scopes a real function with no subject
  literal). It refuses a target in `include/proto/`, a name the SDK headers already use and a subject the
  SDK declares. An enum in a `.c` is visible only there: `@` positions in other files need a header target.
