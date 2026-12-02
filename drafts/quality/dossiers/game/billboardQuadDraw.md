# billboardQuadDraw (game, src/game/game_1A89B0.c)
## Sites
game:1517D074:noop-arith:uadcce noop-arith: [count * 4 + 0] in the flag chain; fixed by dropping + 0
## Attempts
2026-12-01 2026-12-01: cleanup Cleanfunc_15148AF4 Cleanfunc_15148AF4 anthropic/claude-opus-5-5: hand plain removal -> fdiff 0
## Untried ideas
return (s32)gdl / s32 gdl in billboardQueueFlush: Gfx * return and parameter need the file-scope declarations retyped (stales the fresh func_1517B500/func_1517B6E8/recordTableSort reviews) (review)
## Evidence
each flag store re-indexes billboardVertexBuffers[drawBufferIndex] (lbu 0(s1) at 0x1f94/0x1fbc/0x1fd8/0x1ff8); sh zero,54 at 0x1fb8 then lhu v1,54 at 0x1fd0 (chained assignment reload, Q0831)
