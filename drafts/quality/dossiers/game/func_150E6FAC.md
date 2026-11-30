# func_150E6FAC (game, src/done/game/game_113D60.c)
## Sites
none (review only)
## Attempts
2026-11-30 U Cleanfunc_150E70EC claude-opus: Game113D60Model/Game113D60Node file-local records for model->node and node->direction -> fdiff 0; u8/s32 angle -> 7 diffs
## Untried ideas
retype arg0/arg1 to Vec3f * / an actor record with position at 0x14 and effect list at 0x2F4 (external signature; proto regen)
## Evidence
0x760 sh t6,42(sp) and 0x774 lbu a0,43(sp): angle has a real halfword home (s16).
