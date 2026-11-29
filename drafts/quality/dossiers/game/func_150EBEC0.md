# func_150EBEC0 (game, src/game/game_119370.c)
## Sites
game:150EBEC0:punned-cast:u2ed1b/uc2a3d/ue57d0/ue57d0#2/u7d7a7 (base): (s32 *) views of f32 pointers for func_15145EA4's s32 * file declaration (definition: f32 **). Pure type steers, no codegen.
game:150EBEC0:punned-cast:u0b31c (base): (u8 *)&l.spA4, the light descriptor as separate s8/s16 members of struct l.
game:150EBEC0:other:d27a44, #2 (base): typedef-only scopes as as1 barriers (Q1733): before the lbu reload of arg1 (0xB8), after result = func_151C229C, and the then-arm head.
game:150EBEC0:other:729b26 (copy): source = (f32 *)(s32)&D_800A1518[arg1]; the int round trip keeps arg1 * 12 (0xB8-0xE4) out of CSE with the late shared offset (0x464-0x48C).
## Attempts
2026-11-28 hack-stream H2 claude-opus: reconstruct with plain locals + real block scopes (block-local words at the frame bottom in block order, Q1662) -> fdiff 0, 8 sites -> 1.
2026-11-28 H2: same locals at function scope, no blocks -> score 1550 (barriers needed).
2026-11-28 H2: early source spellings &D_800A1518[arg1].x, (f32 *)&D_800A1518[arg1], R4DVec */void * local, (f32 *)(D_800A1518 + arg1) -> 4085 (CSE with late offset); (u8 *)D_800A1518 + arg1 * 12, (s32)D_800A1518 + arg1 * 12 -> 608 (arg1 load CSE with the arg1 >= 2 test); &D_800A1518[0].x + arg1 * 3 -> 1113; late (s32)&D_800A1518[arg1] pair -> 1360 (offset computed twice).
## Untried ideas
Identity-cast base &((R4DVec *)D_800A1518)[arg1] for the early source (Q0598; still a steer).
A pointer-typed arg0 (offset 0x1D4 = joint matrix base) needs the caller files' prototype.
## Evidence
Frame 0x110; named locals 0x90..0x10C, cfe/uopt temps 0x7C (spilled &D_800A1548[arg1]), 0x80/0x88 (rand results), 0x84/0x8C (func_150ADA68 temps).
0x22C: the func_150ADA20 call between the two func_150ADA68 temps has its result discarded: (func_150ADA20() % 1U) + 0xFF reproduces it (no divu, li 0xFF).
0x4B4/0x4B8: addu a2,v0,t0 / addu a3,v0,t2: one offset for D_800A1518 and D_800A1530.
