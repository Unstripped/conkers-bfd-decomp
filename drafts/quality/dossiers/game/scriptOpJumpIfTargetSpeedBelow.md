# scriptOpJumpIfTargetSpeedBelow (game, src/game/game_A28B0.c)
## Sites
game:150770E4:punned-cast:ub7f5a punned-cast: `*(f32 *)((u8 *)&D_800CC30C + slot * 0x32C)`: split label actors+0x3C as table base (removed in the copy)
## Attempts
2026-12-05 2026-12-05 continue unit (decomp-lead-5) CleanA28B0 anthropic/claude-opus-5-5: actors[slot].speed (speed f32 at 0x3C) -> RELOC-EQUIV OK (fdiff --reloc-ok exit 0)
## Untried ideas
retire D_800CC30C in scriptEvalActorCondition case 0, scriptOpMatchPlayerSpeed, scriptOpBeginMoveAtPlayerSpeed
## Evidence
lui at 0x1d00 identical word; lwc1 at 0x1d30 c4240000 (D_800CC30C+0) vs c424003c (actors+0x3C), same address 0x800CC30C
