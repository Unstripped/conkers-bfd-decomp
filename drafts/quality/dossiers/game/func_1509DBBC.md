# func_1509DBBC (game, src/game/game_CA630.c)
## Sites
none
## Attempts
2026-12-03 2026-12-02 Cleanfunc_1509D8FC anthropic/claude-opus-5-5: review: `((GameCA630Node *(*)[104])effectListHeads)[outer][...]` with `extern u8 effectListHeads[]` -> `extern GameCA630Node *effectListHeads[][104];` (the spelling of game_1944C0/game_1BA670/game_1D9F10) -> fdiff 0; sp3C/sp38/sp34 -> x/y/z after func_150E36BC(id, outX, outY, outZ) (game_1104D0.c)
## Untried ideas
none
## Evidence
sw zero at 0x1509DBD8/0x1509DBDC/0x1509DBE4: the three out-param initialisers are real stores
