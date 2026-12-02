# modelLoadBank01Resources (game, src/game/game_6A3D0.c)
## Sites
game:1503CF20:punned-cast:u4ac51 punned-cast: `(s32 *)&modelDisplayLists[modelIndex][i]` into func_1503D438; no codegen of its own (addu a0,t6,t7 at 0x1D4) - removed (typed u32 slot)
game:1503CF20:punned-cast:ua37c1 punned-cast: `(s32 *)&D_800C48F0[modelIndex][i]` into func_1503D438 (addu a0,t3,t1 at 0x238) - removed (typed u32 slot)
## Attempts
2026-11-29 cleanup polish game_6A3D0 claude-sonnet-5-5: names/review, casts=10 kept
2026-12-02 2026-12-02 Cleanfunc_1503D368 claude-opus: func_1503D438 slot parameter u32 *, modelDisplayLists u32 *[] (game_58F80 type), header unk8 u32 * -> fdiff 0 (whole object); split of the two-role `tmp` (separate vertexEnd local at 3 positions 96-97, first role inline 84, loop bound re-read 43) -> fails
## Untried ideas
`(s32)(hdr + 1)` for the `+ 0x38` stream start (no hack, polish only)
## Evidence
tmp home sp+0x68 (homes: result 0x74, i 0x70, size 0x6C = addiu a0,sp,108, tmp 0x68, hdr 0x64): the ternary result is stored there at 0x174/0x17C (sw a0/t7,104(sp)) and the D_800C48F0 loop bound at 0x220 (sw t2,104(sp)), reloaded at 0x250: two values in one home, tagged // ORIG.
