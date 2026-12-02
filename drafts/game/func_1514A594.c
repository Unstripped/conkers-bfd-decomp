// func_1514A594 (src/game/game_177480.c): stage 6: full=0 text=0 reloc=0 shape=0 with 4 FAKEs (D7A, whole-file OK): volatile f32 t; (f32)x on the 3 lerp adds for add.s x,prod operand order = 80 + 4 open sites, not below the 100 a match saves: kept as draft. Next: a natural form giving add.s d,x,prod (cfe evaluates a non-leaf left operand first, Q0737) and the smoothing factor reloaded from 0x4(sp) per use without volatile; temp1/temp2 reuse (damping->pos.y, frameDelta->pos.z) needed. Copy .scratch/D7A/game_177480.c
typedef struct D7A_Body_1514A594 {
    u8 pad0[0x34];
    Vec3_1514A4EC pos;
    Vec3_1514A4EC prevPos;
    u8 pad4C[0x54 - 0x4C];
    f32 smoothing;
    u8 pad58[0x130 - 0x58];
    f32 vel[3];
    f32 accel;
    f32 damping;
} D7A_Body_1514A594;

s32 func_1514A594(D7A_Body_1514A594 *body) {
    f32 dx;
    f32 dy;
    f32 temp2;
    f32 dz;
    volatile f32 t; // FAKE: keeps the smoothing factor in its stack slot, reloaded per use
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
