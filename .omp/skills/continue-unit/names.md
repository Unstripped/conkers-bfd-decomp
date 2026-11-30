# Names stream

Names debt (`unkXX` field references, `D_` references, `func_` definitions) retires by reference count:
one rename retires every reference at once, so the stream works by reference count, not by file.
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

## Check (lead, each report)

Per proposal, before appending it to the queue:
- the rules of [naming.md](../cleanup-unit/naming.md) "Rules" (no offset/address-encoding names, no
  name in scope, no macro references, not prototyped by the SDK headers in `lib/ultralib/include`);
- `--dry-run` of the exact `rename.py` command prints only the positions the proposal lists
  (`field` lists every user: the worker's evidence must cover every file it prints);
- evidence is behaviour seen in the code (what is stored, compared, passed), never the address,
  the m2c type or a guess from one site; an unconfirmed item stays unnamed (`held: <why>`).

## Queue file (`drafts/cleanup/names-queue.md`, tracked)

One line per accepted proposal, appended by the lead, deleted by the close window that applies it:
`- [field|global|func] <seg or include/h.h> <Record|-> <old> -> <new> | <evidence, file:line> | <worker>`
`held:` lines keep an item out of the queue until new evidence arrives.

## Apply (names window)

1. Once per unit, in the close window (SKILL.md §2): no worker copy, no open types batch (`.scratch/TypesOwner/batch_*/files.txt`). Names workers check out nothing, so their research may run during the unit; their accepted proposals wait in the queue for the close window. Prepare the window inputs (fields file, `SEG:F.tsv` per run, dry-run logs) during the unit in a clean temp worktree at HEAD; at the close re-run every `--dry-run` at the new HEAD (2026-11-29b: 178 lines, 0 refused).
2. `base=$(git rev-parse HEAD)`. Fields: all lines in one batch file, `rename.py fields <batch> --dry-run`
   (seconds; refused lines print `REFUSE`), snapshot, then without `--dry-run`. Globals/functions: per line
   `rename.py global|func --dry-run <seg> <old> <new>`, `python3 tools/merge_drafts.py snapshot <every src
   file listed>` (the gate needs a base for each), then the command (it also renames `data_inc.us.txt`
   rows and regenerates their `assets/inc` file). Two workers naming one symbol: the first applied wins
   (the second prints `not found`). A refusal stays in the queue with the reason.
3. All of steps 2-4 in one command: `python3 tools/names_window.py --unit "<unit>" --message MSG
   [--fields F]... [--globals SEG:F.tsv]... [--funcs SEG:F.tsv]... [--macro-arg FILE:LINE:COL]...
   [--in-macros D_X]...` (dry-run first with `--dry-run`; keep func and global tsv names distinct so
   one glob never swallows the other's files). It snapshots, renames, splits, builds, gates, then
   runs one `carry --rev <gate>^` over every touched file (aliasing renamed `assets/inc` and function `asm/nonmatchings`
   files for REV's text; carry works in chunks of 25 files and appends each finished chunk to the ledger; a failure prints
   the command, exit code and stderr tail, the files of no finished chunk and a `retry:` command) and `carry --header-carve`
   when a header changed: without it every function reaching a
   renamed field loses its automatic rungs. Read `NAMES_WINDOW_OK`; commit `drafts/quality` (and any draft rename the gate
   left staged), then delete the applied queue lines. A window prints nothing between its dry-run line and the carry results and
   runs 1-3 h on a busy host: run it detached (`nohup ... > log &`) and watch the log for `NAMES_WINDOW_OK|FAIL`; split a large
   queue (fields + globals, functions, then very wide functions such as the RNG pair alone) and weigh a 200-file window against its debt.
4. Macro uses: a field spelled as a macro argument at the call site (`MIN(p->unkD, x)`) or a global in
   a `#define` body is renamed only after reading that line: `--macro-arg` with the exact column,
   `--in-macros` per global. A field used inside a macro's own body stays unnamed (rename the macro).
5. Check carry's skip lines: `not a pure rename` on functions whose bodies only changed by renames
   means a carry gap (fix `tools/quality.py`, e.g. renamed callees), not a re-review; a union carve's
   moved sites are real re-reviews (one ledger-only worker). After the carries, `quality.py rank`: a window
   that edits a FAKE line stales its automatic rungs; `sweep <file> --record --unit U --func F` every
   `next=plain|remove` function.
6. A renamed data global (`D_` → name) gets its linker definition from its symbol-file line: both links read both
   `config/symbols/<profile>.txt` and `game-<profile>.txt` and `PROVIDE` every referenced named data entry
   (`scripts/create_bootstrap_symbols.py --symbol-file`; a name bound to two addresses fails the build). A failed window leaves
   its renames applied and uncommitted: `git restore --staged --worktree` only the paths `git status` lists for it (the tree was
   clean at the start), then `tools/dk make split`, touch src, `make expected` and a build (the window re-split and rebuilt with
   the new names), then re-run without the refused items. Hand-written functions (`handwritten_asm.json`, keyed by pragma path)
   rename since d7d3e30d: rename.py moves the key and names_window stages the file (before it, `vanished` failed the window).
