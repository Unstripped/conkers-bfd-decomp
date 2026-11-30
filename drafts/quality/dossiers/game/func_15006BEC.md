# func_15006BEC (game, src/game/game_33990.c)
## Sites
game:15006BEC:volatile:7f261b volatile: keeps sw v0,0x4c(sp) at 0xb68 of the unused func_151DCEF0 result
game:15006BEC:other:8262c6 other: (u8 *)(u32)&D_800BE35A integer cast keeps the IV init at addiu s4,v0,5 (0x8a0)
game:15006BEC:punned-cast:ub09c2 punned-cast: ((u64 *)&D_800C3A60)[i] (fixed)
## Attempts
2026-11-30 cleanup Cleanfunc_15167C58 anthropic/claude-opus-5-5: u64 D_800C3A60[] extern -> D_800C3A60[i] & flag; fdiff 0
2026-11-30 cleanup Cleanfunc_15167C58 anthropic/claude-opus-5-5: out init &D_800BE35A 2 lines; out[0..4] + out += 5 2; &D_800BE358[2] / D_800BE358 + 2 14; extern u8 D_800BE35A[] 2; init at function top / before the D_800BE3F0 test 38
2026-11-30 cleanup Cleanfunc_15167C58 anthropic/claude-opus-5-5: volatile alternatives (struct one/two fields, s32[1]) measured on func_15007360: all lose the store
## Untried ideas
the save header as a struct whose header stores share a non-constant base (permuter not run)
## Evidence
0x878 lui/addiu v0,D_800BE35A; 0x88c-0x89c sb 0..4(v0); 0x8a0 addiu s4,v0,5; 0xb68 sw v0,0x4c(sp) after func_151DCEF0
