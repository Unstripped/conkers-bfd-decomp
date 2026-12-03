#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1DD500.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dense_pointer_families_continued.md
 *
 * TODO: Implement these source-unit functions:
 * - func_151B03B8
 * - func_151B118C
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

extern f32 D_800AA28C;
extern f32 D_800AA290;
extern f32 D_800AA294;
extern f32 D_800AA298;
extern f32 D_800AA29C;
f32 randomUnitFloat(void);
void yawPitchRadiusToVector(s16, s16, f32, void *);
void *particleSpawn(f32 *, f32 *, f32, s16, u8, f32, s32, u8, f32, f32, u8, u8, s32, s16, s16, s32, u8, s32);

s32 func_151B0050(s32 unused1, s32 unused2, f32 x, f32 y, f32 z, s32 unused3, s32 unused4, s32 unused5, s16 arg8, s16 arg9, s32 unused6, s32 unused7, s32 unused8, s32 unused9, u8 arg14) {
    f32 position[3];
    f32 velocity[3];
    f32 randomSpeed;
    u32 random_int2;
    f32 random_float1;
    u32 random_int1;
    u32 random_int0;
    f32 random_float0;

    position[0] = x;
    position[1] = y;
    position[2] = z;
    randomSpeed = randomUnitFloat();
    yawPitchRadiusToVector(arg9, arg8, (randomSpeed * D_800AA28C) + D_800AA290, velocity);
    random_float0 = randomUnitFloat();
    random_int0 = randomU32();
    random_int1 = randomU32();
    random_float1 = randomUnitFloat();
    random_int2 = randomU32();
    particleSpawn(position, velocity, (random_float0 * 0) + D_800AA294, (s16) ((random_int0 % 20U) + 0x1F), (random_int1 % 101U) + 0x9B, (random_float1 * D_800AA298) + D_800AA29C, (random_int2 & 1) + 3, 1, 1.0f, 1.0f, 0, 0, 0, 0x10, 0xF, 0, arg14, 1);
    return 1;
}
typedef struct Game1DD500Impact {
    s16 field00;
    s16 field02;
    s16 field04;
    s16 field06;
    f32 position[3];
    f32 field14;
    f32 field18;
    f32 field1C;
    f32 field20;
    f32 field24;
    f32 field28;
    s16 field2C;
    s16 field2E;
    s16 field30;
    s16 field32;
    s16 field34;
    s16 field36;
    s16 field38;
    s16 field3A;
    s8 field3C;
    f32 field40;
    s16 field44;
    s16 field46;
    s32 field48;
} Game1DD500Impact;
typedef struct Game1DD500Hit { f32 height; u8 geometry[0x20]; } Game1DD500Hit;
void collisionHitFromState(void *, void *);
s32 func_15134070(void *);
void matrixTransformOffset(f32 *, f32 *, s32);
void particleBurstEmit(s16 *, void *, s32, s32, s32);
extern u8 fragmentEffectProfiles[];
extern f32 D_800AA120;
extern f32 D_800AA2A0;
extern f32 D_800AA2A4;
extern f32 D_800AA2A8;
extern f32 D_800AA2AC;
extern f32 D_800AA2B0;

/*
 * The optional arg1 actor supplies the effect profile; arg0 supplies the
 * position/transform. Model bytes 83/165 or an absent arg1 select profile 4
 * locally, before the descriptor-variant checks.
 */
void func_151B01B8(void *actor, void *profileSource) {
    Game1DD500Impact packet;
    u8 shade;
    Game1DD500Hit hit;
    s32 effectProfileIndex;

    if ((actor != 0) && (*(s32 *)((u8 *)actor + 0x1D4) != 0) && ((*(u8 *)((u8 *)actor + 0x74) & 0xF) != 0xF)) {
        collisionHitFromState(&hit, actor);
        effectProfileIndex = profileSource != 0 ?
            ((*(u8 *)((u8 *)profileSource + 4) == 0x53 || *(u8 *)((u8 *)profileSource + 4) == 0xA5) ?
                4 : func_15134070(profileSource)) : 4;
        if (effectProfileIndex != 0x63) {
            if (fragmentEffectProfiles[effectProfileIndex * 0x10 + 0xE] != 2) {
                shade = ((s32) *(u16 *)((u8 *)actor + 0x7A) >> 8) + 0x40;
                matrixTransformOffset(&D_800AA120, &packet.position[0], *(s32 *)((u8 *)actor + 0x1D4) + 0x180);
                packet.field2C = 0xA;
                packet.field2E = 0x14;
                packet.field00 = shade - 0x68;
                packet.field14 = D_800AA2A0;
                packet.field02 = 0xD0;
                packet.field04 = -0x1B;
                packet.field06 = 0x36;
                packet.field30 = 3;
                packet.field32 = 2;
                packet.field34 = 0x1E;
                packet.field36 = 0x28;
                packet.field38 = 0x9B;
                packet.field3A = 0x64;
                packet.field18 = D_800AA2A4;
                packet.field1C = D_800AA2A8;
                packet.field20 = D_800AA2AC;
                packet.field24 = 6.0f;
                packet.field28 = D_800AA2B0;
                packet.field40 = 0.5f;
                if (fragmentEffectProfiles[effectProfileIndex * 0x10 + 0xE] == 1) {
                    packet.field3C = 1;
                } else {
                    packet.field3C = 0;
                }
                packet.field44 = 0x10;
                packet.field46 = 0xF;
                packet.field48 = 0;
                particleBurstEmit(&packet.field00, &packet.position[0], (s32) &hit, 0xFF, 1);
            }
        }
    }
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_1DD500/func_151B03B8.s")
void *func_10022EC0(void *, const void *, u32);
/* The independent wrapper preserves the allocator result in v0. */
s32 func_15134070(void *);
extern u8 D_800A3FE6[];

typedef struct Game1DD500Owner {
    s32 active;
    u8 kind;
    u8 pad5[0x36];
    u8 id;
    u8 pad3C[0x38];
    u8 flags74;
    u8 pad75[0x15F];
    s32 transform;
} Game1DD500Owner;

typedef struct Game1DD500Particle {
    u8 pad0[0x34];
    Vec3f position;
    Vec3f previous;
    u8 pad4C[0xC];
    s32 flags;
    u8 pad5C[0xB4];
    Vec3f velocity;
} Game1DD500Particle;

typedef struct Game1DD500Node {
    Game1DD500Particle *object;
    s32 state;
    struct Game1DD500Node *next;
} Game1DD500Node;

typedef struct Game1DD500Packet {
    Game1DD500Owner *owner;
    u8 id;
    s32 count;
    Game1DD500Node nodes[11];
    f32 time;
    u8 kind;
} Game1DD500Packet;

typedef struct Game1DD500Marker {
    Game1DD500Owner *owner;
    u8 id;
} Game1DD500Marker;

void *func_151B09BC(Game1DD500Owner *owner, u8 *profileSource, s16 duration, u8 arg3, s32 arg4) {
    void *result;
    Game1DD500Packet packet;
    s32 classification;
    u8 timed;
    s16 lifetime;
    Game1DD500Marker marker;

    if (owner == NULL) {
        return NULL;
    }
    classification = profileSource != NULL ?
        ((profileSource[4] == 0x53 || profileSource[4] == 0xA5) ? 4 : func_15134070(profileSource)) : 4;
    if (classification == 0x63) {
        return NULL;
    }
    if (D_800A3FE6[classification * 0x10] == 2) {
        return NULL;
    }
    if (D_800A3FE6[classification * 0x10] == 1) {
        packet.kind = 1;
    } else {
        packet.kind = 0;
    }
    marker.owner = owner;
    marker.id = owner->id;
    func_151494E0(&marker, 0x13);
    timed = 0;
    if (duration == -1) {
        lifetime = 0x12C;
    } else {
        lifetime = duration;
        timed = 1;
    }
    packet.owner = owner;
    packet.id = owner->id;
    packet.count = 0;
    packet.time = 0.0f;
    {
        s32 index;

        for (index = 0; index < 11; index++) {
            packet.nodes[index].object = 0;
            packet.nodes[index].state = 0;
            packet.nodes[index].next = 0;
        }
    }
    result = effectTimedCreateNoDraw(lifetime, -1, 0x13, timed, 0xF, 0x98, arg3, arg4);
    if (result != NULL) {
        func_10022EC0((u8 *)result + 0x28, &packet, 0x98);
    }
    return result;
}
typedef struct Game1DD500Mount {
    u8 joint;
    u8 pad1[3];
    Vec3f offset;
} Game1DD500Mount;

typedef struct Game1DD500SparkPacket {
    u8 kind;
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
    u8 pad46[0x12];
} Game1DD500SparkPacket;

typedef struct Game1DD500SparkMotion {
    u8 pad0[0xC];
    f32 fieldC;
    u8 field10;
    u8 field11;
    u8 field12;
    u8 field13;
    f32 field14;
    f32 field18;
    f32 field1C;
    f32 field20;
    u8 field24;
    u8 field25;
    u8 pad26[2];
} Game1DD500SparkMotion;

void *func_1513D524(void *, u8, u8, u8, u8, u8, s32, u8, s32);
void func_151B1918(u8 *arg0);
extern Game1DD500Mount D_800AA12C[];
extern Game1DD500Mount D_800AA1DC[];
extern f32 D_800AA2E0;
extern f32 D_800AA2E4;
extern f32 D_800AA2E8;
extern f32 D_800AA2EC;
extern u8 D_800AB310[];
extern f32 frameDelta;
extern f32 frameDeltaInverse;
extern s32 frameTicks;

void func_151B0B88(u8 *effect) {
    Game1DD500Packet *list = (Game1DD500Packet *)(effect + 0x28);
    u8 failed;

    failed = 0;
    if (list->owner->active == 0 || list->owner->id != list->id) {
        failed = 1;
    }
    if (!failed) {
        Game1DD500Node *head;
        Game1DD500Node *last;
        s32 i;
        u32 count;

        if (list->owner->transform == 0) {
            goto clear;
        }
        head = NULL;
        last = NULL;
        if ((list->owner->flags74 & 0xF) != 0xF) {
            count = 0;
            for (i = 0; i < 11; i++) {
                Game1DD500Node *node = &list->nodes[i];
                s32 keep;

                if (node->object != NULL) {
                    node->object->previous = node->object->position;
                    matrixTransformOffset(list->owner->kind == 0x36 ? &D_800AA1DC[i].offset.x : &D_800AA12C[i].offset.x,
                                  &node->object->position.x,
                                  list->owner->kind == 0x36 ? (D_800AA1DC[i].joint << 6) + list->owner->transform : (D_800AA12C[i].joint << 6) + list->owner->transform);
                    node->state -= frameTicks;
                    if (node->state < 0) {
                        Vec3f *velocity = &node->object->velocity;

                        velocity->x = (node->object->position.x - node->object->previous.x) * frameDeltaInverse;
                        velocity->y = 0.0f;
                        velocity->z = (node->object->position.z - node->object->previous.z) * frameDeltaInverse;
                        effectGeneratedQuadSetCallbacks(node->object, 0x10, 0x1B, 0, 0x10);
                        node->object->flags |= 1;
                        node->object = NULL;
                        list->count--;
                        keep = 1;
                    } else {
                        keep = 0;
                    }
                } else {
                    keep = 1;
                }
                if (keep) {
                    if (last == NULL) {
                        last = node;
                    }
                    node->next = head;
                    head = node;
                    count++;
                }
            }
            if (count != 0) {
                list->time += randomUnitFloat() * D_800AA2E0 * D_800AA2E4 * frameDelta;
                if (list->time > 1.0f) {
                    Game1DD500SparkPacket packet;
                    Game1DD500SparkMotion motion;

                    last->next = head;
                    packet.kind = D_800AB310[list->kind];
                    packet.flags = 0x1001;
                    packet.life = randomU32() % 51 + 0x34;
                    packet.field8 = 0;
                    packet.fieldC = 0;
                    packet.color[0] = 0;
                    packet.color[1] = 0;
                    packet.color[2] = 0;
                    packet.color[3] = 0xFF;
                    packet.mode = 0;
                    packet.scale.x = 1.0f;
                    packet.scale.y = 1.0f;
                    packet.scale.z = 1.0f;
                    motion.field10 = 0;
                    motion.field11 = 0;
                    packet.direction.x = 0.0f;
                    packet.direction.y = 0.0f;
                    packet.direction.z = 0.0f;
                    motion.field25 = list->kind;
                    motion.field24 = randomU32() & 1;
                    packet.range[0] = 0.0f;
                    packet.range[1] = 0.0f;
                    motion.field14 = 5.0f;
                    motion.field18 = 25.0f;
                    motion.field1C = 2.0f;
                    motion.field20 = 8.0f;
                    do {
                        u32 skip;
                        s32 index;
                        void *result;

                        skip = randomU32() % count;
                        while (skip--) {
                            last = head;
                            head = head->next;
                        }
                        index = head - list->nodes;
                        packet.field45 = randomU32() % 101 + 100;
                        packet.field44 = randomU32() % 101 + 0x9B;
                        motion.field12 = randomU32() % 5 + 4;
                        motion.field13 = randomU32() % 5 + 4;
                        motion.fieldC = (randomUnitFloat() * 506.0f + D_800AA2E8) * D_800AA2EC;
                        matrixTransformOffset(&D_800AA12C[index].offset.x, &packet.position.x, (D_800AA12C[index].joint << 6) + list->owner->transform);
                        packet.direction = packet.position;
                        result = func_1513D524(&packet, 0x11, 0, 0, 0x10, ((randomU32() % 1) ? 1 : 0) | 2, 0x28, effect[0xC], effect[1]);
                        head->object = result;
                        if (result != NULL) {
                            func_10022EC0((u8 *)result + 0x110, &motion, sizeof(motion));
                            head->state = randomU32() % 31 + 20;
                            head = head->next;
                            count--;
                            last->next = head;
                            list->count++;
                        }
                        list->time -= 1.0f;
                    } while (list->time > 1.0f && count != 0);
                }
            }
        } else {
        clear:
            if (list->count != 0) {
                func_151B1918(effect);
            }
        }
    }
    if (failed) {
        *(s16 *)(effect + 0xE) = -1;
    }
}
s32 collisionFindGround(f32 *, u16, f32, void *);
void particleSplatSpawn(u8, f32, s32, s32, f32 *, s32, s32, s32, s32, s32, s32);
extern f32 D_800AA2F0;
extern f32 D_800AA2F4;
extern f32 D_800AA2F8;

typedef struct Game1B118CHorizontal { f32 x, z; } Game1B118CHorizontal;
typedef struct Game1B118CVertical { f32 delta, speed; } Game1B118CVertical;

#if 0 /* CONKER_DEFERRED_CANDIDATE func_151B118C CURRENT (5955) */
s32 func_151B118C(void *arg0) {
    f32 displacementZ;
    f32 oldY;
    Game1B118CHorizontal previous;
    f32 collisionPosition[3];
    f32 effectPosition[3];
    f32 effectSize;
    u8 *motion;
    Game1B118CVertical vertical;
    register f32 displacementX;
    register f32 displacementY;
    register f32 x;
    register f32 y;
    register f32 z;
    f32 blend;
    s8 alive;

    oldY = *(f32 *)((u8 *)arg0 + 0x38);
    motion = (u8 *)arg0 + 0x110;
    previous.x = *(f32 *)motion;
    previous.z = *(f32 *)(motion + 8);
    alive = 1;
    *(f32 *)motion = previous.x * (0.25f * frameDelta);
    *(f32 *)(motion + 8) = previous.z * (0.25f * frameDelta);
    vertical.speed = *(f32 *)(motion + 4);
    displacementX = (*(f32 *)motion + previous.x) * 0.5f * frameDelta;
    vertical.delta = *(f32 *)(motion + 0xC) * frameDelta;
    displacementY = vertical.speed * frameDelta + vertical.delta * frameDelta * 0.5f;
    displacementZ = (*(f32 *)(motion + 8) + previous.z) * 0.5f * frameDelta;
    *(f32 *)(motion + 4) = vertical.speed + vertical.delta;
    *(f32 *)((u8 *)arg0 + 0x38) = oldY + displacementY;
    y = *(f32 *)((u8 *)arg0 + 0x38);
    *(f32 *)((u8 *)arg0 + 0x34) += displacementX;
    x = *(f32 *)((u8 *)arg0 + 0x34);
    *(f32 *)((u8 *)arg0 + 0x3C) += displacementZ;
    *(f32 *)((u8 *)arg0 + 0x40) += displacementX;
    z = *(f32 *)((u8 *)arg0 + 0x3C);
    *(f32 *)((u8 *)arg0 + 0x44) += displacementY;
    *(f32 *)((u8 *)arg0 + 0x48) += displacementZ;
    blend = D_800AA2F0;
    *(f32 *)((u8 *)arg0 + 0x40) = x + (*(f32 *)((u8 *)arg0 + 0x40) - x) * blend;
    *(f32 *)((u8 *)arg0 + 0x44) = y + (*(f32 *)((u8 *)arg0 + 0x44) - y) * blend;
    *(f32 *)((u8 *)arg0 + 0x48) = z + (*(f32 *)((u8 *)arg0 + 0x48) - z) * blend;
    if (motion[0x24] != 0) {
        collisionPosition[0] = x;
        collisionPosition[1] = oldY - *(f32 *)((u8 *)arg0 + 0x30);
        collisionPosition[2] = *(f32 *)((u8 *)arg0 + 0x3C);
        if (collisionFindGround(collisionPosition, 0,
                         *(f32 *)((u8 *)arg0 + 0x38) - *(f32 *)((u8 *)arg0 + 0x30),
                         (u8 *)arg0 + 0x78) != 0) {
            effectPosition[0] = collisionPosition[0];
            effectPosition[2] = collisionPosition[2];
            effectPosition[1] = *(f32 *)((u8 *)arg0 + 0x78) + 5.0f;
            effectSize = (*(f32 *)(motion + 0x14) + *(f32 *)(motion + 0x1C) * 0.5f +
                          (*(f32 *)(motion + 0x18) + *(f32 *)(motion + 0x20) * 0.5f)) * 0.5f;
            if (randomU32() & 1) {
                particleSplatSpawn(motion[0x25], effectSize * D_800AA2F4,
                             *((u8 *)arg0 + 0x5C), (s32)((u8 *)arg0 + 0x7C),
                             effectPosition, 0x64, 0, 1, 0,
                             *((u8 *)arg0 + 0xC), *((u8 *)arg0 + 1));
            } else {
                func_151DAB58(motion[0x25], effectSize * D_800AA2F8,
                             *((u8 *)arg0 + 0x5C), effectPosition, 1,
                             *((u8 *)arg0 + 0xC), *((u8 *)arg0 + 1));
            }
            alive = 0;
        }
    }
    return alive;
}
#endif /* CONKER_DEFERRED_CANDIDATE func_151B118C */
#pragma GLOBAL_ASM("asm/nonmatchings/game_1DD500/func_151B118C.s")
s32 func_151B1478(void *effect) {
    s16 temp_v0;
    s32 temp_v1;

    temp_v0 = *(s16 *)((u8 *)effect + 0x1C);
    if (temp_v0 < 0x20) {
        temp_v1 = temp_v0 * 8;
        if (temp_v1 < (s32) *(u8 *)((u8 *)effect + 0x5C)) {
            *(u8 *)((u8 *)effect + 0x5C) = (u8) temp_v1;
        }
    }
    return 1;
}
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
f32 func_15047C00(f32);
f32 func_15047D60(f32);
void doubleBufferAcquire(void *, s16, s32, void **, u8 *);
extern f32 cameraAngleSine[];
extern f32 cameraAngleCosine[];

void *func_151B14AC(u8 *effect, s16 viewIndex) {
    void *vertices;
    void *base;
    f32 sine;
    f32 cosine;
    f32 heightCos;
    f32 heightSin;
    f32 widthCos;
    f32 widthSin;
    f32 negativeWidth;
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
    negativeWidth = (cameraAngleCosine[viewIndex] * (*(f32 *)(effect + 0x40) - *(f32 *)(effect + 0x34)) -
             (*(f32 *)(effect + 0x48) - *(f32 *)(effect + 0x3C)) * cameraAngleSine[viewIndex]) * frameDeltaInverse;
    if (negativeWidth < 0.0f) {
        sign = 1.0f;
        negativeWidth = -negativeWidth;
    }
    angle = sqrtf(negativeWidth) * 0.25f;
    if (1.5707964f < angle) angle = 1.5707964f;
    angle *= sign;
    sine = func_15047D60(angle);
    cosine = func_15047C00(angle);
    widthCos = *(f32 *)(effect + 0x2C) * cosine;
    widthSin = *(f32 *)(effect + 0x2C) * sine;
    heightCos = *(f32 *)(effect + 0x30) * cosine;
    heightSin = *(f32 *)(effect + 0x30) * sine;
    negativeWidth = -widthCos;
    *(s16 *)vertices = (s32)(*(f32 *)(effect + 0x34) + cameraAngleCosine[viewIndex] * negativeWidth);
    *(s16 *)((u8 *)vertices + 2) = (s32)(*(f32 *)(effect + 0x38) + widthSin);
    *(s16 *)((u8 *)vertices + 4) = (s32)(*(f32 *)(effect + 0x3C) - cameraAngleSine[viewIndex] * negativeWidth);
    *(s16 *)((u8 *)vertices + 6) = 0;
    *(s16 *)((u8 *)vertices + 0x10) = (s32)(*(f32 *)(effect + 0x34) + cameraAngleCosine[viewIndex] * widthCos);
    *(s16 *)((u8 *)vertices + 0x12) = (s32)(*(f32 *)(effect + 0x38) - widthSin);
    *(s16 *)((u8 *)vertices + 0x14) = (s32)(*(f32 *)(effect + 0x3C) - cameraAngleSine[viewIndex] * widthCos);
    *(s16 *)((u8 *)vertices + 0x16) = 0;
    cosine = widthCos - heightSin;
    *(s16 *)((u8 *)vertices + 0x20) = (s32)(*(f32 *)(effect + 0x34) + cameraAngleCosine[viewIndex] * cosine);
    *(s16 *)((u8 *)vertices + 0x22) = (s32)(*(f32 *)(effect + 0x38) - widthSin - heightCos);
    *(s16 *)((u8 *)vertices + 0x24) = (s32)(*(f32 *)(effect + 0x3C) - cameraAngleSine[viewIndex] * cosine);
    *(s16 *)((u8 *)vertices + 0x26) = 0;
    cosine = -(widthCos + heightSin);
    *(s16 *)((u8 *)vertices + 0x30) = (s32)(*(f32 *)(effect + 0x34) + cameraAngleCosine[viewIndex] * cosine);
    *(s16 *)((u8 *)vertices + 0x32) = (s32)(*(f32 *)(effect + 0x38) + widthSin - heightCos);
    *(s16 *)((u8 *)vertices + 0x34) = (s32)(*(f32 *)(effect + 0x3C) - cameraAngleSine[viewIndex] * cosine);
    *(s16 *)((u8 *)vertices + 0x36) = 0;
    return base;
}
/* Call context: byteAngleSin: unique active project prototype */

s32 func_151B1828(u8 *effect) {
    u8 angle;
    f32 second;
    f32 first;
    u8 *state = effect + 0x110;

    effect[0x120] += *(s8 *)(effect + 0x122) * frameTicks;
    effect[0x121] += *(s8 *)(effect + 0x123) * frameTicks;
    angle = effect[0x120] - 0x40;
    first = byteAngleSin(angle);
    second = byteAngleSin(state[0x11] - 0x40);
    *(f32 *)(effect + 0x2C) += ((*(f32 *)(state + 0x14) + *(f32 *)(state + 0x1C) * first) - *(f32 *)(effect + 0x2C)) * 0.5f;
    *(f32 *)(effect + 0x30) += ((*(f32 *)(state + 0x18) + *(f32 *)(state + 0x20) * second) - *(f32 *)(effect + 0x30)) * 0.5f;
    return 1;
}

void func_151B1918(u8 *effect) {
    struct {
        s32 head[2];
        s32 count;
        s32 entries[11][3];
    } *list;
    s32 i;

    list = (void *)(effect + 0x28);
    list->count = 0;
    *(f32 *)(effect + 0xB8) = 0.0f;
    for (i = 0; i < 11; i++) {
        s32 *entry = list->entries[i];

        if (list->entries[i][0] != 0) {
            effectNodeDestroy((void *)entry[0]);
        }
        entry[0] = 0;
        entry[1] = 0;
        entry[2] = 0;
    }
}
void func_151B19A4(void *effect, void *payload, u8 message) {
    s32 target;
    u8 *state;

    target = *(s32 *)((u8 *)effect + 0x28);
    if ((message == 0) || (message == 0x13)) {
        if ((target == *(s32 *)payload) ||
            (*(u8 *)((u8 *)effect + 0x2C) == *(u8 *)((u8 *)payload + 4))) {
            effectNodeDestroy(effect);
        }
    } else {
        state = (u8 *)effect + 0x28;
        if (message == 0x2D) {
            if (*(s32 *)payload == *(s32 *)state) {
                *(s32 *)state = *(s32 *)((u8 *)payload + 4);
                *(u8 *)(state + 4) = *(u8 *)((u8 *)payload + 9);
                return;
            }
            if (*(s32 *)((u8 *)payload + 4) == *(s32 *)state) {
                *(s32 *)state = *(s32 *)payload;
                *(u8 *)(state + 4) = *(u8 *)((u8 *)payload + 8);
            }
        }
    }
}
void func_151B1918(u8 *arg0);

void func_151B1A58(void *effect) {
    func_151B1918(effect);
    func_1514933C(effect);
}
void func_151B1A84(void *effect) {
    func_151B1918(effect);
    func_15149368(effect);
}
