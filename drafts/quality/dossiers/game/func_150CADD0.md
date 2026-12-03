# func_150CADD0 (game, src/game/game_F5D80.c)
## Sites
game:150CADD0:punned-cast:u0f21e punned-cast: `((s16 *)&arg8)[1]` (lh a0,0xCA(sp) at 0x150CAE54). Removed: `s16 arg8`.
game:150CADD0:punned-cast:u54b24 punned-cast: `((u8 *)&arg14)[3]` (lbu t9,0xE3(sp) at 0x150CAF84 stored sw t9,0x10(sp) at 0x150CAFF0 as effectSpawn's stack argument). Removed: `u8 arg14`.
## Attempts
2026-12-02 continue unit (decomp-lead-3) Cleanfunc_150CAA04 anthropic/claude-opus-5-5: sweep plain hit for u0f21e, nohit for u54b24 (s32 arg14 loads lw 0xE0 for the stack argument, Q2096); `s16 arg8`/`u8 arg14` parameters (trialA) -> fdiff 0; (s16) argument cast dropped -> fdiff 0.
## Untried ideas
none
## Evidence
Same callback family as func_150CDF10 (game_FB060.c) which declares s16 arg8, u8 arg14.
