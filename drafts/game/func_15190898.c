// func_15190898 (src/game/game_1BDC20.c): TEXT MATCH (D9AJ, in .scratch/D9AJ/game_1BDC20.c): full=2 text=0 reloc=2 shape=2; the only diff is the C literal 0.2f (ROM word 0x3E4CCCCD at D_800A8014, loaded at the if-body node start = coloured literal, D7 rule) -> needs the file's rodata placement (0x800A8010..0x800A802F = [0x00000020 func_15191B8C init, 0.2f, pi/2 func_1519108C, 0.15f + 0.05f func_15191520, pad]). Levers that took it from stage 3 (full=310): flip inline as in the matched sibling func_151B0B88 ((randomU32() % 1) ? 1 : 0) | (D_800AB404[c] ? 0 : 2) (+3 uopt blocks: do-loop 25 blocks, so constant 12 (savings 10/bucket 7) beats delay+4/+0xC (11/bucket(26)=8) for s5); count-- after the timer randomU32; owner->unique_id != effect->ownerId; separate spawnDelay (target s0) from loop-1 delay (s2); no particle variable in loop 1 (it took t0 out of the ugen ring); for (i = 0, slot = effect->slots; ...); quad/state block-scoped in the if-body (.bgnb barrier after the literal load); do-body block locals skip/index/result (sibling style) give the 0x188 frame; extern D_800A8014 instead of 0.2f leaves 6 schedule lines.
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
    f32 offset[3];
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
                    matrixTransformOffset((f32 *)&type->anchors[i], &slot->particle->position.x,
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
                        matrixTransformOffset((f32 *)&type->anchors[index], &quad.position.x,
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
