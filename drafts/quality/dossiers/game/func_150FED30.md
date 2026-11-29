# func_150FED30 (game, src/game/game_12C1E0.c)
## Sites
none left (base: 4 punned-casts `*(u8 *)((u8 *)&arg1 + 3)` low-byte reads of s32 arg1).
## Attempts
2026-11-29 H3 H3 anthropic/claude-opus-5-5: arg1 retyped u8 with plain uses -> 0 (no arg1 expression is reused across calls; every use was already lbu sp+0x15F from the home). Caller game_981E0.c declaration -> (u8 *, u8, s32): stand-in .scratch/H3/standin_game_981E0.c (base-derived: exit 3 TEXT OK, the pristine base copy gives the same exit 3 because the working-tree file and expected/ moved on; the same two-line hunk on the working-tree file: fdiff 0).
## Untried ideas
arg0 typed as the emission owner struct (views).
## Evidence
target: lbu t4,351(sp) / lbu a1,351(sp) / lbu t2,351(sp) before each call.
