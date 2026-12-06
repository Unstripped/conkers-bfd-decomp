#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1B1600.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_clipping_resource_families.md
 *
 * TODO: Implement these source-unit functions:
 * - actorGetBoneExtents
 * - func_15184368
 * - func_15185F24
 * - func_15186794
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct Game184150Matrix {
    f32 values[16];
} Game184150Matrix;

typedef struct Game184DF0Actor {
    u8 pad0[4];
    u8 model;
    u8 pad5[0xF];
    f32 x;
    f32 y;
    f32 z;
    u8 pad20[0xAC];
    s16 field_CC;
    u8 padCE[0x55];
    u8 field_123;
    u8 pad124[3];
    u8 field_127;
    u8 pad128[0x24];
    f32 scaleXZ;
    f32 scaleY;
    u8 pad154[0x74];
    u8 field_1C8;
    u8 pad1C9[0xB];
    Game184150Matrix *matrices;
    u8 pad1D8[5];
    u8 field_1DD;
    u8 pad1DE[0x14E];
} Game184DF0Actor;

extern Game184DF0Actor actors[];
extern u8 matricesAreFixedPoint;
extern u8 *modelInfoTable[];

s32 actorGetBoneExtents(s32 arg0, f32 *arg1, f32 *arg2, f32 *arg3) {
    s32 model;
    Game184DF0Actor *actor;
    s32 count;
    s32 i;
    f32 dx;
    f32 dy;
    f32 dz;
    Game184150Matrix *matrices;

    actor = &actors[arg0];
    model = actor->model;
    *arg3 = 0.0f;
    *arg2 = 0.0f;
    *arg1 = 0.0f;
    if (actor->matrices == NULL || matricesAreFixedPoint) {
        return 0;
    }
    count = func_1502DB20(model);
    for (i = 0; i < count; i++) {
        matrices = actor->matrices;
        dx = matrices[i].values[12];
        dy = matrices[i].values[13];
        dz = matrices[i].values[14];
        dx -= actor->x;
        dy -= actor->y;
        dz -= actor->z;
        if (dx < 0.0f) {
            dx = -dx;
        }
        if (*arg1 < dx) {
            *arg1 = dx;
        }
        if (dy < 0.0f) {
            dy = -dy;
        }
        if (*arg2 < dy) {
            *arg2 = dy;
        }
        if (dz < 0.0f) {
            dz = -dz;
        }
        if (*arg3 < dz) {
            *arg3 = dz;
        }
    }
    if (*arg1 == 0.0f || *arg2 == 0.0f || *arg3 == 0.0f) {
        dx = *(s16 *)(modelInfoTable[actor->model] + 0x1A);
        dy = actor->scaleXZ * dx;
        *arg3 = dy;
        *arg1 = dy;
        dx = *(s16 *)(modelInfoTable[actor->model] + 0x1C) + *(s16 *)(modelInfoTable[actor->model] + 0x1E);
        *arg2 = actor->scaleY * dx;
    }
}
typedef struct D10QLight {
    struct D10QLight *next;
    u8 unk4;
    u8 pad5[4];
    u8 unk9;
    u8 padA[4];
    s16 x;
    s16 y;
    s16 z;
} D10QLight;

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
s32 func_150AD9A0(s32, s32, s32);
f32 func_150AD930(void *);
void matrixTransformPoint(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void func_15047390(f32 *, f32, f32, f32, f32, f32, f32, f32, f32, f32);
void func_15047F00(void *, void *, f32, f32, f32, f32, f32);
f32 func_150484A0(f32, f32);
void func_150A7A48(void *, void *, void *);
void func_150A7CB0(void *, f32, f32, f32);
void func_150A7790(void *, s32);
extern void *lightList;
extern u8 D_800DBFF4[];
extern f32 D_800DDFB0[][3];
extern f32 D_800DE010[3];
extern f32 D_800DE028;
extern f32 D_800DE02C;
extern s32 D_800DE034;
extern s32 D_800DE038;
extern f32 D_800DE03C;
extern u8 D_800DE040;
extern u8 D_800DE048[];
extern u8 D_800DF0E1;
extern Game184150Matrix D_800DF0F8[];
extern f32 D_800DF6F8;
extern f32 D_800D3680;
extern f32 D_800D3684;
extern s8 D_8008D3F8[8][3];
extern f32 clipNearZ;
extern f32 clipFarZ;
extern u8 drawBufferIndex;
extern s32 D_800DF088;
extern u16 D_800DF0D0[];
extern u8 D_800DF2F8[];

f32 func_15184368(s32 arg0, s32 view, f32 sx, f32 sy, f32 sz, f32 minDist) {
    f32 delta[3];
    f32 pos[3];
    f32 target[3];
    f32 x;
    f32 y;
    f32 z;
    f32 maxX;
    f32 maxY;
    f32 maxZ;
    f32 best;
    f32 v;
    f32 dist;
    f32 proj[16];
    f32 scaleMtx[16];
    f32 scale;
    s32 done;
    s32 i;
    D10QLight *light;
    f32 lp[3];
    Game184DF0Actor *actor;
    s32 count;
    f32 minY;
    f32 f;

    actor = &actors[arg0];
    done = 0;
    best = 5000.0f;
    pos[0] = actor->x;
    pos[1] = actor->y;
    pos[2] = actor->z;
    scale = 2.0f;
    count = 0;
    if (D_800DE034 == 0) {
        for (light = lightList; light != NULL; light = light->next) {
            if (light->unk4 == 0 && light->unk9 == 0) {
                lp[0] = light->x;
                lp[1] = light->y;
                lp[2] = light->z;
                dist = func_150AD9A0(lp[0] - pos[0], lp[1] - pos[1], lp[2] - pos[2]);
                if (dist < best && minDist < dist) {
                    best = dist;
                    count++;
                    target[0] = lp[0];
                    target[1] = lp[1];
                    target[2] = lp[2];
                }
            }
        }
    }
    if (count == 0) {
        if (minDist != 0.0f) {
            return 0.0f;
        }
        if (D_800DE010[1] <= 0.0f) {
            D_800DE010[0] = 100.0f;
            D_800DE010[1] = 600.0f;
            D_800DE010[2] = -200.0f;
        }
        best = 1.0f;
        target[0] = pos[0] + D_800DE010[0] * D_800DE03C;
        target[1] = pos[1] + D_800DE010[1] * D_800DE03C;
        target[2] = pos[2] + D_800DE010[2] * D_800DE03C;
    }
    if (*(s32 *)D_800DBFF4 != 0 || D_800DE038 >= 2) {
        D_800DDFB0[view][0] = target[0];
        D_800DDFB0[view][1] = target[1];
        D_800DDFB0[view][2] = target[2];
    } else {
        D_800DDFB0[view][0] += (target[0] - D_800DDFB0[view][0]) * 0.3f;
        D_800DDFB0[view][1] += (target[1] - D_800DDFB0[view][1]) * 0.3f;
        D_800DDFB0[view][2] += (target[2] - D_800DDFB0[view][2]) * 0.3f;
    }
    vec3Delta(pos, D_800DDFB0[view], delta);
    D_800DF6F8 = func_150AD930(delta);
    if (D_800DF6F8 < 200.0f) {
        f32 ratio = 200.0f / D_800DF6F8;

        D_800DF6F8 = 200.0f;
        D_800DDFB0[view][0] += delta[0] * ratio - delta[0];
        delta[0] *= ratio;
        D_800DDFB0[view][1] += delta[1] * ratio - delta[1];
        delta[1] *= ratio;
        D_800DDFB0[view][2] += delta[2] * ratio - delta[2];
        delta[2] *= ratio;
    }
    if (D_800DE040 != 0) {
        minY = sqrtf(delta[2] * delta[2] + delta[0] * delta[0]) * 0.57735f;
        if (minY < 10.0f) {
            minY = 10.0f;
        }
    } else {
        minY = 10.0f;
    }
    if (delta[1] < minY) {
        D_800DDFB0[view][1] += minY - delta[1];
        delta[1] = minY;
        dist = func_150AD9A0(delta[0], minY, delta[2]);
        f = D_800DF6F8 / dist;
        D_800DF6F8 = dist;
        D_800DDFB0[view][0] += delta[0] * f - delta[0];
        D_800DDFB0[view][1] += delta[1] * f - delta[1];
        D_800DDFB0[view][2] += delta[2] * f - delta[2];
    }
    if (5000.0f * D_800DE03C < D_800DF6F8) {
        clipFarZ = clipNearZ = 0.0f;
        return 0.0f;
    }
    if (D_800DF0E1 != 0) {
        sy *= 0.25f;
        clipNearZ = -(D_800DE028 * D_800DE03C * 0.5f) - D_800DF6F8;
    } else {
        clipNearZ = -D_800DE028 * D_800DE03C - D_800DF6F8;
    }
    func_15047390(D_800DF0F8[view].values, D_800DDFB0[view][0], D_800DDFB0[view][1], D_800DDFB0[view][2], pos[0],
                  pos[1], pos[2], 0.0f, 1.0f, 0.0f);
    maxY = 0.0f;
    maxX = 0.0f;
    maxZ = -1000000.0f;
    for (i = 0; i < 8; i++) {
        matrixTransformPoint(D_800DF0F8[view].values, pos[0] + D_8008D3F8[i][0] * sx, pos[1] + D_8008D3F8[i][1] * sy,
                             pos[2] + D_8008D3F8[i][2] * sz, &x, &y, &z);
        if (z == 0.0f) {
            z = 0.0001f;
        }
        x /= z;
        y /= z;
        if (x < 0.0f) {
            x = -x;
        }
        if (maxX < x) {
            maxX = x;
        }
        if (y < 0.0f) {
            y = -y;
        }
        if (maxY < y) {
            maxY = y;
        }
        if (maxZ < z) {
            maxZ = z;
        }
    }
    if (maxX < 0.01f || maxY < 0.01f) {
        clipFarZ = clipNearZ = 0.0f;
        return 0.0f;
    }
    D_800D3680 = 1.0f / maxX;
    D_800D3684 = 1.0f / maxY;
    if (D_800D3680 < 1.0f) {
        D_800D3680 = 1.0f;
    }
    if (D_800D3684 < 1.0f) {
        D_800D3684 = 1.0f;
    }
    if (maxZ < -1.0f) {
        clipFarZ = maxZ;
        do {
            f32 maxAbs = 1.0f;

            func_15047F00(proj, &D_800DF0D0[view], func_150484A0(1.0f, D_800D3684) * 57.295776f,
                          func_150484A0(1.0f, D_800D3680) * 57.295776f, -clipFarZ, -clipNearZ, scale);
            func_150A7A48(D_800DF0F8[view].values, proj, proj);
            for (i = 0; i < 16; i++) {
                v = proj[i];
                if (v < 0.0f) {
                    v = -v;
                }
                if (maxAbs < v) {
                    maxAbs = v;
                }
            }
            if (maxAbs < 32767.0f) {
                done = 1;
            } else {
                scale *= 0.5f;
            }
        } while (!done);
        func_150A7CB0(scaleMtx, 0.5f, 0.5f, 1.0f);
        func_150A7A48(proj, scaleMtx, proj);
        func_150A7790(proj, (s32)(D_800DF2F8 + (view << 7) + (drawBufferIndex << 6)));
    } else {
        clipFarZ = clipNearZ = 0.0f;
        return 0.0f;
    }
    D_800DF088 = ((s32)D_800DE048 + 0x3F) & ~0x3F;
    D_800DE02C = 0xFF - (actors[arg0].field_1DD >> 1);
    if (D_800DE02C > 185.0f) {
        D_800DE02C = 185.0f;
    }
    f = actors[arg0].field_CC;
    if (f < -10.0f) {
        D_800DE02C += D_800DE02C * (f + 10.0f) * 0.02f;
        if (D_800DE02C <= 5.0f) {
            return 0.0f;
        }
    }
    return best;
}

typedef struct Game184DF0Camera {
    u8 pad0[0x2F8];
    f32 x;
    f32 y;
    f32 z;
    u8 pad304[0x69C];
} Game184DF0Camera;

extern Game184DF0Camera *cameras;
extern f32 D_800A7378;

s32 func_15184DF0(s32 arg0, s32 arg1, f32 *arg2, f32 *arg3, f32 *arg4) {
    f32 x;
    f32 y;
    f32 z;
    s32 distance;
    f32 scale;

    x = actors[arg0].x;
    y = actors[arg0].y;
    z = actors[arg0].z;
    distance = func_150AD9A0((s32)(x - cameras[arg1].x), (s32)(y - cameras[arg1].y), (s32)(z - cameras[arg1].z));
    if (distance >= 0x7D1) {
        clipNearZ = 0.0f;
        clipFarZ = clipNearZ;
        return 0;
    }
    actorGetBoneExtents(arg0, arg2, arg3, arg4);
    scale = D_800A7378;
    *arg2 *= scale;
    *arg3 *= scale;
    *arg4 *= scale;
    if ((*arg2 == 0.0f) || (*arg3 == 0.0f) || (*arg4 == 0.0f)) {
        clipNearZ = 0.0f;
        clipFarZ = clipNearZ;
        return 0;
    }
    return distance;
}
typedef struct Game1B1600Command {
    u32 w0;
    u32 w1;
} Game1B1600Command;

void *viewScissorEmit(void *, s16, s32, s32, s32, s32);
void *drawBufferColorImageEmit(void *);
void *actorEmitModelDisplayLists(void *, s32, s32, Game184150Matrix *, s32, s32 *, s32, s32);
void *func_1510B7B4(void *, s32);
extern s16 D_80082FA6;
extern u8 D_8008D3E8[];
extern u8 D_8008D448[];
extern u8 D_89470[];

void func_15184FA4(Game1B1600Command *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 count;
    s32 bounds[3];

    if (actors[arg1].field_127 == 0xFF) {
        count = actors[arg1].field_1C8 + 1;
    } else {
        count = actors[arg1].field_1C8;
    }
    { Game1B1600Command *command = arg0++; command->w0 = 0xE7000000; command->w1 = 0; }
    { Game1B1600Command *command = arg0++; command->w0 = 0xFF48003F; command->w1 = D_800DF088; }
    { Game1B1600Command *command = arg0++; command->w0 = 0xDE000000; command->w1 = (u32)D_8008D448; }
    { Game1B1600Command *command = arg0++; command->w0 = 0xDB0E0000; command->w1 = D_800DF0D0[arg2]; }
    { Game1B1600Command *command = arg0++; command->w0 = 0xDC080008; command->w1 = (u32)D_8008D3E8; }
    { Game1B1600Command *command = arg0++; command->w0 = 0xDA380007; command->w1 = (u32)(D_800DF2F8 + (arg2 << 7) + (drawBufferIndex << 6)); }
    { Game1B1600Command *command = arg0++; command->w0 = 0xDA380003; command->w1 = (u32)D_89470; }
    bounds[0] = bounds[1] = bounds[2] = 0;
    arg0 = actorEmitModelDisplayLists(arg0, arg1, arg3, actors[arg1].matrices, actorViewOpacity((u8 *)&actors[arg1], arg3), bounds, 3, 1);
    { Game1B1600Command *command = arg0++; command->w0 = 0xD7000002; command->w1 = 0xFFFFFFFF; }
    { Game1B1600Command *command = arg0++; command->w0 = 0xE7000000; command->w1 = 0; }
    if (count < 2) {
        { Game1B1600Command *command = arg0++; command->w0 = 0xFCFFFFFF; command->w1 = 0xFFFCF87C; }
        { Game1B1600Command *command = arg0++; command->w0 = 0xFA000000; command->w1 = 0xFFFFFFFF; }
        { Game1B1600Command *command = arg0++; command->w0 = 0xEF003C3F; command->w1 = 0x0F0A4000; }
        { Game1B1600Command *command = arg0++; command->w0 = 0xFD900000; command->w1 = D_800DF088; }
        { Game1B1600Command *command = arg0++; command->w0 = 0xF5900000; command->w1 = 0x07018060; }
        { Game1B1600Command *command = arg0++; command->w0 = 0xE6000000; command->w1 = 0; }
        { Game1B1600Command *command = arg0++; command->w0 = 0xF3000000; command->w1 = 0x077FF100; }
        { Game1B1600Command *command = arg0++; command->w0 = 0xE7000000; command->w1 = 0; }
        { Game1B1600Command *command = arg0++; command->w0 = 0xF5881000; command->w1 = 0x00018060; }
        { Game1B1600Command *command = arg0++; command->w0 = 0xF2000000; command->w1 = 0x000FC0FC; }
        { Game1B1600Command *command = arg0++; command->w0 = 0xE40FC0FC; command->w1 = 0; }
        { Game1B1600Command *command = arg0++; command->w0 = 0xE1000000; command->w1 = 0x00100010; }
        { Game1B1600Command *command = arg0++; command->w0 = 0xF1000000; command->w1 = 0x04000400; }
        if (count == 0) {
            { Game1B1600Command *command = arg0++; command->w0 = 0xE7000000; command->w1 = 0; }
            { Game1B1600Command *command = arg0++; command->w0 = 0xFD900000; command->w1 = D_800DF088; }
            { Game1B1600Command *command = arg0++; command->w0 = 0xF5900000; command->w1 = 0x07018060; }
            { Game1B1600Command *command = arg0++; command->w0 = 0xE6000000; command->w1 = 0; }
            { Game1B1600Command *command = arg0++; command->w0 = 0xF3000000; command->w1 = 0x077FF100; }
            { Game1B1600Command *command = arg0++; command->w0 = 0xE7000000; command->w1 = 0; }
            { Game1B1600Command *command = arg0++; command->w0 = 0xF5881000; command->w1 = 0x00018060; }
            { Game1B1600Command *command = arg0++; command->w0 = 0xF2000000; command->w1 = 0x000FC0FC; }
            { Game1B1600Command *command = arg0++; command->w0 = 0xE40FC0FC; command->w1 = 0; }
            { Game1B1600Command *command = arg0++; command->w0 = 0xE1000000; command->w1 = 0x00100010; }
            { Game1B1600Command *command = arg0++; command->w0 = 0xF1000000; command->w1 = 0x04000400; }
        }
        { Game1B1600Command *command = arg0++; command->w0 = 0xE7000000; command->w1 = 0; }
    }
    { Game1B1600Command *command = arg0++; command->w0 = 0xD9FFFFFF; command->w1 = 0x00200001; }
    arg0 = drawBufferColorImageEmit(arg0);
    arg0 = viewScissorEmit(arg0, D_80082FA6, 0, 0, 0, 0);
    func_1510B7B4(arg0, arg3);
    actors[arg1].field_123 = 1;
}
void *func_15185454(u8 *arg0, u8 *arg1, u8 *arg2) {
    f32 ratio;

    ratio = (*(f32 *)(arg0 + 8) - *(f32 *)(arg0 + 4)) /
        ((*(f32 *)(arg1 + 4) - *(f32 *)(arg0 + 4)) - (*(f32 *)(arg1 + 8) - *(f32 *)(arg0 + 8)));
    *(f32 *)arg2 = (*(f32 *)arg1 - *(f32 *)arg0) * ratio + *(f32 *)arg0;
    *(f32 *)(arg2 + 4) = *(f32 *)(arg2 + 8) = (*(f32 *)(arg1 + 4) - *(f32 *)(arg0 + 4)) * ratio + *(f32 *)(arg0 + 4);
    *(s16 *)(arg2 + 0xC) = (s32)((f32)(*(s16 *)(arg1 + 0xC) - *(s16 *)(arg0 + 0xC)) * ratio + (f32)*(s16 *)(arg0 + 0xC));
    *(s16 *)(arg2 + 0xE) = (s32)((f32)(*(s16 *)(arg1 + 0xE) - *(s16 *)(arg0 + 0xE)) * ratio + (f32)*(s16 *)(arg0 + 0xE));
    *(s16 *)(arg2 + 0x10) = (s32)((f32)(*(s16 *)(arg1 + 0x10) - *(s16 *)(arg0 + 0x10)) * ratio + (f32)*(s16 *)(arg0 + 0x10));
    return arg2 + 0x14;
}
s32 func_15185554(void *arg0) {
    return *(f32 *)((u8 *)arg0 + 8) < *(f32 *)((u8 *)arg0 + 4);
}
void *func_1518557C(u8 *arg0, u8 *arg1, u8 *arg2) {
    f32 ratio;

    ratio = (*(f32 *)(arg0 + 8) + *(f32 *)arg0) /
        ((*(f32 *)(arg0 + 8) - *(f32 *)(arg1 + 8)) + (*(f32 *)arg0 - *(f32 *)arg1));
    *(f32 *)arg2 = (*(f32 *)arg1 - *(f32 *)arg0) * ratio + *(f32 *)arg0;
    *(f32 *)(arg2 + 4) = (*(f32 *)(arg1 + 4) - *(f32 *)(arg0 + 4)) * ratio + *(f32 *)(arg0 + 4);
    *(f32 *)(arg2 + 8) = -*(f32 *)arg2;
    *(s16 *)(arg2 + 0xC) = (s32)((f32)(*(s16 *)(arg1 + 0xC) - *(s16 *)(arg0 + 0xC)) * ratio + (f32)*(s16 *)(arg0 + 0xC));
    *(s16 *)(arg2 + 0xE) = (s32)((f32)(*(s16 *)(arg1 + 0xE) - *(s16 *)(arg0 + 0xE)) * ratio + (f32)*(s16 *)(arg0 + 0xE));
    *(s16 *)(arg2 + 0x10) = (s32)((f32)(*(s16 *)(arg1 + 0x10) - *(s16 *)(arg0 + 0x10)) * ratio + (f32)*(s16 *)(arg0 + 0x10));
    return arg2 + 0x14;
}
s32 func_1518567C(void *arg0) {
    return *(f32 *)arg0 < -*(f32 *)((u8 *)arg0 + 8);
}
void *func_151856A8(u8 *arg0, u8 *arg1, u8 *arg2) {
    f32 ratio;

    ratio = (*(f32 *)(arg0 + 8) + *(f32 *)(arg0 + 4)) /
        ((*(f32 *)(arg0 + 8) - *(f32 *)(arg1 + 8)) + (*(f32 *)(arg0 + 4) - *(f32 *)(arg1 + 4)));
    *(f32 *)arg2 = (*(f32 *)arg1 - *(f32 *)arg0) * ratio + *(f32 *)arg0;
    *(f32 *)(arg2 + 4) = (*(f32 *)(arg1 + 4) - *(f32 *)(arg0 + 4)) * ratio + *(f32 *)(arg0 + 4);
    *(f32 *)(arg2 + 8) = -*(f32 *)(arg2 + 4);
    *(s16 *)(arg2 + 0xC) = (s32)((f32)(*(s16 *)(arg1 + 0xC) - *(s16 *)(arg0 + 0xC)) * ratio + (f32)*(s16 *)(arg0 + 0xC));
    *(s16 *)(arg2 + 0xE) = (s32)((f32)(*(s16 *)(arg1 + 0xE) - *(s16 *)(arg0 + 0xE)) * ratio + (f32)*(s16 *)(arg0 + 0xE));
    *(s16 *)(arg2 + 0x10) = (s32)((f32)(*(s16 *)(arg1 + 0x10) - *(s16 *)(arg0 + 0x10)) * ratio + (f32)*(s16 *)(arg0 + 0x10));
    return arg2 + 0x14;
}
s32 func_151857B0(void *arg0) {
    return *(f32 *)((u8 *)arg0 + 4) < -*(f32 *)((u8 *)arg0 + 8);
}
void *func_151857DC(u8 *arg0, u8 *arg1, u8 *arg2) {
    f32 ratio;

    ratio = (*(f32 *)(arg0 + 8) - *(f32 *)arg0) /
        ((*(f32 *)arg1 - *(f32 *)arg0) - (*(f32 *)(arg1 + 8) - *(f32 *)(arg0 + 8)));
    *(f32 *)arg2 = (*(f32 *)arg1 - *(f32 *)arg0) * ratio + *(f32 *)arg0;
    *(f32 *)(arg2 + 4) = (*(f32 *)(arg1 + 4) - *(f32 *)(arg0 + 4)) * ratio + *(f32 *)(arg0 + 4);
    *(f32 *)(arg2 + 8) = *(f32 *)arg2;
    *(s16 *)(arg2 + 0xC) = (s32)((f32)(*(s16 *)(arg1 + 0xC) - *(s16 *)(arg0 + 0xC)) * ratio + (f32)*(s16 *)(arg0 + 0xC));
    *(s16 *)(arg2 + 0xE) = (s32)((f32)(*(s16 *)(arg1 + 0xE) - *(s16 *)(arg0 + 0xE)) * ratio + (f32)*(s16 *)(arg0 + 0xE));
    *(s16 *)(arg2 + 0x10) = (s32)((f32)(*(s16 *)(arg1 + 0x10) - *(s16 *)(arg0 + 0x10)) * ratio + (f32)*(s16 *)(arg0 + 0x10));
    return arg2 + 0x14;
}
s32 func_151858D4(void *arg0) {
    return *(f32 *)((u8 *)arg0 + 8) < *(f32 *)arg0;
}

void *clipEdgeNearPlane(u8 *arg0, u8 *arg1, u8 *arg2) {
    f32 ratio;

    ratio = (clipNearZ - *(f32 *)(arg0 + 8)) / (*(f32 *)(arg1 + 8) - *(f32 *)(arg0 + 8));
    *(f32 *)arg2 = (*(f32 *)arg1 - *(f32 *)arg0) * ratio + *(f32 *)arg0;
    *(f32 *)(arg2 + 4) = (*(f32 *)(arg1 + 4) - *(f32 *)(arg0 + 4)) * ratio + *(f32 *)(arg0 + 4);
    *(f32 *)(arg2 + 8) = clipNearZ;
    *(s16 *)(arg2 + 0xC) = (s32)((f32)(*(s16 *)(arg1 + 0xC) - *(s16 *)(arg0 + 0xC)) * ratio + (f32)*(s16 *)(arg0 + 0xC));
    *(s16 *)(arg2 + 0xE) = (s32)((f32)(*(s16 *)(arg1 + 0xE) - *(s16 *)(arg0 + 0xE)) * ratio + (f32)*(s16 *)(arg0 + 0xE));
    *(s16 *)(arg2 + 0x10) = (s32)((f32)(*(s16 *)(arg1 + 0x10) - *(s16 *)(arg0 + 0x10)) * ratio + (f32)*(s16 *)(arg0 + 0x10));
    return arg2 + 0x14;
}

s32 clipVertexInsideNear(void *arg0) {
    return clipNearZ < *(f32 *)((u8 *)arg0 + 8);
}

void *func_15185A28(u8 *arg0, u8 *arg1, u8 *arg2) {
    f32 ratio;

    ratio = (clipFarZ - *(f32 *)(arg0 + 8)) / (*(f32 *)(arg1 + 8) - *(f32 *)(arg0 + 8));
    *(f32 *)arg2 = (*(f32 *)arg1 - *(f32 *)arg0) * ratio + *(f32 *)arg0;
    *(f32 *)(arg2 + 4) = (*(f32 *)(arg1 + 4) - *(f32 *)(arg0 + 4)) * ratio + *(f32 *)(arg0 + 4);
    *(f32 *)(arg2 + 8) = clipFarZ;
    *(s16 *)(arg2 + 0xC) = (s32)((f32)(*(s16 *)(arg1 + 0xC) - *(s16 *)(arg0 + 0xC)) * ratio + (f32)*(s16 *)(arg0 + 0xC));
    *(s16 *)(arg2 + 0xE) = (s32)((f32)(*(s16 *)(arg1 + 0xE) - *(s16 *)(arg0 + 0xE)) * ratio + (f32)*(s16 *)(arg0 + 0xE));
    *(s16 *)(arg2 + 0x10) = (s32)((f32)(*(s16 *)(arg1 + 0x10) - *(s16 *)(arg0 + 0x10)) * ratio + (f32)*(s16 *)(arg0 + 0x10));
    return arg2 + 0x14;
}

s32 func_15185B28(void *arg0) {
    return *(f32 *)((u8 *)arg0 + 8) < clipFarZ;
}
void *func_15185B54(u8 *arg0, u8 *arg1, u8 *arg2) {
    f32 ratio;

    ratio = *(f32 *)arg0 / (*(f32 *)arg0 - *(f32 *)arg1);
    *(f32 *)arg2 = 0.0f;
    *(f32 *)(arg2 + 4) = (*(f32 *)(arg1 + 4) - *(f32 *)(arg0 + 4)) * ratio + *(f32 *)(arg0 + 4);
    *(f32 *)(arg2 + 8) = (*(f32 *)(arg1 + 8) - *(f32 *)(arg0 + 8)) * ratio + *(f32 *)(arg0 + 8);
    *(s16 *)(arg2 + 0xC) = (s32)((f32)(*(s16 *)(arg1 + 0xC) - *(s16 *)(arg0 + 0xC)) * ratio + (f32)*(s16 *)(arg0 + 0xC));
    *(s16 *)(arg2 + 0xE) = (s32)((f32)(*(s16 *)(arg1 + 0xE) - *(s16 *)(arg0 + 0xE)) * ratio + (f32)*(s16 *)(arg0 + 0xE));
    *(s16 *)(arg2 + 0x10) = (s32)((f32)(*(s16 *)(arg1 + 0x10) - *(s16 *)(arg0 + 0x10)) * ratio + (f32)*(s16 *)(arg0 + 0x10));
    return arg2 + 0x14;
}
s32 func_15185C44(f32 *arg0) {
    return *arg0 <= 0.0f;
}
void *func_15185C6C(u8 *arg0, u8 *arg1, u8 *arg2) {
    f32 ratio;

    ratio = *(f32 *)(arg0 + 4) / (*(f32 *)(arg0 + 4) - *(f32 *)(arg1 + 4));
    *(f32 *)(arg2 + 4) = 0.0f;
    *(f32 *)arg2 = (*(f32 *)arg1 - *(f32 *)arg0) * ratio + *(f32 *)arg0;
    *(f32 *)(arg2 + 8) = (*(f32 *)(arg1 + 8) - *(f32 *)(arg0 + 8)) * ratio + *(f32 *)(arg0 + 8);
    *(s16 *)(arg2 + 0xC) = (s32)((f32)(*(s16 *)(arg1 + 0xC) - *(s16 *)(arg0 + 0xC)) * ratio + (f32)*(s16 *)(arg0 + 0xC));
    *(s16 *)(arg2 + 0xE) = (s32)((f32)(*(s16 *)(arg1 + 0xE) - *(s16 *)(arg0 + 0xE)) * ratio + (f32)*(s16 *)(arg0 + 0xE));
    *(s16 *)(arg2 + 0x10) = (s32)((f32)(*(s16 *)(arg1 + 0x10) - *(s16 *)(arg0 + 0x10)) * ratio + (f32)*(s16 *)(arg0 + 0x10));
    return arg2 + 0x14;
}
s32 func_15185D5C(void *arg0) {
    return *(f32 *)((u8 *)arg0 + 4) <= 0.0f;
}
s32 func_15185D84(f32 *arg0) {
    return *arg0 > 0.0f;
}
s32 func_15185DAC(void *arg0) {
    return *(f32 *)((u8 *)arg0 + 4) > 0.0f;
}
typedef struct {
    s32 words[5];
} Game1B1600Record;

extern Game1B1600Record *(*D_8008D498[])(Game1B1600Record *, Game1B1600Record *, Game1B1600Record *);
extern s32 (*D_8008D4C0[])(Game1B1600Record *);

Game1B1600Record *func_15185DD4(Game1B1600Record *arg0, s32 arg1, s32 arg2,
                                  Game1B1600Record *arg3) {
    s32 (*predicate)(Game1B1600Record *);
    Game1B1600Record *(*combine)(Game1B1600Record *, Game1B1600Record *, Game1B1600Record *);
    Game1B1600Record *previous;
    Game1B1600Record *current;
    s32 index;

    previous = arg0 + arg1 - 1;
    combine = D_8008D498[arg2];
    predicate = D_8008D4C0[arg2];
    current = arg0;
    index = 0;
    if (arg1 > 0) {
        do {
            if (predicate(current) != 0) {
                if (predicate(previous) != 0) {
                    arg3++;
                    arg3[-1] = *current;
                } else {
                    arg3 = combine(previous, current, arg3);
                    *arg3++ = *current;
                }
            } else if (predicate(previous) != 0) {
                arg3 = combine(previous, current, arg3);
            }
            index++;
            previous = current;
            current++;
        } while (index != arg1);
    }
    return arg3;
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_1B1600/func_15185F24.s")
void collisionSelectSet(s32);
void func_100226F0(void *, s32);
s32 collisionLeavesInRadius(s32, s32, s32, void **);
s32 func_150A5B90(u32 *, s32, s32, s32);
extern u8 *D_800D3668;
extern u32 *D_800D3694;
extern u8 D_800DE041;
extern s32 D_800D3690, collisionTriangles;
extern s32 D_800DF0E8, D_800DF0EC, D_800DF0F0, D_800DF0F4;

s32 func_1518652C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    void *items[16];
    s32 count;
    u32 bits[187];
    u8 *data;
    u32 index;
    u32 maximum;
    u8 code;

    maximum = 0;
    collisionSelectSet(0);
    count = collisionLeavesInRadius(arg0, arg1, arg2, items);
    if (count != 0) {
        func_100226F0(bits, 0x2EC);
        while (count != 0) {
            data = items[count - 1];
            index = 0;
            count--;
            data += 0xE;
            if (D_800DE041 != 0) {
                code = *data;
                while (code != 0) {
                    if (*data & 0x80) {
                        index = *data++ << 8;
                        index |= *data++;
                        index &= 0x7FFF;
                    } else {
                        index += *data++;
                    }
                    if (index < 0x1760 && D_800D3668[index] == 1) {
                        bits[index >> 5] |= 1 << (index & 0x1F);
                        if (maximum < index) {
                            maximum = index;
                        }
                    }
                    code = *data;
                }
            } else {
                code = *data;
                while (code != 0) {
                    if (*data & 0x80) {
                        index = *data++ << 8;
                        index |= *data++;
                        index &= 0x7FFF;
                    } else {
                        index += *data++;
                    }
                    if (index < 0x1760) {
                        bits[index >> 5] |= 1 << (index & 0x1F);
                        if (maximum < index) {
                            maximum = index;
                        }
                    }
                    code = *data;
                }
            }
        }
        D_800D3690 = collisionTriangles;
        D_800D3694 = &bits[maximum >> 5] + 1;
        D_800DF0E8 = arg0 - arg2;
        D_800DF0EC = arg0 + arg2;
        D_800DF0F0 = arg1 - arg2;
        D_800DF0F4 = arg1 + arg2;
        return (func_150A5B90(bits, arg3, arg4, arg5) - arg3) / 20;
    }
    return 0;
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_1B1600/func_15186794.s")
extern s32 D_800DE01C;
extern s32 D_800DE020;
extern s32 D_800DE024;
extern s32 D_800DE030;

void func_151872B0(s32 arg0) {
    D_800DE01C = 0x258;
    D_800DE020 = 0xB4;
    D_800DE024 = 0x5A;
    D_800DE030 = 0x3F8;
    D_800DE034 = 0;
    D_800DE038 = 1;
    D_800DE03C = 1.0f;
    D_800DE040 = 1;
    D_800DE041 = 1;
    switch (arg0) {
    case 33:
        D_800DE01C = 0x12C0;
        D_800DE020 = D_800DE01C - 1;
        D_800DE024 = D_800DE01C - 2;
        D_800DE030 = 0x3F2;
        D_800DE034 = 1;
        D_800DE038 = 4;
        D_800DE040 = 0;
        return;
    case 34:
        D_800DE01C = 0x960;
        D_800DE020 = D_800DE01C - 1;
        D_800DE024 = D_800DE01C - 2;
        D_800DE038 = 4;
        D_800DE040 = 0;
        return;
    case 20:
        D_800DE041 = 0;
        return;
    case 41:
        D_800DE01C = 0x4B0;
        D_800DE020 = 0x258;
        D_800DE024 = 0x12C;
        return;
    }
}
/* Call context: func_150A44F0: unique active project prototype */
void func_150A44F0(s32, void *, s32);

s32 func_150A5E44(void *, s32, s32, s32);
extern s32 D_800D3690;
extern u8 D_800D37E0[];
extern s32 collisionTriangles;
extern s32 placedObjectCount;
extern void *placedObjects;
extern s32 D_800DF0E4;
extern s32 D_800DF0E8;
extern s32 D_800DF0EC;
extern s32 D_800DF0F0;
extern s32 D_800DF0F4;

typedef struct {
    u8 pad0[0x10];
    s16 x;
    u8 pad12[2];
    s16 z;
    u8 pad16[0x39];
    u8 flags;
    u16 width;
    u16 depth;
    u8 pad54[0x1A];
    u8 hidden;
    u8 pad6F[0x31];
} Game1873E4Entry;

s32 func_151873E4(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    Game1873E4Entry *entry;
    s32 count;
    s32 i;
    s32 radius;

    if (placedObjectCount == 0) {
        return arg6;
    }
    collisionSelectSet(2);
    arg3 += arg6 * 0x14;
    D_800DF0E8 = arg0 - arg2;
    D_800DF0EC = arg0 + arg2;
    D_800DF0F0 = arg1 - arg2;
    D_800DF0F4 = arg1 + arg2;
    count = 0;
    for (i = 0; i < placedObjectCount; i++) {
        entry = &((Game1873E4Entry *)placedObjects)[i];
        if (entry->hidden != 0) {
            continue;
        }
        if (entry->flags & 0x60) {
            continue;
        }
        radius = (entry->depth < entry->width) ? entry->width : entry->depth;
        if (D_800DF0EC < entry->x - radius) {
            continue;
        }
        if (entry->x + radius < D_800DF0E8) {
            continue;
        }
        if (D_800DF0F4 < entry->z - radius) {
            continue;
        }
        if (entry->z + radius < D_800DF0F0) {
            continue;
        }
        ((s16 *)D_800D37E0)[count] = i;
        count++;
    }
    if (count != 0) {
        func_150A44F0(count, D_800D37E0, 0);
        D_800D3690 = collisionTriangles;
        D_800DF0E4 = count;
        arg6 += (func_150A5E44(D_800D37E0, arg3, arg4, arg5) - arg3) / 20;
    }
    return arg6;
}
