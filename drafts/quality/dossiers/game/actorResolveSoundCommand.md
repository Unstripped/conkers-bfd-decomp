# actorResolveSoundCommand (game, src/game/game_981E0.c)
## Sites
game:1506E46C:other:36531d `value |= 0; // FAKE`: re-stores $a3 (value) between field = (u32)value >> 16 and the field != 0 test (post-uopt ucode: str $a3 between str $v1 and the neq), so the shr is not copy-propagated into the test and srl lands in field's $v1. KEPT.
## Attempts
2026-12-02 2026-12-02 continue unit Cleanfunc_1506B3B8 anthropic/claude-opus-5-5: plain (line removed) -> 3 (srl v0,a3,16 / beqzl v0 / sw v0,24(sp) instead of v1: uopt CSE temp $v0 copied into $v1); if ((field = (u32)value >> 16) != 0) -> 3; if (field) -> 3; field > 0 / field >= 1 -> 3; field = (u32)value / 0x10000 -> 3; field = value; field >>= 16 -> 3; no field for the high half ((u32)value >> 16 at both uses) -> 59; value &= 0x7FFF instead of field = value & 0x7FFF; value = field -> 11 (8 with the tag kept); func_1000F568(field, count) -> 39; variants.py scan of the plain body -> best 3 (truth/swap/width variants)
## Untried ideas
A real statement redefining value between the shift and the test (the target has none: srl at 0x3850, beqzl at 0x3854); a bitfield/union view of the sound command word whose high-half read is an ilod (Q1148) if the command word lives in memory at that point.
## Evidence
0x3850 srl v1,a3,0x10; 0x3854 beqzl v1; 0x385c sw v1,24(sp) (the same home as the field & 0x7FFF spill at 0x3788/0x37a8/0x37c8); 0x3880 andi t8,v1,0x1f after randomU32; 0x3884 andi t9,a3,0x7fff; move a3,t9.
