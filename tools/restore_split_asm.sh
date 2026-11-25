#!/bin/sh
# Restore GLOBAL_ASM .s files deleted by a mid-unit re-split.
#
# A `make split` / splat run while agents work deletes the .s of every function
# matched since the agents' base commit, so their private copies (still GLOBAL_ASM
# for those functions) stop compiling. This writes back every GLOBAL_ASM body the
# sources at <commit> name and that is missing from asm/ now; existing files are
# never overwritten and nothing is pruned.
#
# usage: tools/restore_split_asm.sh <commit>
set -eu
[ $# -eq 1 ] || { echo "usage: $0 <commit>" >&2; exit 64; }
exec tools/dk python3 scripts/prepare_nonmatching_asm.py --profile us --from-rev "$1" --missing-only
