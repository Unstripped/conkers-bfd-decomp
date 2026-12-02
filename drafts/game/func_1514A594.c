// func_1514A594 (src/game/game_177480.c): stage 6: full=0 text=0 reloc=0 shape=0 (whole-file fdiff OK) with 3 FAKEs (the (f32) casts) = over the 2-FAKE limit, kept as draft; cast-free (no FAKE) the same C gives full=3 (only the three lerp add.s operand orders). DERIVED RULES: (1) the smoothing factor t needs NO volatile: it stays in its stack home because it is the 7th simultaneously-live FP candidate with the lowest priority (uopt_trace: t interferes with temp1 f0, temp2 f2, dx/dy/dz f12-f16, x f18, every caller-saved FPR forbidden); temp1/temp2 reuse (damping->pos.y, frameDelta->pos.z) makes one candidate span all three uopt nodes, which supplies the f0/f2 interference. (2) add.s x,prod: cfe emits the right operand first when the left is a leaf (lod of a variable), for x + prod and prod + x alike (tested); x first needs a non-leaf left operand. Field reads (body->pos.x on the left) give the order but either reload after the prevPos stores or move the pos.x load below them (as1 does not lift an a0 load over a0 stores), and inline (x = ...) + ... / x += ... / a delta variable change colouring. Permuter 600s from the cast-free form: no hit (baseline 30). Files .scratch/D7J/t_a594_3.c (match) and t_a594_5.c (cast-free).
#include "types.h"

extern f32 frameDelta;

typedef struct {
    f32 x, y, z;
} Vec3_1514A4EC;

typedef struct Game177480Body {
    u8 pad0[0x34];
    Vec3_1514A4EC pos;
    Vec3_1514A4EC prevPos;
    u8 pad4C[0x54 - 0x4C];
    f32 smoothing;
    u8 pad58[0x130 - 0x58];
    f32 vel[3];
    f32 accel;
    f32 damping;
} Game177480Body;

s32 func_1514A594(Game177480Body *body) {
    f32 dx;
    f32 dy;
    f32 temp2;
    f32 dz;
    f32 t;
    f32 temp1;
    f32 x;

    temp1 = body->damping;
    body->vel[0] *= temp1;
    body->vel[1] += body->accel * frameDelta;
    body->vel[2] *= temp1;
    temp2 = frameDelta;
    dx = body->vel[0] * temp2;
    dy = body->vel[1] * temp2;
    dz = body->vel[2] * temp2;
    body->pos.x += dx;
    body->pos.y += dy;
    body->pos.z += dz;
    body->prevPos.x += dx;
    x = body->pos.x;
    body->prevPos.y += dy;
    body->prevPos.z += dz;
    t = body->smoothing;
    temp1 = body->pos.y;
    temp2 = body->pos.z;
    body->prevPos.x = (f32)x + (body->prevPos.x - x) * t; // FAKE: (f32) makes cfe emit x first (add.s x, prod)
    body->prevPos.y = (f32)temp1 + (body->prevPos.y - temp1) * t; // FAKE: same add.s operand order
    body->prevPos.z = (f32)temp2 + (body->prevPos.z - temp2) * t; // FAKE: same add.s operand order
    return 1;
}
