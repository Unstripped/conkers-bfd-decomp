# actorGetExpressionRecord (game, src/game/game_AB760.c)
## Sites
game:1507E908:other:5c7e9f other (removed): pointer step back one 8-byte record before the read.
## Attempts
2026-12-02 PolishgameAB760 sonnet-5-5: plain/recipe nohit.
2026-12-05 continue unit (decomp-lead-5) CleanC9EC0 opus: descriptor[-1].dataAddress 1 row (no addiu); descriptor--; then descriptor->dataAddress 0 (KEPT untagged); dataAddress retyped u8 * with expressionAddress + expressionIndex * 0xA (offset-first addu kept) drops the int-to-pointer cast, fdiff 0.
## Untried ideas
none.
## Evidence
Target: lw a0,-8(v1) at 0x1507E93C, executed dead decrement addiu v1,v1,-8 at 0x1507E944, addu v0,t8,a0 (index*10 first).
