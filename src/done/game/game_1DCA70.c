#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1DCA70.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_complete_callback_clusters.md
 */

void matrixTransformOffset(f32 *, f32 *, s32);
s32 collisionFindGround(f32 *, u16, f32, Game71820Hit *);
void collisionHitFromState(Game71820Hit *, void *);
extern f32 D_800AA0F0;
extern f32 D_800AA0FC;

s32 func_151AF5C0(f32 *arg0, void *arg1, Game71820Hit *hit, u8 arg3) {
    f32 position[3];
    f32 *offset;
    s32 angle;

    if ((arg3 != 1) && (arg3 != 2)) {
        return 0;
    }
    if (arg3 == 1) {
        offset = &D_800AA0FC;
    } else {
        offset = &D_800AA0F0;
    }
    if (arg3 == 1) {
        angle = *(s32 *)((u8 *)arg1 + 0x1D4) + 0x800;
    } else {
        angle = *(s32 *)((u8 *)arg1 + 0x1D4) + 0x640;
    }
    matrixTransformOffset(offset, arg0, angle);
    if (hit == NULL) {
        return 1;
    }
    position[0] = arg0[0];
    position[1] = arg0[1] + 100.0f;
    position[2] = arg0[2];
    collisionHitFromState(hit, arg1);
    return collisionFindGround(position, 0, arg0[1] - 500.0f, hit);
}
s32 func_151AF6C0(s32 arg0, s32 arg1) {
    return 0xC;
}
typedef struct Game1DCA70Spray {
    u8 field0;
    u8 pad1;
    s16 kind;
    s16 duration;
    u8 pad6[2];
    s32 field8;
    s32 fieldC;
    u8 color[4];
    f32 size0;
    f32 size1;
    f32 position[3];
    f32 rotation[3];
    f32 scale[3];
    s32 flags;
    u8 field44;
    u8 field45;
    u8 field46;
    u8 field47;
    u8 pad48[0x10];
} Game1DCA70Spray;

typedef struct Game1DCA70SprayTail {
    s16 duration;
    f32 scale;
    u8 pad8[4];
} Game1DCA70SprayTail;

void func_150CCD90(f32, f32 *, f32 *, f32 *);
void *func_10022EC0(void *, const void *, u32);
f32 randomUnitFloat(void);
void func_1514C678(f32, f32, f32, f32, s16, s16, s16, u8, s32, f32, s32, u8);
extern f32 D_800AA108;
extern f32 D_800AA10C;
extern s32 currentLevel;

void func_151AF6D4(void *arg0, s32 arg1, s32 arg2) {
    f32 position[3];
    Game71820Hit hit;
    f32 red;
    f32 green;
    f32 blue;
    Game1DCA70SprayTail tail;
    Game1DCA70Spray packet;
    void *result;
    s16 colors[4][5];
    s16 count;
    u8 r;
    u8 g;
    u8 b;

    if (arg0 == NULL) {
        return;
    }
    if (*(s32 *)((u8 *)arg0 + 0x1D4) == 0) {
        return;
    }
    if (func_151AF5C0(position, arg0, &hit, arg1) == 0) {
        return;
    }
    if (currentLevel == 0x14) {
        func_150CCD90(position[2], &red, &green, &blue);
        r = red;
        g = green;
        b = blue;
    } else {
        b = 0xFF;
        g = 0xFF;
        r = 0xFF;
    }
    colors[0][0] = r;
    colors[0][1] = g;
    colors[0][2] = b;
    colors[0][3] = 0xB4;
    colors[0][4] = 0;
    colors[1][0] = r;
    colors[1][1] = g;
    colors[1][2] = b;
    colors[1][3] = 0xB4;
    colors[1][4] = 0;
    colors[2][0] = r;
    colors[2][1] = g;
    colors[2][2] = b;
    colors[2][3] = 0xB4;
    colors[2][4] = 0;
    colors[3][0] = r;
    colors[3][1] = g;
    colors[3][2] = b;
    colors[3][3] = 0xB4;
    colors[3][4] = 0;
    packet.field0 = 0x50;
    packet.kind = 0x2502;
    packet.duration = (randomU32() % 61U) + 0x58;
    packet.field8 = 0;
    packet.fieldC = 0;
    packet.color[0] = 0xFF;
    packet.color[1] = 0xFF;
    packet.color[2] = 0xFF;
    packet.color[3] = 0xFF;
    packet.size0 = packet.size1 = ((randomUnitFloat() * 21.0f) + 91.0f) * D_800AA108;
    packet.flags = 0x401C0001;
    packet.scale[0] = 1.0f;
    packet.scale[1] = 1.0f;
    packet.scale[2] = 1.0f;
    packet.position[0] = position[0];
    packet.rotation[0] = 0.0f;
    packet.rotation[1] = 0.0f;
    packet.rotation[2] = 0.0f;
    packet.position[1] = hit.height;
    packet.position[2] = position[2];
    packet.field44 = (randomU32() % 41U) + 0x50;
    packet.field45 = 0xFF;
    tail.duration = packet.duration - (randomU32() % 6U) - 8;
    tail.scale = ((randomUnitFloat() * 40.0f) + 51.0f) * packet.size0 * D_800AA10C;
    packet.field46 = 0;
    packet.field47 = 6;
    result = func_1513D668(
        (s32)&packet, (s32)colors, 0, 0x16, 0, 0,
        (*(u16 *)((u8 *)arg0 + 0x7A) >> 8) - ((arg1 == 1) ? -10 : 10), 500.0f, 500.0f, 0,
        (s32)hit.points, 1, 8, 0xFF, 0);
    if (result != NULL) {
        func_10022EC0((u8 *)result + 0x128, &tail, 8);
    }
    count = (randomU32() % 11U) + 5;
    func_1514C678(position[0], position[1], position[2],
                  (randomUnitFloat() * 17.0f) + 29.0f, 0, 0xFF, count, 0x10, 0, 0.0f, 0, 0xFF);
}
s32 func_151AFBD4(void *arg0) {
    s16 remaining;
    s32 fade;

    remaining = *(s16 *)((u8 *)arg0 + 0x1C);
    if (remaining < 0x20) {
        fade = remaining * 8;
        if (fade < *(u8 *)((u8 *)arg0 + 0x28)) {
            *(u8 *)((u8 *)arg0 + 0x28) = fade;
        }
    }
    return 1;
}
extern f32 frameDelta;

s32 func_151AFC08(u8 *arg0) {
    f32 growth;
    Game1DCA70SprayTail *tail;
    s32 fade;

    if (*(s32 *)(arg0 + 0x58) & 1) {
        tail = (Game1DCA70SprayTail *)(arg0 + 0x128);
        if (*(s16 *)(arg0 + 0x1C) < 0x20) {
            fade = *(s16 *)(arg0 + 0x1C) * 8;
            if (fade < *(u8 *)(arg0 + 0x5C)) {
                *(u8 *)(arg0 + 0x5C) = fade;
            }
        }
        if (tail->duration < *(s16 *)(arg0 + 0x1C)) {
            growth = tail->scale * frameDelta;
            *(f32 *)(arg0 + 0x2C) += growth;
            *(f32 *)(arg0 + 0x30) += growth;
        }
    }
    return 1;
}
typedef struct Game1DCA70Particle {
    s32 flags, field4;
    s16 kind, duration;
    s32 fieldC, field10;
    u8 color0[4], color1[4];
    u8 field1C, field1D;
    s16 field1E, field20, field22;
    f32 field24, size0, size1;
    f32 position[3];
    u8 pad3C[0xC];
    f32 direction[3];
    f32 field54;
    s32 flags58;
    u8 pad5C[4];
    u8 field60, field61, field62;
    s8 field63;
    u8 pad64[0xC];
} Game1DCA70Particle;

void *func_10022EC0(void *, const void *, u32);
void *func_15130374(void *, u8, s32, u8, s32);
void yawPitchRadiusToVector(s16, s16, f32, void *);
extern f32 D_800AA110, D_800AA114, D_800AA118, D_800AA11C;

s32 func_151AFC88(s32 arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4,
                   s32 arg5, s32 arg6, s32 arg7, s16 arg8, s32 arg9,
                   s32 arg10, s32 arg11, s32 arg12, s32 arg13, u8 arg14) {
    void *particle;
    Game1DCA70Particle packet;
    f32 size;
    f32 damping;
    f32 fraction;
    u32 random;

    packet.field1D = 0x29;
    packet.kind = 0xE03;
    packet.flags = 0x200005;
    packet.field4 = 0;
    packet.duration = (randomU32() & 0xF) + 0x19;
    packet.fieldC = 0;
    packet.field10 = 0;
    packet.color1[0] = 0xB0;
    packet.color1[1] = 0xA0;
    packet.color1[2] = 0x2A;
    packet.color0[0] = 0x40;
    packet.color0[1] = 0xB;
    packet.color0[2] = 0x6A;
    packet.color0[3] = 0xFF;
    packet.color1[3] = (randomU32() % 156U) + 0x64;
    packet.field1C = 0xFF;
    packet.field60 = 3;
    packet.field61 = 3;
    size = (randomUnitFloat() * 202.0f) + 101.0f;
    packet.size0 = size;
    packet.size1 = size;
    packet.position[0] = arg2;
    packet.position[1] = arg3;
    packet.position[2] = arg4;
    random = randomU32();
    fraction = randomUnitFloat();
    yawPitchRadiusToVector(arg8, (random % 21U) - 0x14, ((fraction * D_800AA110) + 500.0f) * D_800AA114, &packet.direction);
    packet.flags58 = 0xE05;
    packet.field54 = 0.0f;
    if (randomU32() & 1) {
        packet.flags58 |= 0x40;
    }
    if (randomU32() & 1) {
        packet.flags58 |= 0x80;
    }
    packet.field62 = 6;
    packet.field63 = -1;
    packet.field1E = 0xF;
    packet.field20 = 0x11;
    packet.field22 = 0x19;
    packet.field24 = D_800AA118;
    damping = D_800AA11C;
    particle = func_15130374(&packet, 1, 4, arg14, 1);
    if (particle != NULL) {
        func_10022EC0((u8 *)particle + 0xA8, &damping, 4);
    }
    return 1;
}

extern s32 frameTicks;

s32 func_151AFEA4(void *arg0, s32 arg1) {
    f32 *factor;
    s32 remaining;

    factor = (f32 *)((u8 *)arg0 + 0xA8);
    remaining = frameTicks;
    while (remaining != 0) {
        *(f32 *)((u8 *)arg0 + 0x58) *= *factor;
        *(f32 *)((u8 *)arg0 + 0x60) *= *factor;
        remaining--;
    }
    return 1;
}
