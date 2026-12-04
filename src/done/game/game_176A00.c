#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_176A00.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_segments_extended.md
 */

typedef struct Game176A00Emitter {
    Vec3f position;
    f32 maxA;
    f32 maxB;
    f32 minA;
    f32 minB;
    f32 alternateB;
    s16 maxC;
    s16 minC;
    s16 life;
    u8 color[4];
    u16 mode;
    u8 field44;
    u8 field45;
    u8 kindArg;
    u8 layerArg;
    s32 size;
    u8 effect;
    u8 pad35[3];
    f32 scale;
    f32 field4C;
    f32 field40;
    f32 field44f;
} Game176A00Emitter;

typedef struct Game176A00Packet {
    s8 kind;
    u8 pad1;
    s16 flags;
    s16 life;
    u8 pad6[2];
    s32 field8;
    s32 fieldC;
    u8 color[4];
    f32 range[2];
    Vec3f position;
    Vec3f direction;
    Vec3f scale;
    s32 mode;
    u8 field44;
    u8 field45;
    u8 pad46[2];
    s32 region;
    u8 pad4C[0xC];
} Game176A00Packet;

typedef struct Game176A00MotionInit {
    f32 maxA, minA, targetA;
    s16 timerA;
    s16 rangeA;
    f32 factorA;
    f32 maxB, minB, alternateB, targetB;
    s16 timerB;
    s16 rangeB;
    f32 factorB;
    s32 maxC, minC, targetC;
    s16 timerC;
    s16 rangeC;
    f32 factorC;
    f32 field40;
    f32 field44;
    u8 effect;
    u8 pad49[3];
    f32 field4C;
} Game176A00MotionInit;

void *func_10022EC0(void *, const void *, u32);
void collisionSelectSet(s32);
s32 collisionLeafAt(s32, s32);
void *effectQuadCreateDefaultColors(void *, u8, u8, u8, u8, u8, s32, u8, s32);
extern f32 D_800A5780;
extern f32 D_800A5784;
extern f32 D_800A5788;

void *func_15149550(Game176A00Emitter *emitter, u8 arg1, u8 arg2, u8 kindSelector, u8 arg4, s32 arg5) {
    void *result;
    Game176A00Packet packet;
    Game176A00MotionInit motion;
    s32 flip;

    packet.mode = emitter->mode | 0x40000000;
    packet.position = emitter->position;
    if (arg2) {
        packet.mode |= 0x01000000;
        collisionSelectSet(0);
        packet.region = collisionLeafAt(packet.position.x, packet.position.z);
    } else {
        packet.mode &= ~0x01000000;
        packet.region = 0;
    }
    switch (kindSelector) {
    case 1:
        packet.kind = 0x13;
        break;
    case 2:
        packet.kind = 0x71;
        break;
    case 0:
    default:
        if (randomU32() & 1) {
            packet.kind = 0x13;
        } else {
            packet.kind = 0x14;
        }
        break;
    }
    packet.flags = 0x301;
    packet.life = emitter->life;
    packet.color[0] = emitter->color[0];
    packet.color[1] = emitter->color[1];
    packet.color[2] = emitter->color[2];
    packet.color[3] = emitter->color[3];
    packet.field44 = emitter->field44;
    packet.field45 = emitter->field45;
    packet.direction.x = 0.0f;
    packet.direction.y = 0.0f;
    packet.direction.z = 0.0f;
    packet.scale.x = emitter->scale;
    packet.scale.y = 0.0f;
    packet.scale.z = 1.0f;
    motion.maxA = emitter->maxA;
    motion.minA = emitter->minA;
    motion.targetA = (motion.maxA + motion.minA) * 0.5f;
    motion.timerA = 0;
    motion.rangeA = 6;
    motion.factorA = D_800A5780;
    motion.maxB = emitter->maxB;
    motion.minB = emitter->minB;
    motion.alternateB = emitter->alternateB;
    motion.targetB = (motion.maxB + motion.minB) * 0.5f;
    motion.timerB = 0;
    motion.rangeB = 0x11;
    motion.factorB = D_800A5784;
    motion.maxC = emitter->maxC;
    motion.minC = emitter->minC;
    motion.targetC = 0;
    motion.timerC = 0;
    motion.rangeC = 0xF;
    motion.factorC = D_800A5788;
    motion.field40 = emitter->field40;
    motion.field44 = emitter->field44f;
    packet.field8 = 0;
    packet.fieldC = (motion.maxC + motion.minC) >> 1;
    packet.range[0] = 0.0f;
    packet.range[1] = 0.0f;
    motion.effect = emitter->effect;
    motion.field4C = emitter->field4C;
    if (randomU32() & 1) {
        flip = 1;
    } else {
        flip = 0;
    }
    result = effectQuadCreateDefaultColors(&packet, emitter->kindArg, 0xE, emitter->layerArg, arg1, flip | 2,
                           emitter->size + 0x50, arg4, arg5);
    if (result != NULL) {
        func_10022EC0((u8 *)result + 0x110, &motion, 0x50);
    }
    return result;
}
typedef struct Game176A00Motion {
    f32 maxA, minA, targetA;
    s16 timerA;
    s16 rangeA;
    f32 factorA;
    f32 maxB, minB, alternateB, targetB;
    s16 timerB;
    s16 rangeB;
    f32 factorB;
    s32 maxC, minC, targetC;
    s16 timerC;
    s16 rangeC;
    f32 factorC;
    u8 pad40[4];
    f32 factor44;
    u8 effect;
} Game176A00Motion;

f32 randomUnitFloat(void);
extern s32 frameTicks;

s32 func_15149838(u8 *effect) {
    Game176A00Motion *motion;
    u32 random;
    s32 minimumC;

    motion = (Game176A00Motion *)(effect + 0x110);
    motion->timerA -= frameTicks;
    if (motion->timerA < 0) {
        motion->timerA = randomU32() % (u32)motion->rangeA;
        motion->targetA = randomUnitFloat() * (motion->maxA - motion->minA) + motion->minA;
    }
    *(f32 *)(effect + 0x2C) += (motion->targetA - *(f32 *)(effect + 0x2C)) * motion->factorA;
    motion->timerB -= frameTicks;
    if (motion->timerB < 0) {
        motion->timerB = randomU32() % (u32)motion->rangeB;
        if (randomU32() & 3) {
            motion->targetB = randomUnitFloat() * (motion->maxB - motion->minB) + motion->minB;
        } else {
            motion->targetB = randomUnitFloat() * (motion->alternateB - motion->maxB) + motion->maxB;
        }
    }
    *(f32 *)(effect + 0x30) += (motion->targetB - *(f32 *)(effect + 0x30)) * motion->factorB;
    motion->timerC -= frameTicks;
    if (motion->timerC < 0) {
        motion->timerC = randomU32() % (u32)motion->rangeC;
        random = randomU32();
        minimumC = motion->minC;
        motion->targetC = random % (u32)(motion->maxC - minimumC + 1) + minimumC;
    }
    *(s32 *)(effect + 0x24) += (s32)(((f32)motion->targetC - (f32)*(s32 *)(effect + 0x24)) * motion->factorC);
    if (*(s16 *)(effect + 0x1C) < 5) {
        effectGeneratedQuadSetCallbacks(effect, effect[0x70], motion->effect, effect[0x72], effect[0x73]);
        *(s16 *)(effect + 0x1C) = 0x12C;
        *(s32 *)(effect + 0x58) &= ~1;
    }
    return 1;
}
extern f32 D_800A578C;
extern f32 D_800A5790;

s32 func_15149A94(u8 *effect) {
    Game176A00Motion *motion = (Game176A00Motion *)(effect + 0x110);
    s32 flags = effect[0x74];
    s32 ready = TRUE;

    if (!(flags & 2)) {
        *(f32 *)(effect + 0x2C) += (motion->targetA - *(f32 *)(effect + 0x2C)) * motion->factor44;
        if (motion->targetA * D_800A578C < *(f32 *)(effect + 0x2C)) {
            flags = effect[0x74] |= 2;
        } else {
            ready = FALSE;
            flags = effect[0x74];
        }
    }
    if (!(flags & 8)) {
        *(f32 *)(effect + 0x30) += (motion->targetB - *(f32 *)(effect + 0x30)) * motion->factor44;
        if (motion->targetB * D_800A5790 < *(f32 *)(effect + 0x30)) {
            effect[0x74] |= 8;
        } else {
            ready = FALSE;
        }
    }
    if (ready) {
        effectGeneratedQuadSetCallbacks(effect, effect[0x70], 0xD, effect[0x72], effect[0x73]);
    }
    if (*(s16 *)(effect + 0x1C) < 5) {
        effectGeneratedQuadSetCallbacks(effect, effect[0x70], motion->effect, effect[0x72], effect[0x73]);
        *(s16 *)(effect + 0x1C) = 100;
        *(s32 *)(effect + 0x58) &= ~1;
    }
    return 1;
}
s32 func_15149BF4(void *effect) {
    *(f32 *)((u8 *)effect + 0x2C) -= *(f32 *)((u8 *)effect + 0x2C) * *(f32 *)((u8 *)effect + 0x150);
    *(f32 *)((u8 *)effect + 0x30) -= *(f32 *)((u8 *)effect + 0x30) * *(f32 *)((u8 *)effect + 0x150);
    if ((*(f32 *)((u8 *)effect + 0x2C) < 2.0f) || (*(f32 *)((u8 *)effect + 0x30) < 2.0f)) {
        return 0;
    }
    return 1;
}
extern f32 frameDelta;

s32 func_15149C58(void *effect) {
    f32 temp_fa0;
    f32 temp_fv0;
    f32 temp_fv1;

    temp_fv0 = *(f32 *)((u8 *)effect + 0x2C);
    temp_fv1 = *(f32 *)((u8 *)effect + 0x150);
    temp_fa0 = *(f32 *)((u8 *)effect + 0x30);
    *(f32 *)((u8 *)effect + 0x2C) = (f32) (temp_fv0 - (temp_fv0 * temp_fv1));
    *(f32 *)((u8 *)effect + 0x30) = (f32) (temp_fa0 - (temp_fa0 * temp_fv1));
    *(f32 *)((u8 *)effect + 0x50) += *(f32 *)((u8 *)effect + 0x4C) * frameDelta;
    *(f32 *)((u8 *)effect + 0x38) += *(f32 *)((u8 *)effect + 0x50) * frameDelta;
    if (*(f32 *)((u8 *)effect + 0x15C) < *(f32 *)((u8 *)effect + 0x38)) {
        return 0;
    }
    if ((*(f32 *)((u8 *)effect + 0x2C) < 4.0f) || (*(f32 *)((u8 *)effect + 0x30) < 4.0f)) {
        return 0;
    }
    return 1;
}
void *func_10022EC0(void *, const void *, u32);
void doubleBufferAcquire(void *, s16, s32, void **, u8 *);
extern f32 cameraAngleSine[];
extern f32 cameraAngleCosine[];

typedef struct Game176A00QuadVertex {
    s16 x, y, z, flag;
    u8 other[8];
} Game176A00QuadVertex;

typedef struct Game176A00QuadOwner {
    u8 pad0[0x2C];
    f32 scale;
    f32 height;
    f32 x, y, z;
    u8 pad40[0x80];
    u8 templateData[0x40];
    u8 *buffers[1];
} Game176A00QuadOwner;

void *func_15149D18(Game176A00QuadOwner *owner, s16 cameraIndex) {
    Game176A00QuadVertex *vertices;
    void *result;
    f32 offsetZ;
    f32 offsetX;
    u8 fresh;

    doubleBufferAcquire(owner->buffers, cameraIndex, 0x40, (void **)&vertices, &fresh);
    result = vertices;
    if (vertices != 0) {
        if (fresh != 0) {
            func_10022EC0(owner->buffers[cameraIndex], owner->templateData, 0x40);
            func_10022EC0(owner->buffers[cameraIndex] + 0x40, owner->templateData, 0x40);
        }
    } else {
        return 0;
    }
    offsetZ = cameraAngleSine[cameraIndex] * owner->scale;
    offsetX = cameraAngleCosine[cameraIndex] * owner->scale;
    vertices[0].x = vertices[3].x = (s32)(owner->x + offsetX);
    vertices[0].y = vertices[1].y = (s32)owner->y;
    vertices[0].z = vertices[3].z = (s32)(owner->z - offsetZ);
    vertices[1].x = vertices[2].x = (s32)(owner->x - offsetX);
    vertices[2].y = vertices[3].y = (s32)(owner->y + owner->height);
    vertices[1].z = vertices[2].z = (s32)(owner->z + offsetZ);
    return result;
}
typedef struct {
    s32 values[3];
} Game176A00Position;

typedef struct {
    Game176A00Position position;
    u8 pad0C[0xA];
    s16 field16;
    s16 field18;
    s16 field1A;
    s16 field1C;
    s16 field1E;
    s16 field20;
    s16 field22;
    s16 field24;
    s16 field26;
    u8 field28;
    u8 field29;
    u8 field2A;
    u8 field2B;
    u8 field2C;
    u8 field2D;
    u8 field2E;
    s8 field2F;
    s8 field30;
    s8 field31;
} Game176A00Effect;

void effectPaletteRandomColor(u8, u8 *, u8 *, u8 *);
void func_1518CA80();

s32 func_15149EC4(void *arg0) {
    u8 effect_storage[sizeof(Game176A00Effect)];
    Game176A00Effect *effect = (Game176A00Effect *)effect_storage;

    effect->position = *(Game176A00Position *)((u8 *)arg0 + 0x34);
    effect->field16 = 0;
    effect->field18 = 0;
    effect->field1C = (randomU32() % 6U) + 8;
    effect->field1A = effect->field1C;
    effect->field1E = 0;
    effect->field20 = 0;
    effect->field22 = (randomU32() % 201U) + 0x64;
    effect->field24 = (randomU32() % 5U) + 3;
    effect->field26 = 0x258;
    effectPaletteRandomColor(3, &effect->field28, &effect->field29, &effect->field2A);
    effectPaletteRandomColor(4, &effect->field2B, &effect->field2C, &effect->field2D);
    effect->field2E = 0xFF;
    effect->field2F = (randomU32() % 65U) + 0x5C;
    effect->field30 = (randomU32() % 3U) + 1;
    effect->field31 = 0;
    func_1518CA80(effect, 1);
    return 0;
}
