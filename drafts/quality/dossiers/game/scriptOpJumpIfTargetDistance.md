# scriptOpJumpIfTargetDistance (game, src/game/game_A28B0.c)
## Sites
game:1507839C:punned-cast:u18ab6 punned-cast: (s32 *)((u8 *)&actors + slot*0x32C) passed to actorDistanceXZ(void *, void *) -- removed (&actors[slot])
game:1507839C:punned-cast:ud978f punned-cast: same for actorDistance3D -- removed
game:1507839C:punned-cast:u39101 punned-cast: *(f32 *)((u8 *)&D_800CC2E8 + slot*0x32C), split label = actors+0x18 -- removed (actors[slot].position_y)
## Attempts
2026-11-30 continue-unit 2026-11-30b Cleanfunc_15078544 anthropic/claude-opus-5-5: actors typed, &actors[slot] to the void * callees, split label folded -> fdiff 3 TEXT OK / --reloc-ok 0; objdump -drz: words equal except lwc1 $f6 LO16 at 0x3088 (imm 0 D_800CC2E8 vs 0x18 actors) and its HI16 at 0x3054, both 0x800CC2E8
2026-11-30 continue-unit 2026-11-30b Cleanfunc_15078544 anthropic/claude-opus-5-5: scriptJump((s32) scriptOperand0) -> scriptJump(scriptOperand0) -> fdiff --reloc-ok 0
2026-11-30 continue-unit 2026-11-30b Cleanfunc_15078544 anthropic/claude-opus-5-5: variants scan: all scored variants full=2 reloc=2 (the label relocation), nothing to apply
## Untried ideas
none
## Evidence
actors = 0x800CC2D0 (config/symbols/game-us.txt); D_800CC2E8 - actors = 0x18 = position_y.
