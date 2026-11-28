# func_151EBB50 (game, src/game/game_215960.c)
## Sites
game:151EBB50:punned-cast:u3ede2 punned-cast: `((s16 *)&D_80090060)[3] = 0x10` = sh t0,6(a1) at 0x3b7c (sprite width before the 16x16 draw)
game:151EBB50:punned-cast:u15a48 punned-cast: `((s16 *)&D_80090060)[4] = 0x10` = sh t0,8(a1) at 0x3b80 (height)
game:151EBB50:punned-cast:u0cf94 punned-cast: `((s16 *)&D_80090060)[3] = 0x20` = sh v1,6(a1) at 0x3bb4 (width restored after the call)
game:151EBB50:punned-cast:uff32d punned-cast: `((s16 *)&D_80090060)[4] = 0x20` = sh v1,8(a1) at 0x3bbc
game:151EBB50:punned-cast:u58c5b punned-cast: `((s8 *)&D_80090060)[0xA] = 4` = sb t7,10(a1) at 0x3c58 (format G_IM_FMT_I)
game:151EBB50:punned-cast:ub9bab punned-cast: `((s8 *)&D_80090060)[0xB] = 1` = sb t8,11(a1) at 0x3c5c (size G_IM_SIZ_8b)
game:151EBB50:punned-cast:ue4150 punned-cast: `((s16 *)&D_80090060)[3] = 0x40` = sh t0,6(a1) at 0x3c64
game:151EBB50:punned-cast:u2fdad punned-cast: `((s16 *)&D_80090060)[4] = 0x40` = sh t0,8(a1) at 0x3c68
game:151EBB50:punned-cast:u0cf94#2 punned-cast: `((s16 *)&D_80090060)[3] = 0x20` = sh v1,6(a1) at 0x3ca0
game:151EBB50:punned-cast:uff32d#2 punned-cast: `((s16 *)&D_80090060)[4] = 0x20` = sh v1,8(a1) at 0x3ca4
game:151EBB50:punned-cast:u60c42 punned-cast: `((s8 *)&D_80090060)[0xA] = 0` = sb zero,10(a1) at 0x3ca8 (format G_IM_FMT_RGBA)
game:151EBB50:punned-cast:ubeee5 punned-cast: `((s8 *)&D_80090060)[0xB] = 3` = sb t5,11(a1) at 0x3cac (size G_IM_SIZ_32b)
None steer codegen: all are views of an untyped `extern s32 D_80090060` that is really the sprite descriptor
func_151ED29C/func_151ED430 read (resource +0, width u16 +6, height u16 +8, format u8 +0xA, size u8 +0xB).
## Attempts
2026-11-28 cleanup Clean151EBB50 anthropic/claude-opus-5-5: sweep on the base copy: plain/recipe nohit on all 12.
Moved the file's `Game215960Sprite` typedef above func_151EBB50 (+4 member `u8 pad4[2]` -> `s16 field_4`, matching
game_70200.c Game70200TextureInfo), retyped both `extern s32 D_80090060;` declarations to `extern Game215960Sprite
D_80090060;` (and the `#if 0` func_151EC3E8 candidate store to `.resource`), wrote the 12 sites (plus the two
`(&D_80090060)[0]` resource stores) as field stores with gbi.h format/size constants
-> fdiff exit 0 (whole object), clint uninit exit 0, cfe warnings 0 -> 0. All 12 sites fixed.
## Untried ideas
Shared header type for D_80090060 (game_70200.c declares it `Game70200TextureInfo`, same layout minus format/size):
header-request.md (TypesOwner).
func_151ED430 `void *arg1` -> `Game215960Sprite *arg1` would drop its five `((Game215960Sprite *)arg1)->` casts;
callers pass `u8[]` descriptors (D_800917F8, D_800917EC, D_80091804, D_80091810, D_8009181C, D_80091828, D_8009013C):
retype those externs too (polish, other functions).
func_151ED29C `u8 *arg1` with `*(u16 *)(arg1 + 6)` views: same struct (polish, other function).
D_800E0BD8 views: 14 `((s32 *)D_800E0BD8)[0x204/4..0x238/4]` reads; the owner game_20F9A0.c declares `extern u8 **D_800E0BD8;`
(string-pointer table it allocates); retype this file's extern from the `Game215960State *` view to `u8 **` and write
`(s32)D_800E0BD8[0x81]`.. for func_15042D94's s32 text argument (touches func_151E84B0, func_151EB96C, func_151EC178: polish).
## Evidence
Target (expected/build/game-integrated/us/src/game/game_215960.o, func_151EBB50 at 0x36a0): `D_80090060` formed once
per block (lui/addiu a1 at 0x3b28/0x3ba4/0x3bc8+0x3c10/0x3c8c) and stored by offset: sw +0 at 0x3b78/0x3c60, sh +6/+8
at 0x3b7c/0x3b80/0x3bb4/0x3bbc/0x3c64/0x3c68/0x3ca0/0x3ca4, sb +0xA/+0xB at 0x3c58/0x3c5c/0x3ca8/0x3cac.
After each draw the function restores 0x20/0x20 (and RGBA/32b): the descriptor defaults are a 32x32 RGBA32 sprite.
