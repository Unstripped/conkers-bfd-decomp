// func_15190898 (src/game/game_1BDC20.c): stage 3: full=310 text=279 reloc=6 shape=149; D9U first pass. Callee-saved set (s0-s8,f20,f22) matches; frame 0x180 vs 0x188, 436 vs 449 insns. Found: slot loop if/else with free=1 in the outer else (uopt hoists it, leaves the b-to-next), expired arm needs block-scoped st/velocityX/velocityZ (.endb keeps the b delay slot unfilled), timed/duration if/else, owner local for the ownerId test, (f32 *)&type->anchors[i] arg vs anchors[i].matrix (two sll/addu), flip = randomU32() % 1 then (D_800AB404[c] ? 0 : 2) | flip (keeps move v1,zero + or), spreadA/B via delay->spreadA in the loop (target spills delay+4/+0xC at sp+0x74/0x70). Remaining: target hoists constant 12 into s5 (div by s5 with break checks + andi a1,s5,0xff for the u8 callback arg) while mine colours delay+4 instead and emits li at,12 (flip = 0 variant does hoist 12: the extra randomU32 call in the loop tips uopt's savings, cf. Q2122); pad[3]/pad2[2] are frame guesses; as1 lifts of the accum-arm setup (lui D_800A9D40, li 15/17, addiu a0,sp,0xCC) missing.
typedef struct D9UPair {
    f32 a;
    f32 b;
} D9UPair;

typedef struct D9UDelay {
    s16 base;
    s16 range;
    D9UPair spreadA;
    D9UPair spreadB;
} D9UDelay;

typedef struct D9UAnchor {
    f32 offset[3];
    u8 matrix;
    u8 padD[3];
} D9UAnchor;

typedef struct D9UEmitterType {
    /* 0x00 */ u8 delayIndex;
    /* 0x04 */ s32 count;
    /* 0x08 */ D9UAnchor *anchors;
    /* 0x0C */ f32 rate;
    /* 0x10 */ s32 max;
    /* 0x14 */ s16 base;
    /* 0x16 */ s16 range;
} D9UEmitterType;

typedef struct D9USlot {
    u8 *particle;
    s32 timer;
    struct D9USlot *next;
} D9USlot;

typedef struct D9UEmitter {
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
    /* 0x24 */ D9USlot *slots;
    /* 0x28 */ u8 pad28[4];
    /* 0x2C */ u8 colorIndex;
} D9UEmitter;

typedef struct D9UParticleState {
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
    /* 0x28 */ D9UPair spreadA;
    /* 0x30 */ D9UPair spreadB;
    /* 0x38 */ u8 hit[0x24];
    /* 0x5C */ u8 colorIndex;
} D9UParticleState;

typedef struct D9UQuadDesc {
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
} D9UQuadDesc;

typedef struct D9UParticle {
    /* 0x000 */ u8 pad0[0x1C];
    /* 0x01C */ s16 delay;
    /* 0x01E */ u8 pad1E[0x16];
    /* 0x034 */ Vec3f position;
    /* 0x040 */ Vec3f previous;
    /* 0x04C */ u8 pad4C[0xC];
    /* 0x058 */ s32 flags;
    /* 0x05C */ u8 pad5C[0xB4];
    /* 0x110 */ D9UParticleState state;
} D9UParticle;

extern s32 frameTicks;
extern f32 frameDelta;
extern f32 frameDeltaInverse;
extern D9UEmitterType D_8008FA70[];
extern f32 D_800A8014;
extern u8 D_800A9D40[];
extern u8 D_800AB310[];
extern u8 D_800AB404[];
void matrixTransformOffset(f32 *, f32 *, s32);
void collisionHitFromState(void *, void *);
void *effectQuadCreateDefaultColors(void *, u8, u8, u8, u8, u8, s32, u8, s32);

void func_15190898(D9UEmitter *effect) {
    D9UEmitter *self;
    u8 destroy;
    struct127 *owner;
    D9UEmitterType *type;
    D9USlot *slot;
    D9USlot *prev;
    D9USlot *first;
    s32 i;
    u32 free;
    u32 count;
    D9UDelay *delay;
    D9UParticle *particle;
    u32 skip;
    s32 index;
    u32 flip;
    s16 duration;
    u8 timed;
    s32 pad[3];
    D9UQuadDesc quad;
    D9UParticleState state;
    s32 pad2[2];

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
        if (owner->interaction_state == 0 || effect->ownerId != owner->unique_id) {
            destroy = 1;
        }
    }
    if (!destroy) {
        if (effect->owner->matrices != NULL) {
            type = &D_8008FA70[effect->type];
            prev = NULL;
            first = NULL;
            count = 0;
            slot = effect->slots;
            for (i = 0; i < type->count; i++, slot++) {
                if (slot->particle != NULL) {
                    particle = (D9UParticle *)slot->particle;
                    particle->previous = particle->position;
                    matrixTransformOffset((f32 *)&type->anchors[i], &((D9UParticle *)slot->particle)->position.x,
                                          type->anchors[i].matrix * 64 + (s32)effect->owner->matrices);
                    slot->timer -= frameTicks;
                    if (slot->timer < 0) {
                        D9UParticleState *st;
                        f32 velocityX;
                        f32 velocityZ;

                        st = &((D9UParticle *)slot->particle)->state;
                        velocityX = (((D9UParticle *)slot->particle)->position.x -
                                     ((D9UParticle *)slot->particle)->previous.x) * frameDeltaInverse;
                        velocityZ = (((D9UParticle *)slot->particle)->position.z -
                                     ((D9UParticle *)slot->particle)->previous.z) * frameDeltaInverse;
                        delay = (D9UDelay *)&D_800A9D40[st->delayIndex * 0x14];
                        st->velocity[1] = 0.0f;
                        st->velocity[0] = velocityX;
                        st->velocity[2] = velocityZ;
                        effectGeneratedQuadSetCallbacks(slot->particle, 0xD, 0x12, 0, 0xD);
                        free = 1;
                        ((D9UParticle *)slot->particle)->delay = (randomU32() % (u32)(delay->range + 1)) + delay->base;
                        ((D9UParticle *)slot->particle)->flags |= 1;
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
                    delay = (D9UDelay *)&D_800A9D40[type->delayIndex * 0x14];
                    first->next = prev;
                    state.velocity[0] = 0.0f;
                    state.velocity[1] = 0.0f;
                    state.velocity[2] = 0.0f;
                    state.unk10 = D_800A8014;
                    state.unk14 = 0xF;
                    state.unk16 = 0x11;
                    state.unk18 = 0.0f;
                    state.unk1C = D_800A8014;
                    state.unkC = -1.0f;
                    state.delayIndex = type->delayIndex;
                    collisionHitFromState(state.hit, effect->owner);
                    state.colorIndex = effect->colorIndex;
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
                    quad.colorIndex = D_800AB310[effect->colorIndex];
                    do {
                        skip = randomU32() % count;
                        while (skip--) {
                            first = prev;
                            prev = prev->next;
                        }
                        index = prev - effect->slots;
                        quad.unk44 = (randomU32() % 101) + 100;
                        quad.unk14 = 0.0f;
                        quad.unk18 = 0.0f;
                        state.spreadA = delay->spreadA;
                        state.spreadB = delay->spreadB;
                        state.unk23 = (randomU32() % 5) + 4;
                        state.unk24 = (randomU32() % 5) + 4;
                        matrixTransformOffset((f32 *)&type->anchors[index], &quad.position.x,
                                              type->anchors[index].matrix * 64 + (s32)effect->owner->matrices);
                        quad.origin = quad.position;
                        if (effect->owner->groundY < quad.position.y - state.spreadA.b - state.spreadB.b) {
                            flip = randomU32() % 1;
                            prev->particle = effectQuadCreateDefaultColors(
                                &quad, 12, 0, 0, 0xD, (D_800AB404[effect->colorIndex] ? 0 : 2) | flip, 0x60, 0xFF, 0);
                            if (prev->particle != NULL) {
                                func_10022EC0(&((D9UParticle *)prev->particle)->state, &state, 0x60);
                                count--;
                                prev->timer = (randomU32() % (u32)(type->range + 1)) + type->base;
                                prev = prev->next;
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
