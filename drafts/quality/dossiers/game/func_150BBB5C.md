# func_150BBB5C (game, src/game/game_E8C10.c)
## Sites
game:150BBB5C:other:c3f4a1 other: `alpha = 0xFF - ((u8)(*(u32 *)(arg0 + 0x184) >> 5) << 6)`: the value-no-op (u8) burns one ugen ring temp (t6) between lw t5 (0x504) and srl t7 (0x50c); every later t-register depends on it
game:150BBB5C:punned-cast:ufb75b punned-cast: `func_1516865C((u8 *)&packet, 0xFF, 0xFF, 0xFF, 0xFF)`: callee defined with u8 * (game_1944C0.c) reading a 0xA8-byte decal packet; no codegen
## Attempts
2026-12-05 decomp-lead-5 unit Cleanfunc_150B2740 claude-opus: plain -> full 113 (srl t6, sll t7, li t8, andi t9, all later temps one lower)
2026-12-05 same: u8 step in the if block 117; u8 step declared after alpha 116 / after offsetZ 116; alpha refined in place 114; `* 64` 113; `/ 32` 113; `(u8)((x >> 5) << 6)` 2 (burn after the srl); `(u8)(0xFF - ...)` 113; ternary (`!= 0`, bare) 113, (`== 0` first) 118; if/else swapped 118; `(u32)*(s32 *)` 113; `alpha = 0xFF; alpha -= ...` 113; u32 timer local 230
2026-12-05 same: variants scan of the plain copy (120 variants) -> best `alpha` s16 45, no zero
2026-12-05 same: shared GameDecalPacket (include/game_effect_desc.h) + callee declared with it -> `func_1516865C(&packet, ...)` fdiff --shadow OK (owner game_1944C0.c not retyped/verified)
## Untried ideas
A bitfield view of the 0x184 word (`u32 hi : 27` extraction = srl 5) if the actor type gets a real field there (types stream) (this unit)
Narrowing the loaded word itself (a u16/u8 typed field read through lw is impossible; a typed actor field of the right type, once known) (this unit)
## Evidence
0x4d8 li v0,255 (else value, hoisted), 0x4f8 lw t4,0x1d4(s3) / beqz; 0x504 lw t5,0x184(s3); 0x508 li t9,255; 0x50c srl t7,t5,5; 0x510 sll t8,t7,6; 0x514 subu v0,t9,t8; 0x518 andi t0,v0,0xff; 0x51c b / 0x520 move v0,t0; 0x5c4 sw v0,0x1c8(sp) (packet.field80 = alpha)
0x53c addiu s0,sp,0x148 (&packet) for func_1516865C (0x5d4) and func_15168800 (0x5e4); function end 0xcf4 sets no v0 (no return value)
