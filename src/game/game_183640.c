#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_183640.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_complete_callback_clusters.md
 *
 * TODO: Implement these source-unit functions:
 * - streakDraw
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct Game183640Copy3 { s32 words[3]; } Game183640Copy3;
void func_100226F0(void *, s32);

#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>

typedef struct R183640Streak {
    u8 pad0[0x10];
    Vec3f pos;
    Vec3f vel;
    Vec3f tail;
    Vec3f tailVel;
    u8 flags;
    u8 pad41;
    s16 timer;
    u16 look;
    u8 pad46[2];
    f32 width;
    u8 alpha;
    u8 pad4D;
    s16 fadeTime;
    s16 fadeRate;
    u8 pad52[6];
    Vtx template[3];
    Vtx *buffers[4];
} R183640Streak;

typedef struct R183640StreakDesc {
    Vec3f pos;
    Vec3f dir;
    f32 speed;
    f32 tailSpeed;
    u8 headColor[4];
    u8 tailColor[4];
    u8 flags;
    u8 pad29;
    s16 timer;
    u16 look;
    u8 pad2E[2];
    f32 width;
    u8 alpha;
    u8 pad35;
    s16 fadeTime;
    s16 fadeRate;
} R183640StreakDesc;

#define R183640_DESC(addr) ((R183640StreakDesc *)(addr))

void *streakSpawn(s32 arg0, u8 arg1, s32 arg2, u8 arg3, s32 arg4) {
    R183640Streak *streak;
    s32 kind;
    Vtx *vtx;
    Vec3f pos;

    switch (arg1) {
    case 0:
        kind = 0x2C;
        break;
    case 1:
        kind = 0x53;
        break;
    default:
        kind = 0x2C;
        break;
    }
    streak = func_15167A68(kind, arg4, arg2 + sizeof(R183640Streak), 1, arg3, 1);
    if (streak == NULL) {
        return NULL;
    }
    vtx = streak->template;
    vtx[0].v.flag = 0;
    vtx[0].v.cn[0] = R183640_DESC(arg0)->tailColor[0];
    vtx[0].v.cn[1] = R183640_DESC(arg0)->tailColor[1];
    vtx[0].v.cn[2] = R183640_DESC(arg0)->tailColor[2];
    vtx[0].v.cn[3] = R183640_DESC(arg0)->tailColor[3];
    vtx[0].v.tc[0] = 0;
    vtx[0].v.tc[1] = 0;
    vtx[1].v.flag = 0;
    vtx[1].v.cn[0] = R183640_DESC(arg0)->headColor[0];
    vtx[1].v.cn[1] = R183640_DESC(arg0)->headColor[1];
    vtx[1].v.cn[2] = R183640_DESC(arg0)->headColor[2];
    vtx[1].v.cn[3] = R183640_DESC(arg0)->headColor[3];
    vtx[2].v.flag = 0;
    vtx[2].v.cn[0] = R183640_DESC(arg0)->headColor[0];
    vtx[2].v.cn[1] = R183640_DESC(arg0)->headColor[1];
    vtx[2].v.cn[2] = R183640_DESC(arg0)->headColor[2];
    vtx[2].v.cn[3] = R183640_DESC(arg0)->headColor[3];
    pos = R183640_DESC(arg0)->pos;
    streak->tail = pos;
    streak->pos = pos;
    streak->vel.x = R183640_DESC(arg0)->dir.x * R183640_DESC(arg0)->speed;
    streak->vel.y = R183640_DESC(arg0)->dir.y * R183640_DESC(arg0)->speed;
    streak->vel.z = R183640_DESC(arg0)->dir.z * R183640_DESC(arg0)->speed;
    streak->tailVel.x = R183640_DESC(arg0)->dir.x * R183640_DESC(arg0)->tailSpeed;
    streak->tailVel.y = R183640_DESC(arg0)->dir.y * R183640_DESC(arg0)->tailSpeed;
    streak->tailVel.z = R183640_DESC(arg0)->dir.z * R183640_DESC(arg0)->tailSpeed;
    streak->flags = R183640_DESC(arg0)->flags;
    streak->timer = R183640_DESC(arg0)->timer;
    streak->look = R183640_DESC(arg0)->look;
    streak->width = R183640_DESC(arg0)->width;
    streak->alpha = R183640_DESC(arg0)->alpha;
    streak->fadeTime = R183640_DESC(arg0)->fadeTime;
    streak->fadeRate = R183640_DESC(arg0)->fadeRate;
    func_100226F0(streak->buffers, sizeof(streak->buffers));
    return streak;
}

#undef R183640_DESC
void *streakSpawn(s32 arg0, u8 arg1, s32 arg2, u8 arg3, s32 arg4);

void func_15156388(s32 arg0, u8 arg1, s32 arg2) {
    streakSpawn(arg0, arg1, arg2, 0xFF, 0);
}
extern f32 frameDelta;
extern s32 frameTicks;

void func_151563B8(u8 *arg0) {
    s32 value;
    s16 product;
    s32 expired;

    expired = 0;
    if (arg0[0x40] & 1) {
        *(s16 *)(arg0 + 0x42) = *(s16 *)(arg0 + 0x42) - frameTicks;
        if (*(s16 *)(arg0 + 0x42) < 0) {
            expired = 1;
        }
    }
    if (expired == 0) {
        *(f32 *)(arg0 + 0x10) += *(f32 *)(arg0 + 0x1C) * frameDelta;
        *(f32 *)(arg0 + 0x14) += *(f32 *)(arg0 + 0x20) * frameDelta;
        *(f32 *)(arg0 + 0x18) += *(f32 *)(arg0 + 0x24) * frameDelta;
        *(f32 *)(arg0 + 0x28) += *(f32 *)(arg0 + 0x34) * frameDelta;
        *(f32 *)(arg0 + 0x2C) += *(f32 *)(arg0 + 0x38) * frameDelta;
        *(f32 *)(arg0 + 0x30) += *(f32 *)(arg0 + 0x3C) * frameDelta;
        if (arg0[0x40] & 8) {
            value = *(s16 *)(arg0 + 0x42);
            if (value < *(s16 *)(arg0 + 0x4E)) {
                product = *(s16 *)(arg0 + 0x50) * *(s16 *)(arg0 + 0x42);
                if (product < arg0[0x4C]) {
                    arg0[0x4C] = product;
                }
            }
        }
    }
    if (expired != 0) {
        effectNodeDestroy(arg0);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/game_183640/streakDraw.s")
typedef struct { f32 first, second; } Game183640Pair;

typedef struct {
    Vec3f position;
    s16 field_0C, field_0E, field_10, field_12, field_14, field_16;
    f32 field_18, field_1C, field_20, field_24;
    u8 field_28, field_29, field_2A, field_2B, field_2C;
    u8 field_2D, field_2E, field_2F, field_30;
    u8 pad31;
    s16 field_32, field_34;
    u16 field_36;
    f32 field_38, field_3C;
    u8 field_40, field_41;
    s16 field_42, field_44;
    u8 field_46, field_47;
    u16 field_48;
    u8 pad4A[2];
    s32 field_4C, field_50;
    s16 field_54;
    u8 pad56[2];
    s32 field_58, field_5C;
    u8 field_60, field_61, field_62, field_63, field_64;
    u8 field_65, field_66, field_67, field_68;
    u8 pad69[3];
    Game183640Pair pair_6C;
    s16 field_74, field_76, field_78;
    u8 pad7A[2];
    f32 field_7C;
    s32 field_80;
    u8 field_84, field_85;
    s8 field_86, field_87;
    u8 field_88, field_89, field_8A, field_8B, field_8C;
} Game183640CombinedRecord;

typedef struct {
    s16 field_00, field_02;
    Vec3f position;
    s16 field_10, field_12, field_14, field_16;
    f32 field_18, field_1C, field_20, field_24;
    u8 field_28, field_29, field_2A, field_2B, field_2C;
    u8 field_2D, field_2E, field_2F, field_30;
    u8 pad31;
    s16 field_32, field_34;
    u16 field_36;
    f32 field_38, field_3C;
    u8 field_40, field_41;
    s16 field_42, field_44;
    u8 field_46;
} Game183640BurstDescriptor;

typedef struct {
    s32 field_00, field_04;
    u16 field_08;
    s16 field_0A;
    s32 field_0C, field_10;
    u8 field_14, field_15, field_16, field_17, field_18;
    u8 field_19, field_1A, field_1B, field_1C, field_1D;
    s16 field_1E, field_20, field_22;
    f32 field_24;
    Game183640Pair pair_28;
    Vec3f position;
    u8 unused_3C[0xC];
    f32 field_48, field_4C, field_50, field_54;
    s32 field_58;
    u8 unused_5C[4];
    u8 field_60, field_61;
    s8 field_62, field_63;
    u8 unused_64[0xC];
} Game183640SpriteDescriptor;

void func_151539B4(void *, u8);
void *func_15130374(s32, u8, s32, u8, s32);

void func_151568F8(Game183640CombinedRecord *arg0, u8 arg1) {
    Game183640BurstDescriptor burst;
    Game183640SpriteDescriptor sprite;

    burst.field_00 = arg0->field_0C;
    burst.field_02 = arg0->field_0E;
    burst.position = arg0->position;
    burst.field_10 = arg0->field_10;
    burst.field_14 = arg0->field_14;
    burst.field_12 = arg0->field_12;
    burst.field_16 = arg0->field_16;
    burst.field_18 = arg0->field_18;
    burst.field_1C = arg0->field_1C;
    burst.field_20 = arg0->field_20;
    burst.field_24 = arg0->field_24;
    burst.field_28 = arg0->field_28;
    burst.field_29 = arg0->field_29;
    burst.field_2A = arg0->field_2A;
    burst.field_2B = arg0->field_2B;
    burst.field_2C = arg0->field_2C;
    burst.field_2D = arg0->field_2D;
    burst.field_2E = arg0->field_2E;
    burst.field_2F = arg0->field_2F;
    burst.field_30 = arg0->field_30;
    burst.field_32 = arg0->field_32;
    burst.field_34 = arg0->field_34;
    burst.field_36 = arg0->field_36;
    burst.field_38 = arg0->field_38;
    burst.field_3C = arg0->field_3C;
    burst.field_40 = arg0->field_40;
    burst.field_41 = arg0->field_41;
    burst.field_42 = arg0->field_42;
    burst.field_44 = arg0->field_44;
    burst.field_46 = arg0->field_46;
    func_151539B4(&burst, arg1);
    sprite.field_1D = arg0->field_47;
    sprite.field_08 = arg0->field_48;
    sprite.field_04 = arg0->field_50;
    sprite.field_00 = arg0->field_4C;
    sprite.field_0C = arg0->field_58;
    sprite.field_10 = arg0->field_5C;
    sprite.field_14 = arg0->field_60;
    sprite.field_15 = arg0->field_61;
    sprite.field_16 = arg0->field_62;
    sprite.field_17 = arg0->field_63;
    sprite.field_18 = arg0->field_64;
    sprite.field_19 = arg0->field_65;
    sprite.field_1A = arg0->field_66;
    sprite.position = arg0->position;
    sprite.field_58 = arg0->field_80;
    sprite.field_1B = arg0->field_67;
    sprite.field_1C = arg0->field_68;
    sprite.field_62 = arg0->field_86;
    sprite.field_63 = arg0->field_87;
    sprite.field_1E = arg0->field_74;
    sprite.field_20 = arg0->field_76;
    sprite.field_60 = arg0->field_84;
    sprite.field_61 = arg0->field_85;
    sprite.field_22 = arg0->field_78;
    sprite.field_24 = arg0->field_7C;
    sprite.field_0A = arg0->field_54;
    sprite.pair_28 = arg0->pair_6C;
    sprite.field_48 = 0.0f;
    sprite.field_4C = 0.0f;
    sprite.field_50 = 0.0f;
    sprite.field_54 = 0.0f;
    func_15130374((s32)&sprite, arg0->field_88, 0, arg1, 0);
}
s32 lightEffectCreate(u8 *, s32 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_15156D24(void *, u8);

typedef struct Game183640Point {
    f32 x, y, z;
    s32 value;
} Game183640Point;
extern Game183640Point D_800DCA30[3][10];

typedef struct Game183640Light {
    u8 kind;
    s8 mode;
    s16 lifetime;
    u8 state;
} Game183640Light;

void func_15156B54(u8 *arg0) {
    u32 index;
    u32 row;
    s16 *timers;
    Game183640Light light;
    s32 position[3];
    *(s16 *)(arg0 + 0x2C) -= frameTicks;
    if (*(s16 *)(arg0 + 0x2C) < 0) {
        row = func_150ADA20() % 3U;
        index = func_150ADA20() % 10U;
        if (D_800DCA30[row][index].x != 0.0f && D_800DCA30[row][index].y != 0.0f && D_800DCA30[row][index].z != 0.0f) {
            func_15156D24(&D_800DCA30[row][index], arg0[0xC]);
            light.kind = 3;
            light.mode = -1;
            light.lifetime = func_150ADA20() % 11U + 5;
            light.state = 0;
            position[0] = D_800DCA30[row][index].x;
            position[1] = D_800DCA30[row][index].y;
            position[2] = D_800DCA30[row][index].z;
            lightEffectCreate((u8 *)&light, position, func_150ADA20() % 156U + 0x64,
                         0xFF, 0xFF, 0xFF, 0xFF, 0, 0, arg0[0xC], arg0[1]);
        }
        timers = (s16 *)(arg0 + 0x28);
        timers[2] = timers[0] + func_150ADA20() % (timers[1] + 1);
    }
}
void *func_10022EC0(void *, const void *, u32);
f32 func_150ADA68(void);
void func_151568F8(Game183640CombinedRecord *, u8);

void func_15156D24(void *arg0, u8 arg1) {
    Game183640CombinedRecord record;

    func_10022EC0(&record.position, arg0, 0xC);
    record.field_0C = 10;
    record.field_0E = 30;
    record.field_12 = -63;
    record.field_14 = 255;
    record.field_16 = 128;
    record.field_8A = record.field_28 = record.field_64 = 255;
    record.field_8B = record.field_29 = record.field_65 = 255;
    record.field_8C = record.field_2A = record.field_66 = 255;
    record.field_2B = 255;
    record.field_2C = 255;
    record.field_2D = 255;
    record.field_2E = 255;
    record.field_2F = 255;
    record.field_30 = 9;
    record.field_10 = 0;
    record.field_32 = 5;
    record.field_34 = 10;
    record.field_36 = 0x1601;
    record.field_40 = 100;
    record.field_41 = 155;
    record.field_42 = 4;
    record.field_44 = 63;
    record.field_46 = 0;
    record.field_47 = 43;
    record.field_48 = 0x1A01;
    record.field_4C = 0x200005;
    record.field_50 = 0;
    record.field_20 = 1.6899999f;
    record.field_24 = 1.6899999f;
    record.field_18 = 6.97f;
    record.field_1C = 3.37f;
    record.field_38 = 2.01f;
    record.field_3C = 3.02f;
    record.field_54 = (func_150ADA20() % 3U) + 7;
    record.field_58 = 0;
    record.field_5C = 0;
    record.field_60 = 255;
    record.field_61 = 255;
    record.field_62 = 255;
    record.field_63 = 255;
    func_150ADA20();
    record.field_67 = 255;
    record.field_68 = 255;
    record.pair_6C.first = record.pair_6C.second = (func_150ADA68() * 150.0f) + 196.0f;
    record.field_74 = 4;
    record.field_76 = 63;
    record.field_78 = 22;
    record.field_80 = 0xE01;
    record.field_7C = 1.25f;
    if (func_150ADA20() & 1) {
        record.field_80 |= 0x40;
    }
    if (func_150ADA20() & 1) {
        record.field_80 |= 0x80;
    }
    record.field_84 = 4;
    record.field_85 = 4;
    record.field_86 = -1;
    record.field_87 = -1;
    record.field_88 = 1;
    record.field_89 = 1;
    func_151568F8(&record, arg1);
}
void func_15156F94(u8 *arg0) {
    func_151D5E30(arg0 + 0x88, arg0);
}

void func_15156FB8(void *arg0) {
    func_15156F94(arg0);
    func_15169804(arg0);
}

void func_15156FE4(void *arg0) {
    func_15156F94(arg0);
    func_15169824(arg0);
}
