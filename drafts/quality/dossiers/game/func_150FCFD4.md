# func_150FCFD4 (game, src/game/game_12A460.c)
## Sites
game:150FCFD4:punned-cast:uc4257 punned-cast: `(u8 *)&ring` as func_1516284C's `u8 *descriptor` (a0 = addiu sp,0xC4 at 0x3C8); no codegen role, a type bridge. Fixed: `&ring.flags`.
game:150FCFD4:other:587501 other: typedef-only scope = .endb between the func_1516284C call statement and the onGround test (keeps lui at,0x3f80/mtc1 f0 at 0x3FC-0x400 above sw v0,0x24(s0) at 0x404). Fixed: plain block around the ring setup declaring its own callee func_1516284C (Q1836).
game:150FCFD4:other:894e07 other: typedef-only scope = .bgnb at the start of the onGround arm (li t0,3 / lui at,0x4248 / li t3,0x3103 stay above beqz t8 at 0x414). Fixed: arm-local prototype of func_1513D594 (Q1836).
## Attempts
2026-11-30 cleanup Cleanfunc_151B6420 anthropic/claude-opus-5-5: ring/center in a block + glow in the arm (Q1766 real block locals) -> fdiff 1 (ring 0xC4->0xBC, center 0xB8->0xB0, glow 0x60->0x58: spawned/grounded keep the bottom words)
2026-11-30 cleanup Cleanfunc_151B6420 anthropic/claude-opus-5-5: function-scope ring/center/glow, ring block declaring func_1516284C, arm declaring func_1513D594, `&ring.flags` -> fdiff 0 (kept)
2026-11-30 cleanup Cleanfunc_151B6420 anthropic/claude-opus-5-5: no ring block (prototype at file scope) -> fdiff 1, 535 (sw v0,0x24(s0) moves to 0x3FC); prototype at the top of the spawned arm -> fdiff 1, 535
2026-11-30 cleanup Cleanfunc_151B6420 anthropic/claude-opus-5-5: separate `u8 *object` for the func_1513D2F0 result (3 declaration positions) -> fdiff 1 (frame 0x1C8 -> 0x1D0)
## Untried ideas
arg0 as struct127 * (views: unk7, x/y/z_position, unique_id, unk7A) once the types stream owns D2B2FxSub.target / Sub150FD514.target (types batch)
## Evidence
frame 0x1C8: hit 0x1A4, pos 0x198, onGround 0x197, ray 0x188, packet 0x130, sub 0xD4, ring 0xC4, center 0xB8, glow 0x60, spawned/grounded below glow; spawned in s0 (addiu s0,v0,0x110 at 0x358)
0x3F4 jal func_1516284C; 0x3FC lui at,0x3f80; 0x400 mtc1 at,f0; 0x404 sw v0,0x24(s0); 0x408 lbu t8,0x197(sp); 0x40C lui at,0x4248; 0x414 beqz t8 (delay li t3,0x3103)
