#!/bin/sh
# Host-side: merge one agent's private copies into src/ and gate on the full ROM build.
#   tools/merge_gate.sh [--commit MSG [--stage PATH]...] [--allow-lost NAME]... <copy-dir> <base-commit> <src/.../file.c> [<src/.../file.c> ...]
#   tools/merge_gate.sh [--commit MSG [--stage PATH]...] [--allow-lost NAME]... - - <src/.../file.c> ...   re-check src after a manual fix (merge with no copies)
# --allow-lost NAME (repeatable) passes through to merge_drafts.py: a data label the copy folded
# into a table it defines under another name.
# For each src file, merges <copy-dir>/<basename> with `merge_drafts.py merge --base`, stops
# on a merge failure (exit 1 compile/clash, 2 conflict: src left for inspection). The merges
# (and their objdiff checks) run in this checkout. A merge whose only complaint is
# `FAILED: Relocations mismatch` (reloc-only: own late_rodata as .rodata+off, raw-address
# constants) goes on to the ROM gate.
# The build runs in a separate gate worktree (CONKER_GATE_DIR, default .scratch/gate) with its own
# dkd container: it is reset to HEAD, gets exactly the given src files and every --stage PATH
# copied in (so it builds what the commit will contain), and runs `tools/dk make -j4` there;
# GATE_OK only when that build exits 0 and prints both gate lines (the game blob and the ROM).
# The gate tree is created on first use: a detached worktree, its submodules, a copy of
# roms/baserom.us.z64 and one full `tools/dk make setup` (~15 minutes).
# It re-splits itself when a splat config or symbol file changed, and touches every C file when
# include/ changed (make has no header deps). Then every file is compiled there with
# -DNON_MATCHING (parked blocks) and any cfe error fails the gate. Agents' tools/dk calls in this
# checkout never wait for the gate, and the gate never waits for them; gates are serialised by an
# exclusive lease of the gate tree's server. This checkout's build/ is not updated by the gate.
# Without --commit it never commits. With --commit MSG it commits only after GATE_OK: deletes
# the drafts of the given files' newly matched functions, then commits exactly the given src
# files, the drafts of their functions (`unit_check.py drafts`) and every --stage PATH (files the
# build depends on outside them: include/ headers, symbol files), never other staged changes;
# any failure exits non-zero before committing, so no pipe can turn a failed gate into a commit.
# A modified config/roms.json (the expected ROM hashes) fails the gate, before the merges and
# after the build.
# cfe warning ratchet: `tools/cwarn.py count` runs in the gate tree at HEAD and after the build, over the
# given src files (every built src file when a --stage path is under include/); any file whose
# warning count rose fails the gate (`ROSE <path>: <before> -> <after>`, GATE_FAIL: cfe warnings rose).
root=$(cd "$(dirname "$0")/.." && pwd)
cd "$root" || exit 1
gate=${CONKER_GATE_DIR:-$root/.scratch/gate}

if [ -z "$CONKER_GATE_LEASE" ]; then
  # First run: create the gate worktree (no .dkd state: it gets its own container) and set it up.
  if [ ! -e "$gate/.git" ]; then
    git worktree add -q --detach "$gate" HEAD || { echo "GATE_FAIL: cannot create gate worktree $gate"; exit 1; }
    rm -rf "$gate/.dkd"
  fi
  if [ ! -e "$gate/.scratch/gate-setup.ok" ]; then
    echo "gate: first-time setup of $gate (submodules, ROM, make setup; this takes a while)"
    git -C "$gate" submodule update --init --recursive ||
      git -C "$gate" submodule update --init --recursive --reference "$root/lib/ultralib" ||
      { echo "GATE_FAIL: gate submodule update failed"; exit 1; }
    mkdir -p "$gate/roms" || exit 1
    [ -e "$gate/roms/baserom.us.z64" ] || cp roms/baserom.us.z64 "$gate/roms/" ||
      { echo "GATE_FAIL: cannot copy roms/baserom.us.z64 into the gate tree"; exit 1; }
    mkdir -p "$gate/.scratch"
    (cd "$gate" && tools/dk make setup BASEROM=roms/baserom.us.z64 > .scratch/setup.log 2>&1) ||
      { tail -5 "$gate/.scratch/setup.log"; echo "GATE_FAIL: gate setup failed"; exit 1; }
    : > "$gate/.scratch/gate-setup.ok"
  fi
  # Serialise gates on the gate tree's server; keep this checkout's own lease (if any) for the merges.
  CONKER_MAIN_LEASE=${CONKER_LEASE:-} CONKER_GATE_LEASE=1 CONKER_LEASE= \
    exec "$gate/tools/dk" --hold "$0" "$@"
fi

# tools/dk calls for THIS checkout must not carry the gate tree's lease.
main_dk_env() {
  if [ -n "$CONKER_MAIN_LEASE" ]; then env CONKER_LEASE="$CONKER_MAIN_LEASE" "$@"; else env -u CONKER_LEASE "$@"; fi
}

msg=; extra=
if [ "$1" = "--commit" ]; then
  msg=$2; shift 2; [ -n "$msg" ] || { echo "--commit needs a message" >&2; exit 64; }
  while [ "$1" = "--stage" ]; do extra="$extra $2"; shift 2; done
fi
lost=
while [ "$1" = "--allow-lost" ]; do lost="$lost --allow-lost $2"; shift 2; done
[ $# -ge 3 ] || { echo "usage: $0 [--commit MSG [--stage PATH]...] [--allow-lost NAME]... <copy-dir>|- <base-commit>|- <src/.../file.c>..." >&2; exit 64; }
dir=$1; base=$2; shift 2
roms_guard() {
  changed=$(git diff --name-only HEAD -- config/roms.json) || { echo "GATE_FAIL: git diff failed"; exit 1; }
  [ -z "$changed" ] || { echo "GATE_FAIL: expected ROM hashes differ from HEAD:" $changed; exit 1; }
}
roms_guard
mkdir -p .scratch
for src in "$@"; do
  name=$(basename "$src")
  if [ "$dir" = "-" ]; then
    log=.scratch/merge_recheck_$name.log
    main_dk_env python3 tools/merge_drafts.py merge $lost "$src" > "$log" 2>&1
  else
    log=.scratch/merge_$(basename "$dir")_$name.log
    main_dk_env python3 tools/merge_drafts.py merge $lost --base "$base" "$src" "$dir/$name" > "$log" 2>&1
  fi
  rc=$?
  tail -4 "$log"
  echo "merge $src exit $rc"
  if [ $rc -eq 1 ] && grep -q 'FAILED: Relocations mismatch' "$log" && ! grep -qE 'cfe: Error|Error:|error:' "$log"; then
    echo "reloc-only differences: the ROM gate decides"
    continue
  fi
  [ $rc -eq 0 ] || [ $rc -eq 3 ] || exit $rc
done

# Copy into the gate tree through a temp file in the same directory + mv: a new inode. Rewriting a
# file in place that the gate container has already read can leave it with the old size cached, so
# cfe reads the new text cut short (seen as `An if directive is not terminated` in a staged header).
stage_copy() {
  mkdir -p "$(dirname "$2")" && cp -p "$1" "$2.gatetmp.$$" && mv -f "$2.gatetmp.$$" "$2"
}
# Gate tree = HEAD + the given files + --stage paths.
head=$(git rev-parse HEAD) || exit 1
git -C "$gate" checkout -q -f --detach "$head" || { echo "GATE_FAIL: gate checkout failed"; exit 1; }
git -C "$gate" clean -fdq -- src include drafts || exit 1
# The ratchet counts with this checkout's tools/cwarn.py, like this script itself (HEAD's may be older).
stage_copy tools/cwarn.py "$gate/tools/cwarn.py" || exit 1
glog=$gate/.scratch/gate.log
mkdir -p "$gate/.scratch"
# Digest of stdin: Git for Windows has sha1sum but not always shasum, so pick what exists.
hash_stdin() {
  if command -v sha1sum > /dev/null 2>&1; then sha1sum
  elif command -v shasum > /dev/null 2>&1; then shasum
  else python3 -c 'import hashlib,sys; print(hashlib.sha1(sys.stdin.buffer.read()).hexdigest())'
  fi | cut -c1-40
}
stamp() { (cd "$gate" && cat config/profiles/us.yaml config/game/us.yaml config/symbols/*.txt config/relocs/*.txt data_inc.us.txt 2>/dev/null | hash_stdin); }
split_if_needed() {
  want=$(stamp)
  if [ ! -d "$gate/asm" ] || [ "$(cat "$gate/.scratch/split.stamp" 2>/dev/null)" != "$want" ]; then
    echo "gate: splitting the gate tree"
    (cd "$gate" && tools/dk make split > .scratch/split.log 2>&1) || { tail -5 "$gate/.scratch/split.log"; echo "GATE_FAIL: gate split failed"; exit 1; }
    echo "$want" > "$gate/.scratch/split.stamp"
    find "$gate/src" -name '*.c' -exec touch {} +
  fi
}
# The integrated split (asm/game_integrated/us, whose nonmatching .s files feed the bootstrap symbols, and the
# integrated build dir) is regenerated from the src tree present whenever its .prepared stamp goes stale, e.g. a
# staged Makefile or `make split`. Made while a candidate was staged and the candidate was not committed, it
# lacks the .s of every function the candidate had in C, so every later HEAD gate links without their D_/jtbl_
# labels. A marker taken before staging records the stamp; a run that finds the stamp changed under an
# uncommitted candidate drops it, and the split is regenerated at HEAD (by `make split`, or here) before staging.
prepared=$gate/build/game-integrated/us/.prepared
taint=$gate/.scratch/integrated-candidate
prep_sig() { ls -l --full-time "$prepared" 2>/dev/null || echo absent; }
if [ -e "$taint" ] && [ "$(prep_sig)" != "$(cat "$taint")" ]; then
  echo "gate: the integrated split was made with an uncommitted candidate; regenerating it at HEAD"
  rm -f "$prepared"
fi
rm -f "$taint"
integrated_at_head() {
  [ -e "$prepared" ] && return
  (cd "$gate" && tools/dk make game-integrated-prepare > .scratch/integrated-prepare.log 2>&1) ||
    { tail -5 "$gate/.scratch/integrated-prepare.log"; echo "GATE_FAIL: integrated split at HEAD failed"; exit 1; }
}
# Ratchet scope: the given files present in the gate tree (a merge may delete one), or nothing
# (= every built src file) when a --stage path is a header.
warn_scope() {
  case " $extra " in *" include/"*) return ;; esac
  for p in "$@"; do [ -e "$gate/$p" ] && echo "$p"; done
}
split_if_needed
integrated_at_head
(cd "$gate" && python3 tools/cwarn.py count --json $(warn_scope "$@") > .scratch/warn_before.json) ||
  { echo "GATE_FAIL: cfe warning count at HEAD failed"; exit 1; }
prep_sig > "$taint"
for p in "$@" $extra; do
  if [ -e "$p" ]; then
    stage_copy "$p" "$gate/$p" || exit 1
  else
    rm -f "$gate/$p"
  fi
done
split_if_needed
# make has no header deps: rebuild every C file whenever the headers differ from the ones the
# gate tree's objects were last compiled with (also after a failed gate with a --stage header).
inc=$(cd "$gate" && find include -type f | LC_ALL=C sort |
        while IFS= read -r f; do printf '%s ' "$f"; cat "$f"; done | hash_stdin)
if [ "$(cat "$gate/.scratch/include.stamp" 2>/dev/null)" != "$inc" ]; then
  find "$gate/src" -name '*.c' -exec touch {} +
  echo "$inc" > "$gate/.scratch/include.stamp"
fi
(cd "$gate" && touch "$@" && tools/dk make -j4 > "$glog" 2>&1)
build_rc=$?
grep -E 'FAILED|Error|error:|exceeds' "$glog" | head -5
if [ $build_rc -ne 0 ]; then
  echo "GATE_FAIL: build exited $build_rc (log: $glog)"
  exit 1
fi
# Windows python3 writes CRLF through Git Bash: strip the CR before matching the container's log.
gate_lines=$(python3 tools/project.py gate-lines | tr -d '\r')
while IFS= read -r line; do
  [ -n "$line" ] || continue
  grep -qF "$line" "$glog" || { echo "GATE_FAIL: missing gate line '$line' (log: $glog)"; exit 1; }
done <<EOF
$gate_lines
EOF
# fdiff.sh --non-matching reads the expected object: snapshot this (matching) build.
(cd "$gate" && tools/dk make expected > .scratch/expected.log 2>&1) || { tail -5 "$gate/.scratch/expected.log"; echo "GATE_FAIL: gate make expected failed"; exit 1; }
(cd "$gate" && python3 tools/cwarn.py count --json $(warn_scope "$@") > .scratch/warn_after.json) ||
  { echo "GATE_FAIL: cfe warning count failed"; exit 1; }
(cd "$gate" && python3 tools/cwarn.py ratchet .scratch/warn_before.json .scratch/warn_after.json) ||
  { echo "GATE_FAIL: cfe warnings rose"; exit 1; }
roms_guard
for src in "$@"; do
  nmlog=$gate/.scratch/nonmatching_$(basename "$src").log
  if ! (cd "$gate" && tools/fdiff.sh --non-matching "$src" "$src" > "$nmlog" 2>&1); then
    grep -iE 'error' "$nmlog" | head -5
    echo "GATE_FAIL: NON_MATCHING compile of $src (log: $nmlog)"
    exit 1
  fi
done
echo GATE_OK
if [ -n "$msg" ]; then
  now=$(git rev-parse HEAD)
  if [ "$now" != "$head" ]; then
    # HEAD moved while the gate built: still commit when the new commits touch neither the gated
    # files nor any build input (include/, config/, scripts/, tools/, lib/, asm/, assets/, Makefile,
    # handwritten_asm.json, data_inc*): independent src/ files were gated by their own commits.
    moved=$(git diff --name-only "$head" "$now" | tr -d '\r') || exit 1
    for p in $moved; do
      case "$p" in
        include/*|config/*|scripts/*|tools/*|lib/*|asm/*|assets/*|Makefile|handwritten_asm.json|data_inc*)
          echo "COMMIT_FAILED: HEAD moved during the gate (build input $p)"; exit 1 ;;
      esac
      for f in "$@" $extra; do
        [ "$p" = "$f" ] && { echo "COMMIT_FAILED: HEAD moved during the gate (gated file $p)"; exit 1; }
      done
    done
  fi
  drafts=$(python3 tools/unit_check.py drafts --prune "$@" | tr -d '\r') || exit 1
  git add -A -- "$@" $drafts $extra && git commit -q -m "$msg" -- "$@" $drafts $extra || { echo "COMMIT_FAILED"; exit 1; }
  echo "COMMITTED $(git rev-parse --short HEAD)"
  # The gate tree now equals the new HEAD (unless HEAD moved meanwhile), so a split made during this run is current.
  [ "$now" != "$head" ] || rm -f "$taint"
fi
