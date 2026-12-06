#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_40490.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_early_callback_state_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_150130B4
 * - func_15014094
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

extern s32 feedbackFrameBuffer;
extern s8 D_800BE574;
extern s8 D_800BE575;

typedef s32 (*Game40490SimpleCallback)(u8 *);

extern Game40490SimpleCallback D_80082EA0[];
extern Game40490SimpleCallback D_80082ECC[];
extern Game40490SimpleCallback D_80082F40[];

void func_15012FE0(void) {
    feedbackFrameBuffer = 0;
    D_800BE574 = 0;
    D_800BE575 = 0;
}
typedef void (*Game40490DispatchCallback)(u8 *, void *);
extern Game40490DispatchCallback D_80082E30[];
extern u32 scenePointCount;
extern u8 *scenePointTable;
extern f32 weightedRegionTotal;
extern void *weightedRegionList;

void func_15013000(void) {
    weightedRegionList = 0;
    weightedRegionTotal = 0.0f;
    {
        u32 i;
        s32 offset;

        for (i = 0, offset = 0; i < scenePointCount; i++, offset += 0x34) {
            u8 *base = scenePointTable;
            s32 index = *(u8 *)((s32)base + offset + 0x15);
            Game40490DispatchCallback callback = D_80082E30[(index >> 2) & 0xFF];

            if (callback != 0) {
                callback(offset + base, callback);
            }
        }
    }
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_40490/func_150130B4.s")
s32 func_1501370C(u8 *scenePoint) {
    Game40490SimpleCallback callback;
    s32 index;

    index = scenePoint[0x17];
    callback = D_80082EA0[index];
    if (callback != 0) {
        callback(scenePoint);
    }
    return 1;
}
s32 func_1501374C(u8 *scenePoint) {
    scenePoint[0x16] |= 4;
    func_1515D088(scenePoint);
    return 1;
}
void *func_10022EC0(void *, const void *, u32);
void matrixTransformPoint(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void func_150A8050(f32 *, f32, f32, f32);
extern u8 D_1000EF40[];
extern f32 D_80096640;
extern f32 D_80096644;

typedef struct Game40490BeamPacket {
    f32 position[3];
    f32 direction[3];
    f32 height;
    f32 width;
    f32 rotation[2];
    f32 zero;
    f32 field2C;
    f32 field30;
} Game40490BeamPacket;

s32 func_15013778(u8 *scenePoint) {
    u8 *result;
    Game40490BeamPacket packet;
    f32 matrix[4][4];

    if (*(s16 *)(scenePoint + 8) != 0) {
        f32 inverse;
        s16 height;

        packet.height = 2.0f * (f32)*(s16 *)(scenePoint + 8);
        inverse = 1.0f / packet.height;
        packet.width = (f32)*(s16 *)(scenePoint + 6);
        packet.rotation[0] = *(f32 *)(scenePoint + 0xC);
        packet.rotation[1] = *(f32 *)(scenePoint + 0x10);
        packet.zero = 0.0f;
        packet.field2C = D_80096640;
        packet.field30 = D_80096644;
        packet.position[0] = (f32)*(s16 *)scenePoint;
        packet.position[1] = (f32)*(s16 *)(scenePoint + 2);
        packet.position[2] = (f32)*(s16 *)(scenePoint + 4);
        func_150A8050((f32 *)matrix, *(f32 *)(scenePoint + 0xC), *(f32 *)(scenePoint + 0x10), 0.0f);
        matrixTransformPoint(matrix, 0.0f, packet.height, 0.0f,
                      &packet.direction[0], &packet.direction[1], &packet.direction[2]);
        packet.direction[0] *= inverse;
        packet.direction[1] *= inverse;
        packet.direction[2] *= inverse;
        result = effectTimedCreate(0x12C, -1, 0x19, -1, 0, 0x17, 0x34, 0xFF, 0);
        if (result != 0) {
            func_10022EC0(result + 0x28, &packet, 0x34);
        }
        height = *(s16 *)(scenePoint + 8);
        func_1000FA64(0x67C, *(s16 *)scenePoint,
                      (s16)(*(s16 *)(scenePoint + 2) + height), *(s16 *)(scenePoint + 4),
                      0x2EE0, height * 2, height / 2, D_1000EF40, 0, 0, 8, 0);
    }
    return 1;
}
s32 func_1501396C(u8 *scenePoint) {
    Game40490SimpleCallback callback;
    s32 index;

    index = scenePoint[0x17];
    callback = D_80082ECC[index];
    if (callback != 0) {
        callback(scenePoint);
    }
    return 1;
}
typedef struct Game40490EmitterTemplate {
    f32 scale;
    f32 values4[4];
    s16 angles[2];
    f32 values18[2];
    f32 values20[4];
    u8 color[3];
    u8 hasSound;
    u8 hasRegion;
    u8 pad35[3];
} Game40490EmitterTemplate;

typedef struct Game40490EmitterPacket {
    u8 *object;
    f32 radiusSq;
    f32 scale;
    f32 zeroC;
    f32 range;
    f32 values14[4];
    s16 angles[2];
    f32 values28[2];
    f32 values30[4];
    u8 color[3];
    u8 pad43;
    s16 sound;
    u8 pad46[2];
    f32 constant48;
    u8 pad4C[0x14];
    s32 zero60;
    s8 zero64;
    s8 zero65;
    u8 pad66[2];
    s32 zero68;
    s32 region;
} Game40490EmitterPacket;

extern Game40490EmitterTemplate D_80095FA0[];
extern f32 D_80096648;
extern f32 D_8009664C;
void collisionSelectSet(s32);
s32 collisionLeafAt();

s32 func_150139AC(u8 *scenePoint) {
    Game40490EmitterPacket packet;
    Game40490EmitterTemplate *template;
    s32 index;

    index = *(s32 *)(scenePoint + 0x18);
    scenePoint[0x16] |= 4;
    packet.object = scenePoint;
    packet.zeroC = 0.0f;
    switch (scenePoint[0x15] & 3) {
    default:
        packet.radiusSq = 1.0f;
        packet.range = 1000.0f;
        break;
    case 2:
        packet.radiusSq = (f32)(*(s16 *)(scenePoint + 0xA) * *(s16 *)(scenePoint + 6)) * 4.0f;
        packet.range = (f32)(*(s16 *)(scenePoint + 8) + *(s16 *)(scenePoint + 2));
        break;
    case 0:
    case 1:
        packet.radiusSq = (f32)(*(s16 *)(scenePoint + 6) * *(s16 *)(scenePoint + 6)) * D_80096648;
        packet.range = (f32)(*(s16 *)(scenePoint + 8) + *(s16 *)(scenePoint + 2));
        break;
    }
    template = &D_80095FA0[index];
    packet.values14[0] = template->values4[0];
    packet.values14[1] = template->values4[1];
    packet.values14[2] = template->values4[2];
    packet.values14[3] = template->values4[3];
    packet.values28[0] = template->values18[0];
    packet.values28[1] = template->values18[1];
    packet.zero60 = 0;
    packet.zero64 = 0;
    packet.zero65 = 0;
    packet.zero68 = 0;
    packet.angles[0] = template->angles[0];
    packet.angles[1] = template->angles[1];
    packet.values30[0] = template->values20[0];
    packet.values30[1] = template->values20[1];
    packet.values30[2] = template->values20[2];
    packet.values30[3] = template->values20[3];
    packet.scale = template->scale;
    packet.color[0] = template->color[0];
    packet.color[1] = template->color[1];
    packet.color[2] = template->color[2];
    packet.constant48 = D_8009664C;
    if (template->hasRegion != 0) {
        collisionSelectSet(0);
        packet.region = collisionLeafAt(*(s16 *)scenePoint, *(s16 *)(scenePoint + 4));
    } else {
        packet.region = 0;
    }
    if (template->hasSound != 0) {
        packet.sound = func_1000FA64(0x4D, *(s16 *)scenePoint, *(s16 *)(scenePoint + 2), *(s16 *)(scenePoint + 4),
                                     0x5DC0, 0x3E8, 0x12C, NULL, 0, 0, 0, 0);
    } else {
        packet.sound = 0;
    }
    template = effectTimedCreateNoDraw(0x12C, -1, 6, 0, 0xA, 0x70, 0xFF, 0); // FAKE: template (the emitter template pointer) is reused for the effect node; a separate local gives fdiff 1
    if (template != NULL) {
        func_10022EC0((u8 *)template + 0x28, &packet, 0x70);
    }
    return 1;
}
typedef struct Game40490CallbackState {
    u8 pad0[0x16];
    u8 flags;
    u8 pad17;
    s32 callback_index;
    u32 callback_value;
} Game40490CallbackState;

typedef void (*Game40490Callback)(Game40490CallbackState *, f32);

extern Game40490Callback D_80082F28[];
extern f32 D_80096650;
extern s32 currentLevel;
extern u8 cutsceneIndex;
extern u8 cutsceneState;
extern u8 *gameFlags;

s32 func_15013C38(Game40490CallbackState *state) {
    Game40490Callback callback;
    f32 callback_value;
    s32 index;

    index = state->callback_index;
    state->flags |= 4;
    if ((gameFlags[0x11] & 4) && (currentLevel == 0x13)) {
        return 1;
    }
    if ((cutsceneState == 1) &&
        ((cutsceneIndex == 0xF) || (cutsceneIndex == 0x10) || (cutsceneIndex == 0x11))) {
        return 1;
    }
    if (index >= 6) {
        return 1;
    }
    callback = D_80082F28[index];
    if (callback != 0) {
        callback_value = D_80096650 * (f32)state->callback_value;
        callback(state, callback_value);
    }
    return 1;
}
typedef struct Game40490DispatchState {
    s16 value_x;
    s16 value_y;
    s16 value_z;
    u8 pad6[0xA];
    s32 callback_arg;
    u8 pad14[2];
    u8 flags;
    u8 pad17;
    s32 callback_result;
    u8 pad1C[3];
    u8 callback_index;
} Game40490DispatchState;

extern void func_151BE850(f32 *arg0, s32 arg1, s32 arg2, u8 arg3, s32 arg4, s32 arg5, s32 arg6);

s32 func_15013D38(Game40490DispatchState *scenePoint) {
    f32 position[3];
    s32 callbackResult;

    scenePoint->flags |= 4;
    position[0] = (f32)scenePoint->value_x;
    position[1] = (f32)scenePoint->value_y;
    position[2] = (f32)scenePoint->value_z;
    callbackResult = scenePoint->callback_result;
    func_151BE850(&position[0], scenePoint->callback_arg, (callbackResult != 0 ? callbackResult : 1) & 0xFF, scenePoint->callback_index, 1, 0xFF, 1);
    return 1;
}
void func_15149550(f32 *, s32, s32, s32, s32, s32);
extern f32 D_80096654;
extern f32 D_80096658;
extern f32 D_8009665C;
extern f32 D_80096660;
extern f32 D_80096664;
extern f32 D_80096668;
extern f32 D_8009666C;
extern f32 D_80096670;
extern f32 D_80096674;
extern f32 D_80096678;

s32 func_15013DE8(u8 *scenePoint) {
    struct {
        f32 position[3];
        f32 offsets[5];
        s16 first;
        s16 second;
        s16 angle;
        u8 bytes56[4];
        s16 short5A;
        u8 bytes5C[4];
        s32 field60;
        u8 field64;
        u8 pad65[3];
        f32 zero;
        f32 value6C;
        f32 value70;
        f32 value74;
    } packet;
    f32 scaledX;
    f32 scaledY;
    s32 mode;

    scenePoint[0x16] |= 4;
    scaledX = (f32)*(s16 *)(scenePoint + 6) * D_80096654;
    scaledY = (f32)*(s16 *)(scenePoint + 8) * D_80096658;
    packet.first = 0x6231; packet.second = 0x1A4D;
    packet.bytes56[0] = 0;
    packet.bytes56[1] = 0;
    packet.bytes56[2] = 0;
    packet.bytes56[3] = 0xFF;
    packet.short5A = 0;
    packet.bytes5C[1] = 0xFF;
    packet.field60 = 0;
    packet.bytes5C[2] = 0;
    packet.bytes5C[3] = 0;
    packet.field64 = 0;
    packet.value6C = D_8009665C;
    packet.position[0] = (f32)*(s16 *)scenePoint;
    packet.position[1] = (f32)*(s16 *)(scenePoint + 2);
    packet.position[2] = (f32)*(s16 *)(scenePoint + 4);
    packet.angle = 300;
    packet.zero = 0.0f;
    packet.value70 = D_80096660;
    packet.value74 = D_80096664;
    packet.bytes5C[0] = (randomU32() % 56U) + 200;
    packet.offsets[0] = D_80096668 * scaledX; packet.offsets[2] = D_8009666C * scaledX;
    packet.offsets[1] = D_80096670 * scaledY; packet.offsets[3] = D_80096674 * scaledY; packet.offsets[4] = D_80096678 * scaledY;
    mode = *(s32 *)(scenePoint + 0x18) ? 2 : 1;
    func_15149550(packet.position, 10, 1, mode & 0xFF, 0xFF, 1);
    return 1;
}
s32 func_151CD2C0(s32 arg0, u8 arg1, s32 arg2);

s32 func_15013F9C(s32 scenePoint) {
    func_151CD2C0(scenePoint, 0xFF, 1);
    return 1;
}
s32 func_15013FC4(u8 *scenePoint) {
    Game40490SimpleCallback callback;
    s32 index;

    index = scenePoint[0x1B];
    callback = D_80082F40[index];
    if (callback != 0) {
        callback(scenePoint);
    }
    return 1;
}
extern void *flameOwnerScenePoints[];

s32 func_15014004(void *scenePoint) {
    s32 index;

    index = *(s32 *)((u8 *)scenePoint + 0x1C);
    if (index < 0) {
        return 1;
    }
    if (index >= 6) {
        return 1;
    }
    flameOwnerScenePoints[index] = scenePoint;
    return 1;
}
extern void *D_800D9A20;
extern void *D_800D9A24;

s32 func_15014040(void *scenePoint) {
    s32 slot;

    slot = *(s32 *)((u8 *)scenePoint + 0x18);
    *(u8 *)((u8 *)scenePoint + 0x16) = (u8) (*(u8 *)((u8 *)scenePoint + 0x16) | 4);
    if (slot == 0) {
        D_800D9A20 = scenePoint;
    } else if (slot == 1) {
        D_800D9A24 = scenePoint;
    }
    return 1;
}
extern s8 D_800D987C;

s32 func_1501407C(s32 unused) {
    D_800D987C = 0;
    return 1;
}
f32 scenePointVolumeFootprintArea();
extern void collisionSelectSet(s32 arg0);
void *func_10022EC0(void *, const void *, u32);

s32 func_15014094(void *scenePoint) {
    struct {
        void *owner;
        f32 squaredRadius;
        f32 unk8;
        s32 region;
        u8 pad10[0x1C];
        s8 flag;
        u8 pad2D[7];
    } packet;
    u8 *effect;

    *(u8 *)((u8 *)scenePoint + 0x16) |= 4;
    packet.owner = scenePoint;
    packet.squaredRadius = scenePointVolumeFootprintArea(scenePoint);
    packet.unk8 = 0.0f;
    collisionSelectSet(0);
    packet.region = collisionLeafAt(*(s16 *)(u8 *)scenePoint, *(s16 *)((u8 *)scenePoint + 4), scenePoint);
    packet.flag = 0;
    effect = effectTimedCreate(0x12C, -1, 0x21, -1, 0, 0, 0x34, 0xFF, 1);
    if (effect != 0) {
        func_10022EC0((void *)(effect + 0x28), &packet, 0x34);
    }
    /* No return value: an s32 handler that falls off the end keeps the effect pointer in v1 (Q1702). */
}
s32 func_151A9390(s32, u8, void *, s32, f32, f32, s32, s32, s32);
extern f32 D_8009667C;

s32 func_15014144(void *scenePoint) {
    s32 flags;
    s32 bit0;
    s32 bit1;
    s32 bit2;
    s32 bit3;
    s32 bit4;

    flags = *(s32 *)((u8 *)scenePoint + 0x18);
    bit3 = (flags & 8) ? 8 : 0;
    bit2 = (flags & 4) ? 4 : 0;
    bit1 = (flags & 2) ? 0 : 2;
    bit0 = (flags & 1) ? 1 : 0;
    bit4 = (flags & 0x10) ? 0x10 : 0;
    func_151A9390((bit4 | bit0 | bit1 | bit2 | bit3) & 0xFF,
                  *(u8 *)((u8 *)scenePoint + 0x1F), scenePoint, 0,
                  D_8009667C, 100.0f, -1, 0xFF, 1);
    return 1;
}
typedef struct Game4049014210Packet {
    f32 value;
    void *owner;
    u8 active;
    u8 pad9[3];
} Game4049014210Packet;

s32 func_15014220(void *scenePoint) {
    Game4049014210Packet packet;
    u8 *effect;

    *(u8 *)((u8 *)scenePoint + 0x16) = (u8)(*(u8 *)((u8 *)scenePoint + 0x16) | 4);
    packet.active = 1;
    packet.owner = scenePoint;
    packet.value = 0.0f;
    effect = effectTimedCreate(0x12C, -1, 0x26, -1, 0, 0x24, 0xC, 0xFF, 0);
    if (effect != 0) {
        func_10022EC0((void *)(effect + 0x28), &packet, 0xC);
    }
    return 1;
}
extern void *scenePointSlots[];

s32 func_150142AC(void *scenePoint) {
    s32 slot;

    slot = *(u8 *)((u8 *)scenePoint + 0x1B);
    *(u8 *)((u8 *)scenePoint + 0x16) |= 4;
    if ((slot < 0) || (slot >= 3)) {
        return 1;
    }
    scenePointSlots[slot] = scenePoint;
    return 1;
}
typedef struct Game40490ScaledPacket {
    void *owner;
    f32 scaledX;
    f32 scaledY;
    f32 x;
    f32 y;
    f32 zero;
} Game40490ScaledPacket;

extern s32 maxPlayerIndex;
extern f32 D_80096680;
extern f32 D_80096684;

s32 func_150142EC(Game40490CallbackState *scenePoint) {
    Game40490ScaledPacket packet;
    f32 factor;
    f32 low0;
    f32 high0;
    f32 low1;
    f32 high1;
    u32 first;

    scenePoint->flags |= 4;
    if (maxPlayerIndex >= 2) {
        return 1;
    }
    if ((gameFlags[0x11] & 4) && (currentLevel == 0x13)) {
        return 1;
    }
    low0 = (f32)(scenePoint->callback_value & 0xFFFF) * D_80096680;
    high0 = (f32)((scenePoint->callback_value >> 16) & 0xFFFF) * D_80096680;
    first = *(u32 *)((u8 *)scenePoint + 0x20);
    low1 = (f32)(first & 0xFFFF) * D_80096680;
    high1 = (f32)((first >> 16) & 0xFFFF) * D_80096680;
    factor = scenePointVolumeSize(scenePoint);
    packet.owner = scenePoint;
    packet.scaledX = low0 * factor * D_80096684;
    packet.scaledY = high0 * factor * D_80096684;
    packet.x = low1;
    packet.y = high1;
    packet.zero = 0.0f;
    first = (u32)effectTimedCreate(0x12C, -1, 0x29, -1, 0, 0, 0x18, 0xFF, 0); // FAKE: first (the packed word read above) is reused for the effect node address; a separate local gives fdiff 1
    if (first != 0) {
        func_10022EC0((void *)(first + 0x28), &packet, 0x18);
    }
    return 1;
}
typedef struct Game40490144B8Packet {
    void *owner;
    s32 choice;
    s32 low;
    s32 range;
    s16 countX, countY;
    f32 sizeX, sizeY;
    f32 angleX, angleY;
    f32 arc, factor;
    f32 steps, inverse, height;
} Game40490144B8Packet;

f32 func_150484A0(f32, f32);
void directionToYawPitch(void *, f32 *, f32 *);

s32 func_150144B8(u8 *scenePoint) {
    Game40490144B8Packet packet;
    u32 value;
    struct { f32 direction[3]; f32 matrix[16]; } scratch;

    scenePoint[0x16] |= 4;
    if (maxPlayerIndex >= 2) {
        return 1;
    }
    func_150A8050(scratch.matrix, *(f32 *)(scenePoint + 0xC), *(f32 *)(scenePoint + 0x10), 0.0f);
    matrixTransformPoint(scratch.matrix, 0.0f, 100.0f, 0.0f, &scratch.direction[0], &scratch.direction[1], &scratch.direction[2]);
    directionToYawPitch(scratch.direction, &packet.angleX, &packet.angleY);
    packet.angleX *= 0.017453292f;
    packet.angleY *= 0.017453292f;
    packet.low = *(u32 *)(scenePoint + 0x18) & 0xFFU;
    packet.range = (*(u32 *)(scenePoint + 0x18) >> 8) & 0xFFU;
    value = randomU32();
    packet.owner = scenePoint;
    packet.choice = value % (u32)(packet.range + 1) + packet.low;
    packet.countX = (*(u32 *)(scenePoint + 0x18) >> 16) & 0xFFU;
    packet.countY = (*(u32 *)(scenePoint + 0x18) >> 24) & 0xFFU;
    packet.sizeX = (f32)(*(u32 *)(scenePoint + 0x1C) & 0xFFU) * 0.015625f;
    packet.sizeY = (f32)((*(u32 *)(scenePoint + 0x1C) >> 8) & 0xFFU) * 0.015625f;
    packet.steps = (f32)((*(u32 *)(scenePoint + 0x1C) >> 24) & 0xFFU);
    packet.inverse = 1.0f / packet.steps;
    packet.height = (f32)*(s16 *)(scenePoint + 8) * packet.inverse;
    packet.arc = func_150484A0((f32)*(s16 *)(scenePoint + 6), (f32)*(s16 *)(scenePoint + 8));
    packet.factor = (f32)((*(u32 *)(scenePoint + 0x1C) >> 16) & 0xFFU) * 0.00390625f * 0.7853982f;
    value = (u32)effectTimedCreate(0x12C, -1, 0x2A, -1, 0, 0, 0x38, 0xFF, 0); // FAKE: value (the random draw) is reused for the effect node address; a separate local gives fdiff 1
    if (value != 0) {
        func_10022EC0((void *)((u32)value + 0x28U), &packet, 0x38);
    }
    return 1;
}
f32 func_15047C00(f32);
f32 func_15047D60(f32);

typedef struct Game40490PlanePoint {
    f32 x;
    f32 z;
} Game40490PlanePoint;

typedef struct Game40490PlanePacket {
    Game40490PlanePoint start;
    Game40490PlanePoint end;
    f32 edge[4];
    f32 top;
    f32 bottom;
    f32 scaleX;
    f32 scaleZ;
    f32 unk30;
    f32 unk34;
    f32 unk38;
    s8 bytes[4];
} Game40490PlanePacket;

s32 func_1501474C(void *arg) {
    Game40490PlanePacket packet;
    void *result;
    Game40490PlanePoint corners[4];
    f32 s;
    f32 c;
    f32 z;
    u8 *arg0;
    f32 x;

    arg0 = arg;
    arg0[0x16] |= 4;
    x = *(s16 *)arg0;
    z = *(s16 *)(arg0 + 4);
    s = func_15047D60(*(f32 *)(arg0 + 0x10) * 0.017453292f);
    c = func_15047C00(*(f32 *)(arg0 + 0x10) * 0.017453292f);
    corners[0].x = *(s16 *)(arg0 + 0xA) * s + (*(s16 *)(arg0 + 6) * c + x);
    corners[0].z = *(s16 *)(arg0 + 0xA) * c + z - *(s16 *)(arg0 + 6) * s;
    corners[1].x = -*(s16 *)(arg0 + 0xA) * s + (*(s16 *)(arg0 + 6) * c + x);
    corners[1].z = -*(s16 *)(arg0 + 0xA) * c + z - *(s16 *)(arg0 + 6) * s;
    corners[2].x = -*(s16 *)(arg0 + 0xA) * s + (-*(s16 *)(arg0 + 6) * c + x);
    corners[2].z = -*(s16 *)(arg0 + 0xA) * c + z - -*(s16 *)(arg0 + 6) * s;
    corners[3].x = *(s16 *)(arg0 + 0xA) * s + (-*(s16 *)(arg0 + 6) * c + x);
    corners[3].z = *(s16 *)(arg0 + 0xA) * c + z - -*(s16 *)(arg0 + 6) * s;
    packet.start = corners[1];
    packet.end = corners[2];
    packet.edge[0] = corners[0].x - corners[1].x;
    packet.edge[1] = corners[0].z - corners[1].z;
    packet.edge[2] = corners[3].x - corners[2].x;
    packet.edge[3] = corners[3].z - corners[2].z;
    packet.top = *(s16 *)(arg0 + 8) + *(s16 *)(arg0 + 2);
    packet.bottom = *(s16 *)(arg0 + 2);
    packet.scaleX = (f32)(*(u32 *)(arg0 + 0x1C) & 0xFF) * 0.00390625f * 0.5f;
    packet.scaleZ = (f32)((*(u32 *)(arg0 + 0x1C) >> 8) & 0xFF) * 0.00390625f * 0.5f;
    packet.unk30 = 0.0f;
    packet.unk34 = (f32)((*(u32 *)(arg0 + 0x1C) >> 16) & 0xFF) * 0.00390625f * 250.0f;
    packet.unk38 = (f32)((*(u32 *)(arg0 + 0x1C) >> 24) & 0xFF) * 0.00390625f * 250.0f;
    packet.bytes[0] = *(u32 *)(arg0 + 0x18) & 0xFF;
    packet.bytes[1] = (*(u32 *)(arg0 + 0x18) >> 8) & 0xFF;
    packet.bytes[2] = (*(u32 *)(arg0 + 0x18) >> 16) & 0xFF;
    packet.bytes[3] = (*(u32 *)(arg0 + 0x18) >> 24) & 0xFF;
    result = effectTimedCreate(0x12C, -1, 0x2C, -1, 0, 0, 0x40, 0xFF, 0);
    if (result != NULL) {
        func_10022EC0((u8 *)result + 0x28, &packet, 0x40);
    }
    return 1;
}
u32 func_10024770(void);
s32 lightEffectCreate(GameLightDescriptor *, s32 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern u8 D_800A0938[][3];


typedef struct Game4049014B60Packet {
    f32 position[3];
    f32 angle[3];
    f32 scale[3];
    void *lights[6];
    f32 rate;
    void *owner;
    s8 active;
} Game4049014B60Packet;

s32 func_15014B60(u8 *scenePoint) {
    Game4049014B60Packet packet;
    void *result;
    s32 i;
    s32 lightPosition[3];

    scenePoint[0x16] |= 4;
    packet.active = 1;
    packet.owner = scenePoint;
    packet.position[0] = *(s16 *)scenePoint;
    packet.position[1] = *(s16 *)(scenePoint + 2);
    packet.position[2] = *(s16 *)(scenePoint + 4);
    packet.angle[0] = (f32)((func_10024770() * randomU32()) & 0xFFFF) * 0.000015259022f * 360.0f;
    packet.angle[1] = (f32)((func_10024770() * randomU32()) & 0xFFFF) * 0.000015259022f * 360.0f;
    packet.angle[2] = (f32)((func_10024770() * randomU32()) & 0xFFFF) * 0.000015259022f * 360.0f;
    packet.scale[0] = (f32)(*(u32 *)(scenePoint + 0x18) & 0xFFFF) * 0.15258789f * 0.001f;
    packet.scale[1] = (f32)((*(u32 *)(scenePoint + 0x18) >> 16) & 0xFFFF) * 0.15258789f * 0.001f;
    packet.scale[2] = (f32)(*(u32 *)(scenePoint + 0x1C) & 0xFFFF) * 0.15258789f * 0.001f;
    packet.rate = (f32)((*(u32 *)(scenePoint + 0x1C) >> 16) & 0xFFFF) * 0.45776367f * 0.000001f;
    lightPosition[0] = *(s16 *)scenePoint;
    lightPosition[1] = *(s16 *)(scenePoint + 2);
    lightPosition[2] = *(s16 *)(scenePoint + 4);
    for (i = 0; i < 6; i++) {
        GameLightDescriptor light;

        light.flags = 2;
        light.updateIndex = -1;
        light.lifetime = 0x12C;
        light.typeIndex = 0;
        packet.lights[i] = (void *)lightEffectCreate(&light, lightPosition, 5,
                                                 (currentLevel == 0x40) ? 0xFF : D_800A0938[i][0],
                                                 (currentLevel == 0x40) ? 0 : D_800A0938[i][1],
                                                 (currentLevel == 0x40) ? 0 : D_800A0938[i][2], 0xFF, 0, 0, 0xFF, 0);
    }
    result = effectTimedCreate(0x12C, -1, 0x2E, -1, 0, 0x29, 0x48, 0xFF, 0);
    if (result != NULL) {
        func_10022EC0((u8 *)result + 0x28, &packet, 0x48);
    } else {
        for (i = 0; i < 6; i++) {
            if (packet.lights[i] != NULL) {
                effectNodeDestroy(packet.lights[i]);
            }
        }
    }
    return 1;
}
typedef struct {
    void *object;
    s32 rangeStart;
    s32 rangeSize;
    s32 value;
    f32 matrix[12];
    f32 position[3];
    u8 pad4C[4];
    s8 enabled;
    s8 type;
    u8 pad52[2];
} Game40490ParticlePacket;

void func_150A8050(f32 *, f32, f32, f32);

typedef struct struct260 { u8 bytes[0x24]; } struct260;

typedef struct Game40490Struct134 {
    s16 x; s16 y; s16 z; s16 unk6; u16 unk8; u16 unkA; f32 unkC; f32 unk10; u16 unk14; u8 unk16; u8 unk17; s32 unk18; s32 unk1C; s32 unk20; s32 unk24;
} struct134;

s32 func_15014F6C(struct134 *scenePoint) {
    typedef struct {
        struct134 *emitter;
        s32 rangeStart;
        s32 rangeSize;
        s32 unkC;
        f32 mtx[4][4];
        u8 unk50;
        u8 unk51;
        u8 pad52[2];
    } Pack;
    Pack p;
    u8 *effect;
    s32 flag;

    scenePoint->unk16 |= 4;
    p.unk51 = scenePoint->unk20;
    if (scenePoint->unk1C & 1) {
        flag = 1;
    } else {
        flag = 0;
    }
    p.unk50 = flag;
    p.emitter = scenePoint;
    p.rangeStart = scenePoint->unk18 & 0xFFFF;
    p.rangeSize = ((u32) scenePoint->unk18 >> 16) & 0xFFFF;
    p.unkC = (randomU32() % (u32) (p.rangeSize + 1)) + p.rangeStart;
    func_150A8050((f32 *)p.mtx, scenePoint->unkC, scenePoint->unk10, 0.0f);
    p.mtx[3][0] = (f32) scenePoint->x;
    p.mtx[3][1] = (f32) scenePoint->y;
    p.mtx[3][2] = (f32) scenePoint->z;
    effect = effectTimedCreate(0x12C, -1, 0x31, -1, 0, 0x2A, 0x54, 0xFF, 0);
    if (effect != 0) {
        func_10022EC0(effect + 0x28, &p, 0x54);
    }
    return 1;
}
void func_1515F25C();

s32 func_150150A4(s32 arg0) {
    void *temp_v0;

    temp_v0 = func_1515F1B0(arg0);
    if (temp_v0 == 0) {
        return 1;
    }
    func_1515F25C(&weightedRegionList, temp_v0);
    *&weightedRegionTotal += *(f32 *)((u8 *)temp_v0 + 8);
    return 1;
}
void *func_10022EC0(void *, const void *, u32);

typedef struct Game40490SpawnPacket {
    void *object;
    s8 value4;
    u8 pad5[3];
    s32 value8;
    s8 valueC;
    u8 padD[3];
    s32 value10;
} Game40490SpawnPacket;

s32 func_15015104(u8 *scenePoint) {
    Game40490SpawnPacket packet;
    u8 *result;
    s32 present;
    s32 flag1;
    s32 flag2;

    scenePoint[0x14] = 1;
    packet.object = scenePoint;
    packet.value4 = *(s32 *)(scenePoint + 0x1C);
    collisionSelectSet(0);
    packet.value8 = collisionLeafAt(*(s16 *)scenePoint, *(s16 *)(scenePoint + 4), scenePoint);
    present = *(s32 *)(scenePoint + 0x20);
    if (present != 0) {
        flag1 = 1;
    } else {
        flag1 = 0;
    }
    if (present != 0) {
        flag2 = 2;
    } else {
        flag2 = 0;
    }
    packet.valueC = flag2 | flag1;
    packet.value10 = 0;
    result = effectTimedCreate(0x12C, -1, -1, -1, 0, 0x2C, 0x14, 0xFF,
                           0);
    if (result != 0) {
        func_10022EC0((void *)(result + 0x28), &packet, 0x14);
    }
    return 1;
}
extern f32 D_800966B4;

typedef struct Game40490LargeSpawnPacket {
    void *object;
    f32 zero4;
    s16 minusOne8;
    u8 padA[2];
    f32 coordinates[5];
    f32 constant20;
    u8 pad24[0x14];
    s32 zero38;
    u8 zero3C;
    u8 zero3D;
    u8 pad3E[2];
    s32 zero40;
    s32 value44;
} Game40490LargeSpawnPacket;

s32 func_150151D4(u8 *scenePoint) {
    Game40490LargeSpawnPacket packet;
    u8 *result;

    scenePoint[0x16] |= 4;
    scenePoint[0x14] = 1;
    packet.object = scenePoint;
    packet.minusOne8 = -1;
    packet.zero4 = 0.0f;
    packet.coordinates[0] = (f32)*(s16 *)scenePoint;
    packet.coordinates[1] = (f32)*(s16 *)(scenePoint + 2);
    packet.coordinates[2] = (f32)*(s16 *)(scenePoint + 4);
    packet.coordinates[3] = (f32)*(s16 *)(scenePoint + 6);
    packet.coordinates[4] = (f32)*(s16 *)(scenePoint + 8);
    packet.zero40 = 0;
    packet.zero3D = 0;
    packet.zero3C = 0;
    packet.zero38 = 0;
    packet.constant20 = D_800966B4;
    collisionSelectSet(0);
    packet.value44 = collisionLeafAt(*(s16 *)scenePoint, *(s16 *)(scenePoint + 4), scenePoint);
    result = effectTimedCreate(0x12C, -1, 0x3C, -1, 0, 0x2D, 0x48, 0xFF, 0);
    if (result != 0) {
        func_10022EC0((void *)(result + 0x28), &packet, sizeof(packet));
    }
    return 1;
}
typedef struct {
    u8 pad_0[0x1C];
    s32 field_1C;
} Game40490State;

extern void (*D_80082F70[])(void);

s32 func_15015300(Game40490State *scenePoint) {
    void (*temp_v1)(void);
    s32 temp_v0;

    temp_v0 = scenePoint->field_1C;
    if ((temp_v0 < 0) || (temp_v0 >= 2)) {
        return 1;
    }
    temp_v1 = D_80082F70[temp_v0];
    if (temp_v1 != 0) {
        temp_v1();
    }
    return 1;
}
typedef struct Game15354Packet {
    void *owner;
    s16 index;
    f32 elapsed;
    Vec3f corners[4];
    Vec3f edges[4];
    s32 region;
    s32 zero;
} Game15354Packet;

void func_15015354(void *scenePoint) {
    Game15354Packet packet;
    u8 *result;
    Vec3f origin;
    Vec3f corners[4];
    f32 matrix[16];
    u8 index;

    packet.owner = scenePoint;
    packet.index = -1;
    packet.elapsed = 0.0f;
    *((u8 *)scenePoint + 0x14) = 1;
    origin.x = *(s16 *)scenePoint;
    origin.y = *(s16 *)((u8 *)scenePoint + 2);
    origin.z = *(s16 *)((u8 *)scenePoint + 4);
    corners[0].x = *(s16 *)((u8 *)scenePoint + 6);
    corners[0].y = 0.0f;
    corners[0].z = *(s16 *)((u8 *)scenePoint + 0xA);
    corners[1].x = *(s16 *)((u8 *)scenePoint + 6);
    corners[1].y = 0.0f;
    corners[1].z = -*(s16 *)((u8 *)scenePoint + 0xA);
    corners[2].x = -*(s16 *)((u8 *)scenePoint + 6);
    corners[2].y = 0.0f;
    corners[2].z = -*(s16 *)((u8 *)scenePoint + 0xA);
    corners[3].x = -*(s16 *)((u8 *)scenePoint + 6);
    corners[3].y = 0.0f;
    corners[3].z = *(s16 *)((u8 *)scenePoint + 0xA);
    func_150A8050(matrix, *(f32 *)((u8 *)scenePoint + 0xC), *(f32 *)((u8 *)scenePoint + 0x10), 0.0f);
    index = 0;
    matrix[12] = origin.x;
    matrix[13] = origin.y;
    matrix[14] = origin.z;
    do {
        matrixTransformPoint(matrix, corners[index].x, corners[index].y, corners[index].z,
                     &packet.corners[index].x, &packet.corners[index].y, &packet.corners[index].z);
        index++;
    } while (index < 4);
    packet.edges[0].x = packet.corners[1].x - packet.corners[0].x;
    packet.edges[0].y = packet.corners[1].y - packet.corners[0].y;
    packet.edges[0].z = packet.corners[1].z - packet.corners[0].z;
    packet.edges[1].x = packet.corners[2].x - packet.corners[1].x;
    packet.edges[1].y = packet.corners[2].y - packet.corners[1].y;
    packet.edges[1].z = packet.corners[2].z - packet.corners[1].z;
    packet.edges[2].x = packet.corners[3].x - packet.corners[2].x;
    packet.edges[2].y = packet.corners[3].y - packet.corners[2].y;
    packet.edges[2].z = packet.corners[3].z - packet.corners[2].z;
    packet.edges[3].x = packet.corners[0].x - packet.corners[3].x;
    packet.edges[3].y = packet.corners[0].y - packet.corners[3].y;
    packet.edges[3].z = packet.corners[0].z - packet.corners[3].z;
    collisionSelectSet(0);
    packet.region = collisionLeafAt(*(s16 *)scenePoint, *(s16 *)((u8 *)scenePoint + 4));
    packet.zero = 0;
    result = effectTimedCreate(300, -1, 0x3D, -1, 0, 0x2E, sizeof(packet), 0xFF, 0);
    if (result != 0) {
        func_10022EC0((void *)(result + 0x28), &packet, sizeof(packet));
    }
}


s32 func_15015644(void *scenePoint, void *arg1) {
    struct { void *owner; f32 value; s32 index; s8 flag; } packet;
    u8 *temp_v0;

    *(u8 *)((u8 *)scenePoint + 0x16) |= 4;
    *(u8 *)((u8 *)scenePoint + 0x14) = 1;
    packet.owner = scenePoint;
    packet.value = scenePointVolumeFootprintArea(scenePoint, arg1);
    collisionSelectSet(0);
    packet.index = collisionLeafAt(*(s16 *)(u8 *)scenePoint, *(s16 *)((u8 *)scenePoint + 4), scenePoint);
    packet.flag = 0;
    temp_v0 = effectTimedCreate(0x12C, -1, 0x44, -1, 0, 0x2F, 0x10, 0xFF, 0);
    if (temp_v0 != 0) {
        func_10022EC0((void *)(temp_v0 + 0x28), &packet, 0x10);
    }
    return 1;
}

typedef struct Game40490BoundsRequest {
    u8 index;
    u8 pad1[3];
    Vec3f upper;
    Vec3f lower;
    f32 height;
    u8 flag;
    u8 pad21[3];
} Game40490BoundsRequest;

void ropeCreate(Game40490BoundsRequest *, s32);
f32 fabsf(f32);
#pragma intrinsic(fabsf)

s32 func_150156F4(u8 *scenePoint) {
    Vec3f points[2];
    f32 matrix[4][4];
    Game40490BoundsRequest request;

    if (currentLevel == 0xB) {
        if (*(u32 *)(scenePoint + 0x18) < 6U) {
            return 1;
        }
    } else if (currentLevel == 0x2C) {
        if (*(u32 *)(scenePoint + 0x18) < 7U) {
            return 1;
        }
    } else if (currentLevel == 0x26) {
        if (*(u32 *)(scenePoint + 0x18) < 2U) {
            return 1;
        }
    }
    func_150A8050(&matrix[0][0], *(f32 *)(scenePoint + 0xC), *(f32 *)(scenePoint + 0x10), 0.0f);
    matrix[3][0] = (f32)*(s16 *)scenePoint;
    matrix[3][1] = (f32)*(s16 *)(scenePoint + 2);
    matrix[3][2] = (f32)*(s16 *)(scenePoint + 4);
    matrixTransformPoint(matrix, 0.0f, (f32)*(s16 *)(scenePoint + 8), 0.0f,
                  &points[1].x, &points[1].y, &points[1].z);
    points[0].x = (f32)*(s16 *)scenePoint;
    points[0].y = (f32)*(s16 *)(scenePoint + 2);
    points[0].z = (f32)*(s16 *)(scenePoint + 4);
    request.index = *(u32 *)(scenePoint + 0x18);
    request.upper = points[points[0].y < points[1].y];
    request.lower = points[points[1].y < points[0].y];
    request.flag = 0;
    request.height = fabsf(points[1].y - points[0].y);
    ropeCreate(&request, 0);
    return 1;
}
