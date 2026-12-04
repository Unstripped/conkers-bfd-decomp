#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1BC650.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dense_pointer_families.md
 */

f32 randomUnitFloat();                                /* extern */
extern f32 frameDelta;
extern f32 D_800A7B68;
extern f32 D_800A7B6C;
extern f32 D_800A7B70;
extern s32 frameTicks;

typedef struct Game1BC650Interpolation {
    f32 high0, low0, target0;
    f32 split1, low1, high1, target1;
    s16 timer0, timer1;
    f32 high2, low2, target2;
    s16 timer2;
} Game1BC650Interpolation;

typedef struct Game1BC650InterpolationOwner {
    u8 pad0[0x24];
    s32 integer;
    u8 pad28[4];
    f32 scale, height;
    u8 pad34[0xDC];
    Game1BC650Interpolation state;
} Game1BC650InterpolationOwner;

s32 func_1518F1A0(Game1BC650InterpolationOwner *owner) {
    Game1BC650Interpolation *state = &owner->state;

    state->timer1 -= frameTicks;
    if (state->timer1 < 0) {
        state->timer1 = randomU32() % 6U;
        if (randomU32() & 3) {
            state->target1 = randomUnitFloat() * (state->split1 - state->low1) + state->low1;
        } else {
            state->target1 = randomUnitFloat() * (state->high1 - state->split1) + state->split1;
        }
    }
    owner->height += (state->target1 - owner->height) * D_800A7B68;
    state->timer0 -= frameTicks;
    if (state->timer0 < 0) {
        state->timer0 = randomU32() % 17U;
        state->target0 = randomUnitFloat() * (state->high0 - state->low0) + state->low0;
    }
    owner->scale += (state->target0 - owner->scale) * D_800A7B6C;
    state->timer2 -= frameTicks;
    if (state->timer2 < 0) {
        state->timer2 = randomU32() % 15U;
        state->target2 = randomUnitFloat() * (state->high2 - state->low2) + state->low2;
    }
    owner->integer += (s32)((state->target2 - owner->integer) * D_800A7B70);
    return 1;
}
extern f32 D_800A7B74;
extern f32 D_800A7B78;

s32 func_1518F384(Game1BC650InterpolationOwner *owner) {
    Game1BC650Interpolation *state = &owner->state;

    if (state->timer0 == 0) {
        state->target0 = randomUnitFloat() * (state->high0 - state->low0) + state->low0;
        state->timer0 = 1;
    }
    if (state->timer1 == 0) {
        state->target1 = randomUnitFloat() * (state->split1 - state->low1) + state->low1;
        state->timer1 = 1;
    }
    owner->height += (state->target1 - owner->height) * D_800A7B74;
    owner->scale += (state->target0 - owner->scale) * D_800A7B78;
    return 1;
}
extern void effectBroadcastMessage(s32 *arg0, s32 arg1, s32 arg2, u8 arg3);
typedef struct {
    s32 value;
} Game1BC650DispatchDescriptor;
extern Game1BC650DispatchDescriptor D_800A74D4;

void func_1518F45C(s32 message, u8 messageType) {
    Game1BC650DispatchDescriptor descriptor = D_800A74D4;

    effectBroadcastMessage(&descriptor.value, 1, message, messageType);
}
void effectOwnerLinkMessage(void *, u8, s32 *, u8 *, void *);

typedef struct Game1BC650LinkNode {
    u8 pad0[0x18];
    s32 linkTarget;
    u8 linkKind;
} Game1BC650LinkNode;

typedef struct Game1BC650LinkMessage {
    s32 target;
    u8 kind;
} Game1BC650LinkMessage;

void func_1518F49C(Game1BC650LinkNode *node, Game1BC650LinkMessage *message, u8 messageType) {
    s32 nodeTarget;
    s32 messageTarget;
    u8 nodeKind;
    u8 messageKind;

    effectOwnerLinkMessage(message, messageType, &node->linkTarget, &node->linkKind, node);
    if (messageType == 0x49) {
        nodeTarget = node->linkTarget;
        messageTarget = message->target;
        nodeKind = node->linkKind;
        messageKind = message->kind;
        if ((nodeTarget == messageTarget) || (nodeKind == messageKind)) {
            effectNodeDestroy(node);
        }
    }
}

/* Row of the per-kind effect tables (D_8008D630); the emitter copies it to the start of its data. */
typedef struct Game1BC650Record {
    f32 rate;
    f32 rateVariance;
    f32 burst;
    f32 burstVariance;
    f32 size[2];
    f32 sizeVariance[2];
    u8 variantBase;
    u8 variantRange;
    s16 lifeBase;
    s16 lifeRange;
    u8 pad26[2];
    s32 maxCount;
    u8 pad2C[0x18];
    s32 model;
    u8 flags;
    u8 pad49[3];
    f32 velocityZ;
} Game1BC650Record;

/* The effect node's own data, at 0x30 of the node. */
typedef struct Game1BC650EmitterData {
    f32 pending;
    Game1BC650Record record;
    s32 light;
    s8 updateCallback;
    s8 endCallback;
    u8 field5A;
    u8 pad5B;
} Game1BC650EmitterData;

typedef struct Game1BC650Emitter {
    u8 pad0;
    u8 row;
    u8 pad2[0xA];
    u8 fieldC;
    u8 padD[3];
    void *source;
    u8 pad14[0xC];
    s16 count;
    u8 pad22[0xE];
    Game1BC650EmitterData data;
} Game1BC650Emitter;

typedef struct Game1BC650Spawn {
    void *source;
    u8 owner;
    u8 pad5;
    s16 timer;
    s8 flags;
    s8 updateCallback;
    s8 enterCallback;
    s8 leaveCallback;
    s8 endCallback;
    s8 kind;
} Game1BC650Spawn;

typedef struct Game1BC650Source {
    u8 pad0[4];
    u8 id;
    u8 pad5[0x36];
    u8 owner;
    u8 pad3C[0x38];
    u8 flags;
    u8 pad75[0x15F];
    s32 transform;
} Game1BC650Source;

extern Game1BC650Record *D_8008D630[];
s32 func_1518FDC4(Game1BC650Source *, u8 *, u8);
s32 func_1518F5D0(Game1E2180Actor *, Game1BC650Record *, s16, s8, s8, s8, u8, s32, u8, s32);

s32 func_1518F51C(void *arg0, u8 variant, s16 duration, s8 updateCallback, s8 endCallback,
                  s8 lightIndex, u8 arg6, s32 extraSize, u8 arg8, s32 row) {
    Game1BC650Record *record;
    u8 index;

    if (arg0 == 0) {
        return 0;
    }
    if (func_1518FDC4(arg0, &index, variant) == 0) {
        return 0;
    }
    record = &D_8008D630[index][variant];
    return func_1518F5D0(arg0, record, duration, updateCallback, endCallback, lightIndex,
                         arg6, extraSize, arg8, row);
}

void *func_10022EC0(void *, const void *, u32);
s32 func_1519021C(void *, Game1E2180Actor *, u8, s16, u8, s32);
void resourceRefAcquire(s32);
void *func_151D2F00(void *, s32, u8, s32);

s32 func_1518F5D0(Game1E2180Actor *actor, Game1BC650Record *record, s16 duration,
                  s8 updateCallback, s8 endCallback, s8 lightIndex, u8 arg6,
                  s32 extraSize, u8 arg8, s32 row) {
    Game1BC650Spawn spawn;
    s8 enabled;
    Game1BC650EmitterData data;
    Game1BC650EmitterData *dest;
    Game1BC650Emitter *result;

    data.pending = 0.0f;
    data.record = *record;
    data.updateCallback = updateCallback;
    data.endCallback = endCallback;
    data.field5A = arg6;
    spawn.source = actor;
    spawn.owner = actor->field3B;
    if (duration == -1) {
        spawn.timer = 0x12C;
    } else {
        spawn.timer = duration;
    }
    if (duration == -1) {
        enabled = 0;
    } else {
        enabled = 1;
    }
    spawn.flags = enabled;
    spawn.updateCallback = 0;
    spawn.enterCallback = 0;
    spawn.leaveCallback = 0;
    spawn.endCallback = 0;
    spawn.kind = 1;
    result = func_151D2F00(&spawn, extraSize + 0x60, arg8, row);
    if (result != 0) {
        dest = &result->data;
        func_10022EC0(dest, &data, sizeof(*dest));
        if (lightIndex != -1) {
            dest->light = func_1519021C(result, actor, lightIndex, duration, arg8, row);
        } else {
            dest->light = 0;
        }
        resourceRefAcquire(dest->record.model);
        func_1000FA64(0x4D, (s16)(s32)actor->x, (s16)(s32)actor->y, (s16)(s32)actor->z,
                      0x3A98, 0x7D0, 0x320, func_1518E298, (s32)result, (s32)actor, 0, 0);
    }
    return (s32)result;
}
extern s32 (*D_8008D67C[])(void *);
extern void func_1518F8E0(Game1BC650Emitter *emitter);

s32 func_1518F7C4(Game1BC650Emitter *emitter) {
    Game1BC650EmitterData *data = &emitter->data;

    data->pending += (data->record.rate + (randomUnitFloat() * data->record.rateVariance)) * frameDelta;
    func_1518F8E0(emitter);
    if (data->updateCallback != -1) {
        return D_8008D67C[data->updateCallback](emitter);
    }
    return 1;
}
extern void (*D_8008D680[])(void);

void func_1518F858(Game1BC650Emitter *emitter) {
    s8 *callback = &emitter->data.endCallback;

    if (*callback != -1) {
        D_8008D680[*callback]();
    }
}
void func_1518F89C(Game1BC650Emitter *emitter) {
    Game1BC650EmitterData *data = &emitter->data;

    data->pending = data->record.burst + (data->record.burstVariance * randomUnitFloat());
    func_1518F8E0(emitter);
}
void matrixTransformOffset(f32 *, f32 *, s32);
void *func_1514B8E4(Vec3f *, f32 *, s16, u8, Vec3f *, f32, f32, f32,
                    u8, u8, u8, s32, u8, s16, s16, s32, u8, s32);
void *func_151D2BA4(void *, void *, s32, u8, s32);
extern Vec3f D_800A5480;
extern s16 D_800E0968[];
extern s32 D_800E0990[];

typedef struct Game1BC650ModelPoint {
    u8 bone;
    u8 pad1[3];
    Vec3f position;
} Game1BC650ModelPoint;

typedef struct {
    void *source;
    u8 owner;
    u8 pad5[3];
    Vec3f position;
    u8 frame;
    u8 pad15;
    s16 timer;
    u8 flags, updateCallback, endCallback, pad1B;
    s32 effect;
    void *parent;
} Game1BC650Motion;

void func_1518F8E0(Game1BC650Emitter *emitter) {
    Game1BC650Source *source;
    Game1BC650EmitterData *data;
    f32 sizes[2];
    Vec3f position;
    s32 model;
    Game1BC650ModelPoint *entry;
    void *effect;
    Game1BC650Motion motion;

    source = emitter->source;
    if (emitter->data.pending > 1.0f) {
        data = &emitter->data;
        if ((source->transform != 0) && ((source->flags & 15) != 15)) {
            do {
                if (emitter->count < data->record.maxCount) {
                    model = data->record.model;
                    entry = (Game1BC650ModelPoint *)D_800E0990[model] + randomU32() % (u16)D_800E0968[model];
                    sizes[0] = data->record.size[0] + data->record.sizeVariance[0] * randomUnitFloat();
                    sizes[1] = data->record.size[1] + data->record.sizeVariance[1] * randomUnitFloat();
                    matrixTransformOffset(&entry->position.x, &position.x, source->transform + (entry->bone << 6));
                    effect = func_1514B8E4(&position, sizes, -1,
                        data->record.variantBase + randomU32() % (u32)(data->record.variantRange + 1),
                        &D_800A5480, 0.0f, 1.0f, data->record.velocityZ,
                        0, 0x23, 0, (randomU32() & 1) ? 0x13 : 0x14, 1, 1, 255, 0,
                        emitter->fieldC, emitter->row);
                    if (effect != NULL) {
                        motion.source = source;
                        motion.owner = source->owner;
                        motion.position = entry->position;
                        motion.frame = entry->bone;
                        motion.timer = data->record.lifeBase + randomU32() % (u32)(data->record.lifeRange + 1);
                        motion.flags = 1;
                        if (data->record.flags & 1) {
                            motion.updateCallback = 1;
                        } else {
                            motion.updateCallback = 0;
                        }
                        motion.endCallback = 0;
                        motion.parent = emitter;
                        motion.effect = (s32)effect;
                        func_151D2BA4(&motion, &position, 0, emitter->fieldC, emitter->row);
                    }
                }
                data->pending -= 1.0f;
            } while (data->pending > 1.0f);
        } else {
            do {
                data->pending -= 1.0f;
            } while (data->pending > 1.0f);
        }
    }
}

extern void func_1514BE20(s32 arg0);

typedef struct Game1BC650Particle {
    u8 pad0[0x34];
    Vec3f position;
} Game1BC650Particle;

typedef struct Game1BC650MotionNode {
    u8 pad0[0x2C];
    Game1BC650Particle *particle;
    Game1BC650Emitter *parent;
    Vec3f result;
} Game1BC650MotionNode;

s32 func_1518FC04(Game1BC650MotionNode *motion, Vec3f *position) {
    Game1BC650Particle *particle;

    particle = motion->particle;
    particle->position = *position;
    func_1514BE20((s32)particle);
    return 1;
}

s32 func_1518FC44(Game1BC650MotionNode *motion, Vec3f *position) {
    Game1BC650Particle *particle;

    particle = motion->particle;
    particle->position = *position;
    func_1514BF50(particle);
    return 1;
}
void func_1518FC84(Game1BC650MotionNode *motion, f32 *position) {
    u8 *object;
    u8 *fields;
    u32 roll;
    u8 *settings;

    object = (u8 *)motion->particle;
    if (motion->parent == NULL) {
        effectNodeDestroy(object);
        return;
    }
    settings = (u8 *)motion->parent;
    *(f32 *)(object + 0x148) = *(f32 *)(settings + 0x60) * (position[0] - motion->result.x);
    *(f32 *)(object + 0x14C) = *(f32 *)(settings + 0x60) * (position[1] - motion->result.y);
    *(f32 *)(object + 0x150) = *(f32 *)(settings + 0x60) * (position[2] - motion->result.z);
    position = (f32 *)(object + 0x110); // FAKE: position param reused as the object+0x110 pointer (a fresh local moves fields' spill slot)
    fields = settings + 0x30;
    position[0x11] = *(f32 *)(fields + 0x34) + *(f32 *)(fields + 0x38) * randomUnitFloat();
    position[0x12] = *(f32 *)(fields + 0x3C);
    *(s16 *)(object + 0x6C) = *(s16 *)(fields + 0x40);
    *(s16 *)(object + 0x6E) = *(s16 *)(fields + 0x42);
    roll = randomU32();
    *(s16 *)(object + 0x1C) = *(s16 *)(fields + 0x44) + roll % (u32)(*(s16 *)(fields + 0x46) + 1);
    if (fields[0x4C] & 1) {
        object[0x70] = 0x21;
    } else {
        object[0x70] = 0x20;
    }
    object[0x71] = 0x24;
    *(s32 *)(object + 0x58) |= 0x8000001;
}

s32 func_1518FDC4(Game1BC650Source *source, u8 *index, u8 variant) {
    switch (source->id) {
    case MODEL_SHC_SOLDIER_DECORATED_UNIFORM:
    case MODEL_SHC_SOLDIER_DECORATED_UNIFORM_VARIANT:
        *index = 0xD;
        if (variant > 0) {
            return 0;
        }
        return 1;
    case MODEL_TEDIZ_BROAD_SHOULDERED_VARIANT:
        *index = 0xE;
        if (variant > 0) {
            return 0;
        }
        return 1;
    case MODEL_GREGG_THE_GRIM_REAPER_WITHOUT_ROBE:
        *index = 0xF;
        if (variant > 0) {
            return 0;
        }
        return 1;
    case MODEL_GREGG_THE_GRIM_REAPER_SCYTHE:
    case MODEL_GREGG_THE_GRIM_REAPER_HOODED:
        *index = 0x10;
        if (variant > 0) {
            return 0;
        }
        return 1;
    case MODEL_FANGY:
        *index = 0x11;
        if (variant > 0) {
            return 0;
        }
        return 1;
    case MODEL_CONKER_BLACK_OUTFIT:
        *index = 0x12;
        if (variant > 0) {
            return 0;
        }
        return 1;
    case MODEL_CONKER:
    case MODEL_CONKER_VARIANT_1:
    case MODEL_CONKER_VARIANT_2:
    case MODEL_CONKER_VARIANT_3:
    case MODEL_CONKER_VARIANT_4:
        *index = 0;
        if (variant > 0) {
            return 0;
        }
        return 1;
    case 0x49:
        *index = 1;
        if (variant > 0) {
            return 0;
        }
        return 1;
    case MODEL_SHC_SOLDIER:
        *index = 2;
        if (variant > 0) {
            return 0;
        }
        return 1;
    case 0x50:
        *index = 3;
        if (variant > 0) {
            return 0;
        }
        return 1;
    case MODEL_TEDIZ:
    case MODEL_TEDIZ_AMMUNITION_BELT:
    case MODEL_TEDIZ_VARIANT_1:
    case MODEL_TEDIZ_VARIANT_2:
    case MODEL_TEDIZ_VARIANT_3:
        *index = 4;
        if (variant > 0) {
            return 0;
        }
        return 1;
    case MODEL_SHC_SOLDIER_VARIANT:
        *index = 5;
        if (variant > 0) {
            return 0;
        }
        return 1;
    case MODEL_WEASEL_GUARD_TALL_VARIANT:
    case MODEL_WEASEL_GUARD_SHORT_SHIELD_VARIANT:
    case MODEL_WISE_GUY:
    case MODEL_WEASEL_BLACK_HELMET_AND_UNIFORM:
    case 0x99:
        *index = 6;
        if (variant > 0) {
            return 0;
        }
        return 1;
    case MODEL_UGA_BUGA_BLUE_HEADGEAR:
        *index = 7;
        if (variant > 0) {
            return 0;
        }
        return 1;
    case MODEL_UGA_BUGA:
    case MODEL_SURF_PUNK_SUNGLASSES:
        *index = 8;
        if (variant > 0) {
            return 0;
        }
        return 1;
    case MODEL_VILLAGER_BROWN_HAT:
        *index = 9;
        if (variant > 0) {
            return 0;
        }
        return 1;
    case MODEL_VILLAGER_STRIPED_BONNET:
        *index = 0xA;
        if (variant > 0) {
            return 0;
        }
        return 1;
    case MODEL_ZOMBIE_DARK_SUIT:
        *index = 0xB;
        if (variant > 0) {
            return 0;
        }
        return 1;
    case MODEL_ZOMBIE_PURPLE_DRESS:
        *index = 0xC;
        if (variant > 0) {
            return 0;
        }
        return 1;
    default:
        return 0;
    }
}

extern u8 D_800A7AC8;
extern u8 D_800A7ACC;
extern u8 D_800A7AD0;
extern u8 D_800A7AD4;
extern u8 D_800A7AD8;
extern u8 D_800A7ADC;
extern u8 D_800A7AE0;
extern u8 D_800A7AE4;
extern u8 D_800A7AE8;
extern u8 D_800A7AEC;
extern u8 D_800A7AF0;
extern u8 D_800A7AF4;
extern u8 D_800A7AF8;
extern u8 D_800A7AFC;
extern u8 D_800A7B00;
extern u8 D_800A7B04;
extern u8 D_800A7B08;
extern u8 D_800A7B0C;
extern u8 D_800A7B10;

u8 *func_1519003C(Game1BC650Source *source, s32 *found) {
    u8 *entry;

    switch (source->id) {
    case MODEL_SHC_SOLDIER_DECORATED_UNIFORM:
    case MODEL_SHC_SOLDIER_DECORATED_UNIFORM_VARIANT:
        entry = &D_800A7AFC;
        *found = 1;
        break;
    case MODEL_TEDIZ_BROAD_SHOULDERED_VARIANT:
        entry = &D_800A7B00;
        *found = 1;
        break;
    case MODEL_GREGG_THE_GRIM_REAPER_WITHOUT_ROBE:
        entry = &D_800A7B04;
        *found = 1;
        break;
    case MODEL_GREGG_THE_GRIM_REAPER_SCYTHE:
    case MODEL_GREGG_THE_GRIM_REAPER_HOODED:
        entry = &D_800A7B08;
        *found = 1;
        break;
    case MODEL_FANGY:
        entry = &D_800A7B0C;
        *found = 1;
        break;
    case MODEL_CONKER_BLACK_OUTFIT:
        entry = &D_800A7B10;
        *found = 1;
        break;
    case MODEL_CONKER:
    case MODEL_CONKER_VARIANT_1:
    case MODEL_CONKER_VARIANT_2:
    case MODEL_CONKER_VARIANT_3:
    case MODEL_CONKER_VARIANT_4:
        entry = &D_800A7AC8;
        *found = 1;
        break;
    case 0x49:
        entry = &D_800A7ACC;
        *found = 1;
        break;
    case MODEL_SHC_SOLDIER:
        entry = &D_800A7AD0;
        *found = 1;
        break;
    case 0x50:
        entry = &D_800A7AD4;
        *found = 1;
        break;
    case MODEL_TEDIZ_VARIANT_2:
        entry = &D_800A7AD8;
        *found = 1;
        break;
    case MODEL_SHC_SOLDIER_VARIANT:
        entry = &D_800A7ADC;
        *found = 1;
        break;
    case MODEL_WEASEL_GUARD_TALL_VARIANT:
    case MODEL_WEASEL_GUARD_SHORT_SHIELD_VARIANT:
    case MODEL_WISE_GUY:
    case MODEL_WEASEL_BLACK_HELMET_AND_UNIFORM:
    case 0x99:
        entry = &D_800A7AE0;
        *found = 1;
        break;
    case MODEL_UGA_BUGA_BLUE_HEADGEAR:
        entry = &D_800A7AE4;
        *found = 1;
        break;
    case MODEL_UGA_BUGA:
    case MODEL_SURF_PUNK_SUNGLASSES:
        entry = &D_800A7AE8;
        *found = 1;
        break;
    case MODEL_VILLAGER_BROWN_HAT:
        entry = &D_800A7AEC;
        *found = 1;
        break;
    case MODEL_VILLAGER_STRIPED_BONNET:
        entry = &D_800A7AF0;
        *found = 1;
        break;
    case MODEL_ZOMBIE_DARK_SUIT:
        entry = &D_800A7AF4;
        *found = 1;
        break;
    case MODEL_ZOMBIE_PURPLE_DRESS:
        entry = &D_800A7AF8;
        *found = 1;
        break;
    default:
        entry = 0;
        *found = 0;
        break;
    }
    return entry;
}

typedef struct Game19021CLocals {
    s32 position[3];
    void *source;
    f32 values[8];
    void *node;
    u8 color;
    u8 pad35[3];
    GameLightDescriptor descriptor;
    u8 pad3E[6];
} Game19021CLocals;

s32 lightEffectCreate(GameLightDescriptor *, s32 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern f32 lightFlickerCommonEndAlphas[];
extern f32 lightFlickerPivotAlphas[];
extern f32 lightFlickerRareEndAlphas[];
extern f32 D_800A8004;

s32 func_1519021C(void *owner, Game1E2180Actor *actor, u8 lightIndex, s16 duration, u8 arg4,
                  s32 arg5) {
    Game19021CLocals locals;
    s32 result;

    if (lightIndex >= 0x18) {
        return 0;
    }
    locals.source = owner;
    locals.values[0] = lightFlickerPivotAlphas[lightIndex];
    locals.values[1] = lightFlickerCommonEndAlphas[lightIndex];
    locals.values[2] = lightFlickerRareEndAlphas[lightIndex];
    locals.values[3] = 1.0f;
    locals.values[4] = 0.0f;
    locals.values[5] = 5.0f;
    locals.values[6] = D_800A8004;
    locals.values[7] = 0.0f;
    locals.descriptor.flags = (duration == -1 ? 0 : 1) | 2;
    locals.descriptor.updateIndex = 0x12;
    locals.descriptor.lifetime = duration == -1 ? 0x12C : duration;
    locals.descriptor.typeIndex = 0x25;
    locals.node = actor;
    locals.color = actor->field3B;
    locals.position[0] = (s32)actor->x;
    locals.position[1] = (s32)actor->y;
    locals.position[2] = (s32)actor->z;
    result = lightEffectCreate(&locals.descriptor, locals.position,
                               0, 0xFF, 0xD1, 0, 0xFF, 0, 0x30, arg4, arg5);
    if (result != 0) {
        func_10022EC0((u8 *)result + 0x18, &locals.node, 8);
        func_10022EC0((u8 *)result + 0x20, locals.values, 0x20);
        func_10022EC0((u8 *)result + 0x40, &locals.source, 4);
    }
    return result;
}
