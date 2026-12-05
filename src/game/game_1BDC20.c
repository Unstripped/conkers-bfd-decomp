#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1BDC20.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_owner_particle_lifecycle.md
 */

void *func_10022EC0(void *, const void *, u32);
void func_100226F0(void *, s32);
void func_15191B8C(void *, u8);
u8 func_151D8E20(void);

void *func_15190770(void *arg0, s32 extraSize, u8 arg2, s32 arg3) {
    void *result;
    struct {
        void *field_0;
        u8 field_4;
    } data;

    data.field_0 = *(void **)arg0;
    data.field_4 = *(u8 *)((u8 *)*(void **)arg0 + 0x3B);
    func_15191B8C(&data, 0xE);
    result = func_15167A68(0x20, arg3, extraSize + 0x300, 1, arg2, 1);
    if (result == 0) {
        return 0;
    }
    func_10022EC0((u8 *)result + 0x10, arg0, 0xC);
    *(void **)((u8 *)result + 0x24) = (u8 *)result + 0x30;
    *(void **)((u8 *)result + 0x28) = (u8 *)result + 0x300;
    *(s32 *)((u8 *)result + 0x20) = 0;
    *(f32 *)((u8 *)result + 0x1C) = 0.0f;
    func_100226F0((u8 *)result + 0x30, 0x2D0);
    *(u8 *)((u8 *)result + 0x2C) = func_151D8E20();
    return result;
}
void func_15191400(u8 *);
void func_15190840(void *effect) {
    func_15191400(effect);
    effectNodeDestroyDefault(effect);
}

void func_1519086C(void *effect) {
    func_15191400(effect);
    effectNodeFree(effect);
}

typedef struct D9AJPair {
    f32 a;
    f32 b;
} D9AJPair;

typedef struct D9AJDelay {
    s16 base;
    s16 range;
    D9AJPair spreadA;
    D9AJPair spreadB;
} D9AJDelay;

typedef struct D9AJAnchor {
    Vec3f offset;
    u8 matrix;
    u8 padD[3];
} D9AJAnchor;

typedef struct D9AJEmitterType {
    /* 0x00 */ u8 delayIndex;
    /* 0x04 */ s32 count;
    /* 0x08 */ D9AJAnchor *anchors;
    /* 0x0C */ f32 rate;
    /* 0x10 */ s32 max;
    /* 0x14 */ s16 base;
    /* 0x16 */ s16 range;
} D9AJEmitterType;

typedef struct D9AJSlot {
    struct D9AJParticle *particle;
    s32 timer;
    struct D9AJSlot *next;
} D9AJSlot;

typedef struct D9AJEmitter {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ struct127 *owner;
    /* 0x14 */ u8 ownerId;
    /* 0x15 */ u8 pad15;
    /* 0x16 */ s16 timer;
    /* 0x18 */ u8 flags;
    /* 0x19 */ u8 pad19;
    /* 0x1A */ u8 type;
    /* 0x1C */ f32 accum;
    /* 0x20 */ s32 count;
    /* 0x24 */ D9AJSlot *slots;
    /* 0x28 */ u8 pad28[4];
    /* 0x2C */ u8 colorIndex;
} D9AJEmitter;

typedef struct D9AJParticleState {
    /* 0x00 */ f32 velocity[3];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ u8 delayIndex;
    /* 0x21 */ u8 unk21;
    /* 0x22 */ u8 unk22;
    /* 0x23 */ u8 unk23;
    /* 0x24 */ u8 unk24;
    /* 0x28 */ D9AJPair spreadA;
    /* 0x30 */ D9AJPair spreadB;
    /* 0x38 */ u8 hit[0x24];
    /* 0x5C */ u8 colorIndex;
} D9AJParticleState;

typedef struct D9AJQuadDesc {
    /* 0x00 */ u8 colorIndex;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ u8 unk10;
    /* 0x11 */ u8 unk11;
    /* 0x12 */ u8 unk12;
    /* 0x13 */ u8 unk13;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ Vec3f position;
    /* 0x28 */ Vec3f origin;
    /* 0x34 */ f32 scale[3];
    /* 0x40 */ s32 unk40;
    /* 0x44 */ u8 unk44;
    /* 0x45 */ u8 unk45;
} D9AJQuadDesc;

typedef struct D9AJParticle {
    /* 0x000 */ u8 pad0[0x1C];
    /* 0x01C */ s16 delay;
    /* 0x01E */ u8 pad1E[0x16];
    /* 0x034 */ Vec3f position;
    /* 0x040 */ Vec3f previous;
    /* 0x04C */ u8 pad4C[0xC];
    /* 0x058 */ s32 flags;
    /* 0x05C */ u8 pad5C[0xB4];
    /* 0x110 */ D9AJParticleState state;
} D9AJParticle;

extern s32 frameTicks;
extern f32 D_800A8018, frameDeltaInverse;
extern u8 D_800A9D40[];
extern f32 frameDelta, D_800A801C, D_800A8020;
extern D9AJEmitterType D_8008FA70[];
extern u8 D_800AB310[];
extern u8 D_800AB404[];
void matrixTransformOffset(f32 *, f32 *, s32);
void collisionHitFromState(void *, void *);
void *effectQuadCreateDefaultColors(void *, u8, u8, u8, u8, u8, s32, u8, s32);

void func_15190898(D9AJEmitter *effect) {
    D9AJEmitter *self;
    u8 destroy;
    struct127 *owner;
    D9AJEmitterType *type;
    D9AJSlot *slot;
    D9AJSlot *prev;
    D9AJSlot *first;
    s32 i;
    u32 free;
    u32 count;
    D9AJDelay *delay;
    D9AJParticle *particle;
    s16 duration;
    u8 timed;
    D9AJDelay *spawnDelay;
    s32 pad[2];

    self = effect;
    destroy = 0;
    if (effect->flags & 1) {
        effect->timer -= frameTicks;
        if (effect->timer < 0) {
            destroy = 1;
        }
    }
    if (!destroy) {
        owner = effect->owner;
        if (owner->interaction_state == 0 || owner->unique_id != effect->ownerId) {
            destroy = 1;
        }
    }
    if (!destroy) {
        if (effect->owner->matrices != NULL) {
            type = &D_8008FA70[effect->type];
            prev = NULL;
            first = NULL;
            count = 0;
            for (i = 0, slot = effect->slots; i < type->count; i++, slot++) {
                if (slot->particle != NULL) {
                    slot->particle->previous = slot->particle->position;
                    matrixTransformOffset(&type->anchors[i].offset.x, &slot->particle->position.x,
                                          type->anchors[i].matrix * 64 + (s32)effect->owner->matrices);
                    slot->timer -= frameTicks;
                    if (slot->timer < 0) {
                        D9AJParticleState *st;
                        f32 velocityX;
                        f32 velocityZ;

                        st = &slot->particle->state;
                        delay = (D9AJDelay *)&D_800A9D40[st->delayIndex * 0x14];
                        velocityX = (slot->particle->position.x - slot->particle->previous.x) * frameDeltaInverse;
                        velocityZ = (slot->particle->position.z - slot->particle->previous.z) * frameDeltaInverse;
                        st->velocity[1] = 0.0f;
                        st->velocity[0] = velocityX;
                        st->velocity[2] = velocityZ;
                        effectGeneratedQuadSetCallbacks(slot->particle, 0xD, 0x12, 0, 0xD);
                        free = 1;
                        slot->particle->delay = (randomU32() % (u32)(delay->range + 1)) + delay->base;
                        slot->particle->flags |= 1;
                        slot->particle = NULL;
                        effect->count--;
                    } else {
                        free = 0;
                    }
                } else {
                    free = 1;
                }
                if (free) {
                    count++;
                    if (first == NULL) {
                        first = slot;
                    }
                    slot->next = prev;
                    prev = slot;
                }
            }
            if (count != 0) {
                effect->accum += type->rate * frameDelta;
                if (1.0f < effect->accum) {
                    D9AJQuadDesc quad;
                    D9AJParticleState state;
                    s32 pad2[2];

                    spawnDelay = (D9AJDelay *)&D_800A9D40[type->delayIndex * 0x14];
                    first->next = prev;
                    state.velocity[0] = 0.0f;
                    state.velocity[1] = 0.0f;
                    state.velocity[2] = 0.0f;
                    state.unk10 = 0.2f;
                    state.unk14 = 0xF;
                    state.unk16 = 0x11;
                    state.unk18 = 0.0f;
                    state.unk1C = 0.2f;
                    state.unkC = -1.0f;
                    state.delayIndex = type->delayIndex;
                    collisionHitFromState(state.hit, effect->owner);
                    state.colorIndex = effect->colorIndex;
                    quad.colorIndex = D_800AB310[effect->colorIndex];
                    quad.unk2 = 0x1001;
                    quad.unk4 = 0x12C;
                    quad.unk8 = 0;
                    quad.unkC = 0;
                    quad.unk10 = 0;
                    quad.unk11 = 0;
                    quad.unk12 = 0;
                    quad.unk13 = 0xFF;
                    quad.origin.x = 0.0f;
                    quad.origin.y = 0.0f;
                    quad.origin.z = 0.0f;
                    quad.unk40 = 0;
                    quad.unk45 = 0xFF;
                    quad.scale[0] = 1.0f;
                    quad.scale[1] = 1.0f;
                    quad.scale[2] = 1.0f;
                    state.unk21 = 0;
                    state.unk22 = 0;
                    do {
                        u32 skip;
                        s32 index;
                        D9AJParticle *result;

                        skip = randomU32() % count;
                        while (skip--) {
                            first = prev;
                            prev = prev->next;
                        }
                        index = prev - effect->slots;
                        quad.unk44 = (randomU32() % 101) + 100;
                        quad.unk14 = 0.0f;
                        quad.unk18 = 0.0f;
                        state.spreadA = spawnDelay->spreadA;
                        state.spreadB = spawnDelay->spreadB;
                        state.unk23 = (randomU32() % 5) + 4;
                        state.unk24 = (randomU32() % 5) + 4;
                        matrixTransformOffset(&type->anchors[index].offset.x, &quad.position.x,
                                              type->anchors[index].matrix * 64 + (s32)effect->owner->matrices);
                        quad.origin = quad.position;
                        if (effect->owner->groundY < quad.position.y - state.spreadA.b - state.spreadB.b) {
                            result = effectQuadCreateDefaultColors(&quad, 12, 0, 0, 0xD,
                                                                   ((randomU32() % 1) ? 1 : 0) |
                                                                       (D_800AB404[effect->colorIndex] ? 0 : 2),
                                                                   0x60, 0xFF, 0);
                            prev->particle = result;
                            if (result != NULL) {
                                func_10022EC0(&result->state, &state, 0x60);
                                prev->timer = (randomU32() % (u32)(type->range + 1)) + type->base;
                                prev = prev->next;
                                count--;
                                first->next = prev;
                                effect->count++;
                            }
                        }
                        effect->accum -= 1.0f;
                    } while (1.0f < effect->accum && count != 0 && self->count < type->max);
                }
            }
        } else {
            destroy = 1;
            if (effect->flags & 1) {
                timed = 1;
                duration = effect->timer;
            } else {
                timed = 0;
                duration = 0x12C;
            }
            particle = effectTimedCreateNoDraw(duration, -1, 0xD, timed, 8, 0xC, 0xFF, 0);
            if (particle != NULL) {
                func_10022EC0((u8 *)particle + 0x28, &effect->owner, 0xC);
            }
        }
    }
    if (destroy) {
        effectNodeDestroy(effect);
    }
}
/* Call context: byteAngleSin: unique active project prototype */

s32 func_15190F9C(u8 *effect) {
    u8 angle;
    f32 second;
    f32 first;
    u8 *state = effect + 0x110;

    effect[0x131] += *(s8 *)(effect + 0x133) * frameTicks;
    effect[0x132] += *(s8 *)(effect + 0x134) * frameTicks;
    angle = effect[0x131] - 0x40;
    first = byteAngleSin(angle);
    second = byteAngleSin(state[0x22] - 0x40);
    *(f32 *)(effect + 0x2C) += ((*(f32 *)(state + 0x28) + *(f32 *)(state + 0x30) * first) - *(f32 *)(effect + 0x2C)) * 0.5f;
    *(f32 *)(effect + 0x30) += ((*(f32 *)(state + 0x2C) + *(f32 *)(state + 0x34) * second) - *(f32 *)(effect + 0x30)) * 0.5f;
    return 1;
}
void doubleBufferAcquire(void *, s16, s32, void **, u8 *);
f32 func_15047C00(f32);
f32 func_15047D60(f32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
extern u8 cameraAngleSine[], cameraAngleCosine[];

void *func_1519108C(u8 *effect, s16 viewIndex) {
    void *vertices;
    void *base;
    f32 cosine;
    f32 sine;
    f32 widthCos;
    f32 heightCos;
    f32 heightSin;
    f32 widthSin;
    f32 neg;
    f32 x;
    f32 sign;
    f32 angle;
    u8 fresh;

    doubleBufferAcquire(effect + 0x100, viewIndex, 0x40, &vertices, &fresh);
    base = vertices;
    if (vertices != 0) {
        if (fresh != 0) {
            func_10022EC0(((void **)(effect + 0x100))[viewIndex], effect + 0xC0, 0x40U);
            func_10022EC0(((u8 **)(effect + 0x100))[viewIndex] + 0x40, effect + 0xC0, 0x40U);
        }
    } else {
        return 0;
    }
    sign = -1.0f;
    x = (*(f32 *)(cameraAngleCosine + viewIndex * 4) * (*(f32 *)(effect + 0x40) - *(f32 *)(effect + 0x34)) -
         (*(f32 *)(effect + 0x48) - *(f32 *)(effect + 0x3C)) * *(f32 *)(cameraAngleSine + viewIndex * 4)) * frameDeltaInverse;
    if (x < 0.0f) {
        sign = 1.0f;
        x = -x;
    }
    angle = *(f32 *)(effect + 0x12C) * sqrtf(x);
    if (D_800A8018 < angle) angle = D_800A8018;
    angle *= sign;
    sine = func_15047D60(angle);
    cosine = func_15047C00(angle);
    widthCos = *(f32 *)(effect + 0x2C) * cosine;
    widthSin = *(f32 *)(effect + 0x2C) * sine;
    heightCos = *(f32 *)(effect + 0x30) * cosine;
    heightSin = *(f32 *)(effect + 0x30) * sine;
    neg = -widthCos;
    *(s16 *)vertices = (s32)(*(f32 *)(effect + 0x34) + *(f32 *)(cameraAngleCosine + viewIndex * 4) * neg);
    *(s16 *)((u8 *)vertices + 2) = (s32)(*(f32 *)(effect + 0x38) + widthSin);
    *(s16 *)((u8 *)vertices + 4) = (s32)(*(f32 *)(effect + 0x3C) - *(f32 *)(cameraAngleSine + viewIndex * 4) * neg);
    *(s16 *)((u8 *)vertices + 6) = 0;
    *(s16 *)((u8 *)vertices + 0x10) = (s32)(*(f32 *)(effect + 0x34) + *(f32 *)(cameraAngleCosine + viewIndex * 4) * widthCos);
    *(s16 *)((u8 *)vertices + 0x12) = (s32)(*(f32 *)(effect + 0x38) - widthSin);
    *(s16 *)((u8 *)vertices + 0x14) = (s32)(*(f32 *)(effect + 0x3C) - *(f32 *)(cameraAngleSine + viewIndex * 4) * widthCos);
    *(s16 *)((u8 *)vertices + 0x16) = 0;
    *(s16 *)((u8 *)vertices + 0x20) = (s32)(*(f32 *)(effect + 0x34) + *(f32 *)(cameraAngleCosine + viewIndex * 4) * (widthCos - heightSin));
    *(s16 *)((u8 *)vertices + 0x22) = (s32)(*(f32 *)(effect + 0x38) - widthSin - heightCos);
    *(s16 *)((u8 *)vertices + 0x24) = (s32)(*(f32 *)(effect + 0x3C) - *(f32 *)(cameraAngleSine + viewIndex * 4) * (widthCos - heightSin));
    *(s16 *)((u8 *)vertices + 0x26) = 0;
    *(s16 *)((u8 *)vertices + 0x30) = (s32)(*(f32 *)(effect + 0x34) + *(f32 *)(cameraAngleCosine + viewIndex * 4) * -(widthCos + heightSin));
    *(s16 *)((u8 *)vertices + 0x32) = (s32)(*(f32 *)(effect + 0x38) + widthSin - heightCos);
    *(s16 *)((u8 *)vertices + 0x34) = (s32)(*(f32 *)(effect + 0x3C) - *(f32 *)(cameraAngleSine + viewIndex * 4) * -(widthCos + heightSin));
    *(s16 *)((u8 *)vertices + 0x36) = 0;
    return base;
}

typedef struct {
    s16 base;
    s16 range;
    u8 pad4[0x10];
} Game1BDC20Delay;
void func_15191400(u8 *effect) {
    s32 i;
    u8 **entry;
    Game1BDC20Delay *delay;
    u8 *state;

    *(f32 *)(effect + 0x1C) = 0.0f;
    *(s32 *)(effect + 0x20) = 0;
    entry = *(u8 ***)(effect + 0x24);
    for (i = 0; i < 0x3C; i++, entry += 3) {
        state = *entry + 0x110;
        if (*entry != 0) {
            *(f32 *)(state) = 0.0f;
            *(f32 *)(state + 4) = 0.0f;
            *(f32 *)(state + 8) = 0.0f;
            delay = (Game1BDC20Delay *)&D_800A9D40[state[0x20] * 0x14];
            effectGeneratedQuadSetCallbacks(*entry, 0xD, 0x12, 0, 0xD);
            *(s16 *)(*entry + 0x1C) = (randomU32() % (u32)(delay->range + 1)) + delay->base;
            *(s32 *)(*entry + 0x58) |= 1;
        }
    }
    func_100226F0(*(void **)(effect + 0x24), 0x2D0);
}
s32 func_1514672C(f32 *);
s32 collisionFindGround(f32 *, u16, f32, void *);
void func_151DBCBC(u8, f32, s16, s32, f32 *, u8, s32);
void particleSplatSpawn(u8, f32, s32, s32, f32 *, s32, s32, s32, s32, s32, s32);

s32 func_15191520(u8 *arg0) {
    f32 dX;
    f32 dZ;
    f32 dY;
    u8 *motion;
    s8 alive;
    f32 oldY;
    f32 prevZ;
    f32 prevX;

    oldY = *(f32 *)(arg0 + 0x38);
    motion = arg0 + 0x110;
    prevX = *(f32 *)motion;
    prevZ = *(f32 *)(motion + 8);
    alive = 1;
    *(f32 *)motion *= *(f32 *)(motion + 0x10) * frameDelta;
    *(f32 *)(motion + 8) *= *(f32 *)(motion + 0x10) * frameDelta;
    dX = (*(f32 *)motion + prevX) * 0.5f * frameDelta;
    dY = *(f32 *)(motion + 0xC) * frameDelta * frameDelta * 0.5f + *(f32 *)(motion + 4) * frameDelta;
    dZ = (*(f32 *)(motion + 8) + prevZ) * 0.5f * frameDelta;
    *(f32 *)(motion + 4) += *(f32 *)(motion + 0xC) * frameDelta;
    *(f32 *)(arg0 + 0x34) += dX;
    *(f32 *)(arg0 + 0x38) += dY;
    *(f32 *)(arg0 + 0x3C) += dZ;
    *(f32 *)(arg0 + 0x40) += dX;
    *(f32 *)(arg0 + 0x44) += dY;
    *(f32 *)(arg0 + 0x48) += dZ;
    *(f32 *)(arg0 + 0x40) = (*(f32 *)(arg0 + 0x40) - *(f32 *)(arg0 + 0x34)) * *(f32 *)(motion + 0x18) + *(f32 *)(arg0 + 0x34);
    *(f32 *)(arg0 + 0x44) = (*(f32 *)(arg0 + 0x44) - *(f32 *)(arg0 + 0x38)) * *(f32 *)(motion + 0x18) + *(f32 *)(arg0 + 0x38);
    *(f32 *)(arg0 + 0x48) = (*(f32 *)(arg0 + 0x48) - *(f32 *)(arg0 + 0x3C)) * *(f32 *)(motion + 0x18) + *(f32 *)(arg0 + 0x3C);
    {
        f32 position[3];

        position[0] = *(f32 *)(arg0 + 0x34);
        position[1] = oldY - *(f32 *)(arg0 + 0x30);
        position[2] = *(f32 *)(arg0 + 0x3C);
        if (func_1514672C(position) == 0) {
            return 0;
        }
        if (collisionFindGround(position, 0, *(f32 *)(arg0 + 0x38) - *(f32 *)(arg0 + 0x30), motion + 0x38) != 0) {
            position[1] = *(f32 *)(motion + 0x38);
            if (motion[0x55] == 3) {
                func_151DBCBC(motion[0x5C], *(f32 *)(arg0 + 0x30) * *(f32 *)(arg0 + 0x2C) * 0.25f, arg0[0x5C],
                              (s32)(motion + 0x3C), position, arg0[0xC], arg0[1]);
            } else if (randomU32() & 1) {
                particleSplatSpawn(motion[0x5C], *(f32 *)(arg0 + 0x30) * *(f32 *)(arg0 + 0x2C) * D_800A801C, arg0[0x5C],
                                   (s32)(motion + 0x3C), position, randomU32() % 41U + 0x50, 1, 1, 0, arg0[0xC],
                                   arg0[1]);
            } else {
                func_151DAB58(motion[0x5C], *(f32 *)(arg0 + 0x30) * *(f32 *)(arg0 + 0x2C) * D_800A8020, arg0[0x5C],
                              position, 1, arg0[0xC], arg0[1]);
            }
            alive = 0;
        }
    }
    return alive;
}
s32 func_1519187C(void *effect) {
    s16 temp_v0;
    s32 temp_lo;

    temp_v0 = *(s16 *)((u8 *)effect + 0x1C);
    if (temp_v0 < *(s16 *)((u8 *)effect + 0x124)) {
        temp_lo = temp_v0;
        temp_lo *= *(s16 *)((u8 *)effect + 0x126);
        if (temp_lo < (s32) *(u8 *)((u8 *)effect + 0x5C)) {
            *(u8 *)((u8 *)effect + 0x5C) = (u8) temp_lo;
        }
    }
    return 1;
}

void func_151918BC(void *effect) {
    u8 *actor;
    u8 *link;
    u8 done;

    link = (u8 *)effect + 0x28;
    actor = *(u8 **)link;
    done = 0;
    if (*(s32 *)actor == 0) {
        done = 1;
    } else if (link[4] != actor[0x3B]) {
        done = 1;
    }
    if (!done && (*(s32 *)(actor + 0x1D4) != 0)) {
        if ((*(u8 *)((u8 *)effect + 0xD) & 1) != 0) {
            *(s16 *)(link + 6) = *(s16 *)((u8 *)effect + 0xE);
            link[8] |= 1;
        } else {
            *(s16 *)(link + 6) = 0x12C;
        }
        done = 1;
        func_15190770(link, 0, *(u8 *)((u8 *)effect + 0xC), *(u8 *)((u8 *)effect + 1));
    }
    if (done) {
        effectNodeDestroy(effect);
    }
}
void effectOwnerLinkMessage(void *, u8, s32 *, u8 *, void *);

void func_15191980(void *arg0, void *arg1, u8 arg2) {
    if (arg2 == 0xD) {
        if (*(s32 *)((u8 *)arg0 + 0x10) == *(s32 *)arg1) {
            goto hit2;
        }
        if (*((u8 *)arg0 + 0x14) != ((u8 *)arg1)[4]) {
            goto skip;
        }
    hit2:
        *((u8 *)arg0 + 0x18) |= 1;
        *(s16 *)((u8 *)arg0 + 0x16) = 0x64;
    skip:;
    } else if ((arg2 == 0xC) || (arg2 == 0x50) || (arg2 == 0xE)) {
        if (*(s32 *)((u8 *)arg0 + 0x10) == *(s32 *)arg1) {
            goto hit;
        }
        if (*((u8 *)arg0 + 0x14) == ((u8 *)arg1)[4]) {
        hit:
            effectNodeDestroy(arg0);
        }
    } else if (arg2 == 0x4E) {
        effectNodeDestroy(arg0);
    } else {
        effectOwnerLinkMessage(arg1, arg2, (s32 *)((u8 *)arg0 + 0x10), (u8 *)arg0 + 0x14, arg0);
    }
}
void func_15191A84(void *arg0, void *arg1, u8 arg2) {
    u8 *temp_a2;

    temp_a2 = (u8 *)arg0 + 0x28;
    if ((arg2 == 0xC) || (arg2 == 0xE) || (arg2 == 0x50)) {
        if (*(s32 *)temp_a2 == *(s32 *)arg1) {
            goto hit;
        }
        if (temp_a2[4] == ((u8 *)arg1)[4]) {
        hit:
            effectNodeDestroy(arg0);
        }
    } else if (arg2 == 0x4E) {
        effectNodeDestroy(arg0);
    } else if (arg2 == 0xD) {
        if (*(s32 *)temp_a2 == *(s32 *)arg1) {
            goto hit2;
        }
        if (temp_a2[4] != ((u8 *)arg1)[4]) {
            goto skip;
        }
    hit2:
        *(u8 *)((u8 *)arg0 + 0xD) |= 1;
        *(s16 *)((u8 *)arg0 + 0xE) = 0x64;
    skip:;
    } else {
        effectOwnerLinkMessage(arg1, arg2, (s32 *)temp_a2, temp_a2 + 4, arg0);
    }
}
void effectBroadcastMessage(s32 *, s32, void *, u8);
extern s32 D_800A8010;

void func_15191B8C(void *target, u8 message) {
    s32 sp1C;

    sp1C = D_800A8010;
    func_151494E0(target, message);
    effectBroadcastMessage(&sp1C, 1, target, message);
}
