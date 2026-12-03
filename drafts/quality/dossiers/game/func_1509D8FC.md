# func_1509D8FC (game, src/game/game_CA630.c)
## Sites
game:1509D8FC:punned-cast:uc3eb6 punned-cast: `(s8 *)&request` only satisfied the per-file `effectBroadcastColumn(s32, s8 *, u8)` declaration; the definition (game_1944C0.c) takes `void *`. a1 = addiu sp,0x2c at 0x1509DA80 either way.
game:1509D8FC:punned-cast:u93385 punned-cast: `*((u8 *)&arg2->value + 3)` read the low byte of the s32 command word at 8; the target loads it with `lbu a0,11(a3)` at 0x1509DB98, which the plain s32 field passed to the u8 parameter of func_150DEC28 also gives (Q1605, Q0594).
## Attempts
2026-12-03 2026-12-02 Cleanfunc_1509D8FC anthropic/claude-opus-5-5: effectBroadcastColumn declared `(s32, void *, u8)` (its definition), `&request` -> fdiff 0
2026-12-03 2026-12-02 Cleanfunc_1509D8FC anthropic/claude-opus-5-5: `func_150DEC28(arg2->value, ...)` -> fdiff 0 (sweep plain hit too)
2026-12-03 2026-12-02 Cleanfunc_1509D8FC anthropic/claude-opus-5-5: review: hidden `(arg1 == 6) & 0xFF` -> `arg1 == 6` with `func_151645C4(u8)` (its light.c definition) -> fdiff 0; hidden `(arg1 == 3) & 0xFF` -> `arg1 == 3` with the per-file `func_150DEC28(u8, u8)` // ORIG (caller-side andi a1,t0,0xff at 0x1509DBA8; with the s32 declaration the andi is missing, fdiff 1) -> fdiff 0
## Untried ideas
none
## Evidence
0x1509D9B0 `andi a0,t1,0xff` and 0x1509DBA8 `andi a1,t0,0xff`: caller-side narrowing of 0/1 compare results to u8 parameters. func_150DEC28 (game_10C090.c) never reads its second parameter; a stand-in game_10C090.c with `(u8 arg0, u8 arg1)` fdiffs 0 (.scratch/Cleanfunc_1509D8FC/standin_10C090.c).
