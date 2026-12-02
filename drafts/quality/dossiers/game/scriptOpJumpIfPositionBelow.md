# scriptOpJumpIfPositionBelow (game, src/game/game_A28B0.c)
## Sites
game:1507911C:punned-cast:uc1d5e punned-cast: byte view ->position_y (removed: actors[index].position_y)
game:1507911C:punned-cast:u673f8 punned-cast: byte view ->position_x (removed: actors[index].position_x)
## Attempts
2026-12-02 Cleanfunc_15076FA8 opus-5-5: both views -> actors[index].field, (s32) casts dropped -> identical words, fdiff --reloc-ok 0; review probes: index = 0; if (op3 & 1) ... -> 7, ternary -> 19 (current flag-as-index spelling kept)
## Untried ideas
none
## Evidence
0x3d58 move v0,t1 copies the masked bit as index 0 when the flag is clear; 0x3d90 addu a1,t2,t3 one element base for lwc1 0x18(a1) (0x3d94) and 0x14(a1) (0x3db4)
