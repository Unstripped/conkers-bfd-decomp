# func_15134DAC (game, src/game/effects/blood.c)
## Sites
removed in H1b: other:d4bb9d (t8 = config), other:8f9ccc (v0 = effect), other:5f1829 (f0 = 0.0f), other:c466f1 (nine & 0xFFFF masks on the s16 read)
## Attempts
2026-11-28 H1b hack-stream H1 claude-opus: reconstruct with one u8 *effect, literal 0.0f stores, -*(s16 *)((u8 *)config + 0x28) -> fdiff OK; void *effect with (u8 *) casts also 0; chained 0.0f stores 4; u16 read 1
## Untried ideas
a blood-effect record type for effect + 0x10..0x78 shared with the file siblings (views)
## Evidence
config and effect reloaded from homes after the memcpy call (lw t8,0x28(sp) / lw v0,0x24(sp) at 0x15134E08/0C); one mtc1 zero,fv0 feeds the three swc1 at 0x15134E2C..34; lh/negu/sh at 0x15134E14..24
2026-11-29 H4 lead-measure.H4 claude-opus: base f8519308 already holds the H1 cleanup (f7c0ff3a); sweep of the copy: 0 sites; review only, no edit
## Untried ideas (H4)
config is the 0x3C-byte packet of func_15138120 (s16 at 0x28 = its height field): a file-scope packet typedef for both would replace the config view (types phase, stales func_15138120)
