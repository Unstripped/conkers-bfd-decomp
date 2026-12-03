#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_173D40.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dispatch_position_groups.md
 */

struct Game71820CollisionState;

s32 collisionFindGround(Vec3f *, u16, f32, Game71820Hit *);
void collisionHitFromState(Game71820Hit *, struct Game71820CollisionState *);

s32 actorProbeBoneGround(f32 *out, void *actor, Game71820Hit *hit, u8 boneChoice) {
    Vec3f position;
    s32 bone;

    if ((boneChoice != 1) && (boneChoice != 2)) {
        return 0;
    }
    if (boneChoice == 1) {
        bone = 0x13;
    } else {
        bone = 0x17;
    }
    matrixGetTranslation(*(void **)((u8 *)actor + 0x1D4), bone, out);
    if (hit == 0) {
        return 1;
    }
    position.x = out[0];
    position.y = out[1] + 10.0f;
    position.z = out[2];
    collisionHitFromState(hit, actor);
    return collisionFindGround(&position, 0, out[1] - 50.0f, hit);
}
s32 func_151420F8();
u32 scenePointFindActorInside(u32, s32, s32 *);
extern s32 currentLevel;
extern u8 actors[];

s32 func_15146970(u32 kind, void *actor) {
    switch (kind) {
    case 8:
        return 0x10;
    case 7:
        return 0xF;
    case 5:
        return 5;
    case 2:
        return 2;
    case 0:
        return 0;
    case 1:
        if (currentLevel == 4) {
            if (func_151420F8(actor) != 0) {
                return 6;
            }
            return 3;
        }
        return 1;
    case 4:
        return 4;
    case 3:
        return 3;
    case 6: {
        const s32 ids[5] = { 0x401D, 0x401E, 0x401F, 0x4020, 0x4021 };

        if (scenePointFindActorInside(((u8 *)actor - actors) / 0x32C, 5, (s32 *)ids) == -1) {
            return -1;
        }
    }
        return 6;
    default:
        return -1;
    }
}
typedef struct Game173D40Effect {
    s32 countBase;
    s32 countRange;
    Vec3f position;
    f32 speedBase;
    f32 speedRange;
    s16 angleBase;
    s16 angleRange;
    s16 pitchBase;
    s16 pitchRange;
    f32 directionBase;
    f32 directionRange;
    f32 jitter;
    f32 sizeBase;
    f32 sizeRange;
    f32 scale;
    u8 kind;
    u8 pad3D;
    s16 lifeBase;
    s16 lifeRange;
} Game173D40Effect;

void func_15150F90(Game173D40Effect *, u8, u8, s32);

void func_15146A98(void *actor, s32 boneChoice, s32 strength) {
    Vec3f position;
    Game173D40Effect effect;

    if (*(s32 *)((u8 *)actor + 0x1D4) == 0) {
        return;
    }
    actorProbeBoneGround(&position.x, actor, 0, boneChoice);
    effect.countBase = 5;
    effect.countRange = 0x16;
    effect.position = position;
    effect.speedBase = 0.024999999f;
    effect.speedRange = 0.0199f;
    effect.angleBase = 0;
    effect.angleRange = 0xFF;
    effect.pitchBase = -0x14;
    effect.pitchRange = 0xE;
    effect.kind = 3;
    effect.lifeBase = 0x19;
    effect.lifeRange = 0x19;
    effect.directionBase = 6.0f;
    effect.directionRange = 3.0f;
    effect.jitter = 7.9760003f;
    effect.sizeBase = -0.40300003f;
    effect.sizeRange = 0.284f;
    effect.scale = 0.95355f;
    func_15150F90(&effect, 0, 0xFF, 1);
}
void func_15146BF8(s32 actor, s32 boneChoice, s32 strength, s32 variant);

void func_15146BB8(s32 actor, s32 boneChoice, s32 strength) {
    func_15146BF8(actor, boneChoice, strength, 0);
}
void func_15146BD8(s32 actor, s32 boneChoice, s32 strength) {
    func_15146BF8(actor, boneChoice, strength, 1);
}
void func_15141F78(u8, void *, f32, u8, void *, u8);
extern f32 D_800A5720;
extern f32 D_800A5724;

void func_15146BF8(s32 actor, s32 boneChoice, s32 strength, s32 variant) {
    f32 position[3];
    Game71820Hit hit;

    if (*(s32 *)(actor + 0x1D4) != 0) {
        if (actorProbeBoneGround(position, (void *)actor, &hit, boneChoice) != 0) {
            func_15141F78((u8)variant != 0 ? 0xC : 0xB, &hit,
                          (f32)strength * D_800A5720,
                          (u32)(*(f32 *)(actor + 0x40) * D_800A5724),
                          position, boneChoice);
            if (strength >= 0x73) {
                impactBurstEmit(2, position, hit.object, 1.0f, 1.0f);
            }
        }
    }
}

void func_15146D60(void *actor, s32 boneChoice, s32 strength) {
    f32 position[3];
    Game71820Hit hit;

    if (*(s32 *)((u8 *)actor + 0x1D4) == 0) {
        return;
    }
    if (actorProbeBoneGround(position, actor, &hit, boneChoice) != 0) {
        func_15141F78(0xA, &hit, (f32)strength * 0.011764706f,
                      (u32)(*(f32 *)((u8 *)actor + 0x40) * 0.7111111f),
                      position, boneChoice);
    }
}
f32 randomUnitFloat(void);
u8 func_151D8E20(void);
void particleSplatSpawn(u8, f32, u8, s32, f32 *, s16, u8, u8, u8, u8, s32);

void func_15146E84(void *actor, s32 boneChoice, s32 strength) {
    f32 position[3];
    Game71820Hit hit;
    u8 kind;
    f32 ground[3];

    if (*(s32 *)((u8 *)actor + 0x1D4) == 0) {
        return;
    }
    if (actorProbeBoneGround(position, actor, &hit, boneChoice) == 0) {
        return;
    }
    kind = func_151D8E20();
    if (strength >= 0x47) {
        impactBurstEmit(kind, position, hit.object, 1.0f, 1.0f);
    }
    ground[0] = position[0];
    ground[1] = hit.height;
    ground[2] = position[2];
    if (randomU32() & 1) {
        particleSplatSpawn(kind,
                       randomUnitFloat() * 10.0f + 10.0f,
                       randomU32() % 101U + 0x64,
                       (s32)hit.points, ground,
                       (randomU32() % 41U) + 0x50,
                       1, 1, 0, 0xFF, 1);
        return;
    }
    func_151DAB58(kind, randomUnitFloat() * 8.0f + 5.0f,
                   randomU32() % 101U + 0x64,
                   ground, 1, 0xFF, 1);
}
void func_1514C678(f32, f32, f32, f32, s16, s16, s16, u8, s32, f32, s32, u8);

void func_15147040(void *actor, s32 boneChoice, s32 strength) {
    f32 coordinates[3];
    s16 count;

    if (*(s32 *)((u8 *)actor + 0x1D4) == 0) {
        return;
    }
    actorProbeBoneGround(coordinates, actor, 0, boneChoice);
    count = (randomU32() % 11U) + 5;
    func_1514C678(coordinates[0], coordinates[1], coordinates[2], randomUnitFloat() * 11.0f,
                  0, 0xFF, count, 0x16, 0, 0.0f, 0, 0xFF);
}
typedef struct Game173D40Particle {
    s32 flags, field4;
    s16 kind, duration;
    s32 fieldC, field10;
    u8 color0[4], color1[4];
    u8 field1C, field1D;
    s16 field1E, field20, field22;
    f32 field24, size0, size1;
    f32 position[3];
    u8 pad3C[0xC];
    f32 direction[3];
    f32 field54;
    s32 flags58;
    u8 pad5C[4];
    u8 field60, field61, field62;
    s8 field63;
    u8 pad64[0xC];
} Game173D40Particle;

void *func_10022EC0(void *, const void *, u32);
void *func_15130374(void *, u8, s32, u8, s32);
void yawPitchRadiusToVector(s16, s16, f32, void *);
extern f32 D_800A5730, D_800A5734, D_800A5738;

s32 func_151470FC(s32 arg0, s32 arg1, f32 x, f32 y, f32 z,
                   s32 arg5, s32 arg6, s32 arg7, s32 yaw, s32 arg9,
                   s32 arg10, s32 arg11, s32 arg12, s32 arg13, s32 arg14) {
    Game173D40Particle packet;
    void *particle;
    f32 extra;
    f32 fraction;
    u32 pitchRandom;

    packet.field1D = 0x29;
    packet.kind = 0xE03;
    packet.flags = 0x200005;
    packet.field4 = 0;
    packet.duration = (randomU32() & 0xFU) + 0x14;
    packet.fieldC = 0;
    packet.field10 = 0;
    packet.color1[0] = 0xB0;
    packet.color1[1] = 0xA0;
    packet.color1[2] = 0x2A;
    packet.color0[0] = 0x40;
    packet.color0[1] = 0xB;
    packet.color0[2] = 0x6A;
    packet.color0[3] = 0xFF;
    packet.color1[3] = (randomU32() % 101U) + 0x64;
    packet.field1C = 0xFF;
    packet.field60 = 3;
    packet.field61 = 3;
    packet.size1 = (randomUnitFloat() * 95.0f) + 101.0f;
    packet.position[0] = x;
    packet.position[1] = y;
    packet.position[2] = z;
    packet.size0 = packet.size1;
    pitchRandom = randomU32();
    fraction = randomUnitFloat();
    yawPitchRadiusToVector(yaw, (s16) ((pitchRandom % 11U) - 0xB), ((fraction * 396.0f) + 202.0f) * D_800A5730, &packet.direction);
    packet.flags58 = 0xE05;
    packet.field54 = 0.0f;
    if (randomU32() & 1) {
        packet.flags58 |= 0x40;
    }
    if (randomU32() & 1) {
        packet.flags58 |= 0x80;
    }
    packet.field62 = 0xA;
    packet.field63 = -1;
    packet.field1E = 0x14;
    packet.field20 = 0xC;
    packet.field22 = 0x1B;
    packet.field24 = D_800A5734;
    extra = D_800A5738;
    particle = func_15130374(&packet, 1, 4, arg14, 1);
    if (particle != 0) {
        func_10022EC0((u8 *)particle + 0xA8, &extra, 4);
    }
    return 1;
}
extern s32 (*D_8008FD04)(void);

void func_15147318(void *actor, s32 boneChoice, s32 strength) {
    f32 position[3];
    Game71820Hit hit;

    if (*(s32 *)((u8 *)actor + 0x1D4) == 0) {
        return;
    }
    if (actorProbeBoneGround(position, actor, &hit, boneChoice) != 0) {
        if (strength >= 0x73) {
            impactBurstEmit(0, position, hit.object, 1.0f, 1.0f);
        }
        func_15141F78(D_8008FD04(), &hit,
                      (f32)strength * 0.0076923077f,
                      (u32)(*(f32 *)((u8 *)actor + 0x40) * 0.7111111f),
                      position, boneChoice);
    }
}
extern s32 (*D_8008FD1C)(void);

void func_15147478(void *actor, s32 boneChoice, s32 strength) {
    f32 position[3];
    Game71820Hit hit;

    if (*(s32 *)((u8 *)actor + 0x1D4) == 0) {
        return;
    }
    if (actorProbeBoneGround(position, actor, &hit, boneChoice) != 0) {
        func_15141F78(D_8008FD1C(), &hit,
                      (f32)strength * 0.0076923077f,
                      (u32)(*(f32 *)((u8 *)actor + 0x40) * 0.7111111f),
                      position, boneChoice);
        if (strength >= 0x73) {
            impactBurstEmit(6, position, hit.object, 1.0f, 1.0f);
        }
    }
}
extern s32 (*D_8008FD30)(void);

void func_151475D8(void *actor, s32 boneChoice, s32 strength) {
    f32 position[3];
    Game71820Hit hit;

    if (*(s32 *)((u8 *)actor + 0x1D4) == 0) {
        return;
    }
    if (actorProbeBoneGround(position, actor, &hit, boneChoice) != 0) {
        func_15141F78(D_8008FD30(), &hit,
                      (f32)strength * 0.0076923077f,
                      (u32)(*(f32 *)((u8 *)actor + 0x40) * 0.7111111f),
                      position, boneChoice);
        if (strength >= 0x73) {
            impactBurstEmit(0xB, position, hit.object, 1.0f, 1.0f);
        }
    }
}
