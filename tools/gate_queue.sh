#!/usr/bin/env bash
# Run one lead's gate-lock scripts under the shared gate lock (continue-unit SKILL §4).
#   tools/gate_queue.sh <lead> <queue-file>       run the file's lines in order (one script path + args per line,
#                                                 popped as they start; lines appended meanwhile are picked up)
#   tools/gate_queue.sh <lead> - <script> [args]  run one script
# Lock: `mkdir .scratch/gate.lock` (atomic) plus an owner line. A lead waiting for it holds
# .scratch/gate.wait/<lead> and deletes it once it has the lock. After each script the holder releases the lock when
# another lead's wait file exists and does not re-take it until that file is gone (at most GATE_YIELD_MAX s, for a
# dead waiter's stale file); a yielding lead never waits with its own wait file present (two such leads deadlock).
# The queue stops (lock released, remaining lines kept) when a script leaves build inputs modified that were clean
# before it, or `protos.py gen --check` names a header it did not name before: the next gate would build on either.
# Run it detached (async bash, timeout 0): a deadline kills merge_record or a gate mid-step.
set -u
[ $# -ge 2 ] || { sed -n '2,12p' "$0"; exit 64; }
lead=$1; queue=$2; shift 2
lock=.scratch/gate.lock; waits=.scratch/gate.wait
poll=${GATE_POLL:-20}; yield_max=${GATE_YIELD_MAX:-120}
mkdir -p "$waits"
trap 'rm -f "$waits/$lead"' EXIT
others() { ls "$waits" 2>/dev/null | grep -vx "$lead" | head -1; }
dirty() { git status --porcelain -- src include config scripts Makefile | sort; }
stale() { uv run tools/protos.py gen --check 2>/dev/null | tr -d '\r' | grep '^CHANGED' | sort; }
take() {
  touch "$waits/$lead"
  until mkdir "$lock" 2>/dev/null; do sleep "$poll"; done
  rm -f "$waits/$lead"
  echo "LOCK TAKEN $(date -Iseconds)"
  headers=$(stale)
}
release() { rm -rf "$lock"; echo "LOCK RELEASED $1 $(date -Iseconds)"; }
# After yielding to <other>: let it take the lock before queueing again.
let_in() {
  local waited=0
  while [ -e "$waits/$1" ] && [ "$waited" -lt "$yield_max" ]; do sleep "$poll"; waited=$((waited + poll)); done
  [ -e "$waits/$1" ] && echo "WARNING: $waits/$1 still present after ${yield_max}s (stale?); taking the lock again"
}
# One script under the held lock; returns 1 when the queue must stop.
run_one() {
  local before after new
  echo "$lead: $* $(date -Iseconds)" > "$lock/owner"
  echo "== $* $(date -Iseconds)"
  before=$(dirty)
  bash "$@"; echo "rc=$?"
  after=$(dirty)
  new=$(comm -13 <(echo "$before") <(echo "$after"))
  if [ -n "$new" ]; then printf 'QUEUE_STOPPED: %s left build inputs modified:\n%s\n' "$1" "$new"; return 1; fi
  after=$(stale)
  new=$(comm -13 <(echo "$headers") <(echo "$after"))
  headers=$after
  if [ -n "$new" ]; then printf 'QUEUE_STOPPED: proto headers out of date after %s:\n%s\n' "$1" "$new"; return 1; fi
}
take
if [ "$queue" = - ]; then run_one "$@"; rc=$?; release "(done)"; exit $rc; fi
held=1
while [ -s "$queue" ]; do
  [ $held = 1 ] || { take; held=1; }
  item=$(head -1 "$queue"); sed -i '1d' "$queue"
  # shellcheck disable=SC2086 # a line is a script path plus its arguments
  run_one $item || { release "(stopped; queue kept)"; exit 1; }
  o=$(others)
  if [ -n "$o" ] && [ -s "$queue" ]; then release "(yield to $o)"; held=0; let_in "$o"; fi
done
[ $held = 0 ] || release "(queue empty)"
