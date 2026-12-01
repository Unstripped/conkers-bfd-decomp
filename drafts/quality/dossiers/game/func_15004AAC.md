# func_15004AAC (game, src/game/game_30E90.c)
## Sites
game:15004AAC:dead-if:u058d5 dead-if `if (!arg0) {}`: no effect; removed (fdiff 0).
game:15004AAC:dead-if:u7974d -> dead-if:98ac31 `if (object && object && object) {}`: keeps count in a1 (lhu a1 at 0x10d0, blez/sll a1); removal, a guard on 1/object/object && object/count gives v1.
game:15004AAC:other:e6f35f (copy-only, pre-existing alias new_var2) `vertexCount = count;`: without it offset/end/vertex/distSq take v1/a3/a2/a1 instead of a2/t0/a3/v1.
game:15004AAC:dead-store:c4dedb (copy-only, pre-existing) dead pre-loop `z = vertex->v.ob[2] * scaleZ;`: without it scaleX/scaleY lwc1 f2/f14 (target f12/f16), z product f16 (f2).
game:15004AAC:dead-store:74acf5 (copy-only, pre-existing) dead pre-loop `x = vertex->v.ob[0] * scaleX;`: without it scaleY f14 (f16), x product f16 (f14).
## Attempts
2026-12-01 d7 Cleanfunc_15116EA4 claude-opus: removed if (!arg0) {}, the sy alias new_var (0), the re-read of +0x50 while cur held it (`!oldRadius`, 0; `oldRadius == 0` 3), val split into distSq/newRadius, `newRadius = sqrtf(maxDistSq)` without the f32 radius local (0); s16 *p walk -> Vtx *vertex -> fdiff 0.
2026-12-01 d7 Cleanfunc_15116EA4 claude-opus: each kept steer re-measured on the final base: alias 23, guard 3, z product 7, x product 4, both products 7, all four 30; variants scan of the guard removal: nothing below 3.
2026-12-01 d7 Cleanfunc_15116EA4 claude-opus: reconstruct: for (i < count local) unrolls 4x (156-158, Q1692/Q0228), in-memory bound 48-50, + `pos = vertices[i].v.ob` 12, scale locals 17, if (count > 0) wrapper 17-19, products x/y/z order 15, Vtx element pointer 37; permuter 900 s on the hack-free reconstruct: base 220 best 90 (the pos local).
## Untried ideas
A typed record for object (0x16 u16 vertex count, 0x28 Vtx *, 0x2C-0x34 f32 scale, 0x50/0x52 u16 radius) with the pos-local for loop: the record view may change the count/scale webs (types stream).
## Evidence
Leaf, only the a1 home spill (sw a1,4(sp) at 0x10cc; caller passes sp+0x4C). Preheader: lhu a1 0x16, blez a1, sll t0,a1,4, lw a3 0x28, lwc1 f0 0x34, f12 0x2c, f16 0x30 (0x10d0-0x10f0); loop byte-offset a2 += 16 against t0, pointer a3 += 16 (scalar, not unrolled); sqrt.s in the bnez delay slot, trunc.w.s per path (0x118c, 0x11b8).
