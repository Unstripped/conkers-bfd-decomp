#include "types.h"
#include <PR/mbi.h>
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_EF410.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_upstream_c_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_150C2C00
 * - func_150C3230
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

/* Burst descriptor read by func_15151A38 (game_17CAF0.c): each *Base/*Range pair is
 * random() % (range + 1) + base per particle. */
typedef struct GameEF410Burst {
    Vec3f position;
    f32 sizeBase;
    f32 sizeRange;
    f32 growthBase;
    f32 growthRange;
    f32 speedBase;
    f32 speedRange;
    s16 countBase;
    s16 countRange;
    s16 yawBase;
    s16 yawRange;
    s16 pitchBase;
    s16 pitchRange;
    s16 fadeBase;
    s16 fadeRange;
    s16 lifeBase;
    s16 lifeRange;
    u8 green;
    u8 enabled;
    u8 red;
    u8 pad3B;
    s32 callbacks[6];
    u8 blue;
    u8 alphaBase;
    u8 alphaRange;
    u8 pad57;
    s32 field58;
    s32 field5C;
    s32 flags[7];
    u8 flags7[4];
    s16 field80;
    s16 field82;
    s32 field84;
} GameEF410Burst;

/* Particle spawn descriptor read by func_15150178 (game_17CAF0.c): the four leading
 * shorts are its s16 * argument (yaw and pitch base/range), the rest starts at position. */
typedef struct GameEF410Spawn {
    s16 yawBase;
    s16 yawRange;
    s16 pitchBase;
    s16 pitchRange;
    Vec3f position;
    s16 countBase;
    s16 countRange;
    f32 directionBase;
    f32 directionRange;
    s16 lifeBase;
    s16 lifeRange;
    f32 speedBase;
    f32 speedRange;
    u8 alphaBase;
    u8 alphaRange;
    u8 pad2E[2];
    f32 sizeBase;
    f32 sizeRange;
    u8 field38;
    u8 kind;
    u8 pad3A[2];
    f32 variantChance;
    u8 flag;
    u8 pad41[3];
    f32 flagChance;
} GameEF410Spawn;

void func_15150178(s16 *, f32 *, s32, u8, s32);
void func_15151A38(f32 *, u8, s32);
extern f32 D_800A0230;
extern f32 D_800A0234;
extern f32 D_800A0238;
extern f32 D_800A023C;
extern f32 D_800A0240;
extern f32 D_800A0244;
extern f32 D_800A0248;
extern f32 D_800A024C;
extern f32 D_800A0250;
extern f32 D_800A0254;

void func_150C1F60(u8 arg0) {
    GameEF410Burst burst;

    burst.position.x = D_800A0230;
    burst.position.y = 40.0f;
    burst.position.z = D_800A0234;
    burst.speedBase = D_800A0238;
    burst.speedRange = D_800A023C;
    burst.sizeBase = 9.0f;
    burst.sizeRange = D_800A0240;
    burst.countBase = 0xC;
    burst.countRange = 0xD;
    burst.yawBase = -0xA0;
    burst.pitchBase = -0x3C;
    burst.yawRange = 0x45;
    burst.pitchRange = 0x43;
    burst.fadeBase = 3;
    burst.fadeRange = 5;
    burst.lifeBase = 0x32;
    burst.lifeRange = 0x1F;
    burst.growthBase = D_800A0244;
    burst.growthRange = 0.5f;
    burst.green = 0xB;
    burst.enabled = 1;
    burst.red = 0x28;
    burst.callbacks[0] = 1;
    burst.callbacks[1] = 4;
    burst.callbacks[2] = 0;
    burst.callbacks[3] = 0;
    burst.callbacks[4] = 0;
    burst.callbacks[5] = 0;
    burst.blue = 0xFF;
    burst.alphaBase = 0xFF;
    burst.alphaRange = 0;
    burst.field58 = 3;
    burst.field5C = 0xFF;
    burst.flags[0] = 0;
    burst.flags[1] = 0x220005;
    burst.flags[2] = 0x1D0600;
    burst.flags[3] = 1;
    burst.flags[4] = 0x3B;
    burst.flags[5] = 0x80;
    burst.flags[6] = 0x20;
    burst.flags7[0] = 0;
    burst.flags7[1] = 7;
    burst.field80 = 0xC;
    burst.field82 = 0x15;
    func_15151A38(&burst.position.x, arg0, 1);
    burst.speedBase = 100.0f;
    burst.speedRange = 57.5f;
    burst.sizeBase = D_800A0248;
    burst.sizeRange = 39.0f;
    burst.countBase = 2;
    burst.countRange = 3;
    burst.yawBase = -0x6C;
    burst.pitchBase = -0x16;
    burst.yawRange = 0x15;
    burst.pitchRange = 0x16;
    burst.fadeBase = 7;
    burst.fadeRange = 0;
    burst.lifeBase = 0x30;
    burst.lifeRange = 0x15;
    burst.growthBase = D_800A024C;
    burst.growthRange = 1.0f;
    func_15151A38(&burst.position.x, arg0, 1);
    {
        GameEF410Spawn spawn;

        spawn.position = burst.position;
        spawn.countBase = 0x19;
        spawn.countRange = 0x12;
        spawn.yawBase = -0x9F;
        spawn.yawRange = 0x44;
        spawn.pitchBase = -0x34;
        spawn.pitchRange = 0x26;
        spawn.lifeBase = 0x19;
        spawn.lifeRange = 0x19;
        spawn.alphaBase = 0x9B;
        spawn.alphaRange = 0x64;
        spawn.field38 = 1;
        spawn.kind = 6;
        spawn.variantChance = 0.0f;
        spawn.flag = 1;
        spawn.flagChance = 0.0f;
        spawn.directionBase = 40.0f;
        spawn.directionRange = 35.0f;
        spawn.speedBase = D_800A0250;
        spawn.speedRange = D_800A0254;
        spawn.sizeBase = 1152.0f;
        spawn.sizeRange = 848.0f;
        func_15150178(&spawn.yawBase, &spawn.position.x, 0, arg0, 1);
    }
}


extern f32 D_800A0258;
extern f32 D_800A025C;
extern f32 D_800A0260;
extern f32 D_800A0264;

void func_150C2290(u8 arg0) {
    GameEF410Burst burst;

    burst.position.x = D_800A0258;
    burst.position.y = 40.0f;
    burst.position.z = D_800A025C;
    burst.speedBase = 100.0f;
    burst.speedRange = 57.5f;
    burst.sizeBase = D_800A0260;
    burst.sizeRange = 39.0f;
    burst.countBase = 2;
    burst.countRange = 3;
    burst.yawBase = -0x29;
    burst.pitchBase = -0x16;
    burst.yawRange = 0x15;
    burst.pitchRange = 0x16;
    burst.fadeBase = 7;
    burst.fadeRange = 0;
    burst.lifeBase = 0x30;
    burst.lifeRange = 0x15;
    burst.growthBase = D_800A0264;
    burst.growthRange = 1.0f;
    burst.green = 0xB;
    burst.enabled = 1;
    burst.red = 0x28;
    burst.callbacks[0] = 1;
    burst.callbacks[1] = 4;
    burst.callbacks[2] = 0;
    burst.callbacks[3] = 0;
    burst.callbacks[4] = 0;
    burst.callbacks[5] = 0;
    burst.blue = 0xFF;
    burst.alphaBase = 0xFF;
    burst.alphaRange = 0;
    burst.field58 = 3;
    burst.field5C = 0xFF;
    burst.flags[0] = 0;
    burst.flags[1] = 0x220005;
    burst.flags[2] = 0x1D0600;
    burst.flags[3] = 1;
    burst.flags[4] = 0x3B;
    burst.flags[5] = 0x80;
    burst.flags[6] = 0x20;
    burst.flags7[0] = 0;
    burst.flags7[1] = 7;
    burst.field80 = 0xC;
    burst.field82 = 0x15;
    func_15151A38(&burst.position.x, arg0, 1);
}
f32 randomUnitFloat(void);
void func_1514C470(f32, f32, f32, f32, f32, f32, f32, s32, s32, f32, s32, u8);
extern f32 D_800A0268;
extern f32 D_800A026C;

void func_150C2424(u8 arg0) {
    f32 *p = &D_800A0268;

    func_1514C470(
        *p,
        -490.0f,
        -328.0f,
        *p,
        -490.0f,
        328.0f,
        (randomUnitFloat() * 8.0f) + 8.0f,
        1,
        0,
        0.0f,
        0,
        arg0
    );
    func_1514C470(
        D_800A026C,
        -560.0f,
        -580.0f,
        8117.0f,
        -560.0f,
        -580.0f,
        (randomUnitFloat() * 3.0f) + 4.0f,
        3,
        0,
        0.0f,
        0,
        arg0
    );
}

typedef struct GameEF410Appearance {
    u8 pad0[0x1B];
    u8 alpha;
} GameEF410Appearance;

/* Particle object ticked by the update callbacks func_150C251C, func_150C2FCC and
 * func_150C308C. life, sizeA and sizeB are the fields func_15149838 (game_176A00.c)
 * drives at 0x1C, 0x2C and 0x30. */
typedef struct GameEF410Effect {
    u8 pad0[0x1C];
    s16 life;
    u8 pad1E[0x2C - 0x1E];
    f32 sizeA;
    f32 sizeB;
    u8 pad34[4];
    f32 position;
    u8 pad3C[0x10];
    f32 acceleration;
    f32 velocity;
    u8 pad54[0x98 - 0x54];
    GameEF410Appearance *appearance;
    u8 pad9C[0x150 - 0x9C];
    f32 drag;
    u8 pad154[0x160 - 0x154];
    f32 angle;
} GameEF410Effect;

s32 func_150C251C(GameEF410Effect *effect) {
    GameEF410Appearance *appearance = effect->appearance;
    s32 alpha = effect->life * 8;

    if (alpha >= 0x100) {
        alpha = 0xFF;
    }
    appearance->alpha = alpha;
    if ((u8)alpha < 0) {
        return 0;
    }
    return 1;
}
extern f32 D_800A0270;

s32 func_150C2558(s32 arg0, s32 index, f32 x, f32 y, f32 z,
                   s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9,
                   s32 arg10, s32 arg11, s32 arg12, s32 arg13, u8 arg14) {
    GameEF410Burst burst;

    burst.position.x = x;
    burst.position.y = y;
    burst.position.z = (z + 15.0f) - randomUnitFloat() * 30.0f;
    burst.countBase = 1;
    burst.countRange = 0;
    burst.yawBase = (s32)(burst.position.z * D_800A0270) - 0x40;
    burst.pitchBase = 0;
    burst.yawRange = 9;
    burst.pitchRange = 0;
    burst.fadeBase = 3;
    burst.fadeRange = 3;
    burst.lifeBase = 0x28;
    burst.lifeRange = 0x15;
    burst.speedBase = 200.0f;
    burst.speedRange = 150.0f;
    burst.sizeBase = 22.0f;
    burst.sizeRange = 44.0f;
    burst.growthBase = 0.0f;
    burst.growthRange = 0.0f;
    burst.green = 0xB;
    burst.enabled = 1;
    burst.red = 0x28;
    burst.callbacks[0] = 1;
    burst.callbacks[1] = 4;
    burst.callbacks[2] = 0;
    burst.callbacks[3] = 0;
    burst.callbacks[4] = 0;
    burst.callbacks[5] = 0;
    burst.blue = 0xFF;
    burst.alphaBase = 0xFF;
    burst.alphaRange = 0;
    burst.field58 = 3;
    burst.field5C = 0xFF;
    burst.flags[0] = 0;
    burst.flags[1] = 0x220005;
    burst.flags[2] = 0x1D0600;
    burst.flags[3] = 1;
    burst.flags[4] = 0x3B;
    burst.flags[5] = 0x80;
    burst.flags[6] = 0x20;
    burst.flags7[0] = 0;
    burst.flags7[1] = 7;
    burst.field80 = 0xC;
    burst.field82 = 0x15;
    func_15151A38(&burst.position.x, arg14, 1);
    return 1;
}


extern f32 D_800A0274;
extern f32 D_800A0278;
extern f32 D_800A027C;

s32 func_150C2700(s32 arg0, s32 index, f32 x, f32 y, f32 z,
                   s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9,
                   s32 arg10, s32 arg11, s32 arg12, s32 arg13, u8 arg14) {
    GameEF410Spawn spawn;

    spawn.position.x = x;
    spawn.position.y = y;
    spawn.position.z = z;
    spawn.countBase = 6;
    spawn.countRange = 5;
    spawn.yawBase = 0x6B;
    spawn.yawRange = 0x46;
    spawn.pitchBase = -0x1F;
    spawn.pitchRange = 0x2E;
    spawn.lifeBase = 0x64;
    spawn.lifeRange = 0;
    spawn.alphaBase = 0x9B;
    spawn.alphaRange = 0x64;
    spawn.sizeRange = 0.0f;
    spawn.field38 = 1;
    spawn.kind = 6;
    spawn.variantChance = 0.0f;
    spawn.flag = 1;
    spawn.flagChance = 0.0f;
    spawn.directionBase = 30.0f;
    spawn.directionRange = 35.0f;
    spawn.speedBase = D_800A0274;
    spawn.speedRange = D_800A0278;
    spawn.sizeBase = D_800A027C;
    func_15150178(&spawn.yawBase, &spawn.position.x, 0, arg14, 1);
    return 1;
}
extern f32 D_800A0280;
extern f32 D_800A0284;

typedef struct GameEF410Link {
    f32 *x;
    f32 *y;
    f32 *z;
    f32 size;
    f32 scale;
    s16 duration;
    s8 field16;
    s8 field17;
    s8 field18;
    s8 field19;
} GameEF410Link;

void func_150C2804(f32 *x, f32 *y, f32 *z, s16 duration, u8 arg4, s32 arg5) {
    GameEF410Link link;

    link.size = D_800A0280;
    link.x = x;
    link.y = y;
    link.z = z;
    link.scale = D_800A0284;
    link.duration = duration;
    link.field16 = 5;
    link.field17 = 6;
    link.field18 = 3;
    link.field19 = -1;
    func_15134908(&link, 0, arg4, arg5);
}
typedef struct GameEF410Emitter {
    u8 pad0;
    u8 field1;
    u8 pad2[0xA];
    u8 fieldC;
    u8 padD;
    s16 timerE;
    u8 pad10[0x18];
    f32 field28[4];
} GameEF410Emitter;

void func_151D9014(f32 *, f32 *, s32, f32, s32, s32, f32, s32, f32, f32,
                   s32, s32, s32, s32, s32, s32);
extern f32 D_800A0288;
extern f32 D_800A028C;
extern f32 D_800A0290;

void func_150C2898(f32 x, f32 y, f32 z, f32 directionX, f32 directionY,
                   f32 directionZ, GameEF410Emitter *emitter) {
    f32 position[3];
    f32 velocity[3];
    f32 speedScale;
    f32 sizeRoll;
    u32 alphaRoll;
    u32 lifeRoll;
    f32 speedRoll;

    position[0] = x;
    position[1] = y;
    position[2] = z;
    speedScale = ((randomUnitFloat() * 112.0f) + 247.0f) * D_800A0288;
    velocity[0] = -directionX * speedScale;
    velocity[1] = -directionY * speedScale;
    velocity[2] = -directionZ * speedScale;
    speedRoll = randomUnitFloat();
    lifeRoll = randomU32();
    alphaRoll = randomU32();
    sizeRoll = randomUnitFloat();
    func_151D9014(position, velocity, 6, (speedRoll * D_800A028C) + D_800A0290,
                   (lifeRoll & 0xF) + 0x19, (alphaRoll % 101U) + 0x9B,
                   (sizeRoll * 119.0f) + 129.0f, 0, 1.0f, 1.0f,
                   1, 0, 1, 0, emitter->fieldC, emitter->field1);
}
/* Particle emitter descriptor consumed by func_15149550 (game_176A00.c). */
typedef struct GameEF410Particle {
    f32 position[3];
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
    u8 field2C;
    u8 field2D;
    u8 kindArg;
    u8 layerArg;
    s32 size;
    u8 effect;
    u8 pad35[3];
    f32 scale;
    f32 field3C;
    f32 field40;
    f32 field44;
} GameEF410Particle;

void *func_15149550(f32 *, u8, u8, u8, u8, s32);
extern f32 D_800A02A0;
extern f32 D_800A02A4;
extern f32 D_800A02A8;
extern f32 D_800A02AC;
extern f32 D_800A02B0;
extern f32 D_800A02B4;
extern f32 D_800A02B8;
extern f32 D_800A02BC;

void func_150C29F0(GameEF410Emitter *emitter) {
    f32 *area;
    GameEF410Particle packet;
    f32 firstScale;
    f32 secondScale;
    u8 angle;
    f32 waveX;
    f32 waveZ;
    f32 radius;

    angle = randomU32() & 0xFF;
    waveX = byteAngleSin(angle - 0x40);
    waveZ = byteAngleSin(angle);
    area = emitter->field28;
    radius = area[2] * randomUnitFloat();
    packet.maxC = 0x6231; packet.minC = 0x1A4D; // LAYOUT: both stores on one line; on two lines as1 moves one sh
    packet.color[0] = 0;
    packet.color[1] = 0;
    packet.color[2] = 0;
    packet.color[3] = 0xFF;
    packet.field2C = 0xFF;
    packet.field2D = 0xFF;
    packet.size = 0;
    packet.mode = 1;
    packet.kindArg = 0;
    packet.layerArg = 1;
    packet.life = (randomU32() % 201U) + 100;
    packet.effect = 0xF;
    packet.scale = 0.0f;
    packet.field40 = D_800A02A0;
    packet.field44 = D_800A02A4;
    packet.position[0] = area[0] + radius * waveX;
    packet.position[1] = area[3];
    packet.position[2] = area[1] + radius * waveZ;
    packet.field3C = D_800A02A8;
    firstScale = randomUnitFloat() * 0.5f + 1.0f;
    secondScale = randomUnitFloat() * 0.5f + 1.0f;
    packet.maxA = D_800A02AC * firstScale;
    packet.minA = D_800A02B0 * firstScale;
    packet.maxB = D_800A02B4 * secondScale;
    packet.minB = D_800A02B8 * secondScale;
    packet.alternateB = D_800A02BC * secondScale;
    func_15149550(packet.position, 0xA, 1, 0, emitter->fieldC, emitter->field1);
    emitter->timerE = (randomU32() % 51U) + 25;
}
extern f32 frameDelta;
f32 func_150484A0(f32, f32);
s32 cameraGetPosition(s32);
f32 angleDifference(f32, f32);
extern s32 renderPlayerIndex;
void *func_10022EC0(void *, const void *, u32);
void sinCosScaled(f32, f32, f32 *, f32 *);
extern f32 D_800A02C0;
extern f32 D_800A02C4;
extern f32 D_800A02C8;
extern f32 D_800A02CC;
extern f32 D_800A02D0;
extern f32 D_800A02D4;
extern f32 D_800A02D8;
extern f32 D_800A02DC;
extern f32 D_800A02E0;
extern f32 D_800A02E4;
extern f32 D_800A02E8;
extern f32 D_800A02EC;
extern f32 D_800A02F0;
extern f32 D_800A02F4;
extern f32 D_800A02F8;
extern f32 D_800A02FC;
extern f32 D_800A0300;
extern f32 D_800A0304;
extern f32 D_800A0308;
extern f32 D_800A030C;

#if 0 /* CONKER_DEFERRED_CANDIDATE func_150C2C00 CURRENT (5739) */
void func_150C2C00(GameEF410Emitter *arg0) {
    f32 *timer;
    Vec3f *vector;
    u8 *created;
    GameEF410Particle packet;
    f32 firstScale;
    f32 angle;
    f32 secondScale;
    f32 threshold;
    f32 angleBase;
    f32 angleRange;
    f32 factor;

    timer = &arg0->field28[0];
    *timer += randomUnitFloat() * 20.0f * D_800A02C0 * frameDelta * D_800A02C4;
    if (*timer > 1.0f) {
        vector = (Vec3f *)cameraGetPosition(renderPlayerIndex);
        if (D_800A02C8 < vector->x * vector->x + vector->z * vector->z) {
            threshold = D_800A02D4;
            angleBase = D_800A02D8;
            angleRange = D_800A02DC;
            packet.maxC = 0x6231;
            packet.minC = 0x1A4D;
            packet.color[0] = 0;
            packet.color[1] = 0;
            packet.color[2] = 0;
            packet.color[3] = 255;
            packet.field2D = 255;
            packet.kindArg = 20;
            packet.layerArg = 1;
            packet.size = 4;
            packet.mode = 1;
            packet.effect = 25;
            factor = D_800A02E0;
            packet.position[1] = -390.0f;
            packet.field40 = D_800A02CC;
            packet.field44 = D_800A02D0;
            packet.field3C = 0.0f;
            do {
                angle = randomUnitFloat() * angleRange + angleBase;
                if (angleDifference(func_150484A0(vector->x, vector->z), angle) < threshold) {
                    sinCosScaled(angle, randomUnitFloat() * D_800A02E4 + D_800A02E8,
                                  &packet.position[0], &packet.position[2]);
                    firstScale = (randomUnitFloat() * D_800A02EC + D_800A02F0) * factor;
                    secondScale = randomUnitFloat();
                    packet.maxA = D_800A02F4 * firstScale;
                    packet.minA = D_800A02F8 * firstScale;
                    secondScale = (secondScale * D_800A02FC + D_800A0300) * factor;
                    packet.maxB = D_800A0304 * secondScale;
                    packet.minB = D_800A0308 * secondScale;
                    packet.alternateB = D_800A030C * secondScale;
                    packet.life = randomU32() % 151U + 50;
                    packet.scale = randomUnitFloat() * 500.0f * factor;
                    packet.field2C = randomU32() % 156U + 100;
                    created = func_15149550(packet.position, 10, 1, 0, arg0->fieldC, arg0->field1);
                    if (created != 0) {
                        func_10022EC0(created + 0x160, &angle, 4U);
                    }
                }
                *timer -= 1.0f;
            } while (*timer > 1.0f);
            return;
        }
        do {
            *timer -= 1.0f;
        } while (*timer > 1.0f);
    }
}
#endif /* CONKER_DEFERRED_CANDIDATE func_150C2C00 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_EF410/func_150C2C00.s")


s32 func_150C2FCC(GameEF410Effect *effect) {
    f32 *dt = &frameDelta;

    effect->sizeA = effect->sizeA - (effect->sizeA * effect->drag);
    effect->sizeB = effect->sizeB - (effect->sizeB * effect->drag);
    effect->position += (effect->velocity * *dt) + (((0.5f * effect->acceleration) * *dt) * *dt);
    effect->velocity += effect->acceleration * *dt;
    if ((effect->sizeA < 10.0f) || (effect->sizeB < 10.0f)) {
        return 0;
    }
    return 1;
}
extern f32 D_800A0310;
extern f32 D_800A0314;

s32 func_150C308C(GameEF410Effect *effect) {
    u8 expire;
    Vec3f *player;
    f32 distanceSq;

    expire = 0;
    if (effect->life >= 6) {
        player = (Vec3f *)cameraGetPosition(renderPlayerIndex);
        distanceSq = player->x * player->x + player->z * player->z;
        if (distanceSq < D_800A0310) {
            expire = 1;
        } else if (D_800A0314 < angleDifference(func_150484A0(player->x, player->z), effect->angle)) {
            expire = 1;
        }
    }
    if (expire != 0) {
        effect->life = 5;
    }
    return 1;
}
Gfx *func_150C3160(Gfx *gdl, struct127 *actor) {
    f32 t;
    s32 scroll;
    s32 phase;
    s32 duration;

    duration = actor->unk2E8;
    if (duration != 0) {
        t = (f32)actor->unk2E4 / (f32)duration;
    } else {
        t = 1.0f;
    }
    t = 1.0f - t;
    scroll = (s32)((500.0f * t) + 2.0f);
    phase = 2 - actor->unk2EC;
    actor->unk2EC = scroll / 3;
    while (phase < 0) {
        phase += 0x40;
    }
    gDPSetTileSize(gdl++, 4, scroll, phase, 0x1FE, 0x3E);
    return gdl;
}
void func_15059C84(void *);
void func_1505A770(void *);
void func_15058898(u8 *, s32);
void actorResolveGroundContact(u8 *, f32);
void actorStartAnimation(void *, u16, f32, f32, f32, f32, s32);
void func_1507C324(void *, void *);
void func_1508B20C(f32, f32, f32, f32);
void actorDestroy(struct127 *, s32);
void func_1506AC8C(void *, s32, void *);
extern u8 multiplayerActive;
extern s32 frameTicks;
extern u8 D_800C35EA;
extern u8 D_800CC028[];
extern struct127 actors[];

typedef struct GameEF410Release {
    void *owner;
    Vec3f position;
    s32 index;
} GameEF410Release;

#if 0 /* CONKER_DEFERRED_CANDIDATE func_150C3230 CURRENT (1830) */
void func_150C3230(u8 *arg0) {
    s32 index;
    s32 kind;
    s32 timer;
    u8 *linked;
    GameEF410Release release;
    s32 reason;

    *(s32 *)(arg0 + 0xF8) |= 0x04000000;
    if (arg0[0x222] != 0 && arg0[0x65] == 0) {
        linked = (u8 *)actors + arg0[0x124] * 0x32C;
        *(f32 *)(arg0 + 0x2C) = *(f32 *)(linked - 0x318);
        *(f32 *)(arg0 + 0x30) = *(f32 *)(linked - 0x314);
        *(f32 *)(arg0 + 0x34) = *(f32 *)(linked - 0x310);
        arg0[0x222] = 0;
    }
    func_15059C84(arg0);
    func_1505A770(arg0);
    func_15058898(arg0, *(s32 *)(arg0 + 0x30));
    actorResolveGroundContact(arg0, *(f32 *)(arg0 + 0x180));
    if (*(f32 *)(arg0 + 0x28) == 0.0f) {
        *(f32 *)(arg0 + 0x3C) *= 0.5f;
    }
    index = arg0[0x65];
    if (index != 0) {
        arg0[0x222] = index;
        kind = *(u16 *)(D_800CC028 + index * 0x32C);
        if (kind == 0x1F9) {
            index = 2;
        } else {
            index = 1;
            if (kind == 0x1FB) {
                index = 3;
            }
        }
    } else {
        index = 0;
    }
    actorStartAnimation(arg0, index & 0xFFFF, 0.0f, 0.0f, 0.0f, 0.0f, 0);
    index = arg0[0x65];
    if (index != 0) {
        func_1507C324(arg0, index * 0x32C - 0x32C + (u8 *)actors);
    }
    if (*(s32 *)(arg0 + 0x2E4) != 0) {
        index = arg0[0x65];
        linked = NULL;
        if (index != 0) {
            linked = index * 0x32C - 0x32C + (u8 *)actors;
            if (*(s32 *)linked == 5) {
                arg0[0x65] = 0;
                *(s32 *)(arg0 + 0x2E4) = 0;
            }
        }
        if (multiplayerActive == 0 && D_800C35EA == 0 && arg0[0x65] == 0) {
            *(s32 *)(arg0 + 0x2E4) = 0;
        }
        kind = frameTicks;
        timer = *(s32 *)(arg0 + 0x2E4);
        if (kind < timer) {
            *(s32 *)(arg0 + 0x2E4) = timer - kind;
            if (multiplayerActive != 0) {
                func_1508B20C(*(f32 *)(arg0 + 0x14), *(f32 *)(arg0 + 0x18),
                               *(f32 *)(arg0 + 0x1C), 900.0f);
            }
        } else {
            release.position.x = *(f32 *)(arg0 + 0x14);
            release.position.y = *(f32 *)(arg0 + 0x18);
            release.position.z = *(f32 *)(arg0 + 0x1C);
            release.owner = arg0[0x124] * 0x32C - 0x32C + (u8 *)actors;
            release.index = arg0[0x65];
            if (linked != NULL) {
                linked[0x104] = 0;
                linked[0x125] = 0;
                if (linked[0x1CA] != 0) {
                    linked[0x1CA] = 1;
                }
            }
            reason = 0xE;
            if (multiplayerActive != 0) {
                reason = 0xB;
            }
            func_1506AC8C(arg0, reason, &release);
            actorDestroy(arg0, 1);
        }
    }
}
#endif /* CONKER_DEFERRED_CANDIDATE func_150C3230 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_EF410/func_150C3230.s")

void func_1505A250(f32, f32, f32, f32 *, f32 *);
void actorApproachXZVelocity(f32, void *, f32, f32, u8);
void func_15056B08(struct127 *);
void func_150562FC(struct127 *);
void func_15059140(struct127 *);
s32 yawFromXZDelta(f32, f32, s32);
u8 func_150599C8(struct127 *, u8, u16);
void func_15052490(void *, u16, f32, f32);
void func_1506E5FC(void);
void func_1506E8D8(void);
void func_100109D0(s32);
s32 func_100107F8(struct127 *);
void func_1001091C(struct127 *, s32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
extern f32 D_800A0320;
extern f32 D_800A0324;
extern f32 D_800A0328;
extern f32 D_800A032C;
extern f32 D_800A0330;
extern f32 frameDeltaInverse;
extern struct127 *currentActor;
extern s32 commandArg;

void func_150C3574(struct127 *actor) {
    f32 decel;
    f32 groundSpeed;
    f32 velocityX;
    f32 rate;
    f32 velocityZ;
    u16 angle;
    u16 heading;
    s32 volume;

    decel = 0.25f;
    rate = 0.5f;
    actor->unk80 = 10;
    if (actor->id == 0x25) {
        func_1505A250(0.0f, 0.0f, 0.15f, &actor->unk164, &actor->unk168);
        decel = D_800A0320;
        if (actor->unk87 & 1) {
            actor->unk224 = (s32)actor->y_position;
        }
        *(s16 *)((u8 *)actor + 0x160) = 0;
    }
    actorApproachXZVelocity(0.0f, actor, 2.0f, decel, 0);
    actor->gravity = 3.0f;
    if (actor->id == 0x10) {
        rate = 0.375f;
    }
    if (actor->id == 0xAC) {
        rate = 1.5f;
    }
    rate *= 0.75f;
    func_15056B08(actor);
    if (actor->unk13D != 0) {
        func_150562FC(actor);
    }
    func_15059140(actor);
    *(f32 *)((u8 *)actor + 0xBC) = (actor->x_position - actor->old_x_position) * frameDeltaInverse;
    velocityX = *(f32 *)((u8 *)actor + 0xBC);
    actor->unk148 = (actor->z_position - actor->old_z_position) * frameDeltaInverse;
    velocityZ = actor->unk148;
    groundSpeed = sqrtf(velocityX * velocityX + velocityZ * velocityZ);
    if ((groundSpeed + 4.0f) * 2.0f < actor->xz_velocity) {
        actor->xz_velocity = groundSpeed * 2.0f;
    }
    if (actor->unk87 == 4) {
        commandArg = 0xFF020133;
        currentActor = actors;
        func_1506E8D8();
        currentActor = actor;
        actor->unk164 = *(f32 *)((u8 *)actor + 0xBC);
        actor->unk168 = actor->unk148;
        actor->xz_velocity = 0.0f;
    }
    actor->unk87 *= 2;
    if (groundSpeed > 0.5f && actor->unk13D == 0) {
        actor->unk78 = yawFromXZDelta(actor->x_position - actor->old_x_position,
                                      actor->old_z_position - actor->z_position, 0);
    }
    angle = actor->unk78;
    if ((actor->unk7A - angle - 0x4000) & 0x8000) {
        heading = angle;
    } else {
        heading = angle ^ 0x8000;
    }
    func_150599C8(actor, 2, heading);
    if (actor->heightAboveGround > 30.0f) {
        actor->moveSpeed *= D_800A0324;
    } else {
        actor->moveSpeed = groundSpeed * 2.0f;
    }
    if (actor->unk13D != 0) {
        actor->moveSpeed = 0.0f;
    }
    func_15052490(actor, actor->unk78, actor->moveSpeed,
                  (2.0f - actor->xz_scale) * rate);
    if (actor->moveSpeed < D_800A0328) {
        func_100109D0((s32)actor);
    } else if (func_100107F8(actor) == 0) {
        if (actor->id == 0xAC) {
            commandArg = 0x630;
        } else if (actor->id == 0x25) {
            commandArg = 0x67A;
        } else {
            commandArg = 0x62A;
        }
        func_1506E5FC();
    } else {
        volume = actor->moveSpeed * D_800A032C;
        if (volume > 0x6D60) {
            volume = 0x6D60;
        }
        if (actor->id == 0x25) {
            volume >>= 1;
        }
        func_1001091C(actor, volume);
    }
    if (actor->moveSpeed < D_800A0330) {
        func_100109D0((s32)actor);
    }
}
void func_150C1660(f32, f32, f32, u8);
void func_150C3D5C(struct127 *);
void func_15188810(struct127 *, s32, s32);
void func_151B9BF0(s32, s32, s16, s16, s16, s16, s16, s16, s16, s16, s16, s16, s16, s32, u8, s32);
s32 func_10010344(s32, void *, u32, s16, s32);
void func_10010630(u16, void *, s32, s32, s32);
extern f32 D_800A0334;

void func_150C3994(struct127 *actor) {
    if (actor->interaction_state == 0x14) {
        if (actor->unk2E4 == 0) {
            func_151B9BF0(0x2F, 1, actor->x_position, actor->y_position + 30.0f,
                          actor->z_position, 0x7D0, 0x3E8, 0x190, 0xC8, 0xC00, 0xC00, 1, 1, 0,
                          0xFF, 0);
        } else {
            func_15188810(actor, 0x64, 0);
        }
    }
    if (actor->y_velocity < 0.0f && actor->heightAboveGround > 20.0f &&
        ((u8 *)actor)[0x136] == 0 && actor->heightAboveGround < -20.0f * actor->y_velocity) {
        func_10010630(0x92, actor, 0x7D00, 0xC8, 0x9C4);
        ((u8 *)actor)[0x136] = 1;
    }
    if (actor->unk83 == 0) {
        actor->unk148 = 70.0f;
        if (actor->unk2E4 == 0) {
            func_151B9BF0(0x2F, 1, actor->x_position, actor->y_position + 30.0f,
                          actor->z_position, 0x898, 0x500, 0x320, 0x2BC, 0xC00, 0xC00, 0x14, 1,
                          0, 0xFF, 0);
            func_150C1660(actor->x_position, actor->y_position + 30.0f,
                          actor->z_position, 0xFF);
            func_1506AC8C(actor, 6, NULL);
        } else {
            func_15188810(actor, 0x64, 0);
        }
        func_10010344(0x1A9, actor, 0x7FFF, 0x3E8, 0x7D0);
        actor->unkD0 = 1;
        actor->unk114 = 500.0f;
        actor->unkF8 |= 0x01008000;
    }
    actor->immune = 0xFF;
    if (++actor->unk83 >= 11) {
        actor->unkF8 &= ~0x8000;
    }
    actor->yawDegrees = (actor->unk7A + 0x4000) * 0.005493164f;
    func_15059140(actor);
    actor->unkB8 += actor->unk148;
    actor->unk148 *= D_800A0334;
    if ((actor->heightAboveGround == 0.0f && actor->unk83 >= 21 && actor->unkCC == 0) ||
        actor->unk107 != 0 || actor->health == 0) {
        func_150C3D5C(actor);
        func_10010630(0x93, actor, 0x7D00, 0xC8, 0x9C4);
        actorDestroy(actor, 1);
    }
}
s32 func_150C3D48(s32 scrambledAddress) {
    return scrambledAddress + 0xEDCBA988;
}
void func_10004074(void *);
void func_151EF040(s32, s32 *);
void func_151709B4(s32, s32, s32, s32, f32, u8, s32);
void func_15171200(s32, s32, f32, f32, f32, f32, f32, f32, f32, s32, s32, f32, u8, s32);
s32 lightEffectCreate(GameLightDescriptor *, s32 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_1516D99C(s16, s16, s16, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, s16, s16, s16, s16, u16, u8, u8, u8, u8, s16, u16, u16, u8, u8, u8, u8, u8, s32, u8, u8, u8, s32);
extern f32 D_800A0338;

void func_150C3D5C(struct127 *actor) {
    s32 check;
    void (*readCode)(s32, s32 *);
    u32 *code;
    GameLightDescriptor light;
    s32 position[3];

    func_151B9BF0(0x2F, 1, actor->x_position, actor->y_position, actor->z_position,
                  0x578, 0x500, 0x320, 0x4B0, 0x200, 0x200, 0x1E, 1, 0, 255, 0);
    check = 0xC23459B8;
    readCode = func_151EF040; // ORIG: the target loads func_151EF040 into t9 (lui/addiu at 0x150C3E10) and calls it with jalr at 0x150C3E1C; a direct call emits jal
    readCode(func_150C3D48(0xC23459B8), &check);
    if (check != 0x0330C820) {
        code = (u32 *)func_10004074;
        code[0] = 0x03E00008;
        code[1] = 0;
    }
    func_15171200(3, 0xCB, actor->x_position, actor->y_position, actor->z_position, 10.0f, 1.0f,
                  2.0f, 60.0f, 3, 60, D_800A0338, 255, 0);
    func_151709B4(actor->x_position, actor->y_position + 20.0f,
                  actor->z_position, 10, 2000.0f, 255, 0);
    func_1516D99C(actor->x_position,
                   actor->y_position,
                   actor->z_position,
                   0xD, 0, 0, 0, 0, 0, 0, 0, 0, 4, 0, 0, 0, 255, 0, 0, 0,
                   20, 20, 2, 0, 0, 0, 0, 0x51, 0x51, 0x51, 0x51, 10, 1,
                   0, 255, 10, 0x578, 0x190, 1, 1, 0, 1, 0, 0, 0, 0, 0, 255, 0);
    light.flags = 3;
    light.updateIndex = -1;
    light.lifetime = randomU32() % 11U + 10;
    light.typeIndex = 0;
    position[0] = actor->x_position;
    position[1] = actor->y_position;
    position[2] = actor->z_position;
    lightEffectCreate(&light, position, randomU32() % 52U + 40,
                      255, 255, 90, 255, 0, 0, 255, 1);
}
