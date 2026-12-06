# actorGetExpressionCount (game, src/game/game_AB760.c)
## Sites
game:1507E968:other:655d6d other (removed): pointer step back one 8-byte record before the read.
## Attempts
2026-12-02 PolishgameAB760 sonnet-5-5: plain/recipe nohit.
2026-12-05 continue unit (decomp-lead-5) CleanC9EC0 opus: descriptor[-1].sizeBytes 12 rows (no addiu); descriptor--; then descriptor->sizeBytes 0 (KEPT untagged); sizeBytes retyped u32 (record used only by the two expression functions) drops the (u32) cast, fdiff 0.
## Untried ideas
none.
## Evidence
Target: lw v0,-4(v1) at 0x1507E9C4, then the dead decrement addiu v1,v1,-8 at 0x1507E9CC (executed), divu at 0x1507E9D0.
