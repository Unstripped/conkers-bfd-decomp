# func_150FEFD0 (game, src/game/game_12C1E0.c)
## Sites
none left (base: noop-arith u86c00/u86c00#2 `*(f32 *)((u8 *)arg2 + 0)`, punned-cast ua1348 `(void **)&sp34`).
## Attempts
2026-11-29 H3 H3 anthropic/claude-opus-5-5: arg2 typed f32 * (no C caller) -> arg2[0..2]; sp34/sp30 -> void *input/output passed &input/&output -> 0.
## Untried ideas
arg0 position view (+0x14) as a struct.
## Evidence
s0 = arg2, swc1 0/4/8(s0) on both copy paths.
