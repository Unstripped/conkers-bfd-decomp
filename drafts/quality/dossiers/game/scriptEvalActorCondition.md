# scriptEvalActorCondition (game, src/game/game_A28B0.c)
## Sites
game:15078A60:punned-cast:u355d3 (base u990b9) punned-cast: case 0 `(s32)*(f32 *)((u8 *)&D_800CC30C + actorIndex * 0x32C)`, f32 actors[i]+0x3C (struct127 xz_velocity) inside GameA28B0State pad20; blocked on the file-wide carve (carve-request.md).
game:15078A60:punned-cast:u91e8e (base ucde02) punned-cast: case 1 s32 actors[i]+0x2E4 (D_800CC5B4) inside pad2CB; blocked (carve).
game:15078A60:punned-cast:ub13bb (base uf5ae2) punned-cast: case 2 s32 actors[i]+0x2E8 (D_800CC5B8); blocked (carve).
game:15078A60:punned-cast:uf523b (base uc73b2) punned-cast: case 3 s32 actors[i]+0x2EC (D_800CC5BC); blocked (carve).
game:15078A60:punned-cast:u192a1 (base u75986) punned-cast: case 9 actors[i].nested_31C via D_800CC5EC, then `lh +8` / `lbu +0x16`: needs GameA28B0NestedState field_8 (s16) / field_16; blocked (carve).
game:15078A60:punned-cast:ufd510 (base u654b4) punned-cast: case 10 f32 actors[i]+0x28 (D_800CC2F8, struct127 heightAboveGround) inside pad20, which other functions index at [0x1A]/[0x1B]; blocked (carve + pad fold).
Fixed: u0e004 (case 4 -> `.position_y`), ufe203 (case 5 -> `.field_44`), u6ea21 (case 6 `&actors[actorIndex]`), c3e09f (case 6 heading math: u8 angle + u8 difference, no mask).
## Attempts
2026-12-03 continue unit (decomp-lead-4) CleanscriptEvalActorCondition anthropic/claude-opus-5-5:
- carve trial (pad20 -> heightAboveGround/xz_velocity, padB1 -> field_102/stunned, pad10F -> field_13C/health, pad2CB -> field_2E4/2E8/2EC, nested field_8/16/playerMode/matrix_physics) with every case as actors[i].field -> fdiff --reloc-ok 0; dropped: it put other functions' pad20[0x1A/0x1B], padB1[0x56], pad10F[0x30/0xBA/0xBB/0xC1] indices out of bounds, and any record text change stales 186/208 functions (lead ruling B: body-only)
- case 9 `nested` at function scope -> -g3 frame 0x28 -> 0x30 (fdiff 1); block scope -> 0 (Q1716/Q2089)
- case 6: drop `& 0xFF` on heading alone (v1) -> variants text 211; `(u8)(...)` result cast (v3) -> 211; one-statement heading `(field_7A >> 8) - 0x40` (v2/v4/w9/x16/x18) -> text 85..264; `(u8)(u8)(u32)fexpr - heading` (v5), `(u8)((u8)fexpr - heading)` (w7), u8 angle local (w13/w14/w15), u8 difference (x17/x21) -> match; angle before heading (x20) -> text 93. Kept x17 (u8 angle, u8 difference).
- body-only respellings (no record edit): cases 4/5/15/17/18 -> existing view fields, cases 7/8/13/16 -> pad-index views (pad10F[0x2D], padB1[0x53], actors[0].padB1[0x51], pad10F[0xBB]) -> fdiff --reloc-ok 0 (9 LO16 addend words, rawword_proof.txt)
- variants scan --max 0 on the final body: nothing below the reloc-only baseline (full=25 text=7 reloc=18)
## Untried ideas
the 6 blocked sites: apply carve-request.md (types stream, budgeted re-review of the 186 functions reaching GameA28B0State), then the forms listed there.
## Evidence
0x3660 frame 0x28; 0x3830 `lhu a1,0x7A(v0)`; 0x3844-0x384c `sra t9,a1,8; addiu t0,t9,-64; sb t0,27(sp)` (u8 heading spilled across the call); 0x3854 jal func_150484A0; 0x3868 `lbu a1,27(sp)`; 0x3870-0x38ec f32->u32 conversion (0x4F000000 fixup); 0x38f0 `subu v0,t2,a1`; 0x38f4 `andi t4,v0,0xff`; 0x38fc `slti at,t4,129`.
0x39b8 `lh t9,8(v0)` (s16 at playerData+8; struct126 declares u16 unk8); 0x39c4 `lbu t0,22(v0)`.
0x3a24 `lbu a2,120(t3)` / 0x3a38 `lbu a2,125(t4)` off actors[0]+0x31C (struct126 playerMode / matrix_physics).
Switch without default: 0x3670 `sltiu at,t6,19; beqz -> 0x3b58` reads `value` (sp+36) uninitialised for operand2 >= 19 (original control flow).
