#!/bin/bash
# Compile a PRIVATE COPY of a C file and compare it with expected/ without touching
# the build tree's own object, so several agents can work on copies of the same file at once.
#
#   tools/fdiff.sh [--non-matching] [--reloc-ok] [--shadow DIR]... <copy.c> <src/.../original.c> [FUNC]
#
# The copy is built with exactly the steps make runs for the original (asm-processor and the
# rodata/library post-steps included, `tools/project.py steps`) into build/.scratch/. Output and
# exit codes are tools/objdiff.py's: 0 OK, 3 TEXT OK (code matches, own data differs), 1 mismatch
# (asm-differ diff of FUNC). With FUNC, the printed diff is FUNC's only (tools/asmdiff_func.py);
# without it, the first function and everything after it. Exit 2: the copy has CRLF line endings
# (refused before compiling: cfe would print W513 for every line).
# --reloc-ok: a relocation-only difference resolving to the same addresses (e.g. `D_15012340 + 5`
# for a split splat label `D_15012345`) prints `RELOC-EQUIV OK` and exits 0.
# Shadow headers (tools/shadow.py): a header beside the copy at an include/ path (`actor.h`,
# `proto/game/game_83300.h`), or in a --shadow DIR (ahead of `-I include`), replaces include/'s;
# every include/ header quote-including a shadowed one is shadowed too, unchanged, so nested
# includes reach the private version. stderr names them (`shadow: ...`). A src file given as its own
# copy (`--shadow DIR src/x.c src/x.c`: an includer of an edited header) is shadowed by the DIRs
# only; the headers beside it in src/ are make's own.
set -e

if [ ! -f /.dockerenv ] && [ ! -d /opt/ido5.3 ]; then
    if [ -n "$EXTRA_CFLAGS" ]; then
        exec tools/dk env EXTRA_CFLAGS="$EXTRA_CFLAGS" tools/fdiff.sh "$@"
    else
        exec tools/dk tools/fdiff.sh "$@"
    fi
fi

OBJDIFF_FLAGS=""
SHADOW_ARGS=()
NON_MATCHING=
while [ "$1" = "--non-matching" ] || [ "$1" = "--reloc-ok" ] || [ "$1" = "--shadow" ]; do
    if [ "$1" = "--non-matching" ]; then
        NON_MATCHING=1
    elif [ "$1" = "--shadow" ]; then
        [ -d "$2" ] || { echo "Error: --shadow $2 is not a directory" >&2; exit 1; }
        SHADOW_ARGS+=(--shadow "$2")
        shift
    else
        OBJDIFF_FLAGS="--reloc-ok"
    fi
    shift
done

if [ -z "$2" ]; then
    echo "Usage: tools/fdiff.sh <copy.c> <src/.../original.c> [FUNC]" >&2
    exit 1
fi

COPY="${1#./}"
ORIG="${2#./}"
# A CRLF copy makes cfe print W513 for every line (and cwarn count them): refuse it before compiling.
if grep -q $'\r' "$COPY" 2>/dev/null; then
    echo "Error: copy has CRLF line endings: $COPY (write private copies with LF: newline='\\n')" >&2
    exit 2
fi
EXP="expected/$(python3 tools/project.py obj "$ORIG")"
[ -f "$EXP" ] || { echo "Error: expected object '$EXP' not found (run make expected)." >&2; exit 1; }

# One private directory per copy, holding the object under the unit's own name: the build's
# post-steps (scripts/split_game_rodata.py) read the unit name from the object's file name.
# Runs on the same copy are serialised by a lock on that directory, and each run compiles a
# snapshot of the copy taken when it started: an overlapping run (or an edit of the copy while
# an earlier run is still compiling) can no longer hand objdiff another run's object.
OBJDIR="build/.scratch/${COPY//\//_}"
OBJ="$OBJDIR/$(basename "${ORIG%.c}").o"
mkdir -p "$OBJDIR"
SNAPDIR=$(mktemp -d "$OBJDIR/.src.XXXXXX")
trap 'rm -rf "$SNAPDIR"' EXIT
SNAP="$SNAPDIR/$(basename "$COPY")"
cp "$COPY" "$SNAP"
exec 9>"$OBJDIR/.lock"
flock 9
rm -f "$OBJ"

STEP_ARGS=(--source "$SNAP")
[ -z "$NON_MATCHING" ] || STEP_ARGS+=(--define NON_MATCHING)
for flag in $EXTRA_CFLAGS; do STEP_ARGS+=(--extra "$flag"); done
SHADOW_I=""
if [ "$COPY" != "$ORIG" ]; then
    SHADOW_I=$(python3 tools/shadow.py "$COPY" --out "${OBJ%.o}.shadow" "${SHADOW_ARGS[@]}")
elif [ ${#SHADOW_ARGS[@]} -gt 0 ]; then
    SHADOW_I=$(python3 tools/shadow.py "$COPY" --no-beside --out "${OBJ%.o}.shadow" "${SHADOW_ARGS[@]}")
fi
for token in $SHADOW_I; do
    [ "$token" = "-I" ] || STEP_ARGS+=(--include-first "$token")
done

# The build's own steps for the original, retargeted at the copy and its private object.
STEPS=$(python3 tools/project.py steps "$ORIG" "$OBJ" "${STEP_ARGS[@]}")
[ -n "$STEPS" ] || { echo "Error: no build steps found for $ORIG" >&2; exit 1; }
while IFS= read -r step; do
    [ -n "$step" ] || continue
    # A compile failure (cfe: Error above) is a mismatch, exit 1 like objdiff.py's.
    eval "$step" || exit 1
done <<< "$STEPS"

if [ -n "$NON_MATCHING" ]; then
    echo "NON_MATCHING: not a match check"
    exit 0
fi

python3 tools/objdiff.py $OBJDIFF_FLAGS "$OBJ" "$EXP" "$3"
