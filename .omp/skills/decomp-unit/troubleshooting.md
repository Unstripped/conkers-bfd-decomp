# Troubleshooting (SKILL.md: read on a failure listed here)

## Lost or interrupted agents

- **Subagent usage limit** (`usage_limit_reached`, or OpenRouter `402 ... requires more
  credits`): every running agent fails at its next wake, every queued or new `task` within
  ~1 s. Salvage as after a crash (below), probe with a
  one-line task before relaunching, and meanwhile finish naming / ROADMAP / ok-fine inline
  (mechanically obvious names, e.g. matrix builders read straight off the C, need no agent).
  ROADMAP must say the rounds stopped early (not by the stop rule) and which files still
  have unattempted functions. When quota returns, regenerate `local://brief.md` from the
  template and resume rolling dispatch from HEAD; finish with a second status refresh.
- **Aborted dispatch** (interrupt, crash, usage limit): whole-file `fdiff` of a mid-edit copy
  says nothing (other functions broken or uncompilable); score each assigned function with
  `tools/dk python3 tools/deadsweep.py score .scratch/<A>/<f>.c <src> FUNC`. For
  `full=0` ones, revert the copy's other assigned functions to their pragmas in a new
  `.scratch/<A>Salv/` copy and gate it (`--base <its commit>`); save the rest as drafts when
  their copy score beats the stored draft's (`score --body drafts/...`), score in the note.
  Or relaunch fresh copies from HEAD telling the agent to harvest its C from the `.old` copy.
- **Orchestrator session disposed**: subagents die with it. Keep the unclaimed dispatch
  queue in `.scratch/queue.md` (lists, large functions) so a new session resumes from disk.
  `local://` files of the old session stay on disk (`~/.omp/.../sessions/<id>/local/`): copy
  brief/findings/tasks into the new session. Relaunch every task with "continue from your
  existing copy"; give each surviving copy's base (the recent commit whose file differs
  least from it: `git show <c>:<f> | diff - copy | wc -l`), and finish a half-merged gate first.
- Check `git status` for unrelated work (a parallel session in the same tree): stage only the
  unit's files, never `git add -A`. A gate failing while `git status` shows a modified `src`
  file outside the merge is that session mid-edit: `git checkout` nothing of it; re-run
  `tools/merge_gate.sh - - <your file>` once the gate passes again.

## Namer broke the build

Find the object that changed: `git stash`, `tools/dk make -j4`, copy the maps
(`build/us/original-assets/conker.us.map`, `build/game-integrated/us/conker.game.us.integrated.map`)
aside, `git stash pop`, rebuild, and compare section sizes between the two map sets. Usual
causes: a lost header prototype (missing `andi` at callers), a deleted function
(`unit_check.py vanished`), a pragma still naming the old `.s` (`missing <name> in generated
us <seg> reference`), or a partial re-split (run the whole `tools/dk make split`).
An `undefined reference to D_<addr>` after naming: some C file takes the function's address
as data; grep `D_<addr>` for every new name and point it at the function
(`void name(); p = (s32)name;`).

## Missing asm while agents run

`make split` (yours, the namer's, or a parallel session's) deletes the `GLOBAL_ASM` `.s`
(`python3 tools/project.py asm-path <src> <FUNC>`) of every function matched since the agents'
base commit, so their copies stop compiling; a plain `tools/dk make -j4` writes the bodies its
own pragmas need and deletes nothing. Run
`tools/restore_split_asm.sh <oldest running base or split commit>` right after the split
(writes back every missing `.s` that commit's sources name, never overwrites; after your own
split run both under one lease:
`tools/dk --hold sh -c 'tools/dk make split && tools/restore_split_asm.sh <base>'`),
then tell running agents not to re-copy from `src`.

## Gate tree

Several gates in a row failing the integrated link on the labels of one function HEAD still has as asm (undefined
`D_80099CD8`, `jtbl_...`): the gate tree's integrated split lacks that function's `.s` (a split made while an
uncommitted candidate was staged; since e89e027d merge_gate drops such a split by a taint marker and regenerates it at
HEAD). If it recurs: compare `.scratch/gate/asm/game_integrated/us` with HEAD's pragmas, run `tools/dk make
game-integrated-prepare` in `.scratch/gate`, re-queue the failed scripts (each restored its src).

## Environment

- `tools/dk` fails with `no space left on device`: Docker's disk is full. Ask the user before
  pruning anything; after a prune rebuild the image (`docker build -t conker-decomp .`).
- Each `tools/dk` call gets its own fresh `/tmp`, which does not survive between calls, so
  objdump-and-diff must be one `tools/dk sh -c '...'`.
- `dk: ...` with exit 125 is a dkd error, not the command's: `tools/dk --status` shows the
  server, lock holders and queue; `tools/dk --stop` stops it (the next call starts a new one). After a
  `docker build` the next `tools/dk` call (image id cached ≤5 s) restarts the server once
  running locked jobs finish. A stuck holder shows in `--status`: never kill other agents'
  jobs, ask the user.
- The persistent shell keeps `set -e` between calls: use it only inside `sh -c`.
- Windows host: `bash` on the Windows PATH is the WSL launcher; run `.sh` tools (`tools/fdiff.sh`,
  `tools/merge_gate.sh`) from Git Bash as `tools/<x>.sh`.
- Python splices on the Windows host write CRLF unless `open(p, 'w', newline='\n')`, and `uv run` output ends lines
  with `\r`: `tr -d '\r'` before using it as paths (a CRLF header path made a script's `git checkout` restore fail).
  `str.index('T f(')` can hit a prototype before the definition (it truncated a copy): anchor on the definition line.
- Probe/test files belong in `.scratch/`. Agents still write probes to the repo root (`s.s`,
  `cur.s`): `git status` after each gate, restore tracked probes from HEAD, move untracked
  strays into `.scratch/`.
- fdiff does not resolve symbols: a misspelled extern passes fdiff and breaks the link; the
  gate catches it.
- A function can match only while a LATER function in its file is C (func_150A24C0 with
  func_150A2E4C below it): keep both drafts and merge them together; after any change below a
  matched function run whole-file `fdiff.sh`, never a reduced TU only.

## Tools

- For a parked function, give `tools/permute.py setup --from` a whole-file private copy
  with the new C body: a function-only snippet replaces the `#else` pragma while
  `NON_MATCHING` still selects the old park. Check `base.c` contains the intended body.
  For an unparked pragma, a function-only draft avoids duplicate typedefs; without a
  draft, `--src <src>` can leave an asm-only base (score 0, nothing searched).
- `drafts.py collect` can replace a noted draft with a note-less `_best.c`: `git diff drafts/`
  after it.
- `drafts.py prune` prunes every segment (it can delete another session's drafts): scope
  pruning with `unit_check.py drafts --prune <src>...`.
- ok-fine: call its tools as bash commands (`mcp__ok_fine_read_concept -j '{...}'`) or from
  the eval kernel (`await tool.mcp__ok_fine_read_concept({...})`). `write_concept` takes
  `frontmatter` (object) and `body`: copy both from the read, drop `verified`/`generated`,
  append sources and body, pass `expectedRevision`. `cp` into `local://` works.
- `local://` paths resolve in the bash tool only: Python `subprocess` (e.g. `ledger.py record
  --task`) needs the session's real local dir (the path `write('local://x')` returns).
- There is no `NON_MATCHING=1` ROM build (the Makefile rejects it): parks compile one file
  at a time with `tools/fdiff.sh --non-matching <copy> <src>`; the gate does that per file.
- `deadsweep.py score --body` on a park whose declarations sit inside its `#ifdef` block fails
  (`undefined`/`redeclaration`): score a whole-file copy with the edit instead (no `--body`).
- A lower whole-function score can hide a wrong allocation mechanism: keep a reproducible
  alternate seed when it fixes a target block, record both regional and whole-function
  evidence, and do not claim the remaining diffs are consequences of that block without
  compiling the alternate.
- `as1probe.py keep` needs a park in `#ifdef NON_MATCHING` form (it fails on `#if 1`);
  `permute.py run` takes only the permuter directory; `uopt_trace.sh -l 6` prints no adjsave
  (use `-l 5`); `ringfifo.py sim` can mis-model a function (func_151B8DB0 from record 46):
  check its queue against the listing before trusting it.
- `fdiff.sh` compiles a snapshot of the copy under a per-copy lock and deletes the old object
  first: a failing step (e.g. `unreviewed reference to rodata`) leaves no object to objdump.
- Frame words: `as1probe.py ucode --cfe` vs `ucode` print `def Mmt len` (cfe frame vs uopt frame): a
  difference in the first is a named/hidden cfe word, in the second a uopt temp.
- `as1probe try --insert N:label` that helps: also try a duplicated `.bgnb`/`.endb` record at N; the same
  score means a nested scope with a real local, not control flow. `as1probe try --diff` on an unedited
  `keep` dir prints the objdump diff with normalised branch targets; record moves (`.scratch/D2E1/mv.py`,
  `m:I:J`) + `as1probe as1` preview a ucode reorder before any C spelling search.
