# actorApplyBuoyancy (game, src/game/game_83300.c)
## Sites
game:15058F24:other:bcad8a other: `arg2 = arg1;` writes the unread third parameter so it has no home store; the copy lives in $f12 (mov.s $f12,$f20 at 0x30f4) for the 0x20 scale.
## Attempts
2026-12-02 continue unit Cleanfunc_1505DADC claude-opus: separate copy local at entry or after rise -> 8 (sw a2,0x18(sp) at 0x30e8, bc1fl -> bc1f); adjusted-depth local (arg1 kept for the scale) -> 91
## Untried ideas
none with a real use of the third parameter (callers pass 1.0f, the target never reads a2)
## Evidence
0x30d4: no sw a2; a1 -> $f20, copy $f12; caller game_83300.c:863 passes lui a2,0x3f80.
