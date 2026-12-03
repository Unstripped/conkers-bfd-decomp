# sightPanelSpawn (game, src/game/effects/effects_sight.c)
## Sites
game:151CCF08:other:d19125 other: s32 bits reused for the 0x40 spawn flag and the per-side 4 bit. Fixed (inline ternaries).
game:151CCF08:other:1e38de other: colors = D_8008FC28 per outer iteration; the target performs the copy. Tag dropped (ordinary C).
## Attempts
2026-11-28 Polishgamesight2: direct D_8008FC28 reads -> fdiff 1.
2026-12-02 Cleanfunc_151C899C anthropic/claude-opus-5-5: both roles as inline ternaries, no local -> 0 (kept); s32 flags + s32/u8/u16 sideBit (either order), one local + one ternary (either way), block-scoped sideBit -> 54-56 (frame 0x138 -> 0x140 with any named flag local).
## Untried ideas
none.
## Evidence
0x5e38/0x5e40 v0 = 0x40/0, 0x5e5c ori t3,v0,0x30, 0x5e7c sh t3,0xf4(sp); 0x5f84/0x5f88 v0 = 4/0, 0x5f8c or t7,t6,v0; colour copy lw at,0(s6) 0x5f5c, sw at,0(s1) 0x5f68 (s1 = sp+0x7C) at the outer loop head (back edge 0x6040); inner read addu t0,s1,s0 / lbu t1,0(t0) 0x5fcc/0x5ff4.
