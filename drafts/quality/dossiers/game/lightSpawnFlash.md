# lightSpawnFlash (game, src/game/game_36680.c)
## Sites
game:1500A2F4:punned-cast:u160ba punned-cast: byte read *((u8 *)&indices + effectId - 0x38) of a stack copy of the halfword lightFlashSelectors (lhu/sh at 0x1500A30C/0x1500A318, lbu a1,-0x38 at 0x1500A328)
## Attempts
2026-12-03 continue unit (decomp-lead-4) CleanBundleGame7 anthropic/claude-opus-5-5: const u8 indices[] = { 0, 1 } (Q1823) -> template at .rodata+4, same result and rodata split as func_1500A2AC
## Untried ideas
none (lands with the rodata split)
## Evidence
ROM 0x80095B74 = 00010000 (two bytes + two zero alignment bytes), read only by this function
