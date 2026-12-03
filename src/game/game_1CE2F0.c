#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1CE2F0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_call_connected_beta_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_151A1010
 * - effectSpawnExpandingBurstParticles
 * - effectSpawnSphereBurstParticles
 * - func_151A1FB4
 * - func_151A26EC
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

void func_151A11CC(f32, f32, f32, f32, f32, s32, s32, s32,
                   s32, s32, f32, s32, s32, s32, s32, s32,
                   s32, f32, s32, s32, s32, s32, s32, s32,
                   s32, s32, s32, s32);

void func_151A0E40(f32 x, f32 y, f32 z, u8 arg3, s32 arg4) {
    func_151A11CC(
        x, y, z, 163.0f, 2.019f, 0xA0, 0x4B, 0x41F, 0x4F6,
        1, 2.019f, 0x87, 0x44, 0x41F, 0x4F6, 2, 1, 2.019f, 0x46,
        0x42, 0x41F, 0x4F6, 7, 0x41, 4, 1, arg3, arg4);
}

void func_151A0F28(f32 x, f32 y, f32 z, u8 arg3, s32 arg4) {
    func_151A11CC(
        x, y, z, 163.0f, 2.019f, 0xA0, 0x4B, 0x41F, 0x4F6,
        1, 2.019f, 0x87, 0x44, 0x41F, 0x4F6, 2, 1, 2.019f, 0x46,
        0x42, 0x41F, 0x4F6, 7, 0x41, 4, 1, arg3, arg4);
}
extern f32 D_800A8D28;
typedef void (*Game1CE2F0ScaledSetupFn)(f32, f32, s32, f32, f32, s32, s32, s32,
                                        s32, s32, f32, s32, s32, s32, s32, s32,
                                        s32, f32, s32, s32, s32, s32, s32, s32,
                                        s32, s32, s32, s32);

#if 0 /* CONKER_DEFERRED_CANDIDATE func_151A1010 CURRENT (6476) */
void func_151A1010(f32 arg0, f32 arg1, s32 arg2, s16 arg3, f32 arg4, f32 arg5, u8 arg6, s32 arg7) {
    s16 interval;
    s16 bounded;
    s16 y70;
    s16 y30;
    s16 xScale;
    s16 x100;

    interval = arg3 - 0x20;
    bounded = interval;
    if (interval <= 0) {
        bounded = 1;
    }
    y70 = (s16)(s32)(70.0f * arg5);
    y30 = (s16)(s32)(30.0f * arg5);
    xScale = (s16)(s32)(D_800A8D28 * arg4);
    x100 = (s16)(s32)(100.0f * arg4);
    ((Game1CE2F0ScaledSetupFn)func_151A11CC)(
        arg0, arg1, arg2, 250.0f * arg4,
        1.0f, y70, y30, xScale, x100, 0x12,
        1.0f, (s32)(90.0f * arg5), (s32)(20.0f * arg5), xScale, x100, bounded, 0x10,
        1.0f, y70, y30, xScale, x100, (s32)(15.0f * arg4), (s32)(10.0f * arg4),
        0x12, interval + 0x10, arg6, arg7);
}
#endif /* CONKER_DEFERRED_CANDIDATE func_151A1010 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_1CE2F0/func_151A1010.s")
void func_151A11CC(f32 arg0, f32 arg1, f32 arg2, f32 arg3,
                  f32 arg4, s32 arg5, s32 arg6, s32 arg7,
                  s32 arg8, s32 arg9, f32 arg10, s32 arg11,
                  s32 arg12, s32 arg13, s32 arg14, s32 arg15,
                  s32 arg16, f32 arg17, s32 arg18, s32 arg19,
                  s32 arg20, s32 arg21, s32 arg22, s32 arg23,
                  s32 arg24, s32 arg25, s32 arg26, s32 arg27) {
}
typedef struct D3QParticle {
    void *resource;
    s32 surface;
    u8 unknown08[4];
    s16 field0C, field0E;
    s16 x, y, z;
    s16 velocityX, velocityZ, velocityY;
    u8 lowX, lowZ, lowY;
    s8 mode;
    s16 field20, field22, size, step, lifetime;
    s8 field2A;
    u8 alpha;
    u8 red, green, blue, opacity;
    u8 unknown30[4];
    u16 field34;
    u8 unknown36[2];
} D3QParticle;

typedef struct D3QRamp {
    s16 fadeStep, life0, fadeEnd, spanStep, life1, half0, half1;
    s16 velX, velY, velZ, fracX, fracY, fracZ;
    s16 quarter, quarterStep, half2, halfStep;
} D3QRamp;

typedef struct D3QBurst {
    f32 x, y, z;
    f32 spread;
    f32 count;
    s16 pad14, pad16;
    s16 lifeMin, lifeRange;
    s16 spanMin, spanRange;
} D3QBurst;

extern u8 effectTextureDescriptors[];
extern u8 D_80090D34[];
extern f32 frameDelta;
f32 randomUnitFloat(void);
void *func_10022EC0(void *, const void *, u32);

void effectSpawnExpandingBurstParticles(u8 *effect) {
    void *result;
    D3QParticle particle;
    D3QRamp ramp;
    D3QBurst *burst;
    u8 rx, ry;
    s16 span;
    f32 inv;
    f32 dist;
    f32 sinA, cosA;
    f32 nx;
    f32 n[2];
    f32 vx;
    f32 sinB, cosB;

    *(f32 *)(effect + 0x38) += *(f32 *)(effect + 0x3C) * frameDelta;
    burst = (D3QBurst *)(effect + 0x28);
    if (*(f32 *)(effect + 0x38) > 1.0f) {
        particle.red = 0xFF;
        particle.green = 0xFF;
        particle.blue = 0xFF;
        particle.unknown30[0] = 0;
        particle.unknown30[1] = 0;
        particle.unknown30[2] = 0;
        particle.mode = 0x10;
        particle.field34 = 0x120;
        particle.surface = 0xC0001;
        particle.field0C = 0;
        particle.resource = D_80090D34;
        particle.velocityX = 0;
        particle.field20 = 0;
        particle.velocityZ = 0;
        particle.field22 = 0;
        particle.field2A = 0;
        particle.opacity = 0;
        particle.step = 0x7D0;
        particle.size = 0x7D0;
        do {
            f32 vy, vz;

            rx = randomU32() & 0xFF;
            ry = randomU32() & 0xFF;
            cosA = byteAngleSin(rx - 0x40);
            sinA = byteAngleSin(rx);
            cosB = byteAngleSin(ry - 0x40);
            sinB = byteAngleSin(ry);
            dist = randomUnitFloat() * burst->spread;
            nx = burst->x + dist * sinB * cosA;
            n[0] = burst->y - dist * cosB;
            n[1] = burst->z + dist * sinB * sinA;
            if (randomU32() & 1) {
                particle.field34 |= 4;
            }
            if (randomU32() & 1) {
                particle.field34 |= 8;
            }
            particle.field0E = randomU32() % (u32)(burst->lifeRange + 1) + burst->lifeMin;
            span = randomU32() % (u32)(burst->spanRange + 1) + burst->spanMin;
            particle.lifetime = effectTextureDescriptors[0x1D8] * (0x100 / particle.field0E);
            ramp.life0 = particle.lifetime;
            ramp.life1 = particle.lifetime;
            ramp.fadeStep = 0xFF / (particle.lifetime - (ramp.fadeEnd = particle.lifetime - (particle.lifetime >> 2)));
            ramp.half0 = ramp.life1 >> 1;
            ramp.spanStep = span / (ramp.life1 - ramp.half0);
            ramp.quarter = ramp.life0 >> 2;
            ramp.quarterStep = 0xFF / ramp.quarter;
            ramp.halfStep = span / (ramp.half2 = ramp.life1 >> 1);
            particle.x = burst->x;
            particle.y = burst->y;
            particle.z = burst->z;
            particle.lowX = (s32)(burst->x * 256.0f) & 0xFF;
            particle.lowY = (s32)(burst->y * 256.0f) & 0xFF;
            particle.lowZ = (s32)(burst->z * 256.0f) & 0xFF;
            inv = 1.0f / ramp.half2;
            ramp.half1 = ramp.half2;
            vx = (nx - burst->x) * inv;
            vy = (n[0] - burst->y) * inv;
            vz = (n[1] - burst->z) * inv;
            ramp.velX = vx;
            ramp.velY = vy;
            ramp.velZ = vz;
            ramp.fracX = (s32)(vx * 256.0f) & 0xFF;
            ramp.fracY = (s32)(vy * 256.0f) & 0xFF;
            ramp.fracZ = (s32)(vz * 256.0f) & 0xFF;
            result = func_15167D84(&particle, 0, 0x22, -1, effect[0xC], effect[1]);
            if (result != NULL) {
                func_10022EC0((u8 *)result + 0x50, &ramp, 0x22);
            }
            burst->count -= 1.0f;
        } while (burst->count > 1.0f);
    }
}
extern s32 frameTicks;

void func_151A175C(u8 *effect) {
    s16 shrinkScale;
    s16 growScale;
    u8 *ramp = effect + 0x50;

    if (*(s16 *)((u8 *)effect + 0x54) < *(s16 *)(effect + 0x38)) {
        *(s8 *)((u8 *)effect + 0x3F) = (s8) (*(s16 *)ramp * (*(s16 *)(ramp + 2) - *(s16 *)(effect + 0x38)));
    }
    if (*(s16 *)((u8 *)ramp + 0xA) < *(s16 *)(effect + 0x38)) {
        shrinkScale = *(s16 *)((u8 *)ramp + 6) * (*(s16 *)((u8 *)ramp + 8) - *(s16 *)(effect + 0x38));
        *(s16 *)((u8 *)effect + 0x36) = shrinkScale;
        *(s16 *)((u8 *)effect + 0x34) = shrinkScale;
    }
    if (*(s16 *)((u8 *)ramp + 0xC) < *(s16 *)(effect + 0x38)) {
        s32 x;
        s32 y;
        s32 z;
        s32 vx;
        s32 v;

        x = *(s16 *)(effect + 0x20);
        x <<= 8;
        x |= *(u8 *)(effect + 0x2C);
        vx = *(s16 *)(ramp + 0xE);
        vx <<= 8;
        vx |= *(s16 *)(ramp + 0x14);
        x += vx * frameTicks;
        *(s16 *)(effect + 0x20) = x >> 8;
        *(u8 *)(effect + 0x2C) = x & 0xFF;
        y = *(s16 *)(effect + 0x22);
        y <<= 8;
        y |= *(u8 *)(effect + 0x2E);
        v = *(s16 *)(ramp + 0x10);
        v <<= 8;
        v |= *(s16 *)(ramp + 0x16);
        y += v * frameTicks;
        *(s16 *)(effect + 0x22) = y >> 8;
        *(u8 *)(effect + 0x2E) = y & 0xFF;
        z = *(s16 *)(effect + 0x24);
        z <<= 8;
        z |= *(u8 *)(effect + 0x2D);
        v = *(s16 *)(ramp + 0x12);
        v <<= 8;
        v |= *(s16 *)(ramp + 0x18);
        z += v * frameTicks;
        *(s16 *)(effect + 0x24) = z >> 8;
        *(u8 *)(effect + 0x2D) = z & 0xFF;
    }
    if (*(s16 *)(effect + 0x38) < *(s16 *)((u8 *)ramp + 0x1A)) {
        *(s8 *)((u8 *)effect + 0x3F) = (s8) (*(s16 *)((u8 *)ramp + 0x1C) * *(s16 *)(effect + 0x38));
    }
    if (*(s16 *)(effect + 0x38) < *(s16 *)((u8 *)ramp + 0x1E)) {
        growScale = *(s16 *)((u8 *)ramp + 0x20) * *(s16 *)(effect + 0x38);
        *(s16 *)((u8 *)effect + 0x36) = growScale;
        *(s16 *)((u8 *)effect + 0x34) = growScale;
    }
}

void func_151A18DC(void *effect) {
    typedef struct { s32 words[3]; } Copy3;
    u8 *result;
    struct {
        Copy3 header;
        f32 value40;
        f32 value44;
        f32 value48;
        s16 value4C;
        s16 value4E;
        s16 value50;
        s16 value52;
    } packet;

    packet.header = *(Copy3 *)((u8 *)effect + 0x28);
    packet.value40 = *(f32 *)((u8 *)effect + 0x34);
    packet.value44 = 0.0f;
    packet.value48 = *(f32 *)((u8 *)effect + 0x38);
    packet.value4C = *(s16 *)((u8 *)effect + 0x3E);
    packet.value4E = *(s16 *)((u8 *)effect + 0x40);
    packet.value50 = *(s16 *)((u8 *)effect + 0x42);
    packet.value52 = *(s16 *)((u8 *)effect + 0x44);
    result = effectTimedCreateNoDraw(*(s16 *)((u8 *)effect + 0x3C), -1, 3, 1, 0,
                           0x20, *(u8 *)((u8 *)effect + 0xC),
                           *(u8 *)((u8 *)effect + 1));
    if (result != 0) {
        func_10022EC0((u8 *)result + 0x28, &packet, 0x20);
    }
}
typedef struct D3QTrailRamp {
    s16 fadeStep, life0, fadeEnd, spanStep, life1, half0, quarter, quarterStep, half2, halfStep;
} D3QTrailRamp;

void effectSpawnSphereBurstParticles(u8 *effect) {
    void *result;
    D3QParticle particle;
    D3QTrailRamp ramp;
    D3QBurst *burst;
    u8 rx, ry;
    s16 span;
    f32 dist;
    f32 sinA, cosA;
    f32 nx, ny, nz;
    f32 sinB, cosB;

    *(f32 *)(effect + 0x38) += *(f32 *)(effect + 0x3C) * frameDelta;
    burst = (D3QBurst *)(effect + 0x28);
    if (*(f32 *)(effect + 0x38) > 1.0f) {
        particle.red = 0xFF;
        particle.green = 0xFF;
        particle.blue = 0xFF;
        particle.unknown30[0] = 0;
        particle.unknown30[1] = 0;
        particle.unknown30[2] = 0;
        particle.mode = 0x11;
        particle.field34 = 0x120;
        particle.surface = 0xC0001;
        particle.field0C = 0;
        particle.resource = D_80090D34;
        particle.velocityX = 0;
        particle.field20 = 0;
        particle.velocityZ = 0;
        particle.field22 = 0;
        particle.field2A = 0;
        particle.opacity = 0;
        particle.size = particle.step = 0x7D0;
        do {
            rx = randomU32() & 0xFF;
            ry = randomU32() & 0xFF;
            cosA = byteAngleSin(rx - 0x40);
            sinA = byteAngleSin(rx);
            cosB = byteAngleSin(ry - 0x40);
            sinB = byteAngleSin(ry);
            dist = randomUnitFloat() * burst->spread;
            nx = burst->x + dist * sinB * cosA;
            ny = burst->y - dist * cosB;
            nz = burst->z + dist * sinB * sinA;
            if (randomU32() & 1) {
                particle.field34 |= 4;
            }
            if (randomU32() & 1) {
                particle.field34 |= 8;
            }
            particle.field0E = randomU32() % (u32)(burst->lifeRange + 1) + burst->lifeMin;
            span = randomU32() % (u32)(burst->spanRange + 1) + burst->spanMin;
            particle.lifetime = effectTextureDescriptors[0x1D8] * (0x100 / particle.field0E);
            ramp.life0 = particle.lifetime;
            ramp.life1 = particle.lifetime;
            ramp.fadeStep = 0xFF / (ramp.life0 - (ramp.fadeEnd = ramp.life0 - (ramp.life0 >> 2)));
            ramp.half0 = ramp.life1 >> 1;
            ramp.spanStep = span / (ramp.life1 - ramp.half0);
            ramp.quarter = ramp.life0 >> 2;
            ramp.quarterStep = 0xFF / ramp.quarter;
            ramp.half2 = ramp.life1 >> 1;
            ramp.halfStep = span / ramp.half2;
            particle.x = nx;
            particle.y = ny;
            particle.z = nz;
            particle.lowX = (s32)(nx * 256.0f) & 0xFF;
            particle.lowY = (s32)(ny * 256.0f) & 0xFF;
            particle.lowZ = (s32)(nz * 256.0f) & 0xFF;
            result = func_15167D84(&particle, 0, 0x14, -1, effect[0xC], effect[1]);
            if (result != NULL) {
                func_10022EC0((u8 *)result + 0x50, &ramp, 0x14);
            }
            burst->count -= 1.0f;
        } while (burst->count > 1.0f);
    }
}
typedef struct { s16 mul; s16 base; s16 lim; } Game1CE2F0Ramp3;
typedef struct { s16 lim; s16 mul; } Game1CE2F0Ramp2;
typedef struct { Game1CE2F0Ramp3 a; Game1CE2F0Ramp3 b; Game1CE2F0Ramp2 c; Game1CE2F0Ramp2 d; } Game1CE2F0RampSet;
void func_151A1E34(u8 *effect) {
    s16 age;
    Game1CE2F0RampSet *ramp;

    ramp = (Game1CE2F0RampSet *)(effect + 0x50);
    age = *(s16 *)(effect + 0x38);

    if (ramp->a.lim < age) {
        *(s8 *)(effect + 0x3F) = (ramp->a.base - age) * ramp->a.mul;
    }
    if (ramp->b.lim < age) {
        *(s16 *)(effect + 0x34) = *(s16 *)(effect + 0x36) = (ramp->b.base - age) * ramp->b.mul;
    }
    if (age < ramp->c.lim) {
        *(s8 *)(effect + 0x3F) = age * ramp->c.mul;
    }
    if (age < ramp->d.lim) {
        *(s16 *)(effect + 0x34) = *(s16 *)(effect + 0x36) = age * ramp->d.mul;
    }
}
typedef struct Game1CE2F0CopyHeader {
    s32 words[3];
} Game1CE2F0CopyHeader;

typedef union Game1CE2F0CopyParams {
    struct {
        Game1CE2F0CopyHeader header;
        f32 valueC;
        f32 value10;
        f32 value14;
        s16 values18[6];
    } fields;
    f64 align;
} Game1CE2F0CopyParams;

void func_151A1EE8(u8 *effect) {
    Game1CE2F0CopyParams params;
    u8 *result;

    params.fields.header = *(Game1CE2F0CopyHeader *)(effect + 0x28);
    params.fields.valueC = *(f32 *)(effect + 0x34);
    params.fields.value10 = 0.0f;
    params.fields.value14 = *(f32 *)(effect + 0x38);
    params.fields.values18[0] = *(s16 *)(effect + 0x3E);
    params.fields.values18[1] = *(s16 *)(effect + 0x40);
    params.fields.values18[2] = *(s16 *)(effect + 0x42);
    params.fields.values18[3] = *(s16 *)(effect + 0x44);
    params.fields.values18[4] = *(s16 *)(effect + 0x46);
    params.fields.values18[5] = *(s16 *)(effect + 0x48);
    result = effectTimedCreateNoDraw(*(s16 *)(effect + 0x3C), -1, 4, 1, 0, 0x24,
                           *(u8 *)(effect + 0xC), *(u8 *)(effect + 1));
    if (result != 0) {
        func_10022EC0((void *)(result + 0x28), &params, 0x24);
    }
}
typedef struct D8AHSparkRamp {
    s16 fadeStep, life0, fadeEnd, spanStep, life1, half0, half1, halfStepA;
    s16 quarter, quarterStep, half2, extra, halfLate, jitter;
} D8AHSparkRamp;

typedef struct D8AHSparkBurst {
    f32 x, y, z;
    f32 spread;
    f32 count;
    s16 pad14, pad16;
    s16 lifeMin, lifeRange;
    s16 spanMin, spanRange;
    s16 extraMin, extraRange;
} D8AHSparkBurst;

void func_151A1FB4(u8 *effect) {
    void *result;
    D3QParticle particle;
    D8AHSparkRamp ramp;
    D8AHSparkBurst *burst;
    u8 rx, ry;
    s16 span;
    f32 dist;
    f32 sinA, cosA;
    f32 nx, ny, nz;
    f32 sinB, cosB;

    *(f32 *)(effect + 0x38) += *(f32 *)(effect + 0x3C) * frameDelta;
    burst = (D8AHSparkBurst *)(effect + 0x28);
    if (*(f32 *)(effect + 0x38) > 1.0f) {
        particle.red = 5;
        particle.green = 0;
        particle.blue = 0;
        particle.unknown30[0] = 0;
        particle.unknown30[1] = 0;
        particle.unknown30[2] = 0;
        particle.mode = 0x12;
        particle.field34 = 0x120;
        particle.surface = 0xC0001;
        particle.field0C = 0;
        particle.resource = D_80090D34;
        particle.velocityX = 0;
        particle.field20 = 0;
        particle.velocityZ = 0;
        particle.field22 = 0;
        particle.field2A = 0;
        particle.opacity = 0;
        particle.size = particle.step = 0x7D0;
        do {
            rx = randomU32() & 0xFF;
            ry = randomU32() & 0xFF;
            cosA = byteAngleSin(rx - 0x40);
            sinA = byteAngleSin(rx);
            cosB = byteAngleSin(ry - 0x40);
            sinB = byteAngleSin(ry);
            dist = randomUnitFloat() * burst->spread;
            nx = burst->x + dist * sinB * cosA;
            ny = burst->y - dist * cosB;
            nz = burst->z + dist * sinB * sinA;
            if (randomU32() & 1) {
                particle.field34 |= 4;
            }
            if (randomU32() & 1) {
                particle.field34 |= 8;
            }
            particle.field0E = randomU32() % (u32)(burst->lifeRange + 1) + burst->lifeMin;
            span = randomU32() % (u32)(burst->spanRange + 1) + burst->spanMin;
            particle.lifetime = effectTextureDescriptors[0x1D8] * (0x100 / particle.field0E);
            ramp.life0 = particle.lifetime;
            ramp.life1 = particle.lifetime;
            ramp.fadeStep = 0xFF / (ramp.life0 - (ramp.fadeEnd = ramp.life0 - (ramp.life0 >> 2)));
            ramp.half0 = ramp.life1 >> 1;
            ramp.spanStep = span / (ramp.life1 - (s16)(ramp.life1 >> 1));
            ramp.half1 = ramp.life1 >> 1;
            ramp.halfStepA = 0xFF / (ramp.life1 >> 1);
            ramp.quarter = ramp.life0 >> 2;
            ramp.quarterStep = 0xFF / (ramp.life0 >> 2);
            ramp.half2 = ramp.life1 >> 1;
            ramp.extra = randomU32() % (u32)(burst->extraRange + 1) + burst->extraMin;
            ramp.halfLate = particle.lifetime >> 1;
            ramp.jitter = randomU32() % 81U + 0x50;
            particle.x = nx;
            particle.y = ny;
            particle.z = nz;
            particle.lowX = (s32)(nx * 256.0f) & 0xFF;
            particle.lowY = (s32)(ny * 256.0f) & 0xFF;
            particle.lowZ = (s32)(nz * 256.0f) & 0xFF;
            result = func_15167D84(&particle, 0, 0x1C, -1, effect[0xC], effect[1]);
            if (result != NULL) {
                func_10022EC0((u8 *)result + 0x50, &ramp, 0x1C);
            }
            burst->count -= 1.0f;
        } while (burst->count > 1.0f);
    }
}

void func_151A24A8(u8 *effect) {
    s16 shrinkScale;
    u8 shade;
    u8 *ramp = effect + 0x50;

    if (*(s16 *)((u8 *)effect + 0x54) < *(s16 *)(effect + 0x38)) {
        *(s8 *)((u8 *)effect + 0x3F) = (s8) (*(s16 *)ramp * (*(s16 *)(ramp + 2) - *(s16 *)(effect + 0x38)));
    }
    if (*(s16 *)((u8 *)ramp + 0xA) < *(s16 *)(effect + 0x38)) {
        shrinkScale = *(s16 *)((u8 *)ramp + 6) * (*(s16 *)((u8 *)ramp + 8) - *(s16 *)(effect + 0x38));
        *(s16 *)((u8 *)effect + 0x36) = shrinkScale;
        *(s16 *)((u8 *)effect + 0x34) = shrinkScale;
    }
    if (*(s16 *)(effect + 0x38) < *(s16 *)((u8 *)ramp + 0x10)) {
        *(s8 *)((u8 *)effect + 0x3F) = (s8) (*(s16 *)((u8 *)ramp + 0x12) * *(s16 *)(effect + 0x38));
    }
    if (*(s16 *)(effect + 0x38) < *(s16 *)((u8 *)ramp + 0x14)) {
        s16 scaleStep = *(s16 *)((u8 *)ramp + 0x16) * frameTicks;

        *(s16 *)((u8 *)effect + 0x34) = (s16) (*(s16 *)((u8 *)effect + 0x34) + scaleStep);
        *(s16 *)((u8 *)effect + 0x36) = (s16) (*(s16 *)((u8 *)effect + 0x36) + scaleStep);
    }
    if (*(s16 *)(effect + 0x38) < *(s16 *)((u8 *)ramp + 0xC)) {
        *(s8 *)((u8 *)effect + 0x2F) = 0x13;
        *(u16 *)((u8 *)effect + 0x44) = (u16) (*(u16 *)((u8 *)effect + 0x44) | 0x101);
        shade = *(s16 *)((u8 *)ramp + 0xE) * *(s16 *)(effect + 0x38);
        *(s32 *)((u8 *)effect + 0x14) = 0x520003;
        *(s8 *)((u8 *)effect + 0x42) = shade;
        *(s8 *)((u8 *)effect + 0x41) = shade;
        *(s8 *)((u8 *)effect + 0x40) = shade;
    }
    if (*(s16 *)(effect + 0x38) < *(s16 *)((u8 *)ramp + 0x18)) {
        *(s16 *)((u8 *)effect + 0x32) = (s16) *(s16 *)((u8 *)ramp + 0x1A);
        *(s16 *)((u8 *)ramp + 0x18) = -0x270F;
    }
}

void func_151A25E0(u8 *effect) {
    s16 shrinkScale;
    u8 shade;
    u8 *ramp = effect + 0x50;

    if (*(s16 *)((u8 *)effect + 0x54) < *(s16 *)(effect + 0x38)) {
        *(s8 *)((u8 *)effect + 0x3F) = (s8) (*(s16 *)ramp * (*(s16 *)(ramp + 2) - *(s16 *)(effect + 0x38)));
    }
    if (*(s16 *)((u8 *)ramp + 0xA) < *(s16 *)(effect + 0x38)) {
        shrinkScale = *(s16 *)((u8 *)ramp + 6) * (*(s16 *)((u8 *)ramp + 8) - *(s16 *)(effect + 0x38));
        *(s16 *)((u8 *)effect + 0x36) = shrinkScale;
        *(s16 *)((u8 *)effect + 0x34) = shrinkScale;
    }
    if (*(s16 *)(effect + 0x38) < *(s16 *)((u8 *)ramp + 0x10)) {
        *(s8 *)((u8 *)effect + 0x3F) = (s8) (*(s16 *)((u8 *)ramp + 0x12) * *(s16 *)(effect + 0x38));
    }
    if (*(s16 *)(effect + 0x38) < *(s16 *)((u8 *)ramp + 0x14)) {
        s16 scaleStep = *(s16 *)((u8 *)ramp + 0x16) * frameTicks;

        *(s16 *)((u8 *)effect + 0x34) = (s16) (*(s16 *)((u8 *)effect + 0x34) + scaleStep);
        *(s16 *)((u8 *)effect + 0x36) = (s16) (*(s16 *)((u8 *)effect + 0x36) + scaleStep);
    }
    if (*(s16 *)(effect + 0x38) < *(s16 *)((u8 *)ramp + 0x18)) {
        *(s16 *)((u8 *)effect + 0x32) = (s16) *(s16 *)((u8 *)ramp + 0x1A);
        *(s16 *)((u8 *)ramp + 0x18) = -0x270F;
    }
    shade = *(s16 *)((u8 *)ramp + 0xE) * *(s16 *)(effect + 0x38);
    *(s8 *)((u8 *)effect + 0x42) = shade;
    *(s8 *)((u8 *)effect + 0x41) = shade;
    *(s8 *)((u8 *)effect + 0x40) = shade;
}
typedef struct D3L26ECDescriptor {
    s32 flags;
    s32 field4;
    s16 field8;
    s16 lifetime;
    s32 fieldC;
    s32 field10;
    u8 color14[4];
    u8 color18[4];
    u8 alpha;
    s8 kind;
    s16 field1E;
    s16 field20;
    s16 field22;
    f32 field24;
    f32 field28;
    f32 field2C;
    Vec3f position;
    Vec3f velocity;
    Vec3f acceleration;
    f32 field54;
    u32 field58;
    s32 field5C;
    s8 field60;
    s8 field61;
    s8 field62;
    s8 field63;
    s8 field64;
    s8 field65;
    u8 pad66[0xA];
} D3L26ECDescriptor;

typedef struct D3L26ECFade {
    f32 value0;
    s16 period;
    s16 step;
    s16 field8;
    s8 fieldA;
} D3L26ECFade;

void *func_15130374(void *, u8, s32, u8, s32);

s32 func_151A26EC(Vec3f *position, Vec3f *velocity, Vec3f *acceleration, f32 arg3, f32 arg4, f32 arg5,
                  s16 lifetime, u8 alpha, s16 fadeInFrames, s16 fadeOutFrames, s16 arg10, s8 arg11, u8 red,
                  u8 green, u8 blue, u8 arg15, s32 arg16) {
    D3L26ECFade fade;
    u8 *result;
    D3L26ECDescriptor descriptor;
    s32 second;
    s32 first;

    if (fadeInFrames <= 0) {
        fadeInFrames = 1;
    }
    if (fadeOutFrames <= 0) {
        fadeOutFrames = 1;
    }
    fade.value0 = arg3;
    fade.period = fadeOutFrames;
    fade.step = 0xFF / fadeOutFrames;
    descriptor.field1E = fadeInFrames;
    descriptor.field20 = 0xFF / fadeInFrames;
    fade.field8 = arg10;
    fade.fieldA = arg11;
    descriptor.kind = 0x27;
    descriptor.field8 = 0x5203;
    descriptor.flags = 0x200005;
    descriptor.field4 = 0;
    descriptor.fieldC = 0;
    descriptor.field10 = 0;
    descriptor.lifetime = lifetime;
    descriptor.color14[0] = red;
    descriptor.color14[1] = green;
    descriptor.color14[2] = blue;
    descriptor.color14[3] = 0xFF;
    descriptor.color18[0] = 0xFF;
    descriptor.color18[1] = 0xFF;
    descriptor.color18[2] = 0xFF;
    descriptor.color18[3] = alpha;
    descriptor.alpha = 0xFF;
    descriptor.field2C = arg5;
    descriptor.field28 = arg5;
    descriptor.position = *position;
    descriptor.velocity = *velocity;
    descriptor.acceleration = *acceleration;
    descriptor.field22 = 1;
    descriptor.field54 = arg4;
    descriptor.field24 = 1.0f;
    first = (randomU32() & 1) ? 0x40 : 0;
    second = (randomU32() & 1) ? 0x80 : 0;
    descriptor.field58 = second | 7 | first | 0x8000 | 0x4000 | 0x1000 | 0x200 | 0x800000;
    descriptor.field60 = 7;
    descriptor.field61 = 2;
    descriptor.field62 = 0x11;
    descriptor.field63 = -1;
    descriptor.field64 = -1;
    descriptor.field65 = 2;
    result = func_15130374(&descriptor, 1, 0x10, arg15, arg16);
    if (result != NULL) {
        func_10022EC0(result + 0xA8, &fade, 8);
        func_10022EC0(result + 0xB0, &fade.period, 8);
    }
    return 0;
}
