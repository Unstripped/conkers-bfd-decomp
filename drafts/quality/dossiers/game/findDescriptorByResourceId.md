# findDescriptorByResourceId (game, src/game/game_C9EC0.c)
## Sites
game:1509CA98:other:dad002 other (removed, now LAYOUT): `s32 i = 0;` on its own line before `while`; as1 places `move v1,zero` at 0x1509CAA0 (between lui a1 and ori a1) only when the init has an earlier .loc line than the loop line.
## Attempts
2026-12-02 PolishgameC9EC0 sonnet-5-5: plain/recipe nohit; `for (i = 0; ...)` moves move v1,zero by one instruction.
2026-12-05 continue unit (decomp-lead-5) CleanC9EC0 opus: variants try: for-init 2 rows; for header split over two lines 2 rows; `i = 0; while (...) {` on ONE line 2 rows (same diff as for-init: move v1,zero after addiu v0 at 0x1509CAA8); `s32 i = 0; while` on one line 2 rows; `i = 0;` own line + while 0; `i = 0;` own line + `for (; ...)` 0; `s32 i = 0;` + `for (; ...)` 0; `s32 i = 0;` + do-while 0; pointer-cursor for 15 rows. Kept decl-init + while, FAKE -> LAYOUT (Q1022, Q2255). fdiff 0.
## Untried ideas
none needed.
## Evidence
Target 0x1509CA98: lui v0 / lui a1,0x1fff / move v1,zero (0x1509CAA0) / ori a1 / addiu v0 / li a2,204; loop unrolled x4 (bne v1,a2 at 0x1509CB54).
