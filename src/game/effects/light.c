#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/effects/light.c
 * Boundary evidence: docs/evidence/boundaries/effects/effects_light.md
 *
 * TODO: Implement these source-unit functions:
 * - lightUpdateActorRay
 * - lightNodeCreateRampCycle
 * - lightUpdateFlashBursts
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

void *lightNodeCreate(GameLightDescriptor *, s32, s32, u8, s32);
void *func_10022EC0(void *, const void *, u32);
extern f32 D_800A6AE4;
extern f32 D_800A6AE8;
extern f32 D_800A6AEC;
f32 randomUnitFloat();
extern f32 D_800A6AD8;
extern f32 D_800A6ADC;
extern f32 D_800A6AE0;

void lightPulseStep(s32 arg0, s32 arg1);
void effectBroadcastColumn(s32 arg0, void *arg1, u8 arg2);

typedef struct LightEntry {
    s32 unk0;
    u8 modelId;
} LightEntry;

typedef struct LightCallData {
    u8 value;
    u8 pad1[3];
    s32 arg2;
} LightCallData;

void *lightCreate(s32, s32, s32, s32, s32, s32, s32, s32, s32, u8);

s32 lightEffectCreate(GameLightDescriptor *descriptor, s32 *position, s32 arg2, s32 arg3, s32 arg4,
                  s32 arg5, s32 arg6, s32 arg7, s32 payloadSize, s32 arg9, s32 arg10) {
    void *result;
    void *allocated;

    result = 0;
    allocated = lightCreate(position[0], position[1], position[2], arg2, arg3, arg4,
                              arg5, (u8)arg6, (u8)arg7, 0);
    if (allocated != 0) {
        result = lightNodeCreate(descriptor, (s32)allocated,
                               payloadSize, (u8)arg9, arg10);
        if (result != 0) {
            *(u8 *)((u8 *)result + 0xE) |= 2;
        } else {
            lightListRemove(allocated);
        }
    }
    return (s32)result;
}
void *lightNodeCreate(GameLightDescriptor *descriptor, s32 light, s32 payloadSize, u8 arg3, s32 arg4) {
    void *created;

    created = func_15167A68(0x35, arg4, payloadSize + 0x18, 1, arg3, 1);
    if (created == 0) {
        return 0;
    }
    func_10022EC0((u8 *)created + 0xE, descriptor, 6);
    *(s32 *)((u8 *)created + 0x14) = light;
    return created;
}
typedef s32 (*LightCallback)(void *);

extern LightCallback D_8008B0F0[];
extern s32 frameTicks;

void lightEffectUpdate(void *effect) {
    u8 *ptr = effect;
    u8 ret = 0;

    if ((ptr[0xE] & 1) != 0) {
        *(s16 *)(ptr + 0x10) -= frameTicks;
        if (*(s16 *)(ptr + 0x10) < 0) {
            ret = 1;
        }
    }
    if ((ret == 0) && (*(s8 *)(ptr + 0xF) != -1) && (D_8008B0F0[*(s8 *)(ptr + 0xF)](effect) == 0)) {
        ret = 1;
    }
    if (ret) {
        effectNodeDestroy(effect);
    }
}
extern void (*D_8008B150[])(void *);
void lightPlayRandomSound(u16, s16, u8, s32, void *, s16, s16);

void func_151604A0(void *effect, u8 *message, u8 event) {
    u8 *object = effect;
    void (*callback)(void *);
    Vec3f position;

    switch (event) {
    case 0x17:
    case 0x18:
    case 0x1C:
    case 0x1F:
    case 0x22:
        if (*message != object[0x12]) {
            return;
        }
        switch (event) {
        case 0:
            break;
        case 0x17:
            (*(u8 **)(object + 0x14))[9] = 0;
            break;
        case 0x18:
            (*(u8 **)(object + 0x14))[9] = 1;
            break;
        case 0x1C:
            position.x = (f32)*(s16 *)((u8 *)*(void **)(object + 0x14) + 0xE);
            position.y = (f32)*(s16 *)((u8 *)*(void **)(object + 0x14) + 0x10);
            position.z = (f32)*(s16 *)((u8 *)*(void **)(object + 0x14) + 0x12);
            lightPlayRandomSound(0x3E80, 0, 0, 0, &position, 0x1F4, 0x3E8);
            return;
        case 0x1F:
            object[0xF] = 0xB;
            (*(u8 **)(object + 0x14))[9] = 0;
            break;
        case 0x22:
            effectNodeDestroy(effect);
            return;
        }
        break;
    default:
        callback = D_8008B150[object[0x12]];
        if (callback != 0) {
            callback(effect);
        }
        break;
    }
}
extern u8 D_800A6690;
extern u8 D_800A6698;

s32 lightUpdateFullIntensity(void *effect) {
    *(s8 *)((u8 *)*(void **)((u8 *)effect + 0x14) + 0x2F) =
        tunableParamInt(0, &D_800A6690, 0, 0xFF, 0xFF, &D_800A6698, 0x23F);
    return 1;
}
s32 lightUpdatePulse(s32 effect) {
    lightPulseStep(effect + 0x18, effect);
    return 1;
}
void lightFlickerStep(s32, s32);
s32 lightUpdateFlicker(s32 effect) {
    lightFlickerStep(effect, effect + 0x18);
    return 1;
}
void matrixTransformPoint(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void func_150A8050(void *, f32, f32, f32);
extern f32 D_800A66B4[];

s32 lightUpdateFollowPlacedObject(void *effect) {
    void **source;
    void *anchor;
    struct {
        f32 output[3];
        f32 matrix[16];
    } locals;

    source = (void **)((u8 *)effect + 0x18);
    anchor = *source;
    func_150A8050(locals.matrix, *(f32 *)anchor,
                  *(f32 *)((u8 *)anchor + 4),
                  *(f32 *)((u8 *)anchor + 8));
    locals.matrix[12] = (f32)*(s16 *)((u8 *)*source + 0x10);
    locals.matrix[13] = (f32)*(s16 *)((u8 *)*source + 0x12);
    locals.matrix[14] = (f32)*(s16 *)((u8 *)*source + 0x14);
    matrixTransformPoint(locals.matrix, D_800A66B4[0], D_800A66B4[1],
                  D_800A66B4[2], &locals.output[0], &locals.output[1],
                  &locals.output[2]);
    *(s16 *)((u8 *)*(void **)((u8 *)effect + 0x14) + 0xE) =
        (s16)(s32)locals.output[0];
    *(s16 *)((u8 *)*(void **)((u8 *)effect + 0x14) + 0x10) =
        (s16)(s32)locals.output[1];
    *(s16 *)((u8 *)*(void **)((u8 *)effect + 0x14) + 0x12) =
        (s16)(s32)locals.output[2];
    return 1;
}
void lightDropoutBegin(f32 *, f32 *, f32 *, f32 *, void *);
extern f32 frameDelta;
extern f32 D_800A6AD4;

s32 lightUpdateDropoutFlicker(void *effect) {
    u8 *actor = effect;
    f32 *motion = (f32 *)(actor + 0x18);
    f32 limit;

    if (*(s16 *)(actor + 0x28) != 0) {
        limit = motion[3];
        if (limit < 0.0f) {
            motion[1] += motion[2] * frameDelta;
            if (motion[0] < motion[1]) {
                motion[1] = motion[0];
                *(s16 *)((u8 *)motion + 0x10) -= 1;
                if (*(s16 *)((u8 *)motion + 0x10) != 0) {
                    lightDropoutBegin(&motion[1], motion, &motion[2], &motion[3], effect);
                }
            }
        } else {
            motion[3] = limit - frameDelta;
        }
    } else if (randomUnitFloat() < D_800A6AD4) {
        *(s16 *)((u8 *)motion + 0x10) = (randomU32() % 5U) + 1;
        lightDropoutBegin(&motion[1], motion, &motion[2], &motion[3], effect);
    }
    *(s8 *)(*(u8 **)(actor + 0x14) + 0x2F) = (s8)(u32)motion[1];
    return 1;
}
typedef struct {
    u8 pad0[0xE];
    s16 x;
    s16 y;
    s16 z;
} Light60954Position;

typedef struct {
    u8 pad0[0x14];
    Light60954Position *position;
    u8 pad18[0x12];
    u8 active;
} Light60954State;

void lightDropoutBegin(f32 *value, f32 *maxValue, f32 *speed, f32 *delay,
                   void *effect) {
    Light60954State *state;
    f32 position[3];
    f32 rand;

    state = effect;
    *value = 0.0f;
    rand = randomUnitFloat();
    *speed = *maxValue / ((rand * 12.0f) + 8.0f);
    rand = randomUnitFloat();
    *delay = (rand * 28.0f) + 1.0f;
    position[0] = (f32) state->position->x;
    position[1] = (f32) state->position->y;
    position[2] = (f32) state->position->z;
    if (state->active != 0) {
        lightPlayRandomSound(0x61A8U, 0, 0U, 0, position, 0x1F4, 0x5DC);
    }
}
struct225 *lightEffectCreateFollowActorJoint(struct127 *owner, u8 joint, void *offset, u8 flags, s16 lifetime, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 unusedA, s32 unusedB, s8 updateSelector, s32 extraSize, u8 messageHandler, u8 argE, s32 argF) {
    typedef struct {
        struct127 *owner;
        u8 ownerId;
        u8 joint;
        u8 pad6[2];
        Vec3f offset;
        s8 updateSelector;
        u8 messageHandler;
    } Payload;
    struct225 *effect;
    GameLightDescriptor descriptor;
    Payload payload;
    s32 position[3];

    if (owner == 0) {
        return 0;
    }

    descriptor.flags = flags;
    descriptor.updateIndex = 5;
    descriptor.lifetime = lifetime;
    descriptor.typeIndex = 0x10;

    payload.owner = owner;
    payload.ownerId = owner->unique_id;
    payload.joint = joint;
    payload.offset = *(Vec3f *)offset;
    position[0] = 0;
    position[1] = 0;
    position[2] = 0;
    payload.updateSelector = updateSelector;
    payload.messageHandler = messageHandler;
    effect = (struct225 *)lightEffectCreate(&descriptor, position, arg5, arg6, arg7, arg8, 0xFF, 0, extraSize + sizeof(payload), argE, argF);
    if (effect != 0) {
        func_10022EC0(&effect->unk18, &payload, sizeof(payload));
    }
    return effect;
}
void matrixTransformOffset(f32 *, f32 *, s32);
extern u8 (*D_8008B1F8[])(void *);

u8 lightUpdateFollowActorJoint(void *effect) {
    u8 result;
    s8 selector;
    u8 *slot;
    u8 *entity;

    entity = *(u8 **)((u8 *)effect + 0x18);
    result = 1;
    slot = (u8 *)effect + 0x18;
    if (*(s32 *)entity == 0) {
        return 0;
    }
    if (slot[4] != entity[0x3B]) {
        return 0;
    }
    if (*(s32 *)(entity + 0x1D4) != 0 && (entity[0x74] & 0xF) != 0xF) {
        f32 transformed[3];

        matrixTransformOffset((f32 *)(slot + 8), transformed,
                       (slot[5] << 6) + *(s32 *)(entity + 0x1D4));
        *(s16 *)(*(u8 **)((u8 *)effect + 0x14) + 0xE) = (s16)(s32)transformed[0];
        *(s16 *)(*(u8 **)((u8 *)effect + 0x14) + 0x10) = (s16)(s32)transformed[1];
        *(s16 *)(*(u8 **)((u8 *)effect + 0x14) + 0x12) = (s16)(s32)transformed[2];
    } else {
        *(s16 *)(*(u8 **)((u8 *)effect + 0x14) + 0xE) =
            (s16)(s32)*(f32 *)(entity + 0x14);
        *(s16 *)(*(u8 **)((u8 *)effect + 0x14) + 0x10) =
            (s16)(s32)*(f32 *)(entity + 0x18);
        *(s16 *)(*(u8 **)((u8 *)effect + 0x14) + 0x12) =
            (s16)(s32)*(f32 *)(entity + 0x1C);
    }
    selector = *(s8 *)(slot + 0x14);
    if (selector != -1) {
        result = D_8008B1F8[selector](effect);
    }
    return result;
}
typedef struct LightVector3Words {
    s32 values[3];
} LightVector3Words;

typedef struct Light60CDCPayload {
    void *object;
    u8 object_value;
    u8 arg1;
    u8 pad6[2];
    LightVector3Words vector;
    LightVector3Words other_vector;
    f32 scale;
    u8 flags;
    u8 arg12;
    u8 pad26[2];
} Light60CDCPayload;

s32 lightEffectCreate(GameLightDescriptor *, s32 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);

s32 lightEffectCreateActorRay(void *owner, u8 arg1, void *vector, void *otherVector, f32 scale,
                  u8 flags, s16 lifetime, s32 arg7, s32 arg8, s32 arg9,
                  s32 arg10, u8 flagFirst, u8 payloadByte, u8 flagSecond, u8 arg14,
                  s32 arg15) {
    s32 result;
    GameLightDescriptor descriptor;
    Light60CDCPayload payload;
    s32 position[3];

    if (owner == 0) {
        return 0;
    }
    descriptor.flags = flags;
    descriptor.updateIndex = 6;
    descriptor.lifetime = lifetime;
    descriptor.typeIndex = 0x11;
    payload.object = owner;
    payload.object_value = *(u8 *)((u8 *)owner + 0x3B);
    payload.arg1 = arg1;
    payload.vector = *(LightVector3Words *)vector;
    payload.other_vector = *(LightVector3Words *)otherVector;
    payload.scale = scale;
    payload.flags = (flagFirst ? 1 : 0) | (flagSecond ? 2 : 0);
    payload.arg12 = payloadByte;
    position[0] = 0;
    position[1] = 0;
    position[2] = 0;
    result = lightEffectCreate(&descriptor, position, arg7, arg8, arg9,
                           arg10, 0xFF, 0, 0x28, arg14, arg15);
    if (result != 0) {
        func_10022EC0((u8 *)result + 0x18, &payload, 0x28);
    }
    return result;
}
void matrixTransformOffsets(f32 **, f32 **, s32, s32);
s32 vec3Normalize(f32 *, f32 *, f32 *, f32 *);
void func_15081690(void *, f32, f32, f32, f32, f32, f32, void *, f32, s32, s32, s32, s8, s32, s32);

s32 lightUpdateActorRay(void *arg0) {
    u8 *state;
    u8 *actor;
    f32 *direction;
    f32 hitPos[3];
    f32 delta[3];
    u32 hit[25];

    actor = *(u8 **)((u8 *)arg0 + 0x18);
    state = (u8 *)arg0 + 0x18;
    if (*(s32 *)actor == 0) {
        return 0;
    }
    if (state[4] != actor[0x3B]) {
        return 0;
    }
    if (*(s32 *)(actor + 0x1D4) != 0 && (state[0x24] & 1) && (actor[0x74] & 0xF) != 0xF) {
        direction = delta;
        {
            f32 *src[2];
            f32 *dst[2];

            src[0] = (f32 *)(state + 8);
            src[1] = (f32 *)(state + 0x14);
            dst[0] = hitPos;
            dst[1] = direction;
            matrixTransformOffsets(src, dst, (state[5] << 6) + *(s32 *)(actor + 0x1D4), 2);
        }
        direction[0] -= hitPos[0];
        direction[1] -= hitPos[1];
        direction[2] -= hitPos[2];
        {
            f32 length;
            f32 invLength;
            u8 *obj;

            if (vec3Normalize(direction, direction, &length, &invLength) == 0) {
                *(s16 *)(*(u8 **)((u8 *)arg0 + 0x14) + 0xE) = *(f32 *)(actor + 0x14);
                *(s16 *)(*(u8 **)((u8 *)arg0 + 0x14) + 0x10) = *(f32 *)(actor + 0x18);
                *(s16 *)(*(u8 **)((u8 *)arg0 + 0x14) + 0x12) = *(f32 *)(actor + 0x1C);
                (*(u8 **)((u8 *)arg0 + 0x14))[0x2F] = 0;
                (*(u8 **)((u8 *)arg0 + 0x14))[9] = 1;
                return 1;
            }
            func_15081690(actor, hitPos[0], hitPos[1], hitPos[2], direction[0], direction[1], direction[2],
                          hit, 0.0f, 0, 0, 1, -1, 0, 0);
            if (((u8 *)hit)[0x59] == 0) {
                *(s16 *)(*(u8 **)((u8 *)arg0 + 0x14) + 0xE) = *(f32 *)(actor + 0x14);
                *(s16 *)(*(u8 **)((u8 *)arg0 + 0x14) + 0x10) = *(f32 *)(actor + 0x18);
                *(s16 *)(*(u8 **)((u8 *)arg0 + 0x14) + 0x12) = *(f32 *)(actor + 0x1C);
                (*(u8 **)((u8 *)arg0 + 0x14))[0x2F] = 0;
                (*(u8 **)((u8 *)arg0 + 0x14))[9] = 1;
                return 1;
            }
            if (state[0x24] & 2) {
                obj = *(u8 **)hit;
                if (((u8 *)hit)[0x59] >= 2 && obj[4] == 0x9E) {
                    *(s32 *)(obj + 0x2E4) = 1;
                }
            }
            *(s16 *)(*(u8 **)((u8 *)arg0 + 0x14) + 0xE) = ((f32 *)hit)[2];
            *(s16 *)(*(u8 **)((u8 *)arg0 + 0x14) + 0x10) = ((f32 *)hit)[3];
            *(s16 *)(*(u8 **)((u8 *)arg0 + 0x14) + 0x12) = ((f32 *)hit)[4];
            {
                f32 value;

                value = ((f32 *)hit)[1] * *(f32 *)(state + 0x20);
                if (value > 255.0f) {
                    value = 255.0f;
                }
                if (value < 0.0f) {
                    value = 0.0f;
                }
                (*(u8 **)((u8 *)arg0 + 0x14))[0x2F] = value;
            }
            (*(u8 **)((u8 *)arg0 + 0x14))[9] = 0;
        }
    } else {
        *(s16 *)(*(u8 **)((u8 *)arg0 + 0x14) + 0xE) = *(f32 *)(actor + 0x14);
        *(s16 *)(*(u8 **)((u8 *)arg0 + 0x14) + 0x10) = *(f32 *)(actor + 0x18);
        *(s16 *)(*(u8 **)((u8 *)arg0 + 0x14) + 0x12) = *(f32 *)(actor + 0x1C);
        (*(u8 **)((u8 *)arg0 + 0x14))[0x2F] = 0;
        (*(u8 **)((u8 *)arg0 + 0x14))[9] = 1;
    }
    return 1;
}

s32 func_15161238(LightEntry *entry, LightEntry *other) {
    if (entry->unk0 == 0) {
        return 0;
    }
    if (entry->modelId == 0xFF) {
        return 0;
    }
    if (entry == other) {
        return 0;
    }
    return 1;
}

void *func_1516127C(s32 light, u8 arg1, s32 arg2) {
    void *result;
    GameLightDescriptor descriptor;
    f32 values[4];

    values[0] = 50.0f;
    values[1] = 40.0f;
    values[2] = randomUnitFloat() * D_800A6AD8;
    descriptor.flags = 0;
    descriptor.updateIndex = 1;
    descriptor.lifetime = 0x12C;
    descriptor.typeIndex = 5;
    values[3] = D_800A6ADC;
    result = lightNodeCreate(&descriptor, light, 0x10, arg1, arg2);
    if (result != 0) {
        func_10022EC0((u8 *)result + 0x18, values, 0x10);
    }
    return result;
}
void *func_15161334(s32 light, u8 arg1, s32 arg2) {
    void *result;
    GameLightDescriptor descriptor;
    f32 values[8];

    values[1] = 1.0f;
    values[3] = 1.0f;
    descriptor.flags = 0;
    descriptor.updateIndex = 2;
    descriptor.lifetime = 0x12C;
    descriptor.typeIndex = 6;
    values[0] = 20.0f;
    values[2] = 50.0f;
    values[4] = 0.0f;
    values[5] = 10.0f;
    values[6] = D_800A6AE0;
    values[7] = 127.0f;
    result = lightNodeCreate(&descriptor, light, 0x20, arg1, arg2);
    if (result != 0) {
        func_10022EC0((u8 *)result + 0x18, values, 0x20);
    }
    return result;
}
void *lightNodeCreateFollowPlacedObject(s32 light, u8 arg1, s32 arg2) {
    void *result;
    GameLightDescriptor descriptor;
    void *target;

    target = placedObjectFindById(0xF9U);
    descriptor.flags = 0;
    descriptor.updateIndex = 3;
    descriptor.lifetime = 0x12C;
    descriptor.typeIndex = 8;
    result = lightNodeCreate(&descriptor, light, 4, arg1, arg2);
    if (result != 0) {
        func_10022EC0((u8 *)result + 0x18, &target, 4);
    }
    return result;
}
void *func_15161494(s32 light, u8 arg1, s32 arg2) {
    void *result;
    GameLightDescriptor descriptor;
    f32 values[4];

    descriptor.flags = 0;
    descriptor.updateIndex = 1;
    descriptor.lifetime = 0x12C;
    descriptor.typeIndex = 5;
    values[0] = 127.0f;
    values[1] = 100.0f;
    values[2] = 0.0f;
    values[3] = D_800A6AE4;
    result = lightNodeCreate(&descriptor, light, 0x10, arg1, arg2);
    if (result != 0) {
        func_10022EC0((u8 *)result + 0x18, values, 0x10);
    }
    return result;
}
void *func_15161540(s32 light, u8 arg1, s32 arg2) {
    void *result;
    GameLightDescriptor descriptor;
    f32 values[4];

    values[0] = 28.0f;
    values[1] = 27.0f;
    values[2] = randomUnitFloat() * D_800A6AE8;
    descriptor.flags = 0;
    descriptor.updateIndex = 1;
    descriptor.lifetime = 0x12C;
    descriptor.typeIndex = 5;
    values[3] = D_800A6AEC;
    result = lightNodeCreate(&descriptor, light, 0x10, arg1, arg2);
    if (result != 0) {
        func_10022EC0((u8 *)result + 0x18, values, 0x10);
    }
    return result;
}
extern f32 D_800A66C0[];

void *lightNodeCreateDropoutFlickerPreset(s32 light, u8 arg1, u8 arg2, u8 typeIndex, u8 arg4,
                    s32 arg5) {
    void *result;
    GameLightDescriptor descriptor;
    struct {
        f32 value0;
        f32 value1;
        f32 value2;
        f32 value3;
        s16 field10;
        u8 selector;
        u8 pad;
    } payload;
    f32 value;

    if ((s32)arg2 < 0) {
        return 0;
    }
    if ((s32)arg2 >= 9) {
        return 0;
    }
    value = D_800A66C0[arg2];
    payload.field10 = 0;
    descriptor.flags = 0;
    payload.selector = arg1;
    descriptor.updateIndex = 4;
    descriptor.lifetime = 0x12C;
    descriptor.typeIndex = typeIndex;
    payload.value1 = value;
    payload.value2 = 0.0f;
    payload.value3 = 0.0f;
    payload.value0 = value;
    result = lightNodeCreate(&descriptor, light, 0x14, arg4, arg5);
    if (result != 0) {
        func_10022EC0((u8 *)result + 0x18, &payload, 0x14);
    }
    return result;
}

void lightBroadcastMessage(u8 value, u8 target, s32 arg2) {
    LightCallData data;

    data.value = value;
    data.arg2 = arg2;
    effectBroadcastColumn(0x35, &data, target);
}

void lightFollowActorJointDestroy(void *effect) {
    actorRemoveEffectsByObject(effect, *(void **)((u8 *)effect + 0x18));
    lightTypeDestroyDefault(effect);
}
void lightFollowActorJointDestroyFree(void *effect) {
    actorRemoveEffectsByObject(effect, *(void **)((u8 *)effect + 0x18));
    lightTypeDestroyFreeDefault(effect);
}
void lightActorRayDestroy(void *effect) {
    actorRemoveEffectsByObject(effect, *(void **)((u8 *)effect + 0x18));
    lightTypeDestroyDefault(effect);
}
void lightActorRayDestroyFree(void *effect) {
    actorRemoveEffectsByObject(effect, *(void **)((u8 *)effect + 0x18));
    lightTypeDestroyFreeDefault(effect);
}
void lightTypeDestroyDefault(void *effect) {
    effectNodeDestroyDefault(effect);
}
void lightTypeDestroyFreeDefault(void *effect) {
    effectNodeFree(effect);
}
extern void (*D_8008B208[])(void *);

void lightEffectDestroy(void *effect) {
    if (*(u8 *)((u8 *)effect + 0xE) & 2) {
        lightListRemove(*(void **)((u8 *)effect + 0x14));
    }
    D_8008B208[*(u8 *)((u8 *)effect + 0x12)](effect);
}
extern void (*D_8008B2B0[])(void *);

void lightEffectDestroyFree(void *effect) {
    if (*(u8 *)((u8 *)effect + 0xE) & 2) {
        lightListRemove(*(void **)((u8 *)effect + 0x14));
    }
    D_8008B2B0[*(u8 *)((u8 *)effect + 0x12)](effect);
}
s32 func_10010F88(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);

typedef struct GameLightSoundIds {
    s32 values[10];
} GameLightSoundIds;

extern GameLightSoundIds D_800A66E4;

void lightPlayRandomSound(u16 arg0, s16 arg1, u8 arg2, s32 arg3,
                   void *position, s16 arg5, s16 arg6) {
    GameLightSoundIds soundIds;

    soundIds = D_800A66E4;
    func_10010F88(soundIds.values[randomU32() % 10U], arg0, arg1, arg2,
                   arg3, (s32)*(f32 *)position,
                   (s32)*(f32 *)((u8 *)position + 4),
                   (s32)*(f32 *)((u8 *)position + 8), arg5, arg6);
}

s32 lightEffectCreateCutsceneTrack(s32 payloadWord, s16 lifetime, u8 arg2, s32 arg3) {
    s32 result;
    GameLightDescriptor descriptor;
    s32 payload;
    s32 position[3];

    payload = payloadWord;
    descriptor.flags = 3;
    descriptor.updateIndex = 9;
    descriptor.lifetime = lifetime;
    descriptor.typeIndex = 0x14;
    position[0] = 0;
    position[1] = 0;
    position[2] = 0;
    result = lightEffectCreate(&descriptor, position, 0xFF, 0xFF, 0xFF, 0xFF,
                           0xFF, 0, 4, arg2, arg3);
    if (result != 0) {
        func_10022EC0((void *)(result + 0x18), &payload, 4);
    }
    return result;
}
extern u8 cutsceneState;
extern u8 *D_800C3958[];

s32 lightUpdateCutsceneTrack(void *effect) {
    u8 *object = effect;

    if (cutsceneState == 1) {
        f32 *light;
        f32 red;
        f32 green;
        f32 blue;
        f32 alpha;
        f32 value;

        light = (f32 *)(*(s32 *)(object + 0x18) * 0x44 + D_800C3958[0]);
        *(s16 *)(*(u8 **)(object + 0x14) + 0xE) = light[0];
        *(s16 *)(*(u8 **)(object + 0x14) + 0x10) = light[1];
        *(s16 *)(*(u8 **)(object + 0x14) + 0x12) = light[2];
        red = light[9];
        value = (red < 0.0f) ? 0.0f : (red > 255.0f) ? 255.0f : red;
        light[9] = value;
        (*(u8 **)(object + 0x14))[5] = value;
        green = light[10];
        value = (green < 0.0f) ? 0.0f : (green > 255.0f) ? 255.0f : green;
        light[10] = value;
        (*(u8 **)(object + 0x14))[6] = value;
        blue = light[11];
        value = (blue < 0.0f) ? 0.0f : (blue > 255.0f) ? 255.0f : blue;
        light[11] = value;
        (*(u8 **)(object + 0x14))[7] = value;
        alpha = light[6];
        value = (alpha < 0.0f) ? 0.0f : (alpha > 255.0f) ? 255.0f : alpha;
        light[6] = value;
        (*(u8 **)(object + 0x14))[0x2F] = value;
    }
    return 1;
}
typedef struct LightEffectActor {
    u8 pad0[0x14];
    f32 position[3];
    u8 pad20[0x1B];
    u8 field3B;
} LightEffectActor;


s32 func_15161E24(LightEffectActor *actor, u8 payloadByte, u8 flags, s16 lifetime,
                 s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9) {
    s32 result;
    GameLightDescriptor descriptor;
    struct {
        LightEffectActor *actor;
        u8 field4;
        u8 field5;
        u8 pad6[2];
    } payload;
    s32 position[3];

    if (actor == 0) {
        return 0;
    }
    descriptor.flags = (u8)flags;
    descriptor.updateIndex = 0xA;
    descriptor.lifetime = (s16)lifetime;
    descriptor.typeIndex = 0x15;
    payload.actor = actor;
    payload.field4 = actor->field3B;
    payload.field5 = (u8)payloadByte;
    position[0] = (s32)actor->position[0];
    position[1] = (s32)actor->position[1];
    position[2] = (s32)actor->position[2];
    result = lightEffectCreate(&descriptor, position, arg4, arg5, arg6, arg7,
                          0xFF, 0, 8, (u8)arg8, arg9);
    if (result != 0) {
        func_10022EC0((u8 *)result + 0x18, &payload, 8);
    }
    return result;
}
s32 lightFollowActorPosition();
void lightUpdateFollowActor(s32 effect) {
    lightFollowActorPosition(effect, effect + 0x18);
}
extern void (*D_8008B358[])(void *, void *, u8);

typedef struct LightActor {
    u8 pad0[0x3B];
    u8 type;
} LightActor;

typedef struct LightOwnerRecord {
    LightActor *owner;
    u8 type;
} LightOwnerRecord;

typedef struct LightOwnerSwap {
    LightActor *from;
    LightActor *to;
    u8 fromType;
    u8 toType;
} LightOwnerSwap;

typedef struct LightFollowActorLink {
    LightActor *owner;
    u8 type;
    u8 handler;
} LightFollowActorLink;

typedef struct LightFollowActorState {
    u8 pad0[0x18];
    LightFollowActorLink link;
} LightFollowActorState;

void lightFollowActorHandleMessage(void *effect, void *message, u8 event) {
    void (*callback)(void *, void *, u8);
    LightFollowActorLink *link;

    link = &((LightFollowActorState *)effect)->link;
    if (event == 0) {
        LightOwnerRecord *removed = message;

        if ((removed->owner == link->owner) || (removed->type == link->type)) {
            effectNodeDestroy(effect);
        }
    } else if (event == 0x2D) {
        LightOwnerSwap *swap = message;

        if (link->owner == swap->from) {
            link->owner = swap->to;
            link->type = swap->toType;
        } else if (link->owner == swap->to) {
            link->owner = swap->from;
            link->type = swap->fromType;
        }
    }
    callback = D_8008B358[link->handler];
    if (callback != 0) {
        callback(effect, message, event);
    }
}

extern f32 D_800A6AF0;

void *func_15162034(s32 light, u8 arg1, s32 arg2) {
    void *result;
    GameLightDescriptor descriptor;
    f32 values[8];

    values[1] = 15.0f;
    values[0] = 22.0f;
    descriptor.flags = 0;
    descriptor.updateIndex = 2;
    descriptor.lifetime = 0x12C;
    descriptor.typeIndex = 6;
    values[2] = 45.0f;
    values[3] = 1.0f;
    values[4] = 0.0f;
    values[5] = 10.0f;
    values[6] = D_800A6AF0;
    values[7] = 127.0f;
    result = lightNodeCreate(&descriptor, light, 0x20, arg1, arg2);
    if (result != 0) {
        func_10022EC0((u8 *)result + 0x18, values, 0x20);
    }
    return result;
}
extern f32 D_800A6AF4;

void lightDefaultColorWaveStart(s32 unused) {
    u8 *created;
    struct {
        f32 values[8];
    } payload;

    payload.values[1] = 15.0f;
    payload.values[2] = 0.0f;
    payload.values[4] = 15.0f;
    payload.values[5] = 0.0f;
    payload.values[6] = 0.0f;
    payload.values[0] = 42.5f;
    payload.values[3] = 37.5f;
    payload.values[7] = D_800A6AF4;
    created = effectTimedCreate(0x12C, -1, 0x1E, -1, 0, 0, 0x20, 0xFF, 1);
    if (created != 0) {
        func_10022EC0((u8 *)created + 0x28, payload.values, 0x20);
    }
}
f32 func_15047D60(f32);
f32 wrapAngle(f32);
void lightSetDefaultColor(s32, s32, s32, u8);

typedef struct Light235 { f32 baseRed, baseGreen, baseBlue, amplitudeRed, amplitudeGreen, amplitudeBlue, phase, phaseSpeed; } struct235;

void lightDefaultColorWaveUpdate(void *effect) {
    struct235 *state = (struct235 *)((u8 *)effect + 0x28);
    f32 sine;

    sine = func_15047D60(state->phase);
    lightSetDefaultColor((u8)(state->baseRed + (sine * state->amplitudeRed)), (u8)(state->baseGreen + (sine * state->amplitudeGreen)),
                  (u8)(state->baseBlue + (sine * state->amplitudeBlue)), 0);
    state->phase += state->phaseSpeed * frameDelta;
    state->phase = wrapAngle(state->phase);
}
extern s32 D_800A670C[];
extern s32 D_800A6730[];
extern f32 D_800A6754[];

void *lightNodeCreateColorWavePreset(s32 light, u8 tableIndex, u8 typeIndex, u8 flags, s8 updateIndex,
                    s16 lifetime, u8 arg6, s32 arg7) {
    typedef struct { s32 x; s32 y; s32 z; } Triple;
    struct { Triple first; Triple second; f32 zero; f32 scale; } values;
    GameLightDescriptor descriptor;
    void *result;

    if (tableIndex >= 3) {
        return 0;
    }
    values.first = ((Triple *)D_800A670C)[tableIndex];
    values.second = ((Triple *)D_800A6730)[tableIndex];
    values.zero = 0.0f;
    values.scale = D_800A6754[tableIndex];
    descriptor.flags = flags;
    descriptor.updateIndex = updateIndex;
    descriptor.lifetime = lifetime;
    descriptor.typeIndex = typeIndex;
    result = lightNodeCreate(&descriptor, light, 0x20, arg6, arg7);
    if (result != 0) {
        func_10022EC0((u8 *)result + 0x18, &values, 0x20);
    }
    return result;
}
f32 func_15047D60(f32);

typedef struct Light225Output { u8 pad0[5]; u8 red; u8 green; u8 blue; } Light225Output;
typedef struct Light237 { f32 unk0[5]; Light225Output *output; struct235 colorWave; } struct237;

s32 lightUpdateColorWave(struct237 *effect) {
    struct235 *motion = (struct235 *)((u8 *)effect + 0x18);
    f32 sine;
    sine = func_15047D60(effect->colorWave.phase);
    effect->output->red = motion->baseRed + (sine * motion->amplitudeRed);
    effect->output->green = motion->baseGreen + (sine * motion->amplitudeGreen);
    effect->output->blue = motion->baseBlue + (sine * motion->amplitudeBlue);
    motion->phase += motion->phaseSpeed * frameDelta;
    motion->phase = wrapAngle(motion->phase);
    return 1;
}
extern f32 lightFlickerCommonEndAlphas[];
extern f32 lightFlickerPivotAlphas[];
extern f32 lightFlickerRareEndAlphas[];
extern f32 D_800A6AF8;

void *lightNodeCreateFlickerPreset(s32 light, u8 tableIndex, u8 typeIndex, u8 flags, s16 lifetime,
                    s8 updateIndex, u8 arg6, s32 arg7) {
    void *result;
    GameLightDescriptor descriptor;
    f32 values[8];

    if (tableIndex >= 0x18) {
        return 0;
    }
    values[0] = lightFlickerPivotAlphas[tableIndex];
    values[1] = lightFlickerCommonEndAlphas[tableIndex];
    values[2] = lightFlickerRareEndAlphas[tableIndex];
    values[3] = 1.0f;
    values[4] = 0.0f;
    values[5] = 10.0f;
    values[6] = D_800A6AF8;
    values[7] = 127.0f;
    descriptor.flags = flags;
    descriptor.updateIndex = updateIndex;
    descriptor.lifetime = lifetime;
    descriptor.typeIndex = typeIndex;
    result = lightNodeCreate(&descriptor, light, 0x20, arg6,
                           arg7);
    if (result != 0) {
        func_10022EC0((u8 *)result + 0x18, values, 0x20);
    }
    return result;
}
extern f32 D_800A6AFC;

s32 func_1516284C(GameLightDescriptor *descriptor, s32 *position, s32 arg2, s32 arg3, s32 arg4,
                   u8 arg5, u8 arg6, s32 extraSize, u8 tableIndex, u8 arg9,
                   s32 arg10) {
    s32 result;
    f32 values[8];

    if ((s32)tableIndex >= 0x18) {
        return 0;
    }
    values[0] = lightFlickerPivotAlphas[tableIndex];
    values[1] = lightFlickerCommonEndAlphas[tableIndex];
    values[2] = lightFlickerRareEndAlphas[tableIndex];
    values[3] = 1.0f;
    values[4] = 0.0f;
    values[5] = 10.0f;
    values[6] = D_800A6AFC;
    values[7] = 127.0f;
    result = lightEffectCreate(descriptor, position, 0, arg2, arg3, arg4,
                            (s32)arg5, (s32)arg6, extraSize + 0x20,
                            (s32)arg9, arg10);
    if (result != 0) {
        func_10022EC0((u8 *)result + 0x18, values, 0x20);
    }
    return result;
}
extern f32 lightRampCycleHighAlphas[];
extern f32 lightRampCycleLowAlphas[];
extern f32 lightRampCycleStartTimes[];
extern f32 lightRampCycleLowDurations[];
extern f32 lightRampCycleRampDurations[];
extern f32 lightRampCycleHighDurations[];

enum LightCyclePhase {
    LIGHT_CYCLE_LOW = 0,
    LIGHT_CYCLE_RISE = 1,
    LIGHT_CYCLE_HIGH = 2,
    LIGHT_CYCLE_FALL = 3
};

typedef struct Light6295CPayload {
    f32 values[9];
    s8 phase;
    s8 color[4];
} Light6295CPayload;

void *lightNodeCreateRampCycle(s32 arg0, u8 arg1, u8 arg2, u8 arg3, s16 arg4,
                   s8 arg5, s8 arg6, s8 arg7, s8 arg8, s8 arg9,
                   s32 arg10, u8 arg11, s32 arg12) {
    void *result;
    GameLightDescriptor descriptor;
    Light6295CPayload payload;

    if (arg1 >= 5) {
        return 0;
    }
    payload.color[0] = arg6;
    payload.color[1] = arg7;
    payload.color[2] = arg8;
    payload.color[3] = arg9;
    payload.values[0] = lightRampCycleHighAlphas[arg1];
    payload.values[1] = lightRampCycleLowAlphas[arg1];
    payload.values[2] = lightRampCycleHighAlphas[arg1] - lightRampCycleLowAlphas[arg1];
    payload.values[3] = lightRampCycleStartTimes[arg1];
    payload.values[4] = lightRampCycleLowDurations[arg1];
    payload.values[5] = lightRampCycleLowDurations[arg1] + lightRampCycleRampDurations[arg1];
    payload.values[6] = lightRampCycleLowDurations[arg1] + lightRampCycleRampDurations[arg1] + lightRampCycleHighDurations[arg1];
    payload.values[7] = lightRampCycleLowDurations[arg1] + lightRampCycleRampDurations[arg1] + lightRampCycleHighDurations[arg1] + lightRampCycleRampDurations[arg1];
    if (payload.values[3] < lightRampCycleLowDurations[arg1]) {
        payload.phase = LIGHT_CYCLE_LOW;
    } else if (payload.values[3] < payload.values[5]) {
        payload.phase = LIGHT_CYCLE_RISE;
    } else if (payload.values[3] < payload.values[6]) {
        payload.phase = LIGHT_CYCLE_HIGH;
    } else if (payload.values[3] < payload.values[7]) {
        payload.phase = LIGHT_CYCLE_FALL;
    } else {
        payload.phase = 4;
    }
    descriptor.flags = arg3;
    descriptor.updateIndex = arg5;
    descriptor.lifetime = arg4;
    descriptor.typeIndex = arg2;
    payload.values[8] = 1.0f / lightRampCycleRampDurations[arg1];
    result = lightNodeCreate(&descriptor, arg0, arg10 + 0x30, arg11, arg12);
    if (result != 0) {
        func_10022EC0((u8 *)result + 0x18, &payload, 0x30);
    }
    return result;
}
extern void (*D_8008B364[])(void *);

s32 lightUpdateRampCycle(u8 *effect) {
    u8 previous;
    s32 index;
    Light6295CPayload *state;

    previous = effect[0x3C];
    state = (Light6295CPayload *)(effect + 0x18);
    if (state->values[3] < state->values[4]) {
        (*(u8 **)(effect + 0x14))[0x2F] = (u32)state->values[1];
        state->phase = LIGHT_CYCLE_LOW;
    } else if (state->values[3] < state->values[5]) {
        f32 level = state->values[8] * (state->values[3] - state->values[4]);
        (*(u8 **)(effect + 0x14))[0x2F] = (u32)(state->values[2] * level + state->values[1]);
        state->phase = LIGHT_CYCLE_RISE;
    } else if (state->values[3] < state->values[6]) {
        (*(u8 **)(effect + 0x14))[0x2F] = (u32)state->values[0];
        state->phase = LIGHT_CYCLE_HIGH;
    } else {
        f32 level = 1.0f - state->values[8] * (state->values[3] - state->values[6]);
        (*(u8 **)(effect + 0x14))[0x2F] = (u32)(state->values[2] * level + state->values[1]);
        state->phase = LIGHT_CYCLE_FALL;
    }
    if (previous != (u8)state->phase) {
        switch ((u8)state->phase) {
        default: index = -1; break;
        case LIGHT_CYCLE_LOW: index = state->color[0]; break;
        case LIGHT_CYCLE_RISE: index = state->color[1]; break;
        case LIGHT_CYCLE_HIGH: index = state->color[2]; break;
        case LIGHT_CYCLE_FALL: index = state->color[3]; break;
        }
        if (index != -1) {
            D_8008B364[index](effect);
        }
    }
    state->values[3] += frameDelta;
    while (state->values[7] < state->values[3]) {
        state->values[3] -= state->values[7];
    }
    return 1;
}
void effectBroadcastGeneratedQuadMessage(void *, u8);

void lightRampCycleOnRise(void *effect) {
    s8 message[12];
    u8 *target;

    target = placedObjectFindById(*(u8 *)((u8 *)effect + 0x48));
    if (target != 0) {
        *(s32 *)((u8 *)target + 0x7C) |= 1;
    }
    message[0] = *(u8 *)((u8 *)effect + 0x12) - 0x15;
    effectBroadcastGeneratedQuadMessage(message, 0x24);
}
void lightRampCycleOnFall(void *effect) {
    s8 message[12];
    u8 *target;

    target = placedObjectFindById(*(u8 *)((u8 *)effect + 0x48));
    if (target != 0) {
        *(s32 *)((u8 *)target + 0x7C) &= ~1;
    }
    message[0] = *(u8 *)((u8 *)effect + 0x12) - 0x15;
    effectBroadcastGeneratedQuadMessage(message, 0x25);
}
extern f32 D_800A68F8[];
extern f32 D_800A6904[];
extern f32 D_800A6910[];
extern s32 D_800A691C[];
extern s32 D_800A6928[];
extern f32 D_800A6934[];
extern f32 D_800A6940[];
extern f32 D_800A694C[];
extern f32 D_800A6958[];

typedef struct Light62FACPayload {
    f32 field_0;
    f32 field_4;
    f32 field_8;
    f32 field_C;
    f32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    f32 field_20;
    f32 field_24;
    f32 field_28;
    f32 field_2C;
    f32 field_30;
} Light62FACPayload;

void *lightNodeCreateFlashBurstsPreset(s32 light, u8 tableIndex, u8 typeIndex, u8 flags,
                    s16 lifetime, s8 updateIndex, u8 arg6, s32 arg7) {
    void *result;
    GameLightDescriptor descriptor;
    Light62FACPayload payload;

    if (tableIndex >= 3) {
        return 0;
    }
    payload.field_0 = 0.0f;
    payload.field_4 = D_800A68F8[tableIndex];
    payload.field_8 = 0.0f;
    payload.field_C = D_800A6904[tableIndex];
    payload.field_10 = D_800A6910[tableIndex];
    payload.field_14 = 0;
    payload.field_18 = D_800A691C[tableIndex];
    payload.field_1C = D_800A6928[tableIndex];
    payload.field_20 = 0.0f;
    payload.field_24 = D_800A6934[tableIndex];
    payload.field_28 = D_800A6940[tableIndex];
    payload.field_2C = D_800A694C[tableIndex];
    payload.field_30 = D_800A6958[tableIndex];
    descriptor.flags = flags;
    descriptor.updateIndex = updateIndex;
    descriptor.lifetime = lifetime;
    descriptor.typeIndex = typeIndex;
    result = lightNodeCreate(&descriptor, light, 0x34,
                           arg6, arg7);
    if (result != 0) {
        func_10022EC0((u8 *)result + 0x18, &payload, 0x34);
    }
    return result;
}
s32 func_1000E770(s32 *, s32 *, ...);
s32 func_151EF610(void);

s32 lightUpdateFlashBursts(void *effect) {
    s32 sound[4]; // ORIG: 4-word record at sp+0x20..0x2F that fills the 0x30 frame (addiu sp,sp,-0x30 at 0x151630F4); only the two stores below write it
    Light62FACPayload *state;
    u8 *light;

    light = *(u8 **)((u8 *)effect + 0x14);
    state = (Light62FACPayload *)((u8 *)effect + 0x18);
    if (light[9] == 1) {
        return 1;
    }
    light[0x2F] = (u32)state->field_0;
    {
        s32 ticks;

        for (ticks = frameTicks; ticks != 0; ticks--) {
            state->field_0 -= state->field_0 * state->field_4;
        }
    }
    if (state->field_14 > 0) {
        state->field_20 -= frameDelta;
        if (state->field_20 < 0.0f) {
            state->field_0 = randomUnitFloat() * state->field_30 + state->field_2C;
            state->field_20 = randomUnitFloat() * state->field_28 + state->field_24;
            {
                s32 pitch;
                s32 volume;

                pitch = func_151EF610() % 1200 + state->field_14 * 800 - 2400;
                volume = 60 - state->field_14 * 10;
                sound[0] = volume; // ORIG: target stores volume to the record (sw a2,0x20(sp) at 0x15163360), never reloaded; the call takes a2
                sound[1] = pitch; // ORIG: target stores pitch to the record (sw a3,0x24(sp) at 0x15163364), never reloaded; the call takes a3
                func_1000E770(0, 0, volume, pitch);
            }
            state->field_14--;
        }
    } else {
        state->field_8 -= frameDelta;
        if (state->field_8 < 0.0f) {
            state->field_14 = randomU32() % (u32)(state->field_1C + 1) + state->field_18;
            state->field_20 = 0.0f;
            state->field_8 = randomUnitFloat() * state->field_10 + state->field_C;
        }
    }
    return 1;
}
s32 lightEffectCreateFollowPosition(GameLightDescriptor *descriptor, f32 *sourceX, f32 *sourceY, f32 *sourceZ, s8 payloadByteA,
                  u8 payloadByteB, u8 arg6, u8 arg7, u8 arg8, u8 arg9, u8 arg10,
                  u8 arg11, s32 extraSize, u8 arg13, s32 arg14) {
    s32 result;
    struct {
        f32 *field_0;
        f32 *field_4;
        f32 *field_8;
        s8 field_C;
        u8 field_D;
    } payload;
    s32 position[3];

    payload.field_0 = sourceX;
    payload.field_4 = sourceY;
    payload.field_8 = sourceZ;
    payload.field_C = payloadByteA;
    payload.field_D = payloadByteB;
    position[0] = (s32)*sourceX;
    position[1] = (s32)*sourceY;
    position[2] = (s32)*sourceZ;
    result = lightEffectCreate(descriptor, position, (s32)arg6, (s32)arg7,
                            (s32)arg8, (s32)arg9, (s32)arg10, (s32)arg11,
                            extraSize + 0x10, (s32)arg13, arg14);
    if (result != 0) {
        func_10022EC0((u8 *)result + 0x18, &payload, 0x10);
    }
    return result;
}
typedef s32 (*LightUpdateCallback)(void *);

extern LightUpdateCallback D_8008B36C[];

s32 lightUpdateFollowPosition(void *effect) {
    s32 result;
    s8 *handler;

    result = 1;
    handler = (s8 *)((u8 *)effect + 0x24);
    *(s16 *)((u8 *)*(void **)((u8 *)effect + 0x14) + 0xE) = (s16)(s32)**(f32 **)((u8 *)effect + 0x18);
    *(s16 *)((u8 *)*(void **)((u8 *)effect + 0x14) + 0x10) = (s16)(s32)**(f32 **)((u8 *)effect + 0x1C);
    *(s16 *)((u8 *)*(void **)((u8 *)effect + 0x14) + 0x12) = (s16)(s32)**(f32 **)((u8 *)effect + 0x20);
    if (*(s8 *)((u8 *)effect + 0x24) != -1) {
        return D_8008B36C[*handler](effect);
    }
    return result;
}
extern void (*D_8008B370[])(void *, void *, u8);

void lightFollowPositionHandleMessage(void *effect, void *message, u8 event) {
    u8 *handler;

    handler = (u8 *)effect + 0x25;
    if (D_8008B370[*(u8 *)((u8 *)effect + 0x25)] != 0) {
        D_8008B370[*handler](effect, message, event);
    }
}
extern f32 D_800A6964[];
extern f32 D_800A699C[];
extern f32 D_800A69D4[];
extern f32 D_800A6B00;

void *lightNodeCreatePulsePreset(s32 light, u8 tableIndex, u8 typeIndex, s16 lifetime, u8 flags,
                    s32 unused, u8 arg6, s32 arg7) {
    void *result;
    GameLightDescriptor descriptor;
    f32 values[4];

    if (tableIndex < 0) {
        return 0;
    }
    if (tableIndex >= 0xE) {
        return 0;
    }
    values[0] = D_800A6964[tableIndex];
    values[1] = D_800A699C[tableIndex];
    values[2] = randomUnitFloat() * D_800A6B00;
    values[3] = D_800A69D4[tableIndex];
    descriptor.flags = flags;
    descriptor.updateIndex = 1;
    descriptor.lifetime = lifetime;
    descriptor.typeIndex = typeIndex;
    result = lightNodeCreate(&descriptor, light, 0x10, arg6, arg7);
    if (result != 0) {
        func_10022EC0((u8 *)result + 0x18, values, 0x10);
    }
    return result;
}
f32 func_15047D60(f32);
extern f32 D_800A6B04;

s32 lightUpdatePulseOnce(void *effect) {
    f32 *state = (f32 *)((u8 *)effect + 0x18);
    f32 value;
    f32 angle;

    value = func_15047D60(state[2]);
    (*(u8 **)((u8 *)effect + 0x14))[0x2F] = (u32)(state[1] * value + state[0]);
    state[2] += state[3] * frameDelta;
    angle = wrapAngle(state[2]);
    state[2] = angle;
    if (D_800A6B04 < angle) {
        return 0;
    }
    return 1;
}
void lightNodeCreateTypeOnly(s32 light, u8 typeIndex, u8 arg2, s32 arg3) {
    GameLightDescriptor descriptor;

    descriptor.flags = 0;
    descriptor.updateIndex = -1;
    descriptor.lifetime = 0x12C;
    descriptor.typeIndex = typeIndex;
    lightNodeCreate(&descriptor, light, 0, arg2, arg3);
}
void *lightNodeCreateFromFields(s32 light, u8 flags, s8 updateIndex, s16 lifetime, u8 typeIndex,
                    s32 payloadSize, u8 arg6, s32 arg7) {
    GameLightDescriptor descriptor;

    descriptor.flags = flags;
    descriptor.updateIndex = updateIndex;
    descriptor.lifetime = lifetime;
    descriptor.typeIndex = typeIndex;
    return lightNodeCreate(&descriptor, light, payloadSize, arg6, arg7);
}
void lightWaveGetColor(s32, void *);
void lightWaveGetBlend(s32, f32 *);

s32 lightUpdateWaveIntensity(struct225 *effect) {
    struct227 *state;
    f32 vector[3];
    f32 wave;

    state = (struct227 *)&effect->unk18;
    lightWaveGetColor((s32)*(struct227 **)&effect->unk18, vector);
    lightWaveGetBlend((s32)*(struct227 **)state, &wave);
    effect->unk14->unk2F = state->unk4 + (state->unk8 * wave);
    return 1;
}
void lightHandleSwitchMessage(void *effect, s32 unused, u8 event) {
    if (event == 0x27) {
        *(s8 *)(*(u8 **)((u8 *)effect + 0x14) + 9) = 1;
        return;
    }
    if (event == 0x28) {
        *(s8 *)(*(u8 **)((u8 *)effect + 0x14) + 9) = 0;
    }
}
void lightHandleSwitchMessageInverted(void *effect, s32 unused, u8 event) {
    if (event == 0x27) {
        *(s8 *)(*(u8 **)((u8 *)effect + 0x14) + 9) = 0;
        return;
    }
    if (event == 0x28) {
        *(s8 *)(*(u8 **)((u8 *)effect + 0x14) + 9) = 1;
    }
}
extern f32 D_800A697C, D_800A69B4, D_800A69EC, D_800A6B08;

s32 lightEffectCreatePlacedObjectPulse(u8 actorId, u8 arg1, s32 arg2) {
    s32 effect;
    GameLightDescriptor descriptor;
    f32 values[4];
    s32 target;
    s32 position[3];

    target = (s32)placedObjectFindById(actorId);
    if (target == 0) {
        return 0;
    }
    values[0] = D_800A697C;
    values[1] = D_800A69B4;
    values[2] = randomUnitFloat() * D_800A6B08;
    values[3] = D_800A69EC;
    position[0] = *(s16 *)((u8 *)target + 0x10);
    position[1] = *(s16 *)((u8 *)target + 0x12);
    position[2] = *(s16 *)((u8 *)target + 0x14);
    descriptor.flags = 2;
    descriptor.updateIndex = 0x11;
    descriptor.lifetime = 0x12C;
    descriptor.typeIndex = 5;
    effect = lightEffectCreate(&descriptor, position, (s32)D_800A697C, 0, 0xFF, 0, 0xFF, 0, 0x14, arg1, arg2);
    if (effect != 0) {
        func_10022EC0((void *)(effect + 0x18), values, 0x10);
        func_10022EC0((void *)(effect + 0x28), &target, 4);
    }
    return effect;
}
typedef struct {
    u8 pad_0[0x6E];
    u8 field_6E;
} LightStateData;

typedef struct {
    u8 pad_0[0x28];
    LightStateData *field_28;
} LightState;

s32 lightUpdatePulse(s32);

s32 lightUpdatePlacedObjectPulse(s32 effect) {
    LightStateData *data;

    if (lightUpdatePulse(effect) == 0) {
        return 0;
    }
    data = ((LightState *)effect)->field_28;
    if (data->field_6E == 1) {
        return 0;
    }
    return 1;
}
extern u8 D_800A6A0C;
extern f32 D_800A6B0C;

s32 lightEffectCreateActorPulse(void *owner, u8 arg1, s32 arg2) {
    s32 effect;
    f32 values[4];

    values[0] = D_800A697C;
    values[1] = D_800A69B4;
    values[2] = randomUnitFloat() * D_800A6B0C;
    values[3] = D_800A69EC;
    effect = (s32)lightEffectCreateFollowActorJoint(owner, 1, &D_800A6A0C, 2, 0x12C, 0x64, 0, 0xFF, 0, 0xFF, 0, 0, 0x10, 1, arg1, arg2);
    if (effect != 0) {
        func_10022EC0((void *)(effect + 0x30), values, 0x10);
    }
    return effect;
}
s32 lightFollowIntensityPulse(s32 effect) {
    lightPulseStep(effect + 0x30, effect);
    return 1;
}
typedef struct LightMotionState {
    f32 base;
    f32 scale;
    f32 value;
    f32 velocity;
} LightMotionState;

typedef struct LightMotionOwner {
    u8 pad0[0x14];
    u8 *data;
} LightMotionOwner;

f32 func_15047D60(f32);

void lightPulseStep(s32 stateAddr, s32 ownerAddr) {
    LightMotionState *state;
    LightMotionOwner *owner;
    f32 factor;

    state = (LightMotionState *)stateAddr;
    owner = (LightMotionOwner *)ownerAddr;
    factor = func_15047D60(state->value);
    owner->data[0x2F] =
        (s8)(u32)(state->base + (state->scale * factor));
    state->value += state->velocity * frameDelta;
    state->value = wrapAngle(state->value);
}
typedef struct Light63DECState {
    f32 endpoint0;
    f32 endpoint1;
    f32 endpoint2;
    f32 target;
    f32 timer;
    f32 duration;
    f32 weight;
    f32 value;
} Light63DECState;

void lightFlickerStep(s32 effectAddr, s32 stateAddr) {
    Light63DECState *state = (Light63DECState *)stateAddr;
    f32 current;

    state->timer -= frameDelta;
    if (state->timer < 0.0f) {
        state->timer = randomUnitFloat() * state->duration;
        if (randomU32() & 3) {
            state->target = randomUnitFloat() *
                (state->endpoint0 - state->endpoint1) + state->endpoint1;
        } else {
            state->target = randomUnitFloat() *
                (state->endpoint2 - state->endpoint0) + state->endpoint0;
        }
    }
    state->value += (state->target - state->value) * state->weight;
    *(s8 *)((u8 *)*(void **)((u8 *)effectAddr + 0x14) + 0x2F) =
        (s8)(u32)state->value;
}
s32 lightFollowActorPosition(void *effect, void *link) {
    void *entity;

    entity = *(void **)link;
    if (*(s32 *)entity == 0) {
        return 0;
    }
    if (*(u8 *)((u8 *)entity + 4) == 0xFF) {
        return 0;
    }
    if (*(u8 *)((u8 *)link + 4) != *(u8 *)((u8 *)entity + 0x3B)) {
        return 0;
    }
    *(s16 *)(*(u8 **)((u8 *)effect + 0x14) + 0xE) = (s16) *(f32 *)((u8 *)entity + 0x14);
    *(s16 *)(*(u8 **)((u8 *)effect + 0x14) + 0x10) = (s16) *(f32 *)((u8 *)entity + 0x18);
    *(s16 *)(*(u8 **)((u8 *)effect + 0x14) + 0x12) = (s16) *(f32 *)((u8 *)entity + 0x1C);
    return 1;
}
extern void (*D_8008B374[])(void *, void *, u8);

typedef struct {
    u8 pad0[0x18];
    LightOwnerRecord link;
    u8 pad20[0xD];
    u8 handler;
} LightOwnerState;

void lightFollowActorJointHandleMessage(void *effect, void *message, u8 event) {
    void (*callback)(void *, void *, u8);
    LightOwnerRecord *link;

    link = &((LightOwnerState *)effect)->link;
    if (event == 0) {
        LightOwnerRecord *removed = message;
        LightActor *owner = removed->owner;

        if ((owner == link->owner) || (removed->type == link->type)) {
            effectNodeDestroy(effect);
        }
    } else if (event == 0x2D) {
        LightOwnerSwap *swap = message;

        if (link->owner == swap->from) {
            link->owner = swap->to;
            link->type = swap->toType;
        } else if (link->owner == swap->to) {
            link->owner = swap->from;
            link->type = swap->fromType;
        }
    } else {
        callback = D_8008B374[((LightOwnerState *)effect)->handler];
        if (callback != 0) {
            callback(effect, message, event);
        }
    }
}
typedef struct LightEffectState {
    u8 pad0[0x18];
    LightOwnerRecord owner_record;
    u8 pad20[0x1D];
    u8 handler;
} LightEffectState;

typedef struct LightEvent {
    u8 pad0[4];
    LightOwnerRecord *owner_record;
} LightEvent;

typedef struct LightOutput {
    u8 pad0[0xE];
    s16 field_E;
    s16 field_10;
    s16 field_12;
} LightOutput;

typedef struct LightObject {
    u8 pad0[0x14];
    LightOutput *output;
} LightObject;

typedef struct LightInput {
    u8 pad0[0xC];
    s32 field_C;
} LightInput;

void pointsTransformByRotationPositionPtrs(s32, void **, f32 **, s32);

void lightHandleOwnerDetached(void *effect, void *message, u8 event) {
    LightOwnerRecord *record;
    LightOwnerRecord *own = &((LightEffectState *)effect)->owner_record;
    LightActor *recordOwner;
    LightActor *owner;
    u8 recordType;
    u8 ownType;

    if (event == 0x29) {
        record = ((LightEvent *)message)->owner_record;
        recordOwner = record->owner;
        owner = own->owner;
        ownType = own->type;
        recordType = record->type;
        if (owner == recordOwner || ownType == recordType || owner->type == recordType) {
            effectNodeDestroy(effect);
        }
    }
}
extern void (*D_8008B37C[])(void *, void *, u8);

void lightActorRayHandleMessage(void *effect, void *message, u8 event) {
    void (*callback)(void *, void *, u8);
    LightOwnerRecord *link;

    link = &((LightEffectState *)effect)->owner_record;
    if (event == 0) {
        LightOwnerRecord *removed = message;
        LightActor *owner = removed->owner;

        if ((owner == link->owner) || (removed->type == link->type)) {
            effectNodeDestroy(effect);
        }
    } else if (event == 0x2D) {
        LightOwnerSwap *swap = message;

        if (link->owner == swap->from) {
            link->owner = swap->to;
            link->type = swap->toType;
        } else if (link->owner == swap->to) {
            link->owner = swap->from;
            link->type = swap->fromType;
        }
    } else {
        callback = D_8008B37C[((LightEffectState *)effect)->handler];
        if (callback != 0) {
            callback(effect, message, event);
        }
    }
}
void *lightNodeCreateFlash(s32 light, u8 arg1, u8 arg2, s32 arg3) {
    void *result;
    GameLightDescriptor descriptor;
    struct {
        f32 value;
        u8 selector;
        u8 pad[3];
    } payload;

    payload.value = 0.0f;
    payload.selector = arg1;
    descriptor.flags = 0;
    descriptor.updateIndex = 0x14;
    descriptor.lifetime = 0x12C;
    descriptor.typeIndex = 0x27;
    result = lightNodeCreate(&descriptor, light, 8, arg2, arg3);
    if (result != 0) {
        func_10022EC0((u8 *)result + 0x18, &payload, 8);
    }
    return result;
}
extern f32 D_800A6B10;

s32 lightUpdateFlashDecay(void *effect) {
    f32 value;

    *(s8 *)((u8 *)*(void **)((u8 *)effect + 0x14) + 0x2F) = (s8)(u32)*(f32 *)((u8 *)effect + 0x18);
    value = *(f32 *)((u8 *)effect + 0x18);
    *(f32 *)((u8 *)effect + 0x18) = value - (value * D_800A6B10);
    return 1;
}
void lightHandleFlashMessage(void *effect, void *message, u8 event) {
    void *state;

    state = (u8 *)effect + 0x18;
    if ((event == 0x33) &&
        (*(u8 *)((u8 *)message + 4) == *(u8 *)((u8 *)state + 4))) {
        *(f32 *)state = *(f32 *)message;
        *(u8 *)((u8 *)*(void **)((u8 *)effect + 0x14) + 5) = *(u8 *)((u8 *)message + 5);
        *(u8 *)((u8 *)*(void **)((u8 *)effect + 0x14) + 6) = *(u8 *)((u8 *)message + 6);
        *(u8 *)((u8 *)*(void **)((u8 *)effect + 0x14) + 7) = *(u8 *)((u8 *)message + 7);
    }
}
void lightActorRayHandleToggle(void *effect, u8 unused, u8 event) {
    u8 *state = (u8 *)effect + 0x18;

    if (event == 0x40) {
        state[0x24] |= 1;
    } else if (event == 0x41) {
        state[0x24] &= ~1;
    }
}
void lightFollowMatrixOffset(void *, void *);
s32 lightUpdateFollowMatrix(s32 effect) {
    lightFollowMatrixOffset((void *) effect, (void *) (effect + 0x18));
    return 1;
}
void lightFollowMatrixOffset(void *effect, void *state) {
    void *statePtr;
    f32 *outPtr;
    f32 output[3];

    statePtr = state;
    outPtr = output;
    pointsTransformByRotationPositionPtrs(((LightInput *)state)->field_C, &statePtr, &outPtr, 1);
    ((LightObject *)effect)->output->field_E = (s16)output[0];
    ((LightObject *)effect)->output->field_10 = (s16)output[1];
    ((LightObject *)effect)->output->field_12 = (s16)output[2];
}
void lightPositionTiltedOffset(void *arg0, void *arg1, f32 arg2, f32 arg3, f32 arg4);

s32 lightUpdateTiltedOffset(void *effect) {
    f32 scale;
    void *vector;

    vector = *(void **)((u8 *)effect + 0x20);
    scale = *(f32 *)((u8 *)effect + 0x1C);
    lightPositionTiltedOffset(effect, (u8 *)effect + 0x24, *(f32 *)((u8 *)effect + 0x18), *(f32 *)vector * scale, *(f32 *)((u8 *)vector + 8) * scale);
    return 1;
}
void func_150A8050(void *, f32, f32, f32);

void lightPositionTiltedOffset(void *effect, void *anchor, f32 height, f32 angleX, f32 angleZ) {
    f32 output[3];
    f32 matrix[16];

    func_150A8050(matrix, angleX, 0.0f, angleZ);
    matrix[12] = ((f32 *)anchor)[0];
    matrix[13] = ((f32 *)anchor)[1];
    matrix[14] = ((f32 *)anchor)[2];
    matrixTransformPoint(matrix, 0.0f, height, 0.0f, &output[0], &output[1], &output[2]);
    ((LightObject *)effect)->output->field_E = output[0];
    ((LightObject *)effect)->output->field_10 = output[1];
    ((LightObject *)effect)->output->field_12 = output[2];
}
extern u8 lightingOnDefaultColor[3];
extern u8 lightingOnLevelColor[3];
extern u8 lightingOffDefaultColor[3];
extern u8 *levelSettings;
extern s32 currentLevel;
extern u8 defaultLightColor[3];
extern s8 D_800DCDD0;
void func_1511172C(s32);

void func_151645C4(u8 enable) {
    D_800DCDD0 = enable;
    if (enable != 0) {
        switch (currentLevel) {
        case 0xB:
            func_1511172C(4);
            return;
        case 6:
            lightSetDisabledById(0xA, 1);
            func_1511172C(4);
        case 0x39:
            defaultLightColor[0] = lightingOnDefaultColor[0];
            defaultLightColor[1] = lightingOnDefaultColor[1];
            defaultLightColor[2] = lightingOnDefaultColor[2];
            levelSettings[5] = lightingOnLevelColor[0];
            levelSettings[6] = lightingOnLevelColor[1];
            levelSettings[7] = lightingOnLevelColor[2];
            return;
        case 7:
        case 0xC:
        default:
            return;
        }
    }
    switch (currentLevel) {
    case 6:
        lightSetDisabledById(0xA, 0);
    case 7:
    case 0xC:
    case 0x39:
        func_1511172C(6);
        defaultLightColor[0] = lightingOffDefaultColor[0];
        defaultLightColor[1] = lightingOffDefaultColor[1];
        defaultLightColor[2] = lightingOffDefaultColor[2];
        levelSettings[5] = 0xFF;
        levelSettings[6] = 0xFF;
        levelSettings[7] = 0xFF;
        return;
    case 0xB:
        func_1511172C(6);
        return;
    case 0x29:
        func_1511172C(1);
        return;
    default:
        return;
    }
}
