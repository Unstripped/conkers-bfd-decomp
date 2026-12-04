# placedObjectDraw (game, src/game/game_13F9D0.c)
func_151137D4
## Sites
game:151137D4:other:528420 other: `flags = object->effectFlags; if (object->effectFlags != 0)` re-read beside the local copy. The target loads effectFlags once (`lhu v1,108(s1)` at 0x1394/0x1378 slot), tests v1 (`beqz v1` at 0x1398), uses v1 for `andi t7,v1,1` (0x139c) and copies it into the flags register (`move v0,v1` at 0x13a4) for the 0x10/0x20 tests. Fixed: `flags = object->effectFlags; if (flags) {` (bare truth test on the u16 local).
## Attempts
2026-12-01 Polishgame13F9D0 sonnet-5-5: plain `flags != 0` and comma spellings -> fdiff mismatch.
2026-12-04 CleanBundleGame6 opus-5-5 (variants.py try, 18 bodies): u16 flags: `if (flags)` 0, `if ((flags = object->effectFlags))` 0, `if ((flags = ...) != 0)` 3, `flags != 0` 3, `if (object->effectFlags [!= 0]) { flags = object->effectFlags;` 8; s32/u32 flags: test-then-copy 0, the other spellings 7. Kept `if (flags)` (u16, unchanged declaration) -> whole-file fdiff 0.
## Untried ideas
(none: fixed)
## Evidence
frame 0x30; object in s1 (move s1,a1 at 0x12c4); effectFlags loaded once: `lhu v1,108(s1)` (0x1378 bnel slot, 0x1388 beqzl slot, 0x1394).
