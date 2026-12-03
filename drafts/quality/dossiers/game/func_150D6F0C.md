# func_150D6F0C (game, src/game/game_103BE0.c)
## Sites
game:150D6F0C:noop-arith:ueb2b3 noop-arith: removed (Game103BE0Large view of arg0 + 0xA8).
## Attempts
2026-12-03 2026-12-02 Cleanfunc_150D3A68 anthropic/claude-opus-5-5: member view with field08 * (field08 * field18) -> 2 (mul.s operands swapped); field08 * (field18 * field08) -> 1; field18 * field08 * field08 -> 0, whole-file fdiff OK.
## Untried ideas
none
## Evidence
mul.s f10,f8,f12 at 0x150D6F90, mul.s f16,f10,f12 at 0x150D6F98 (rate * t, then * t).
