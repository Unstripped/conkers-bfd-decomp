// func_1510DA84 (src/game/game_13AE20.c): stage 6: full=8 text=8 reloc=0 shape=8; D9Q: only diff: as1 hoists func_1510E388's 4 arg-setup insns (lw a0/a1, addiu a2/a3) above the 'y < ground' bc1tl into the obj->x/y/z store block; target keeps them after the branch. Regs/frame/everything else identical (v[2][3] array, switch, int-0 compares, dist two-statement)
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
s32 func_150A3FC4(f32, f32, s32, void *, f32 *);
void func_1510E7A4(s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, u16, s32, f32, f32);
s32 func_1510E388(s16 **, s16 (*)[3], f32 *, f32 *);
extern u8 drawBufferIndex;
extern s32 frameTicks;
extern f32 D_800A2D20;
extern f32 D_800A2D24;
extern f32 D_800A2D28;
extern f32 D_800A2D2C;
extern f32 D_800A2D30;
extern f32 D_800A2D34;
extern f32 D_800A2D38;
extern f32 D_800A2D3C;
extern f32 D_800A2D40;
extern f32 D_800A2D44;

typedef struct D9QShadow {
    u8 pad0[0x90];
    s16 vtx[2][4][8]; /* 0x90 */
    u8 *source;       /* 0x110 */
    f32 x, y, z;      /* 0x114 */
    u8 mode;          /* 0x120 */
    u8 texture;       /* 0x121 */
    u8 alpha;         /* 0x122 */
    u8 visible;       /* 0x123 */
    u8 flags;         /* 0x124 */
} D9QShadow;

void func_1510DA84(D9QShadow *obj) {
    s32 i;
    f32 lenA;
    f32 lenB;
    f32 dist;
    s32 alpha;
    s32 pad1[2];
    f32 v[2][3];
    s32 pad2[2];
    f32 k;
    f32 slopeZ;
    f32 slopeX;
    f32 tmp;
    s32 pad3[3];
    f32 x;
    f32 y;
    f32 z;
    f32 ground;
    f32 scale;
    s16 **ptrs;
    s16 (*points)[3];
    u8 angle;
    f32 sine;
    f32 cosine;
    u8 *actor;
    u8 *src;

    obj->visible = 0;
    switch (obj->mode) {
    case 0:
        actor = obj->source;
        x = *(f32 *)(actor + 0x14);
        y = *(f32 *)(actor + 0x18);
        z = *(f32 *)(actor + 0x1C);
        ground = *(f32 *)(actor + 0x180);
        if (actor[4] == 0x25) {
            y = ground;
        }
        ptrs = *(s16 ***)(actor + 0x188);
        points = (s16 (*)[3])(actor + 0x18C);
        scale = *(f32 *)(actor + 0x14C) * (f32)(u32)*(u16 *)(actor + 0x160);
        angle = (*(u16 *)(actor + 0x7A) >> 8) + 0x20;
        break;
    case 1:
        src = obj->source;
        if (src[0x6E] == 1) {
            return;
        }
        points = (s16 (*)[3])(*(u8 **)(src + 0x94) + 0x128);
        if (func_150A3FC4(*(s16 *)(src + 0x10), *(s16 *)(src + 0x14), 0, points, &ground) == 0) {
            func_1510E7A4(0, (s32)points, (s32)&ground, 0, 0, 0, *(s16 *)(src + 0x10), *(s16 *)(src + 0x12),
                          *(s16 *)(src + 0x14), *(s16 *)(src + 0x12), src[0x71] + 1, 0, D_800A2D20,
                          *(s16 *)(src + 0x12));
        }
        ptrs = NULL;
        x = *(s16 *)(src + 0x10);
        y = *(s16 *)(src + 0x12);
        z = *(s16 *)(src + 0x14);
        scale = *(f32 *)(src + 0x2C) * (f32)(src[0x4D] * 4);
        angle = 0;
        break;
    }
    obj->x = x;
    obj->y = z;
    obj->z = ground;
    if (y < ground) {
        return;
    }
    if (func_1510E388(ptrs, points, &slopeX, &slopeZ) == 0) {
        return;
    }
    if (scale == 0.0f) {
        scale = 1.0f;
    }
    dist = y - ground;
    dist = 200.0f + dist;
    if (dist == 0.0f) {
        dist = D_800A2D24;
    }
    if (dist > 800.0f) {
        dist = 800.0f;
    }
    k = scale / dist;
    if (obj->flags & 1) {
        alpha = obj->alpha;
        if (alpha != 0xFF) {
            alpha += frameTicks * 5;
            if (alpha >= 0x100) {
                alpha = 0xFF;
            }
        }
    } else {
        alpha = 32000.0f / dist;
        if (alpha >= 0xA1) {
            alpha = 0xA0;
        }
    }
    obj->alpha = alpha;
    v[0][0] = 0;
    v[0][2] = -100.0f;
    if (angle != 0) {
        tmp = v[0][0];
        sine = func_15048A40(angle);
        cosine = func_150489B0(angle);
        v[0][0] = v[0][2] * sine + v[0][0] * cosine;
        v[0][2] = v[0][2] * cosine - tmp * sine;
    }
    v[0][1] = slopeX * v[0][0] + v[0][2] * slopeZ;
    v[1][0] = -100.0f;
    v[1][2] = 0;
    if (angle != 0) {
        tmp = v[1][0];
        v[1][0] = v[1][2] * sine + v[1][0] * cosine;
        v[1][2] = v[1][2] * cosine - tmp * sine;
    }
    v[1][1] = slopeX * v[1][0] + v[1][2] * slopeZ;
    lenA = v[0][0] * v[0][0] + v[0][1] * v[0][1] + v[0][2] * v[0][2];
    if (D_800A2D28 < lenA) {
        lenA = D_800A2D2C;
    }
    if (lenA < D_800A2D30) {
        lenA = D_800A2D34;
    }
    lenA = sqrtf(lenA);
    lenB = v[1][0] * v[1][0] + v[1][1] * v[1][1] + v[1][2] * v[1][2];
    if (D_800A2D38 < lenB) {
        lenB = D_800A2D3C;
    }
    if (lenB < D_800A2D40) {
        lenB = D_800A2D44;
    }
    lenB = sqrtf(lenB);
    for (i = 0; i < 3; i++) {
        v[0][i] = v[0][i] * 100.0f * k / lenA;
        v[1][i] = v[1][i] * 100.0f * k / lenB;
        obj->vtx[drawBufferIndex][0][i] = v[0][i];
        obj->vtx[drawBufferIndex][1][i] = v[1][i];
        obj->vtx[drawBufferIndex][2][i] = -v[0][i];
        obj->vtx[drawBufferIndex][3][i] = -v[1][i];
    }
    obj->visible = 1;
}
