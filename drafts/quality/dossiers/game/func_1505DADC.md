# func_1505DADC (game, src/game/game_83300.c)
## Sites
game:1505DADC:dead-if:55527f dead-if: `if (index) {}` adds two loop blocks; without it uopt colours actors base s4 / 812 s5 / priority s6 / result s7 / excluded s8 instead of the target priority s4 / actors s5 / 812 s6 / excluded s7 / result s8 (17 lines, registers only). classify kept (class 1).
game:1505DADC:punned-cast:u78c2e (fixed 2026-12-02): `(s16 *)&angle` -> actorMeasureToSlot angleOut retyped u16 *.
## Attempts
2026-12-02 continue unit Cleanfunc_1505DADC claude-opus: actorMeasureToSlot angleOut s16* -> u16* (+ findPlayerInFrontArc angle u16) -> fdiff 0 (kept)
2026-12-02 continue unit Cleanfunc_1505DADC claude-opus: comma `(hitDistance *= hitDistance, !(hitDistance < distance))` -> `!((hitDistance *= hitDistance) < distance)` -> fdiff 0 (kept); `>=` / `<=` forms 2
2026-12-02 continue unit Cleanfunc_1505DADC claude-opus: dead-if removal 17; continue chains 18/23; nested if 17; do-while 19; while 19; (u8) self index 17; &arr[index] 17; variants scan of the removal (88) best 17
## Untried ideas
uopt -l5 adjsave comparison of priority/result/excluded vs the actors/812 constant webs with and without the guard (trace in .scratch/Cleanfunc_1505DADC/t/trD_*.txt, not analysed to a lever)
## Evidence
0x7c8c frame 0xf0; loop counter s1 (andi t8,s1,0xff at 0x7f04); index copy v0 at 0x7d3c for both index compares; div by s6 (812) at 0x7d4c inside the loop; priority s4, result s8, excluded s7, actors s5, 812 s6.
