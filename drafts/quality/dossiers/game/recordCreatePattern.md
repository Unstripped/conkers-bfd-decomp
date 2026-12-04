# recordCreatePattern (game, src/game/game_36680.c)
## Sites
game:1500B3B0:punned-cast:u0aabf punned-cast: ((u8 *)&alphaWord)[3] low byte of an s32 parameter (fixed: u8 alpha)
## Attempts
2026-12-03 continue unit (decomp-lead-4) CleanBundleGame7 anthropic/claude-opus-5-5: u8 alpha parameter -> fdiff 0; extern f32 *recordPlacementPatterns[] (drops (f32 **) casts) -> fdiff 0; (s32)x / x / (s16)x argument spellings and dropping (s32) on the u16 parity -> fdiff 0 each
## Untried ideas
none
## Evidence
sw a1,212(sp) at entry, lbu t9,215(sp) at 0x1500B624 (u8 parameter home read)
