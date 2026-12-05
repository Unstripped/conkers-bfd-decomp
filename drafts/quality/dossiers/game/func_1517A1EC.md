# func_1517A1EC (game, src/game/game_1A7490.c)
## Sites
game:1517A1EC:other:aa2933 other: `(phase = arg0->phaseB2) != 0 && (arg0->phaseB2 >> 4) == (arg0->phaseB2 & 0xF)` dead phase copy steering the phaseB2 value into v1 (removed)
## Attempts
2026-12-05 continue unit (decomp-lead-5) CleansoundEmitterUpdate anthropic/claude-opus-5-5 (variants.py try, full):
- `(phase = arg0->phaseB2) != 0 && (phase >> 4) == (phase & 0xF)` -> 4 (u8, s32, u32 phase alike)
- no local, `arg0->phaseB2 != 0 && ...` -> 4
- `(phase = arg0->phaseB2) && (phase >> 4) == (phase & 0xF)` -> 0 (kept), with `fadeB3 == 0` or `!fadeB3` alike
- no local, bare `arg0->phaseB2 && ...` -> 0
- `phase = arg0->phaseB2;` before the if -> 2
## Untried ideas
none (site removed)
## Evidence
0x384 `lbu v1,0xB2(a0)` once; `beqz v1` 0x388; `andi t4,v1,0xf` 0x38C; `sra t5,v1,4` 0x390; `bnel t4,t5` 0x394.
