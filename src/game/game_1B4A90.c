#include "types.h"
#include "game_functions.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>

/*
 * Reviewed source unit: src/game/game_1B4A90.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_clipping_resource_families.md
 */

typedef struct Game1B4A90Child {
    u32 fixed[2][16];
    f32 rotationX, rotationY, rotationZ, speed;
    f32 translation;
    s16 elapsed, duration;
    u8 mode;
    u8 pad99[7];
} Game1B4A90Child;
typedef struct Game1B4A90Owner {
    u8 pad0[0x10];
    u32 fixed[2][16];
    f32 x, y, z;
    f32 scaleYZ, scaleX;
    Game1B4A90Child *children;
    s16 timer, duration;
} Game1B4A90Owner;

void *func_10003C40(s32, s32, s32, s32);

void func_151875E0(f32 arg0, f32 arg1, f32 arg2, s32 arg3,
                   s32 arg4, s32 arg5, f32 arg6, f32 arg7) {
    Game1B4A90Owner *owner;
    s32 i;

    owner = func_15167A68(6, 0, 0xB0, 1, 0xFF, 1);
    if (owner != NULL) {
        owner->children = func_10003C40(0x780, 1, 2, 1);
        if (owner->children == NULL) {
            effectNodeDestroy(owner);
            return;
        }
        owner->x = arg0;
        owner->y = arg1;
        owner->z = arg2;
        owner->timer = 0;
        owner->duration = arg4;
        owner->scaleYZ = arg6;
        owner->scaleX = arg7;
        for (i = 0; i < 12; i++) {
            if (i < 4) {
                owner->children[i].rotationX = 7U - (randomU32() & 15U);
                owner->children[i].rotationY = 0.0f;
                owner->children[i].rotationZ = (randomU32() & 63U) + (i * 90 - 30);
                owner->children[i].mode = 0;
            } else if (i < 8) {
                owner->children[i].rotationX = 0.0f;
                owner->children[i].rotationY = (randomU32() & 63U) + (i * 90 - 570);
                owner->children[i].rotationZ = 7U - (randomU32() & 15U);
                owner->children[i].mode = 0;
            } else {
                owner->children[i].rotationX = (randomU32() & 63U) + (i * 90 - 30);
                owner->children[i].rotationY = 97U - (randomU32() & 15U);
                owner->children[i].rotationZ = 0.0f;
                owner->children[i].mode = 1;
            }
            if (arg3 >= 4) {
                owner->children[i].speed = randomU32() % (u32)(arg3 >> 2) + arg3;
            } else {
                owner->children[i].speed = (f32)arg3;
            }
            owner->children[i].translation = randomU32() & 15U;
            owner->children[i].elapsed = 0;
            owner->children[i].duration = arg4 - (randomU32() & arg5);
        }
    }
}

void func_10004074(s32);
extern s32 frameTicks;

void func_15187978(Game1B4A90Owner *owner) {
    s32 i;

    if (owner->timer < 0) {
        func_10004074((s32)owner->children);
        effectNodeDestroy(owner);
        return;
    }
    owner->timer += frameTicks;
    if (owner->duration < owner->timer) {
        owner->timer = -10;
        return;
    }
    if (owner->timer >= 0) {
        for (i = 0; i < 12; i++) {
            if (owner->children[i].elapsed < owner->children[i].duration) {
                owner->children[i].elapsed += frameTicks;
                if (owner->children[i].duration < owner->children[i].elapsed) {
                    owner->children[i].elapsed = owner->children[i].duration;
                }
                owner->children[i].translation += owner->children[i].speed -
                    owner->children[i].speed / 3.0f * owner->children[i].elapsed / owner->children[i].duration;
            }
        }
    }
}
void func_150A7790(void *, s32);
void func_150A7A48(void *, void *, void *);
void func_150A7DA0(void *, f32, f32, f32);
void func_150A8050(void *, f32, f32, f32);
void func_15187D6C(f32 [4][4], f32, f32, f32);
void func_151EFD00(f32 *, void *);
extern u32 D_8008D538[];
extern u8 drawBufferIndex;

Gfx *func_15187A98(Gfx *gdl, void *arg1, s32 arg2) {
    Game1B4A90Owner *owner = arg1;
    s32 i;
    f32 matrix[4][4];
    f32 rotation[4][4];

    if (owner->timer >= 0) {
        func_150A7DA0(matrix, owner->x, owner->y, owner->z);
        func_151EFD00(matrix[0], owner->fixed[drawBufferIndex]);
        for (i = 0; i != 12; i++) {
            gSPMatrix(gdl++, owner->fixed[drawBufferIndex], G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
            func_150A7DA0(matrix, owner->children[i].translation, 0.0f, 0.0f);
            matrix[0][0] *= owner->scaleX;
            matrix[1][1] *= owner->scaleYZ;
            matrix[2][2] *= owner->scaleYZ;
            if (owner->children[i].mode == 0) {
                func_150A8050(rotation, owner->children[i].rotationX, owner->children[i].rotationY,
                              owner->children[i].rotationZ);
            } else {
                func_15187D6C(rotation, owner->children[i].rotationX, owner->children[i].rotationY,
                              owner->children[i].rotationZ);
            }
            func_150A7A48(matrix, rotation, matrix);
            func_150A7790(matrix, (s32)owner->children[i].fixed[drawBufferIndex]);
            {
                s32 alpha = (owner->children[i].duration - owner->children[i].elapsed) * 255 / owner->children[i].duration;
                gDPSetPrimColor(gdl++, 1, 0, 255, 255, 255, alpha);
            }
            gSPMatrix(gdl++, owner->children[i].fixed[drawBufferIndex], G_MTX_NOPUSH | G_MTX_MUL | G_MTX_MODELVIEW);
            gSPVertex(gdl++, D_8008D538, 4, 0);
            gSP1Triangle(gdl++, 0, 1, 2, 0);
            gSP1Triangle(gdl++, 0, 1, 3, 0);
            gSP1Triangle(gdl++, 0, 2, 3, 0);
        }
    }
    return gdl;
}

f32 func_15047D60(f32);
f32 func_15047C00(f32);
void func_151EFE00(void *);

void func_15187D6C(f32 m[4][4], f32 x, f32 y, f32 z) {
    f32 sx, sy, sz, cx, cy, cz;

    x *= 0.017453292f;
    y *= 0.017453292f;
    z *= 0.017453292f;
    sx = func_15047D60(x);
    cx = func_15047C00(x);
    sy = func_15047D60(y);
    cy = func_15047C00(y);
    sz = func_15047D60(z);
    cz = func_15047C00(z);
    func_151EFE00(m);
    m[1][2] = sx;
    m[0][0] = cy * cz - sx * sy * sz;
    m[0][1] = cy * sz + sx * sy * cz;
    m[0][2] = -sy * cx;
    m[1][0] = -cx * sz;
    m[1][1] = cx * cz;
    m[2][0] = sy * cz + sx * cy * sz;
    m[2][1] = sy * sz - sx * cy * cz;
    m[2][2] = cx * cy;
}
