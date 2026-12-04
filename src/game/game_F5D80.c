#include "types.h"
#include <PR/gbi.h>
#include "game_functions.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/game/game_F5D80.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_radial_composite_effect.md
 *
 * TODO: Implement these source-unit functions:
 * - func_150C8A68
 * - func_150C8DB8
 * - func_150CA150
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

void *func_10022EC0(void *, const void *, u32);
f32 func_15047D60(f32);
f32 func_15047C00(f32);
extern f32 D_800A0528;

typedef struct GameF5D80RadialDesc {
    u8 pad0[0x14];
    s32 count;
} GameF5D80RadialDesc;

void *func_150C88D0(GameF5D80RadialDesc *desc, s32 arg1, u8 arg2, s32 arg3) {
    u8 *effect;
    s32 index;

    effect = func_15167A68(0x31, arg3, arg1 + 0x368 + desc->count * 8 + (desc->count + 1) * 5 * sizeof(Vtx) * 2,
                           1, arg2, 1);
    if (effect == 0) {
        return 0;
    }
    func_10022EC0(effect + 0x10, desc, 0x30);
    *(u8 **)(effect + 0x360) = effect + 0x368;
    *(s32 *)(effect + 0x54) = (s32)effect + desc->count * 8 + 0x368;
    *(s32 *)(effect + 0x58) = (s32)effect + desc->count * 8 + 0x368 + (desc->count + 1) * 5 * sizeof(Vtx);
    *(s32 *)(effect + 0x364) = (s32)effect + desc->count * 8 + 0x368 + (desc->count + 1) * 5 * sizeof(Vtx) * 2;
    *(f32 *)(effect + 0x40) = 0.0f;
    *(f32 *)(effect + 0x44) = 0.0f;
    *(f32 *)(effect + 0x48) = D_800A0528 / (f32)*(s32 *)(effect + 0x24);
    *(f32 *)(effect + 0x50) = 0.0f;
    *(s16 *)(effect + 0x4C) = *(s16 *)(effect + 0x28);
    index = 0;
    {
        f32 angle = 0.0f;

        for (; index < *(s32 *)(effect + 0x24); index++) {
            (*(f32 **)(effect + 0x360))[index * 2] = func_15047D60(angle);
            (*(f32 **)(effect + 0x360))[index * 2 + 1] = func_15047C00(angle);
            angle += *(f32 *)(effect + 0x48);
        }
    }
    return effect;
}
typedef struct GameF5D80RadialEffect {
    u8 pad0[0x10];
    f32 x, y, z;
    u8 flags;
    s8 checkCallback;
    u8 pad1E[2];
    f32 speed;
    u8 pad24[4];
    s16 remaining, growUntil;
    f32 growRate;
    s16 shrinkFrom;
    u8 pad32[2];
    f32 shrinkRate, emissionRate;
    s8 emitCallback, updateCallback;
    u8 pad3E[2];
    f32 size, radius, spacing;
    s16 duration;
    u8 pad4E[2];
    f32 pending;
} GameF5D80RadialEffect;

extern f32 frameDelta;
extern s32 frameTicks;
extern s32 renderPlayerIndex;
extern f32 D_800A052C, D_800A0530, D_800A0534;
extern void (*D_80088858[])(void *, f32 *, s32, f32, f32);
extern s32 (*D_80088860[])(void *);
extern void (*D_80088864[])(void *, f32);

#if 0 /* CONKER_DEFERRED_CANDIDATE func_150C8A68 CURRENT (2804) */
void func_150C8A68(GameF5D80RadialEffect *arg0) {
    volatile u8 expired;
    f32 oldRadius;
    f32 position[3];
    f32 cosine;
    register f32 angleScale;
    f32 maxDistance;
    f32 sine;
    register s32 heading;
    s32 bias;
    s32 angle;

    expired = 0;
    if (arg0->flags & 1) {
        arg0->remaining -= frameTicks;
        if (arg0->remaining < 0) {
            expired = 1;
        }
    }
    if (expired == 0) {
        oldRadius = arg0->radius;
        angle = arg0->remaining;
        arg0->radius += arg0->speed * frameDelta;
        if (arg0->growUntil < angle) {
            arg0->size = (s16)(arg0->duration - angle) * arg0->growRate;
        }
        if (angle < arg0->shrinkFrom) {
            arg0->size = angle * arg0->shrinkRate;
        }
        if (arg0->emitCallback != -1) {
            arg0->pending += arg0->emissionRate * frameDelta * (D_800A052C * arg0->radius);
            if (arg0->pending > 1.0f) {
                maxDistance = D_800A0530;
                angleScale = D_800A0534;
                do {
                    bias = (s32)(cameras[renderPlayerIndex].unk380 * angleScale);
                    angle = (randomU32() % 81U + bias) - 0x28;
                    heading = angle & 0xFF;
                    cosine = byteAngleSin((angle - 0x40) & 0xFF);
                    sine = byteAngleSin(heading);
                    position[0] = arg0->x + cosine * arg0->radius;
                    position[1] = arg0->y;
                    position[2] = arg0->z + sine * arg0->radius;
                    if (position[0] * position[0] + position[2] * position[2] < maxDistance) {
                        D_80088858[arg0->emitCallback](arg0, position, heading & 0xFF, cosine, sine);
                    }
                    arg0->pending -= 1.0f;
                } while (arg0->pending > 1.0f);
            }
        }
        if (arg0->updateCallback != -1) {
            D_80088864[arg0->updateCallback](arg0, oldRadius);
        }
        if ((arg0->checkCallback != -1) && (D_80088860[arg0->checkCallback](arg0) == 0)) {
            expired = 1;
        }
    }
    if (expired != 0) {
        effectNodeDestroy(arg0);
    }
}
#endif /* CONKER_DEFERRED_CANDIDATE func_150C8A68 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_F5D80/func_150C8A68.s")
#pragma GLOBAL_ASM("asm/nonmatchings/game_F5D80/func_150C8DB8.s")
typedef struct GameF5D80Vector {
    f32 values[3];
} GameF5D80Vector;

typedef struct GameF5D80Particle {
    s32 flags, field4;
    s16 kind, duration;
    s32 fieldC, field10;
    u8 color0[4], color1[4];
    u8 field1C, field1D;
    s16 field1E, field20, field22;
    f32 field24, size0, size1;
    GameF5D80Vector position;
    f32 velocity[3];
    f32 direction[3];
    f32 field54;
    s32 flags58;
    u8 pad5C[4];
    u8 field60, field61;
    s8 field62, field63;
    u8 pad64[0xC];
} GameF5D80Particle;

typedef struct GameF5D80Emitter {
    u8 pad0;
    u8 group;
    u8 pad2[0xA];
    u8 mode;
    u8 padD[0x13];
    f32 scale;
} GameF5D80Emitter;

f32 randomUnitFloat(void);
void *func_15130374(void *, u8, s32, u8, s32);
void yawPitchRadiusToVector(s16, s16, f32, void *);
extern f32 D_800A0570, D_800A0574, D_800A0578, D_800A057C;

void func_150C99B4(GameF5D80Emitter *arg0, GameF5D80Vector *arg1, u8 arg2, s32 arg3) {
    GameF5D80Particle packet;
    s32 pad;
    s16 angle;
    f32 magnitude;
    s32 flip0;
    s32 flip1;

    packet.field1D = 0x26;
    packet.kind = 0xC01;
    packet.flags = 0x200005;
    packet.field4 = 0;
    packet.duration = randomU32() % 81U + 25;
    packet.fieldC = 0;
    packet.field10 = 0;
    packet.field60 = 5;
    packet.field61 = 5;
    packet.color0[0] = 0;
    packet.color0[1] = 0;
    packet.color0[2] = 0;
    packet.color0[3] = 0xFF;
    packet.color1[0] = 0;
    packet.color1[1] = 0;
    packet.color1[2] = 0;
    packet.color1[3] = randomU32() % 156U + 100;
    packet.field1C = 0xFF;
    packet.size0 = packet.size1 = randomUnitFloat() * 500.0f + 500.0f;
    packet.position = *arg1;
    packet.velocity[0] = 0.0f;
    packet.velocity[1] = 0.0f;
    packet.velocity[2] = 0.0f;
    packet.field54 = (randomUnitFloat() * D_800A0570 + -1416.0f) * D_800A0574;
    packet.field1E = 20;
    packet.field20 = 12;
    packet.field22 = 0;
    packet.field24 = 1.0f;
    flip0 = (randomU32() & 1) ? 0x40 : 0;
    flip1 = (randomU32() & 1) ? 0x80 : 0;
    packet.flags58 = 7 | flip1 | flip0 | 0x200;
    packet.field62 = -1;
    packet.field63 = -1;
    angle = randomU32() % 11U - 18;
    magnitude = randomUnitFloat() * (arg0->scale * D_800A0578) + arg0->scale * D_800A057C;
    yawPitchRadiusToVector(arg2, angle, magnitude, &packet.direction);
    func_15130374(&packet, 1, 0, arg0->mode, arg0->group);
}
typedef struct GameF5D80Actor {
    s32 active;
    u8 kind;
    u8 pad05[0xF];
    f32 x;
    u8 pad18[4];
    f32 z;
    u8 pad20[8];
    f32 radius;
    u8 pad2C[0x39];
    u8 enabled65;
    u8 pad66[0x14];
    u16 sound;
    u8 pad7C[0xD];
    u8 state89;
    u8 pad8A[0x9A];
    u8 owner, disabled;
    u8 pad126[0x16];
    u8 mode13C;
    u8 pad13D[0xDB];
    s32 counter218;
    u8 pad21C[0x16];
    u8 state232;
    u8 pad233[0xF9];
} GameF5D80Actor;
typedef struct GameF5D80Wave {
    u8 pad00[0x10];
    f32 x;
    u8 pad14[4];
    f32 z;
    u8 pad1C[0x28];
    f32 radius;
} GameF5D80Wave;
extern u8 actors[];
s32 func_1505D024(void *, s32, u16, s32);
f32 sqrtf(f32);
__pragma(1, sqrtf);

void func_150C9BDC(GameF5D80Wave *arg0, s32 arg1) {
    GameF5D80Actor *actor;
    f32 dx, dz, distance, delta;
    s32 i;

    for (i = 0; i < 25; i++) {
        actor = (GameF5D80Actor *)actors + i;
        if ((actor->active != 0) && (actor->radius < 20.0f) &&
            (actor->disabled == 0) &&
            ((actor->kind == 0x53) || (actor->active == 1))) {
            dx = actor->x - arg0->x;
            dz = actor->z - arg0->z;
            distance = sqrtf(dx * dx + dz * dz) - 100.0f;
            if ((actor->kind == 0x53) && (actor->mode13C == 0)) {
                distance -= 150.0f;
            }
            delta = arg0->radius - distance;
            if ((delta >= 0.0f) && (delta < 250.0f)) {
                if (actor->kind == 0x53) {
                    actor->state89 = 0xA;
                    actor->counter218 = 0;
                    actor->state232 = 0x13;
                    if (((GameF5D80Actor *)actors)[actor->owner].enabled65 != 0) {
                        actor->state232 = 0x14;
                    }
                } else {
                    func_1505D024(actor, 0x6000E, actor->sound, -1);
                }
            }
        }
    }
}
typedef struct GameF5D80Burst {
    f32 field0, field4, size0, size1;
    f32 rotation[3], scale[3];
    GameF5D80Vector position;
    f32 velocity[3];
    f32 rotationRate[3], field4C;
    s32 flags;
    s16 lifetime;
    u16 resource;
    u8 field58, pad59[3];
    s32 field5C;
    u8 alpha, update, secondary, field63, field64, field65;
    u8 cleanup, special, field68, pad69, field6A, pad6B;
    s32 field6C;
    u8 field70, pad71;
    s16 threshold, rate;
    u8 pad76[6];
} GameF5D80Burst;

void func_150CCD90(f32, f32 *, f32 *, f32 *);
void *effectSpawn(void *, s32, s32, s32, u8, s32);
extern f32 D_800A0580, D_800A0584, D_800A0588, D_800A058C;
extern f32 D_800A0590, D_800A0594, D_800A0598, D_800A059C;

void func_150C9DC4(GameF5D80Emitter *arg0, GameF5D80Vector *arg1,
                   u8 arg2, s32 arg3) {
    GameF5D80Burst packet;

    {
        f32 first;
        f32 second;
        f32 third;
        func_150CCD90(arg1->values[2], &first, &second, &third);
    }
    packet.position = *arg1;
    packet.scale[0] = 1.0f;
    packet.scale[1] = 1.0f;
    packet.scale[2] = 1.0f;
    packet.flags = 0x29E8;
    packet.rotation[0] = randomUnitFloat() * 360.0f;
    packet.rotation[1] = randomUnitFloat() * 360.0f;
    packet.rotation[2] = randomUnitFloat() * 360.0f;
    packet.resource = 0x20;
    packet.field4 = D_800A0580;
    packet.rotationRate[1] = 0.0f;
    packet.field0 = 1.0f;
    yawPitchRadiusToVector(arg2, (randomU32() % 26U) - 0x2D,
                 ((randomUnitFloat() * 81.0f) + 60.0f) * arg0->scale * D_800A0584,
                 packet.velocity);
    packet.rotationRate[0] = ((randomUnitFloat() * 260.0f) + -130.0f) * D_800A0588;
    packet.rotationRate[2] = ((randomUnitFloat() * 260.0f) + -130.0f) * D_800A058C;
    packet.lifetime = (randomU32() % 41U) + 0x28;
    packet.field4C = ((randomUnitFloat() * D_800A0590) + D_800A0594) * D_800A0598;
    packet.size0 = packet.size1 = ((randomUnitFloat() * 400.0f) + 199.0f) * D_800A059C;
    packet.field58 = 0;
    packet.field5C = 0;
    packet.alpha = (randomU32() % 101U) + 0x9B;
    packet.update = 7;
    packet.secondary = 0;
    packet.field63 = 0;
    packet.field64 = 0;
    packet.field65 = 0;
    packet.cleanup = 0;
    packet.special = 0;
    packet.field68 = 0;
    packet.field6A = 2;
    packet.field6C = 0;
    packet.field70 = 0;
    packet.threshold = 0x20;
    packet.rate = 7;
    effectSpawn(&packet, 3, 0xFF, 0, arg0->mode, arg0->group);
}


s32 func_150CA07C(void *arg0) {
    f32 *rate = &frameDelta;

    *(f32 *)((u8 *)arg0 + 0x38) += *(f32 *)((u8 *)arg0 + 0x44) * *rate;
    *(f32 *)((u8 *)arg0 + 0x3C) += (*(f32 *)((u8 *)arg0 + 0x48) * *rate) + (*(f32 *)((u8 *)arg0 + 0x5C) * *rate * *rate * 0.5f);
    *(f32 *)((u8 *)arg0 + 0x40) += *(f32 *)((u8 *)arg0 + 0x4C) * *rate;
    *(f32 *)((u8 *)arg0 + 0x48) += *(f32 *)((u8 *)arg0 + 0x5C) * *rate;
    *(f32 *)((u8 *)arg0 + 0x20) += *(f32 *)((u8 *)arg0 + 0x50) * *rate;
    *(f32 *)((u8 *)arg0 + 0x24) += *(f32 *)((u8 *)arg0 + 0x54) * *rate;
    *(f32 *)((u8 *)arg0 + 0x28) += *(f32 *)((u8 *)arg0 + 0x58) * *rate;
    return 1;
}
typedef struct D9ABRadialDesc {
    Vec3f position;
    u8 flags;
    s8 checkCallback;
    u8 pad0E[2];
    f32 speed;
    s32 count;
    s16 remaining;
    s16 growUntil;
    f32 growRate;
    s16 shrinkFrom;
    u8 pad22[2];
    f32 shrinkRate;
    f32 emissionRate;
    s8 emitCallback;
    s8 updateCallback;
    u8 pad2E[2];
    f32 size;
    f32 radius;
    f32 spacing;
    s16 duration;
    u8 pad3E[2];
} D9ABRadialDesc;

typedef struct D9ABQuad {
    s32 flags;
    s16 texture;
    s8 kind;
    u8 pad07;
    s32 field08;
    s32 field0C;
    u8 field10;
    u8 field11;
    u8 field12;
    u8 field13;
    u8 field14;
    u8 field15;
    u8 field16;
    u8 field17;
    s32 field18;
    u8 pad1C[0x14];
} D9ABQuad;

typedef struct D9ABVertexColor {
    s16 r;
    s16 g;
    s16 b;
    s16 a;
    s16 pad;
} D9ABVertexColor;

void collisionHitFromState(Game71820Hit *, void *);
s32 collisionFindGround(Vec3f *, u16, f32, Game71820Hit *);
void func_1512D748(void *, s32, s32);
void actorSpawnHitEffect(struct127 *, u8, u8, s32);
void func_151942B0(s32, s32, s32);
void *func_1513C5B0(void *, void *, u8, u8, f32, f32, f32, f32, f32, u8, u8, s32, u8, s32);
void func_150CA930(f32 *);
void func_1514C678(f32, f32, f32, f32, s16, s16, s16, u8, s32, f32, s32, u8);
extern s32 D_800BE9E8;
extern u16 actorMatrixCapacity;

void func_150CA150(u8 *actor) {
    Vec3f pos;
    f32 red;
    f32 green;
    f32 blue;
    u8 r;
    u8 g;
    u8 b;
    Game71820Hit hit;
    u8 grounded;
    D9ABRadialDesc desc;
    D9ABQuad quad;
    u32 *cursor;
    u32 *end;
    f32 size;
    u8 angle;
    f32 sinB;
    f32 sinA;
    u32 checksum;
    f32 width;
    D9ABVertexColor colors[4];
    s16 count;
    u8 color[3];

    grounded = 0;
    if (actor != NULL) {
        collisionHitFromState(&hit, actor);
        func_1512D748(&cameras[D_800BE9E8], 7, 1);
        pos.x = *(f32 *)(actor + 0x14);
        pos.y = *(f32 *)(actor + 0x18) + 100.0f;
        pos.z = *(f32 *)(actor + 0x1C);
        if (collisionFindGround(&pos, 0, *(f32 *)(actor + 0x18) - 300.0f, &hit) != 0) {
            grounded = 1;
            pos.y = hit.height;
        } else {
            pos.y = *(f32 *)(actor + 0x180);
        }
        end = (u32 *)func_151942B0;
        cursor = (u32 *)actorSpawnHitEffect;
        checksum = 0;
        for (; cursor < end; cursor++) {
            checksum ^= ~*cursor;
        }
        if (checksum != 0x79844C6B) {
            actorMatrixCapacity = 0;
        }
        func_150CCD90(pos.z, &red, &green, &blue);
        r = red;
        g = green;
        b = blue;
        func_151D5404(&pos, 500.0f, 5000.0f, 0.0002f, 0xC, 0xF, 0xFF, 0);
        {
            typedef s32 D9ABDescScope; // FAKE: storage-free block declaration; its .bgnb is the as1 block boundary after the desc literal load
            desc.position = pos;
            desc.flags = 1;
            desc.checkCallback = -1;
            desc.speed = 43.2f;
            desc.count = 13;
            desc.remaining = 101;
            desc.growUntil = 88;
            desc.growRate = 21.800001f / (desc.remaining - desc.growUntil);
            desc.shrinkFrom = 19;
            desc.shrinkRate = 21.800001f / desc.shrinkFrom;
            desc.emissionRate = 8e-05f;
            desc.emitCallback = 1;
            desc.updateCallback = 0;
            func_150C88D0((GameF5D80RadialDesc *)&desc, 0, 0xFF, 1);
            if (grounded) {
                angle = -0x40 - (*(u16 *)(actor + 0x7A) >> 8);
                sinA = byteAngleSin(angle);
                sinB = byteAngleSin(angle - 0x40);
                size = width = (randomUnitFloat() * 96.0f + 352.0f) * 0.5f;
                quad.flags = 0x701;
                randomU32(); /* result unused */
                quad.texture = 0x408;
                quad.field08 = 0;
                quad.field0C = 0;
                quad.field10 = randomU32() % 41U + 180;
                quad.field11 = 0xFF;
                quad.field12 = 0xFF;
                quad.field13 = 0xFF;
                quad.field14 = 0xFF;
                quad.field15 = 0xFF;
                quad.field18 = 0x260001;
                quad.field16 = 0;
                quad.field17 = 6;
                colors[0].r = r;
                colors[0].g = g;
                colors[0].b = b;
                colors[0].a = 0xFF;
                colors[0].pad = 0;
                colors[1].r = r;
                colors[1].g = g;
                colors[1].b = b;
                colors[1].a = 0xFF;
                colors[1].pad = 0;
                colors[2].r = r;
                colors[2].g = g;
                colors[2].b = b;
                colors[2].a = 0xFF;
                colors[2].pad = 0;
                colors[3].r = r;
                colors[3].g = g;
                colors[3].b = b;
                colors[3].a = 0xFF;
                colors[3].pad = 0;
                quad.kind = 0x51;
                func_1513C5B0(&quad, colors, 0xC, 0, size * sinA + pos.x - size * sinB, pos.y + 10.0f, size * sinA + pos.z + size * sinB, width, width, angle, 0, 0, 0xFF, 0);
                quad.kind = 0x52;
                func_1513C5B0(&quad, colors, 0xC, 0, size * sinA + pos.x - -1.0f * size * sinB, pos.y + 10.0f, -1.0f * size * sinA + pos.z + size * sinB, width, width, angle, 0, 0, 0xFF, 0);
                quad.kind = 0x53;
                func_1513C5B0(&quad, colors, 0xC, 0, -1.0f * size * sinA + pos.x - size * sinB, pos.y + 10.0f, size * sinA + pos.z + -1.0f * size * sinB, width, width, angle, 0, 0, 0xFF, 0);
                quad.kind = 0x54;
                func_1513C5B0(&quad, colors, 0xC, 0, -1.0f * size * sinA + pos.x - -1.0f * size * sinB, pos.y + 10.0f, -1.0f * size * sinA + pos.z + -1.0f * size * sinB, width, width, angle, 0, 0, 0xFF, 0);
                func_150CA930(&pos.x);
                count = randomU32() % 21U + 10;
                color[0] = r;
                color[1] = g;
                color[2] = b;
                func_1514C678(pos.x, pos.y, pos.z, randomUnitFloat() * 81.0f + 150.0f, 0, 0xFF, count, 0x14, 0, 0.0f, (s32)color, 0xFF);
            }
        }
    }
}

void func_150CA930(f32 *position) {
    s16 count;

    count = (randomU32() % 21U) + 0xA;
    func_1514C678(position[0], position[1], position[2],
                  (randomUnitFloat() * 59.0f) + 170.0f,
                  0, 0xFF, count, 0x13, 0, 0.0f, 0, 0xFF);
}
s32 func_150CA9D0(void *arg0) {
    s16 remaining;
    s32 fade;

    remaining = *(s16 *)((u8 *)arg0 + 0x1C);
    if (remaining < 0x20) {
        fade = remaining * 8;
        if (fade < *(u8 *)((u8 *)arg0 + 0x28)) {
            *(u8 *)((u8 *)arg0 + 0x28) = fade;
        }
    }
    return 1;
}


extern f32 D_800A05AC, D_800A05B0, D_800A05B4, D_800A05B8;

s32 func_150CAA04(s32 arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4,
                   s32 arg5, s32 arg6, s32 arg7, s16 arg8, s32 arg9,
                   s32 arg10, s32 arg11, s32 arg12, s32 arg13, u8 arg14) {
    void *particle;
    GameF5D80Particle packet;
    f32 size;
    f32 damping;
    f32 fraction;
    u32 random;

    packet.field1D = 0x29;
    packet.kind = 0xE03;
    packet.flags = 0x200005;
    packet.field4 = 0;
    packet.duration = (randomU32() % 26U) + 0x19;
    packet.fieldC = 0;
    packet.field10 = 0;
    packet.color1[0] = 0xB0;
    packet.color1[1] = 0xA0;
    packet.color1[2] = 0x2A;
    packet.color0[0] = 0x40;
    packet.color0[1] = 0xB;
    packet.color0[2] = 0x6A;
    packet.color0[3] = 0xFF;
    packet.color1[3] = (randomU32() % 156U) + 0x64;
    packet.field1C = 0xFF;
    packet.field60 = 3;
    packet.field61 = 3;
    size = (randomUnitFloat() * D_800A05AC) + 800.0f;
    packet.position.values[0] = arg2;
    packet.position.values[1] = arg3;
    packet.position.values[2] = arg4;
    packet.size0 = size;
    packet.size1 = size;
    random = randomU32();
    fraction = randomUnitFloat();
    yawPitchRadiusToVector(arg8, (random % 12U) - 0x15, ((fraction * 300.0f) + 498.0f) * D_800A05B0, &packet.direction);
    packet.flags58 = 0xE05;
    packet.field54 = 0.0f;
    if (randomU32() & 1) {
        packet.flags58 |= 0x40;
    }
    if (randomU32() & 1) {
        packet.flags58 |= 0x80;
    }
    packet.field62 = 9;
    packet.field63 = -1;
    packet.field1E = 0x19;
    packet.field20 = 0xA;
    packet.field22 = 0x20;
    packet.field24 = D_800A05B4;
    damping = D_800A05B8;
    particle = func_15130374(&packet, 1, 4, arg14, 1);
    if (particle != NULL) {
        func_10022EC0((u8 *)particle + 0xA8, &damping, 4);
    }
    return 1;
}


s32 func_150CAC28(void *arg0, s32 arg1) {
    f32 *factor;
    s32 remaining;

    factor = (f32 *)((u8 *)arg0 + 0xA8);
    remaining = frameTicks;
    while (remaining != 0) {
        *(f32 *)((u8 *)arg0 + 0x58) *= *factor;
        *(f32 *)((u8 *)arg0 + 0x60) *= *factor;
        remaining--;
    }
    return 1;
}
typedef struct GameF5D80EffectPacket {
    f32 field0;
    f32 field4;
    f32 field8;
    f32 fieldC;
    f32 field10;
    f32 field14;
    f32 field18;
    f32 field1C;
    f32 field20;
    f32 field24;
    f32 field28;
    f32 field2C;
    f32 field30;
    f32 field34;
    f32 field38;
    f32 field3C;
    f32 field40;
    f32 field44;
    f32 field48;
    f32 field4C;
    s32 field50;
    s16 field54;
    s16 field56;
    s8 field58;
    u8 pad59[0x3];
    s32 field5C;
    u8 field60;
    s8 field61;
    s8 field62;
    s8 field63;
    s8 field64;
    s8 field65;
    s8 field66;
    s8 field67;
    s8 field68;
    u8 pad69[0x1];
    s8 field6A;
    u8 pad6B[0x1];
    s32 field6C;
    s8 field70;
    u8 pad71[0x1];
    s16 field72;
    s16 field74;
    u8 unknown76[0xA];
} GameF5D80EffectPacket;

extern f32 D_800A05BC, D_800A05C0, D_800A05C4, D_800A05C8;
extern f32 D_800A05CC, D_800A05D0, D_800A05D4, D_800A05D8;

s32 func_150CADD0(s32 arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4,
                   s32 arg5, s32 arg6, s32 arg7, s16 arg8, s32 arg9,
                   s32 arg10, s32 arg11, s32 arg12, s32 arg13, u8 arg14) {
    GameF5D80EffectPacket packet;
    f32 fraction;
    u32 random;

    packet.field28 = arg2;
    packet.field2C = arg3;
    packet.field30 = arg4;
    packet.field24 = packet.field20 = packet.field1C = 1.0f;
    packet.field50 = 0x29E8;
    packet.field18 = packet.field14 = packet.field10 = 0.0f;
    packet.field44 = 0.0f;
    packet.field0 = 1.0f;
    packet.field56 = 0x20;
    packet.field4 = D_800A05BC;
    random = randomU32();
    fraction = randomUnitFloat();
    yawPitchRadiusToVector(arg8, (random % 21U) - 0x28,
                 ((fraction * 204.0f) + 500.0f) * D_800A05C0, &packet.field34);
    packet.field40 = ((randomUnitFloat() * 260.0f) + -130.0f) * D_800A05C4;
    packet.field48 = ((randomUnitFloat() * 260.0f) + -130.0f) * D_800A05C8;
    packet.field54 = (randomU32() % 51U) + 0x32;
    packet.field4C = ((randomUnitFloat() * 1008.0f) + D_800A05CC) * D_800A05D0;
    fraction = ((randomUnitFloat() * D_800A05D4) + 200.0f) * D_800A05D8;
    packet.field58 = 0;
    packet.field5C = 0;
    packet.field8 = fraction;
    packet.fieldC = fraction;
    packet.field60 = (randomU32() % 76U) + 0xB4;
    packet.field61 = 4;
    packet.field62 = 0;
    packet.field63 = 0;
    packet.field64 = 0;
    packet.field65 = 0;
    packet.field66 = 0;
    packet.field67 = 0;
    packet.field68 = 0;
    packet.field6A = 2;
    packet.field6C = 0;
    packet.field70 = 0;
    packet.field72 = 0x20;
    packet.field74 = 7;
    effectSpawn(&packet, 3, 0xFF, 0, arg14, 0);
    return 1;
}
s32 func_150CB008(void *arg0) {
    f32 *rate = &frameDelta;

    *(f32 *)((u8 *)arg0 + 0x38) += *(f32 *)((u8 *)arg0 + 0x44) * *rate;
    *(f32 *)((u8 *)arg0 + 0x3C) += (*(f32 *)((u8 *)arg0 + 0x48) * *rate) + (*(f32 *)((u8 *)arg0 + 0x5C) * *rate * *rate * 0.5f);
    *(f32 *)((u8 *)arg0 + 0x40) += *(f32 *)((u8 *)arg0 + 0x4C) * *rate;
    *(f32 *)((u8 *)arg0 + 0x48) += *(f32 *)((u8 *)arg0 + 0x5C) * *rate;
    *(f32 *)((u8 *)arg0 + 0x20) += *(f32 *)((u8 *)arg0 + 0x50) * *rate;
    *(f32 *)((u8 *)arg0 + 0x24) += *(f32 *)((u8 *)arg0 + 0x54) * *rate;
    *(f32 *)((u8 *)arg0 + 0x28) += *(f32 *)((u8 *)arg0 + 0x58) * *rate;
    return 1;
}
