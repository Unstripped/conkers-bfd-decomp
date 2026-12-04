# func_1500A2AC (game, src/game/game_36680.c)
## Sites
game:1500A2AC:punned-cast:uf72d1 punned-cast: byte read *((u8 *)&indices + effectId - 0x33) of a stack copy of the word D_80095B70 (lw/sw at 0x1500A2C4/0x1500A2D0, lbu a1,-0x33 at 0x1500A2E0)
## Attempts
2026-12-03 continue unit (decomp-lead-4) CleanBundleGame7 anthropic/claude-opus-5-5: const u8 indices[] = { 2, 3, 4, 5 } (Q1823) -> text identical except %hi/%lo(.rodata+0) for D_80095B70; .rodata 0x50 (templates at 0/4, jump table moves to +8) -> fdiff 1 until the game_36680 rodata split lands; link proof (.scratch/CleanBundleGame7/linkproof, rodata/link_check.py) .text identical, sub-pools == ROM
## Untried ideas
none: the const table is the original form; it lands with the rodata split (.scratch/CleanBundleGame7/rodata/c36680_cfg.py)
## Evidence
ROM 0x80095B70 = 02030405, read only by this function; IDO emits const local templates ahead of every jump table of the TU, also of earlier functions (func_15009334)
