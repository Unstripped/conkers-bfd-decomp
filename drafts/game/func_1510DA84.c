// func_1510DA84 (src/game/game_13AE20.c): stage 1: score=none (written from asm, not yet compiled in the TU: needs drawBufferIndex/func_15048A40 decls above it); structure: mode 0 (struct127 actor: pos 0x14-0x1C, ground 0x180, ptrs 0x188, points 0x18C, (f32)(u32)u16@0x160*xz_scale, angle=(unk7A>>8)+0x20) / mode 1 (s16 pos source, func_150A3FC4 + func_1510E7A4) / default reads uninitialised y(sp80) and scale(sp74); clamp-sqrt pair with D_800A2D28..44 (1e8/1e4), 3-iteration vertex loop peeled into body+tail; next: compile, then frame 0xE0 (locals b[3]@0xB8, a[3]@0xAC, k@0xA0, slopeZ@0x9C, slopeX@0x98, tmp@0x94, x@0x84 y@0x80 z@0x7C ground@0x78 scale@0x74 ptrs@0x70 points@0x6C angle@0x6B sin@0x64 cos@0x60)
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
s32 func_150A3FC4(f32, f32, s32, void *, f32 *);
void func_1510E7A4(s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, u16, s32, f32, f32);
s32 func_1510E388(s16 **, s16 (*)[3], f32 *, f32 *);
extern f32 D_800A2D20; /* -10000.0f */
extern f32 D_800A2D24; /* 0.0001f */
extern f32 D_800A2D28; /* 1e8 */
extern f32 D_800A2D2C; /* 1e8 */
extern f32 D_800A2D30; /* 1e4 */
extern f32 D_800A2D34; /* 1e4 */
extern f32 D_800A2D38; /* 1e8 */
extern f32 D_800A2D3C; /* 1e8 */
extern f32 D_800A2D40; /* 1e4 */
extern f32 D_800A2D44; /* 1e4 */
extern s32 frameTicks;

/* Shadow quad record allocated by func_1510D970 (0x128/0x13A bytes). */
typedef struct D9KShadow {
    u8 pad0[0x90];
    s16 vtx[2][4][8];   /* 0x90: two buffers of four Vtx */
    u8 *source;         /* 0x110 */
    f32 x, y, z;        /* 0x114 */
    u8 mode;            /* 0x120 */
    u8 texture;         /* 0x121 */
    u8 alpha;           /* 0x122 */
    u8 visible;         /* 0x123 */
    u8 flags;           /* 0x124 */
} D9KShadow;

void func_1510DA84(D9KShadow *obj) {
    f32 b[3];
    f32 a[3];
    f32 k;
    f32 slopeX;
    f32 slopeZ;
    f32 tmp;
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
    f32 lenA;
    f32 lenB;
    f32 dist;
    s32 alpha;
    s32 i;
    u8 *src;

    obj->visible = 0;
    if (obj->mode == 0) {
        src = obj->source;
        x = *(f32 *)(src + 0x14);
        y = *(f32 *)(src + 0x18);
        z = *(f32 *)(src + 0x1C);
        ground = *(f32 *)(src + 0x180);
        if (src[4] == 0x25) {
            y = ground;
        }
        points = (s16 (*)[3])(src + 0x18C);
        ptrs = *(s16 ***)(src + 0x188);
        scale = (f32)(u32)*(u16 *)(src + 0x160) * *(f32 *)(src + 0x14C);
        angle = (*(u16 *)(src + 0x7A) >> 8) + 0x20;
    } else if (obj->mode == 1) {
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
        angle = 0;
        scale = (f32)(src[0x4D] * 4) * *(f32 *)(src + 0x2C);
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
    dist = 200.0f + (y - ground);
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
    a[0] = 0.0f;
    a[2] = -100.0f;
    b[0] = -100.0f;
    b[2] = 0.0f;
    if (angle != 0) {
        sine = func_15048A40(angle);
        cosine = func_150489B0(angle);
        tmp = a[0];
        a[0] = a[0] * cosine + a[2] * sine;
        a[2] = a[2] * cosine - tmp * sine;
    }
    a[1] = a[2] * slopeZ + slopeX * a[0];
    if (angle != 0) {
        tmp = b[0];
        b[0] = b[0] * cosine + b[2] * sine;
        b[2] = b[2] * cosine - tmp * sine;
    }
    b[1] = b[2] * slopeZ + slopeX * b[0];
    lenA = a[2] * a[2] + (a[0] * a[0] + a[1] * a[1]);
    if (D_800A2D28 < lenA) {
        lenA = D_800A2D2C;
    }
    if (lenA < D_800A2D30) {
        lenA = D_800A2D34;
    }
    lenA = sqrtf(lenA);
    lenB = b[2] * b[2] + (b[0] * b[0] + b[1] * b[1]);
    if (D_800A2D38 < lenB) {
        lenB = D_800A2D3C;
    }
    if (lenB < D_800A2D40) {
        lenB = D_800A2D44;
    }
    lenB = sqrtf(lenB);
    for (i = 0; i < 3; i++) {
        a[i] = a[i] * 100.0f * k / lenA;
        b[i] = b[i] * 100.0f * k / lenB;
        obj->vtx[drawBufferIndex][0][i] = a[i];
        obj->vtx[drawBufferIndex][1][i] = b[i];
        obj->vtx[drawBufferIndex][2][i] = -a[i];
        obj->vtx[drawBufferIndex][3][i] = -b[i];
    }
    obj->visible = 1;
}
