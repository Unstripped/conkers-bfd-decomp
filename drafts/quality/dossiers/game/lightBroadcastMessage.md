# lightBroadcastMessage (game, src/game/effects/light.c)
## Sites
game:151616D0:punned-cast:u182b2 punned-cast: (s8 *)&data at the call, needed only by the file-local declaration effectBroadcastColumn(s32, s8 *, u8). Removed.
## Attempts
2026-12-02: cleanup Cleanfunc_15160A58 Cleanfunc_15160A58 anthropic/claude-opus-5-5: file-local declaration retyped to the owner prototype (s32, void *, u8) of game_1944C0.c:1277, &data passed bare -> fdiff 0
## Untried ideas
(none)
## Evidence
0x1438 addiu a1,sp,24 (&data), 0x1440 sw t6,28(sp) (data.arg2) in the jal slot; event byte lbu a2,39(sp) at 0x141C.
