# func_150CAA04 (game, src/game/game_F5D80.c)
## Sites
game:150CAA04:punned-cast:u1f586 punned-cast: `((s16 *)&arg8)[1]` read arg8's home low half (lh a0,0xCA(sp) at 0x150CAB14). Removed: `s16 arg8`.
game:150CAA04:punned-cast:uab937 punned-cast: `((u8 *)&arg14)[3]` read arg14's home low byte (lbu a3,0xE3(sp) at 0x150CABF0). Removed: `u8 arg14`.
## Attempts
2026-12-02 continue unit (decomp-lead-3) Cleanfunc_150CAA04 anthropic/claude-opus-5-5: sweep plain (s32 arg8/arg14 bare) hit for both (register-passed narrow arguments, Q0594/Q1811); kept the family signature `s16 arg8`/`u8 arg14` (Q2096, func_150CDCF4) -> fdiff 0. Review: temp_v0/sp2C/sp24 -> particle/damping/random, func_15130374 shared (void *) prototype, (s16) argument cast dropped -> fdiff 0.
## Untried ideas
Type the spawned particle (+0xA8 damping word, read by func_150CAC28) (types stream).
## Evidence
Frame 0xA8; stack args at 0xB8.. (arg8 home 0xC8, arg14 home 0xE0); no direct callers (callback table).
