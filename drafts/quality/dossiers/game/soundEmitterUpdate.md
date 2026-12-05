# soundEmitterUpdate (game, src/game/game_1A5C00.c)
## Sites
game:151787AC:other:096939 other: else-arm `z = emitter->pos.s.z; tz = z;` (tag dropped as ordinary Q0601; local renamed packedZ). Its candidate keeps the entry loads of emitter->x/y/z in a1/a2/a3 (0x90-0x98) instead of v1/a1/a2.
## Attempts
2026-12-05 continue unit (decomp-lead-5) CleansoundEmitterUpdate anthropic/claude-opus-5-5 (variants.py try, text measure):
- plain `tz = emitter->pos.s.z;`, z deleted -> 18 (temps 0x60-0x68 shift +4 and the x/y/z register shift)
- plain with `pad[5]` or z kept as an unused word -> 10 (only the v1/a1/a2 vs a1/a2/a3 shift)
- block-scoped `s32 z` in the else arm, read first or last -> 10
- function-scope z read first in the arm -> 0; renamed packedZ -> 0 (kept)
- z read before the if and tested (`z = pos.s.z; if (z == -0x8000)`) -> 10 (s16 z too)
- reuse pz for the arm read -> 16; px/py/pz for all three -> 81; three function-scope x/y/z locals -> 87; s16 z -> 74
## Untried ideas
none needed (site retired as ordinary C)
## Evidence
0x8C `lh v0,0x14(s3)` is the only pos.s.z load before the arms; the else arm converts that register (`mtc1 v0,$f8` 0xD0, `cvt.s.w $f22` 0xDC). x/y/z field loads a1-a3 at 0x90-0x98, reused after the if (`mtc1 a1,$f10` 0xC4/0xE8, a2 0xEC, a3 0x114). v1 is unused in 0x8C-0x1CC.
