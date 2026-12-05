// func_1518D6E0 (src/game/game_1BA670.c): stage 4: full=278 text=280 reloc=0 shape=118; D10R first pass: control flow and instruction count match (751 vs 750: jalr nop), callee-saved set right, frame 0x198 vs 0x1A0 (target has 2 more uopt temp words: 3 above the mode-widening spill at 0x78, mine 2); effect needs priority above type (FAKE dead if(effect){} in inner search loop: depth-3 ref, model compute_save 228/36 vs 235/30); remaining: constant 1 coloured into t8 at entry (sb destroy in delay slots), search caller-saved order (owner t2/n t3, list a0/m a2), j s16 increment move, D_8008D620 jalr arg order, loop-bottom self load slot
typedef struct D10RDesc {
    /* 0x00 */ f32 size[5];
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ f32 unk20;
    /* 0x24 */ f32 unk24;
    /* 0x28 */ s16 unk28;
    /* 0x2A */ s16 unk2A;
    /* 0x2C */ f32 unk2C;
    /* 0x30 */ f32 unk30;
    /* 0x34 */ s16 base;
    /* 0x36 */ s16 range;
    /* 0x38 */ u8 updateCallback;
    /* 0x39 */ u8 updateCallback2;
    /* 0x3A */ u8 unk3A;
    /* 0x3B */ u8 callbacks[4];
    /* 0x3F */ u8 setup;
} D10RDesc;

typedef struct D10RState {
    /* 0x00 */ f32 size[2];
    /* 0x08 */ f32 unk8;
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ s16 unk1E;
    /* 0x20 */ f32 unk20;
    /* 0x24 */ f32 unk24;
    /* 0x28 */ u8 pad28[4];
    /* 0x2C */ s16 unk2C;
    /* 0x30 */ f32 velocity[3];
    /* 0x3C */ f32 unk3C;
    /* 0x40 */ f32 unk40;
    /* 0x44 */ f32 unk44;
    /* 0x48 */ s16 unk48;
    /* 0x4A */ s16 unk4A;
    /* 0x4C */ f32 unk4C;
    /* 0x50 */ f32 unk50;
    /* 0x54 */ D10RDesc *desc;
} D10RState;

typedef struct D10RQuad {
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
} D10RQuad;

typedef struct D10RParticle {
    /* 0x000 */ u8 pad0[0x1C];
    /* 0x01C */ s16 delay;
    /* 0x01E */ u8 pad1E[0x16];
    /* 0x034 */ Vec3f position;
    /* 0x040 */ Vec3f previous;
    /* 0x04C */ u8 pad4C[0xC];
    /* 0x058 */ s32 flags;
    /* 0x05C */ u8 pad5C[0xB4];
    /* 0x110 */ D10RState state;
} D10RParticle;

typedef struct D10RSlot {
    /* 0x00 */ D10RParticle *particle;
    /* 0x04 */ s32 timer;
    /* 0x08 */ Vec3f offset;
    /* 0x14 */ struct D10RSlot *next;
} D10RSlot;

typedef struct D10RAnchor {
    /* 0x00 */ Vec3f offset;
    /* 0x0C */ s16 matrix;
} D10RAnchor;

typedef struct D10RType {
    /* 0x00 */ D10RDesc *desc;
    /* 0x04 */ s32 count;
    /* 0x08 */ D10RAnchor *anchors;
    /* 0x0C */ f32 rate;
    /* 0x10 */ s32 max;
    /* 0x14 */ s16 base;
    /* 0x16 */ s16 range;
    /* 0x18 */ u8 shape;
    /* 0x19 */ u8 attach;
    /* 0x1C */ f32 radius;
    /* 0x20 */ f32 height;
    /* 0x24 */ f32 yOffset;
    /* 0x28 */ Vec3f point;
    /* 0x34 */ u8 matrix;
} D10RType;

typedef struct D10RAnimSet {
    /* 0x00 */ s16 count;
    /* 0x04 */ u8 *list;
} D10RAnimSet;

typedef struct D10RTable {
    /* 0x00 */ D10RType **rows;
    /* 0x04 */ s16 count;
    /* 0x08 */ D10RAnimSet *sets;
} D10RTable;

typedef struct D10RScaleSource {
    /* 0x00 */ u8 pad0[0x18];
    /* 0x18 */ f32 *scale;
} D10RScaleSource;

typedef struct D10REmitter {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ s32 flags;
    /* 0x14 */ u8 pad14[4];
    /* 0x18 */ struct127 *owner;
    /* 0x1C */ u8 ownerId;
    /* 0x1E */ s16 timer;
    /* 0x20 */ u8 timed;
    /* 0x21 */ s8 expireCallback;
    /* 0x22 */ u8 type;
    /* 0x24 */ f32 accum;
    /* 0x28 */ s32 count;
    /* 0x2C */ u8 state;
    /* 0x2D */ u8 attach;
    /* 0x30 */ D10RScaleSource *scaleSource;
    /* 0x34 */ f32 scale;
    /* 0x38 */ Vec3f position;
    /* 0x44 */ u8 pad44[4];
    /* 0x48 */ D10RSlot slots[100];
} D10REmitter;

extern f32 D_800A7B5C;
extern f32 frameDeltaInverse;
extern s32 frameTicks;
extern s32 renderPlayerIndex;
extern D10RTable *D_8008D5E0[];
extern void (*D_8008D620[])(D10RQuad *, u8 *, u8 *, u8 *, u8 *, u8 *, s16 *);
extern s32 (*D_8008D628[])(D10REmitter *);
void *effectQuadCreateDefaultColors(void *, u8, u8, u8, u8, u8, s32, u8, s32);
void *func_10022EC0(void *, const void *, u32);
void matrixTransformOffset(f32 *, f32 *, s32);
void matrixTransformPoint(void *, f32, f32, f32, f32 *, f32 *, f32 *);
f32 randomUnitFloat(void);

void func_1518D6E0(D10REmitter *effect) {
    D10REmitter *self;
    s8 destroy;
    u8 mode;
    D10RSlot *prev;

    self = effect;
    destroy = 0;
    if (!(effect->flags & 1)) {
        if (effect->count != 0) {
            func_1518E308((struct Game1BA670State *)effect);
            effect->state = 1;
        }
        return;
    }
    if (effect->owner != NULL && effect->owner->interaction_state != 0 &&
        effect->owner->unique_id == effect->ownerId) {
        if (effect->scaleSource != NULL) {
            effect->scale = *effect->scaleSource->scale * D_800A7B5C;
        }
        if (effect->timed & 1) {
            effect->timer -= frameTicks;
            if (effect->timer < 0) {
                if (effect->expireCallback != -1) {
                    destroy = D_8008D628[effect->expireCallback](effect);
                } else {
                    destroy = 1;
                }
            }
        }
        prev = NULL;
        if (effect->owner->hiddenFromPlayerMask & (1 << renderPlayerIndex)) {
            if (!(effect->state & 1)) {
                func_1518E308((struct Game1BA670State *)effect);
                effect->state |= 1;
            }
        } else {
            D10RTable *table;
            D10RType *type;
            s16 j;
            s16 k;
            s32 found;
            u8 reset;
            u32 count;
            D10RSlot *first;
            D10RSlot *slot;
            D10RType **rows;
            s32 i;
            u8 free;

            reset = 0;
            count = 0;
            first = NULL;
            table = D_8008D5E0[effect->type];
            if (effect->owner->matrices != NULL && (effect->owner->hiddenFromPlayerMask & 0xF) != 0xF) {
                mode = 4;
                rows = &table->rows[effect->owner->pad1C8 * (table->count + 2)];
                j = 0;
                found = 0;
                type = rows[table->count];
                while (!found && j < table->count) {
                    k = 0;
                    while (!found && k < table->sets[j].count) {
                        if (effect) { // FAKE: depth-3 reference raises effect over type (s2/s3)
                        }
                        if (table->sets[j].list[k] == effect->owner->animationIndex.uh) {
                            found = 1;
                            type = rows[j];
                        }
                        k++;
                    }
                    j++;
                }
            } else {
                rows = &table->rows[effect->owner->pad1C8 * (table->count + 2)];
                type = rows[table->count + 1];
                mode = 2;
            }
            if (!(effect->state & 8) && (effect->state != mode || type->attach != effect->attach)) {
                func_1518E308((struct Game1BA670State *)effect);
                reset = 1;
                effect->accum = type->max;
            }
            if (mode == 2) {
                effect->position.x = effect->owner->x_position;
                effect->position.y = effect->owner->y_position + type->yOffset;
                effect->position.z = effect->owner->z_position;
            } else if (type->attach == 2) {
                matrixTransformPoint((u8 *)effect->owner->matrices + (type->matrix << 6), type->point.x,
                                     type->point.y, type->point.z, &effect->position.x, &effect->position.y,
                                     &effect->position.z);
            }
            for (slot = effect->slots, i = 0; i < type->count; i++, slot++) {
                free = 1;
                if (slot->particle != NULL) {
                    slot->particle->previous = slot->particle->position;
                    if (type->attach == 2 || mode == 2) {
                        slot->particle->position.x = effect->position.x + slot->offset.x;
                        slot->particle->position.y = effect->position.y + slot->offset.y;
                        slot->particle->position.z = effect->position.z + slot->offset.z;
                    } else {
                        matrixTransformOffset(&type->anchors[i].offset.x, &slot->particle->position.x,
                                              (type->anchors[i].matrix << 6) + (s32)effect->owner->matrices);
                    }
                    slot->timer -= frameTicks;
                    if (slot->timer < 0) {
                        D10RState *st;

                        st = &slot->particle->state;
                        st->velocity[0] = (slot->particle->position.x - slot->particle->previous.x) * frameDeltaInverse;
                        if (st->velocity[0] > 10.0f) {
                            st->velocity[0] = 10.0f;
                        } else if (st->velocity[0] < -10.0f) {
                            st->velocity[0] = -10.0f;
                        }
                        st->velocity[2] = (slot->particle->position.z - slot->particle->previous.z) * frameDeltaInverse;
                        if (st->velocity[2] > 10.0f) {
                            st->velocity[2] = 10.0f;
                        } else if (st->velocity[2] < -10.0f) {
                            st->velocity[2] = -10.0f;
                        }
                        st->velocity[1] = 0.0f;
                        effectGeneratedQuadSetCallbacks(slot->particle, st->desc->callbacks[0], st->desc->callbacks[1],
                                                        st->desc->callbacks[2], st->desc->callbacks[3]);
                        slot->particle->delay = (randomU32() % (u32)(st->desc->range + 1)) + st->desc->base;
                        slot->particle->flags |= 1;
                        slot->particle = NULL;
                        effect->count--;
                    } else {
                        free = 0;
                    }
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
                effect->accum += type->rate;
                if (effect->accum > 1.0f) {
                    D10RDesc *desc;
                    u32 skip;
                    s32 index;
                    D10RParticle *result;
                    D10RQuad quad;
                    D10RState state;
                    s32 padB0;
                    u8 created;
                    u8 flip;
                    u32 rnd;

                    desc = type->desc;
                    created = 1;
                    first->next = prev;
                    quad.unk8 = 0;
                    state.unk20 = desc->unk14;
                    state.unk24 = desc->unk18;
                    state.unk2C = 0;
                    quad.unkC = (desc->unk14 + desc->unk18) * 0.5f;
                    state.unk3C = desc->unk1C;
                    state.unk40 = desc->unk20;
                    state.unk44 = desc->unk24;
                    state.unk4C = desc->unk2C;
                    state.unk50 = desc->unk30;
                    state.unk48 = desc->unk28;
                    state.unk4A = desc->unk2A;
                    state.size[0] = desc->size[0] * effect->scale;
                    state.size[1] = desc->size[1] * effect->scale;
                    state.unk1C = 0;
                    state.unk8 = quad.unk14 = reset ? (state.size[0] + state.size[1]) * 0.5f : 0.0f;
                    state.unkC = desc->size[2] * effect->scale;
                    state.unk10 = desc->size[3] * effect->scale;
                    state.unk14 = desc->size[4] * effect->scale;
                    state.unk1E = 0;
                    state.unk18 = quad.unk18 = reset ? (state.unkC + state.unk10) * 0.5f : 0.0f;
                    state.desc = desc;
                    quad.scale[0] = 1.0f;
                    quad.scale[1] = 0.0f;
                    quad.scale[2] = 1.0f;
                    quad.unk40 = 0x40000000;
                    quad.unk44 = 0xFF;
                    quad.unk45 = 0xFF;
                    while (created && count != 0 && !(effect->accum < 1.0f) && self->count < type->max) {
                        skip = randomU32() % (count + 1);
                        while (skip--) {
                            first = prev;
                            prev = prev->next;
                        }
                        D_8008D620[desc->setup](&quad, &flip, &quad.unk10, &quad.unk11, &quad.unk12, &quad.unk13,
                                                &quad.unk2);
                        result = effectQuadCreateDefaultColors(&quad, desc->updateCallback, desc->updateCallback2, 0,
                                                               desc->unk3A, flip, 0x58, 0xFF, 0);
                        prev->particle = result;
                        if (result != NULL) {
                            func_10022EC0(&result->state, &state, 0x58);
                            prev->particle->flags |= 0x40000000;
                            if (type->attach == 2 || mode == 2) {
                                switch (type->shape) {
                                case 1: {
                                    u8 a;
                                    u8 b;
                                    f32 r;
                                    f32 cb;
                                    f32 sb;
                                    f32 ca;
                                    f32 sa;

                                    rnd = randomU32();
                                    a = rnd & 0xFF;
                                    rnd = randomU32();
                                    b = rnd & 0xFF;
                                    r = randomUnitFloat() * type->radius;
                                    cb = byteAngleSin(b - 0x40);
                                    sb = byteAngleSin(b);
                                    ca = byteAngleSin(a - 0x40);
                                    sa = byteAngleSin(a);
                                    prev->offset.x = r * sb * ca;
                                    prev->offset.y = -r * cb;
                                    prev->offset.z = r * sb * sa;
                                } break;
                                case 2: {
                                    u8 angle;
                                    f32 radius;

                                    rnd = randomU32();
                                    angle = rnd & 0xFF;
                                    radius = randomUnitFloat() * type->radius;
                                    prev->offset.x = byteAngleSin(angle) * radius;
                                    prev->offset.y = randomUnitFloat() * type->height;
                                    prev->offset.z = -byteAngleSin(angle - 0x40) * radius;
                                } break;
                                }
                                prev->particle->position.x = effect->position.x + prev->offset.x;
                                prev->particle->position.y = effect->position.y + prev->offset.y;
                                prev->particle->position.z = effect->position.z + prev->offset.z;
                            } else {
                                index = prev - effect->slots;
                                matrixTransformOffset(&type->anchors[index].offset.x, &prev->particle->position.x,
                                                      (type->anchors[index].matrix << 6) + (s32)effect->owner->matrices);
                            }
                            prev->particle->previous = prev->particle->position;
                            prev->timer = (randomU32() % (u32)(type->range + 1)) + type->base;
                            prev = prev->next;
                            first->next = prev;
                            effect->count++;
                        } else {
                            created = 0;
                        }
                        count--;
                        effect->accum -= 1.0f;
                    }
                    while (effect->accum > 1.0f) {
                        effect->accum -= 1.0f;
                    }
                }
            }
            effect->state = mode;
            effect->attach = type->attach;
        }
    } else {
        destroy = 1;
    }
    if (destroy) {
        effectNodeDestroy(effect);
    }
}
