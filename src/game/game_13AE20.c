#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_13AE20.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_type4b_framebuffer_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_1510DA84
 * - func_1510E120
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

void *func_1510D970(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    u8 *result;
    s32 size;
    s32 i;

    size = 0x128;
    if (arg3 & 1) {
        size = 0x13A;
    }
    result = func_15167A68(0x4B, 0, size, 1, 0xFF, 1);
    if (result != 0) {
        for (i = 0; i < 2; i++) {
            *(s16 *)(result + i * 0x40 + 0x96) = 0;
            *(s16 *)(result + i * 0x40 + 0x98) = 0x800;
            *(s16 *)(result + i * 0x40 + 0x9A) = 0;
            *(s16 *)(result + i * 0x40 + 0xA6) = 0;
            *(s16 *)(result + i * 0x40 + 0xA8) = 0;
            *(s16 *)(result + i * 0x40 + 0xAA) = 0;
            *(s16 *)(result + i * 0x40 + 0xB6) = 0;
            *(s16 *)(result + i * 0x40 + 0xB8) = 0;
            *(s16 *)(result + i * 0x40 + 0xBA) = 0x800;
            *(s16 *)(result + i * 0x40 + 0xC6) = 0;
            *(s16 *)(result + i * 0x40 + 0xC8) = 0x800;
            *(s16 *)(result + i * 0x40 + 0xCA) = 0x800;
        }
        result[0x120] = arg0;
        *(s32 *)(result + 0x110) = arg1;
        result[0x121] = arg2;
        result[0x124] = arg4;
        if (arg3 & 1) {
            for (i = 0; i < 9; i++) {
                ((s16 *)(result + 0x128))[i] = 0x7FFF;
            }
        }
    }
    return result;
}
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

/* Ground-shadow record allocated by func_1510D970 (0x128 bytes, 0x13A with the triangle cache). */
typedef struct D9QShadow {
    u8 pad0[0x90];
    s16 vtx[2][4][8];   /* 0x90: one 4-vertex quad (Vtx) per draw buffer */
    u8 *source;         /* 0x110 */
    f32 x, y, z;        /* 0x114 */
    u8 mode;            /* 0x120 */
    u8 texture;         /* 0x121 */
    u8 alpha;           /* 0x122 */
    u8 visible;         /* 0x123 */
    u8 flags;           /* 0x124 */
    u8 pad125[3];
    s16 triangle[3][3]; /* 0x128 */
} D9QShadow;

/* Mode-1 shadow source. */
typedef struct D9QShadowOwner {
    u8 pad0[0x10];
    s16 x, y, z;        /* 0x10 */
    u8 pad16[0x16];
    f32 size;           /* 0x2C */
    u8 pad30[0x1D];
    u8 field4D;         /* 0x4D */
    u8 pad4E[0x20];
    u8 field6E;         /* 0x6E */
    u8 pad6F[2];
    u8 field71;         /* 0x71 */
    u8 pad72[0x22];
    D9QShadow *shadow;  /* 0x94 */
} D9QShadowOwner;

void func_1510DA84(D9QShadow *obj) {
    s32 i;
    f32 lenA;
    f32 lenB;
    f32 dist;
    s32 alpha;
    f32 height;
    s32 pad1;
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

    obj->visible = 0;
    switch (obj->mode) {
    case 0: {
        struct127 *actor = (struct127 *)obj->source;

        x = actor->x_position;
        y = actor->y_position;
        z = actor->z_position;
        ground = actor->unk180;
        if (actor->id == 0x25) {
            y = ground;
        }
        ptrs = (s16 **)actor->pad188;
        points = (s16 (*)[3])&actor->unk18C;
        scale = actor->xz_scale * (f32)(u32)*(u16 *)&actor->pad160;
        angle = (actor->unk7A >> 8) + 0x20;
        break;
    }
    case 1: {
        D9QShadowOwner *owner = (D9QShadowOwner *)obj->source;

        if (owner->field6E == 1) {
            return;
        }
        points = owner->shadow->triangle;
        if (func_150A3FC4(owner->x, owner->z, 0, points, &ground) == 0) {
            func_1510E7A4(0, (s32)points, (s32)&ground, 0, 0, 0, owner->x, owner->y, owner->z, owner->y,
                          owner->field71 + 1, 0, D_800A2D20, owner->y);
        }
        ptrs = NULL;
        x = owner->x;
        y = owner->y;
        z = owner->z;
        scale = (f32)(owner->field4D * 4) * owner->size;
        angle = 0;
        break;
    }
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
    height = y - ground;
    dist = 200.0f + height;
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

typedef struct { u32 first, second; } Game13AE20Command;
typedef struct {
    u8 pad0[0x110];
    u8 *source;
    f32 x, y, z;
    u8 mode;
    u8 texture;
    u8 alpha, visible;
} Game13AE20RenderState;

void func_150A7D00(volatile s64 *, f32, f32, f32);
s32 textureResourceLoad(s32, s32 *, s32, s32);
extern s32 D_80091770[];
extern s32 D_800DD1B4;
extern s16 effectCachedPrimAlpha;

Game13AE20Command *func_1510E120(Game13AE20Command *arg0, Game13AE20RenderState *arg1, s16 arg2) {
    s32 alpha;
    s32 opacity;
    s32 address;

    if (arg1->visible != 0) {
        func_150A7D00((volatile s64 *)((u8 *)arg1 + (drawBufferIndex << 6) + 0x10), arg1->x, arg1->z, arg1->y);
        { Game13AE20Command *command = arg0++; command->first = 0xDA380003; command->second = (u32)((u8 *)arg1 + (drawBufferIndex << 6) + 0x10); }
        if (D_800DD1B4 != arg1->texture) {
            D_800DD1B4 = arg1->texture;
            address = textureResourceLoad(D_80091770[arg1->texture], 0, 0x3E, 0);
            { Game13AE20Command *command = arg0++; command->first = 0xE7000000; command->second = 0; }
            { Game13AE20Command *command = arg0++; command->first = 0xFD900000; command->second = address; }
            { Game13AE20Command *command = arg0++; command->first = 0xF3000000; command->second = 0x077FF000; }
        }
        { Game13AE20Command *command = arg0++; command->first = 0xE7000000; command->second = 0; }
        { Game13AE20Command *command = arg0++; command->first = 0xD9FFF9FF; command->second = 0; }
        alpha = arg1->alpha;
        switch (arg1->mode) {
        case 0:
            opacity = actorViewOpacity(arg1->source, arg2);
            break;
        case 1:
            opacity = (arg1->source[0x8A] * arg1->source[arg2 + 0x8B] + 0xFF) >> 8;
            break;
        }
        if (D_800DD1B4 && D_800DD1B4) {} // FAKE: deadsweep dead statement (steers uopt; replace with natural C): extends D_800DD1B4's address range past the switch so its lda stays uncoloured (separate lui per access)
        alpha = (alpha * opacity + 0xFF) >> 8;
        if (alpha != effectCachedPrimAlpha) {
            effectCachedPrimAlpha = alpha;
            { Game13AE20Command *command = arg0++; command->first = 0xE7000000; command->second = 0; }
            { Game13AE20Command *command = arg0++; command->first = 0xFA000100; command->second = alpha & 0xFF; }
        }
        { Game13AE20Command *command = arg0++; command->first = 0x01004008; command->second = (u32)((u8 *)arg1 + (drawBufferIndex << 6) + 0x90); }
        { Game13AE20Command *command = arg0++; command->first = 0x05000204; command->second = 0; }
        { Game13AE20Command *command = arg0++; command->first = 0x05000406; command->second = 0; }
        { Game13AE20Command *command = arg0++; command->first = 0xE7000000; command->second = 0; }
    }
    return arg0;
}
typedef struct { s16 x, y, z; } Game13AE20Point;

s32 func_1510E388(s16 **arg0, s16 (*arg1)[3], f32 *arg2, f32 *arg3) {
    f32 ux, uy, uz, vx, vy, vz;
    f32 swap, cross, product, slope;
    s32 iteration, status, origin, next, last;
    s16 *first, *second;

    iteration = 0;
    if (arg0 == NULL && arg1 == NULL) {
        *arg3 = 0.0f;
        *arg2 = 0.0f;
        return 0;
    }
    do {
        status = 1;
        if (iteration >= 3) {
            origin = iteration - 3;
        } else {
            origin = iteration;
        }
        if (origin != 2) {
            next = origin + 1;
        } else {
            next = 0;
        }
        if (next != 2) {
            last = next + 1;
        } else {
            last = 0;
        }
        if (arg1 != NULL) {
            second = arg1[next]; first = arg1[origin];
            ux = second[0] - first[0];
            uy = second[1] - first[1];
            uz = second[2] - first[2];
            vx = arg1[last][0] - first[0];
            vy = arg1[last][1] - first[1];
            vz = arg1[last][2] - first[2];
        } else {
            second = arg0[next]; first = arg0[origin];
            ux = second[0] - first[0];
            uy = second[1] - first[1];
            uz = second[2] - first[2];
            vx = arg0[last][0] - first[0];
            vy = arg0[last][1] - first[1];
            vz = arg0[last][2] - first[2];
        }
        if (iteration >= 3) {
            swap = ux;
            ux = vx;
            vx = swap;
            swap = uy;
            uy = vy;
            vy = swap;
            swap = uz;
            uz = vz;
            vz = swap;
        }
        cross = vx * uz;
        product = ux * vz;
        if (cross == product) {
            status = 0;
        }
        if (vx == 0.0f) {
            status = 0;
        }
        iteration++;
        if (iteration == 6) {
            status = 2;
        }
    } while (status == 0);
    if (status == 2) {
        *arg2 = 0.0f;
        *arg3 = 0.0f;
        return 0;
    }
    slope = ((vx * uy) - (ux * vy)) / (cross - product);
    *arg3 = slope;
    *arg2 = (vy - (slope * vz)) / vx;
    return 1;
}
extern s32 identityMtx;

Game13AE20Command *func_1510E634(Game13AE20Command *arg0, s32 arg1, s32 arg2) {
    { Game13AE20Command *command = arg0++; command->first = 0xDA380003; command->second = (u32)&identityMtx; }
    return arg0;
}
