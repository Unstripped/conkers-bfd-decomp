# func_15182FDC (game, src/game/game_1AFC80.c)
## Sites
game:15182FDC:other:7671ba other: `arg1 == sample + 1U` unsigned suffix ordering the beq operands (removed)
## Attempts
2026-12-05 continue unit (decomp-lead-5) CleansoundEmitterUpdate anthropic/claude-opus-5-5 (variants.py try, full):
- `arg1 == sample + 1 || arg1 + 1 == sample` -> 1; `sample + 1 == arg1 || ...` -> 1; either with `sample == arg1 + 1` -> 1
- `arg1 - 1 == sample || arg1 + 1 == sample` -> 0 (kept; whole-object fdiff 0)
## Untried ideas
views (not hacks): carve f32 at +0x28 of Game1AFC80Actor (struct127 heightAboveGround) and type arg0 as Game1AFC80Actor * (file-scope: stales the file)
## Evidence
0xA44-0xA54 sample = trunc of func_15182F58 f32 result in v0; 0xA78 `addiu t6,v0,1`; 0xA7C `beq a0,t6` (arg1 first); 0xA80 `addiu t8,a0,1`; 0xA84 `bne t8,v0`.
