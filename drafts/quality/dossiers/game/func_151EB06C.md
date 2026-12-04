# func_151EB06C (game, src/game/game_215960.c)
## Sites
game:151EB06C:punned-cast:ud760c punned-cast: `D8BB_OBJ58` (`*(struct Game1ED90CObject **)&D_80090058` over `extern s32`) in the paused-exit test; target lw a1 at 0x151EB144, beqz 0x151EB148. Removed (retype).
game:151EB06C:punned-cast:ub77bf punned-cast: func_151EDB58(D8BB_OBJ58); move a0,a1 at 0x151EB154. Removed (retype).
game:151EB06C:punned-cast:ua10d7 punned-cast: func_151EDB58(D8BB_OBJ5C); lw a0 at 0x151EB160. Removed (retype).
game:151EB06C:punned-cast:u8e524 punned-cast: D8BB_OBJ58 = 0; sw zero at 0x151EB168. Removed (retype).
game:151EB06C:punned-cast:ud1f35 punned-cast: `*(s32 *)&D_80090060 = (s32)D_891`; sw t5,0(at) at 0x151EB344 (resource, offset 0). Removed (typedef moved above the function, `.resource`).
game:151EB06C:punned-cast:u1ad18 punned-cast: if (D8BB_OBJ58 == 0); lw t5 0x151EB5A4, bnez 0x151EB5B0. Removed (retype).
game:151EB06C:punned-cast:ue924a punned-cast: D8BB_OBJ58 = func_151ED90C(...); sw v0 0x151EB5C8. Removed (retype).
game:151EB06C:punned-cast:uf3fed punned-cast: D8BB_OBJ5C = func_151ED90C(...); sw v0 0x151EB5E4. Removed (retype).
game:151EB06C:punned-cast:uebac0 punned-cast: (D8BB_OBJ58 != 0) && hasValue; lw a1 0x151EB694, beqz 0x151EB6A4. Removed (retype).
game:151EB06C:punned-cast:u70fd6 punned-cast: func_151EDBDC(.., D8BB_OBJ58, ..); a1 reused, jal 0x151EB714. Removed (retype).
game:151EB06C:punned-cast:u9885e punned-cast: (D8BB_OBJ5C != 0) && flag; lw a1 0x151EB724, beqzl 0x151EB730. Removed (retype).
game:151EB06C:punned-cast:ue42d2 punned-cast: func_151EDBDC(.., D8BB_OBJ5C, ..); a1 reused. Removed (retype).
game:151EB06C:punned-cast:u6b6ee punned-cast: `*(s32 *)&D_80090060 = (s32)D_7F6`; sw t4,0(a1) at 0x151EB87C, a1 = la D_80090060 hoisted to 0x151EB81C. Removed (`.resource`).
(hidden, untagged) `lim` reused for the D_800C3C9E cap and the power-of-ten digit loop: one declared slot; a split local shifts the `flag` spill temp sp+0x3C -> 0x38. Removed: D_800C3C9E read in place (uopt CSEs the four reads to one lh at 0x151EB520).
## Attempts
2026-12-03 D9 Cleanfunc_151EB06C anthropic/claude-opus: D_80090058/D_8009005C retyped `extern struct Game1ED90CObject *` (file scope, only declarer), D8BB_OBJ58/5C macros deleted -> fdiff 0
2026-12-03 D9 Cleanfunc_151EB06C anthropic/claude-opus: Game215960Sprite typedef moved above func_151EB06C, both `*(s32 *)&D_80090060` stores -> `D_80090060.resource =` -> fdiff 0
2026-12-03 D9 Cleanfunc_151EB06C anthropic/claude-opus: func_151EDBDC `(s32)object == D_80090058` -> `object == D_80090058` (not a tracked site) -> fdiff 0
2026-12-03 D9 Cleanfunc_151EB06C anthropic/claude-opus: lim split into lim + power (after count, before lim, between, function top, block-scoped in the loop if) -> 8/8/8/20/8; block-scoped `s32 cap`/`s16 cap` for the D_800C3C9E role -> 8/8; both block-scoped, outer lim deleted -> 8; D_800C3C9E read in place (no local) -> 0, applied, lim renamed power
2026-12-03 D9 Cleanfunc_151EB06C anthropic/claude-opus: `else { if .. else .. }` -> `else if` -> fdiff 0; arg0 -> dl rename -> fdiff 0
2026-12-03 D9 Cleanfunc_151EB06C anthropic/claude-opus: uninit offset: `s32 offset = 0;` -> 78, `offset = -0x10;` hoisted before the if -> 5 (pre-existing, original control flow)
2026-12-03 D9 Cleanfunc_151EB06C anthropic/claude-opus: variants.py scan (120) on the final copy: zeros are only truth-test respellings; nothing to apply
## Untried ideas
D8BB_SELECT (`(D8BBSelect *)levelSettings`) and D8BB_VIEWS (`(f32 *)renderViews` over `extern s32 renderViews`) views: types stream (levelSettings is `void *` in 13 files; renderViews has 5 different declarations across src/)
flagNodeData result `*(s32 *)((u8 *)actor + 0x64)`: needs the flag-node record type (flagNodeData proto in include/proto/game/game_C8950.h returns void *)
Game215960Command vs Gfx: func_151EDBDC takes Gfx *, func_151EA15C (GLOBAL_ASM) is declared with s32 dl: the 6 cursor casts go with a file-wide Gfx retype
## Evidence
Function at object .text 0x2BBC = 0x151EB06C, frame 0x98.
D_80090058 / D_8009005C: plain word lw/sw only (0x151EB144, 0x151EB160, 0x151EB168, 0x151EB5A4, 0x151EB5C8, 0x151EB5E4, 0x151EB694, 0x151EB724); the loaded a1 is passed straight to func_151EDB58/func_151EDBDC; func_151EDBDC compares its object argument to D_80090058 as a pointer (0x151EDE38).
D_80090060 first word = Game215960Sprite.resource (s32): sw at 0x151EB344 (D_891) and sw 0(a1) at 0x151EB87C (D_7F6).
D_800C3C9E: one `lh v0` at 0x151EB520 serving the -1, 0, 0x7D00 tests and the subtract (0x151EB524..0x151EB544); the digit loop keeps its power of ten in v0 too (0x151EB6B4..0x151EB6DC).
`flag` copy-propagated spill temp at sp+0x3C (sw at 0x151EB0A4 and 0x151EB0B0); any extra declared local moves it to sp+0x38.
