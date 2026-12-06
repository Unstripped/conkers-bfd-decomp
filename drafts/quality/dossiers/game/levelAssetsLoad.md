# levelAssetsLoad (game, src/game/game_305D0.c)
## Sites
game:150031EC:punned-cast:ue936c punned-cast (removed): `func_1502B6BC((u32 *)&success, ...)` passed an s32 local to the callee's `u32 *statusOut` (game_57FA0.c writes `*state = 1` / `component & 0x0FFFFFFF` as u32).
## Attempts
2026-12-03 Polish_game_305D0 sonnet: review only.
2026-12-05 CleanlevelAssetsLoad opus: `u32 success;` (the callee's out-parameter type), `&success` passed without a cast -> fdiff 0 (exit 0). Unused frame local `Game305D0AssetEntry *entry` renamed `s32 pad` (Q2048: it keeps the frame; no reads) -> fdiff 0.
## Untried ideas
- file-local `void *func_1502B6BC(u32 *, s32, s32 *, s32, s32, s32)` differs from the definition (`s32`, variadic): left as is (shared proto game_57FA0.h is not included by this file).
## Evidence
`if (success != 0)` compares the word the callee stores through statusOut; codegen identical for s32/u32 (bnez on the reloaded word).
