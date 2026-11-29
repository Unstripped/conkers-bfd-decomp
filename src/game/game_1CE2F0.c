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
 * - func_151A2C24
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

void func_151A11CC(f32, f32, f32, f32, f32, s32, s32, s32,
                   s32, s32, f32, s32, s32, s32, s32, s32,
                   s32, f32, s32, s32, s32, s32, s32, s32,
                   s32, s32, s32, s32);

void func_151A0E40(f32 arg0, f32 arg1, f32 arg2, u8 arg3, s32 arg4) {
    func_151A11CC(
        arg0, arg1, arg2, 163.0f, 2.019f, 0xA0, 0x4B, 0x41F, 0x4F6,
        1, 2.019f, 0x87, 0x44, 0x41F, 0x4F6, 2, 1, 2.019f, 0x46,
        0x42, 0x41F, 0x4F6, 7, 0x41, 4, 1, arg3, arg4);
}

void func_151A0F28(f32 arg0, f32 arg1, f32 arg2, u8 arg3, s32 arg4) {
    func_151A11CC(
        arg0, arg1, arg2, 163.0f, 2.019f, 0xA0, 0x4B, 0x41F, 0x4F6,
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

extern u8 D_80090B60[];
extern u8 D_80090D34[];
extern f32 frameDelta;
f32 func_150ADA68(void);
void *func_10022EC0(void *, const void *, u32);

void effectSpawnExpandingBurstParticles(u8 *arg0) {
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

    *(f32 *)(arg0 + 0x38) += *(f32 *)(arg0 + 0x3C) * frameDelta;
    burst = (D3QBurst *)(arg0 + 0x28);
    if (*(f32 *)(arg0 + 0x38) > 1.0f) {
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

            rx = func_150ADA20() & 0xFF;
            ry = func_150ADA20() & 0xFF;
            cosA = byteAngleSin(rx - 0x40);
            sinA = byteAngleSin(rx);
            cosB = byteAngleSin(ry - 0x40);
            sinB = byteAngleSin(ry);
            dist = func_150ADA68() * burst->spread;
            nx = burst->x + dist * sinB * cosA;
            n[0] = burst->y - dist * cosB;
            n[1] = burst->z + dist * sinB * sinA;
            if (func_150ADA20() & 1) {
                particle.field34 |= 4;
            }
            if (func_150ADA20() & 1) {
                particle.field34 |= 8;
            }
            particle.field0E = func_150ADA20() % (u32)(burst->lifeRange + 1) + burst->lifeMin;
            span = func_150ADA20() % (u32)(burst->spanRange + 1) + burst->spanMin;
            particle.lifetime = D_80090B60[0x1D8] * (0x100 / particle.field0E);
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
            result = func_15167D84(&particle, 0, 0x22, -1, arg0[0xC], arg0[1]);
            if (result != NULL) {
                func_10022EC0((u8 *)result + 0x50, &ramp, 0x22);
            }
            burst->count -= 1.0f;
        } while (burst->count > 1.0f);
    }
}
extern s32 frameTicks;

void func_151A175C(u8 *arg0) {
    s16 temp_lo;
    s16 temp_lo_2;
    u8 *temp_v0 = arg0 + 0x50;

    if (*(s16 *)((u8 *)arg0 + 0x54) < *(s16 *)(arg0 + 0x38)) {
        *(s8 *)((u8 *)arg0 + 0x3F) = (s8) (*(s16 *)temp_v0 * (*(s16 *)(temp_v0 + 2) - *(s16 *)(arg0 + 0x38)));
    }
    if (*(s16 *)((u8 *)temp_v0 + 0xA) < *(s16 *)(arg0 + 0x38)) {
        temp_lo = *(s16 *)((u8 *)temp_v0 + 6) * (*(s16 *)((u8 *)temp_v0 + 8) - *(s16 *)(arg0 + 0x38));
        *(s16 *)((u8 *)arg0 + 0x36) = temp_lo;
        *(s16 *)((u8 *)arg0 + 0x34) = temp_lo;
    }
    if (*(s16 *)((u8 *)temp_v0 + 0xC) < *(s16 *)(arg0 + 0x38)) {
        s32 x;
        s32 y;
        s32 z;
        s32 vx;
        s32 v;

        x = *(s16 *)(arg0 + 0x20);
        x <<= 8;
        x |= *(u8 *)(arg0 + 0x2C);
        vx = *(s16 *)(temp_v0 + 0xE);
        vx <<= 8;
        vx |= *(s16 *)(temp_v0 + 0x14);
        x += vx * frameTicks;
        *(s16 *)(arg0 + 0x20) = x >> 8;
        *(u8 *)(arg0 + 0x2C) = x & 0xFF;
        y = *(s16 *)(arg0 + 0x22);
        y <<= 8;
        y |= *(u8 *)(arg0 + 0x2E);
        v = *(s16 *)(temp_v0 + 0x10);
        v <<= 8;
        v |= *(s16 *)(temp_v0 + 0x16);
        y += v * frameTicks;
        *(s16 *)(arg0 + 0x22) = y >> 8;
        *(u8 *)(arg0 + 0x2E) = y & 0xFF;
        z = *(s16 *)(arg0 + 0x24);
        z <<= 8;
        z |= *(u8 *)(arg0 + 0x2D);
        v = *(s16 *)(temp_v0 + 0x12);
        v <<= 8;
        v |= *(s16 *)(temp_v0 + 0x18);
        z += v * frameTicks;
        *(s16 *)(arg0 + 0x24) = z >> 8;
        *(u8 *)(arg0 + 0x2D) = z & 0xFF;
    }
    if (*(s16 *)(arg0 + 0x38) < *(s16 *)((u8 *)temp_v0 + 0x1A)) {
        *(s8 *)((u8 *)arg0 + 0x3F) = (s8) (*(s16 *)((u8 *)temp_v0 + 0x1C) * *(s16 *)(arg0 + 0x38));
    }
    if (*(s16 *)(arg0 + 0x38) < *(s16 *)((u8 *)temp_v0 + 0x1E)) {
        temp_lo_2 = *(s16 *)((u8 *)temp_v0 + 0x20) * *(s16 *)(arg0 + 0x38);
        *(s16 *)((u8 *)arg0 + 0x36) = temp_lo_2;
        *(s16 *)((u8 *)arg0 + 0x34) = temp_lo_2;
    }
}

void func_151A18DC(void *arg0) {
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

    packet.header = *(Copy3 *)((u8 *)arg0 + 0x28);
    packet.value40 = *(f32 *)((u8 *)arg0 + 0x34);
    packet.value44 = 0.0f;
    packet.value48 = *(f32 *)((u8 *)arg0 + 0x38);
    packet.value4C = *(s16 *)((u8 *)arg0 + 0x3E);
    packet.value4E = *(s16 *)((u8 *)arg0 + 0x40);
    packet.value50 = *(s16 *)((u8 *)arg0 + 0x42);
    packet.value52 = *(s16 *)((u8 *)arg0 + 0x44);
    result = effectTimedCreateNoDraw(*(s16 *)((u8 *)arg0 + 0x3C), -1, 3, 1, 0,
                           0x20, *(u8 *)((u8 *)arg0 + 0xC),
                           *(u8 *)((u8 *)arg0 + 1));
    if (result != 0) {
        func_10022EC0((u8 *)result + 0x28, &packet, 0x20);
    }
}
typedef struct D3QTrailRamp {
    s16 fadeStep, life0, fadeEnd, spanStep, life1, half0, quarter, quarterStep, half2, halfStep;
} D3QTrailRamp;

void effectSpawnSphereBurstParticles(u8 *arg0) {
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

    *(f32 *)(arg0 + 0x38) += *(f32 *)(arg0 + 0x3C) * frameDelta;
    burst = (D3QBurst *)(arg0 + 0x28);
    if (*(f32 *)(arg0 + 0x38) > 1.0f) {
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
            rx = func_150ADA20() & 0xFF;
            ry = func_150ADA20() & 0xFF;
            cosA = byteAngleSin(rx - 0x40);
            sinA = byteAngleSin(rx);
            cosB = byteAngleSin(ry - 0x40);
            sinB = byteAngleSin(ry);
            dist = func_150ADA68() * burst->spread;
            nx = burst->x + dist * sinB * cosA;
            ny = burst->y - dist * cosB;
            nz = burst->z + dist * sinB * sinA;
            if (func_150ADA20() & 1) {
                particle.field34 |= 4;
            }
            if (func_150ADA20() & 1) {
                particle.field34 |= 8;
            }
            particle.field0E = func_150ADA20() % (u32)(burst->lifeRange + 1) + burst->lifeMin;
            span = func_150ADA20() % (u32)(burst->spanRange + 1) + burst->spanMin;
            particle.lifetime = D_80090B60[0x1D8] * (0x100 / particle.field0E);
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
            result = func_15167D84(&particle, 0, 0x14, -1, arg0[0xC], arg0[1]);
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
void func_151A1E34(u8 *arg0) {
    s16 t;
    Game1CE2F0RampSet *p;

    p = (Game1CE2F0RampSet *)(arg0 + 0x50);
    t = *(s16 *)(arg0 + 0x38);

    if (p->a.lim < t) {
        *(s8 *)(arg0 + 0x3F) = (p->a.base - t) * p->a.mul;
    }
    if (p->b.lim < t) {
        *(s16 *)(arg0 + 0x34) = *(s16 *)(arg0 + 0x36) = (p->b.base - t) * p->b.mul;
    }
    if (t < p->c.lim) {
        *(s8 *)(arg0 + 0x3F) = t * p->c.mul;
    }
    if (t < p->d.lim) {
        *(s16 *)(arg0 + 0x34) = *(s16 *)(arg0 + 0x36) = t * p->d.mul;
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

void func_151A1EE8(u8 *arg0) {
    Game1CE2F0CopyParams params;
    u8 *result;

    params.fields.header = *(Game1CE2F0CopyHeader *)(arg0 + 0x28);
    params.fields.valueC = *(f32 *)(arg0 + 0x34);
    params.fields.value10 = 0.0f;
    params.fields.value14 = *(f32 *)(arg0 + 0x38);
    params.fields.values18[0] = *(s16 *)(arg0 + 0x3E);
    params.fields.values18[1] = *(s16 *)(arg0 + 0x40);
    params.fields.values18[2] = *(s16 *)(arg0 + 0x42);
    params.fields.values18[3] = *(s16 *)(arg0 + 0x44);
    params.fields.values18[4] = *(s16 *)(arg0 + 0x46);
    params.fields.values18[5] = *(s16 *)(arg0 + 0x48);
    result = effectTimedCreateNoDraw(*(s16 *)(arg0 + 0x3C), -1, 4, 1, 0, 0x24,
                           *(u8 *)(arg0 + 0xC), *(u8 *)(arg0 + 1));
    if (result != 0) {
        func_10022EC0((void *)(result + 0x28), &params, 0x24);
    }
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_1CE2F0/func_151A1FB4.s")

void func_151A24A8(u8 *arg0) {
    s16 temp_lo;
    u8 temp_lo_3;
    u8 *temp_v0 = arg0 + 0x50;

    if (*(s16 *)((u8 *)arg0 + 0x54) < *(s16 *)(arg0 + 0x38)) {
        *(s8 *)((u8 *)arg0 + 0x3F) = (s8) (*(s16 *)temp_v0 * (*(s16 *)(temp_v0 + 2) - *(s16 *)(arg0 + 0x38)));
    }
    if (*(s16 *)((u8 *)temp_v0 + 0xA) < *(s16 *)(arg0 + 0x38)) {
        temp_lo = *(s16 *)((u8 *)temp_v0 + 6) * (*(s16 *)((u8 *)temp_v0 + 8) - *(s16 *)(arg0 + 0x38));
        *(s16 *)((u8 *)arg0 + 0x36) = temp_lo;
        *(s16 *)((u8 *)arg0 + 0x34) = temp_lo;
    }
    if (*(s16 *)(arg0 + 0x38) < *(s16 *)((u8 *)temp_v0 + 0x10)) {
        *(s8 *)((u8 *)arg0 + 0x3F) = (s8) (*(s16 *)((u8 *)temp_v0 + 0x12) * *(s16 *)(arg0 + 0x38));
    }
    if (*(s16 *)(arg0 + 0x38) < *(s16 *)((u8 *)temp_v0 + 0x14)) {
        s16 temp_lo_2 = *(s16 *)((u8 *)temp_v0 + 0x16) * frameTicks;

        *(s16 *)((u8 *)arg0 + 0x34) = (s16) (*(s16 *)((u8 *)arg0 + 0x34) + temp_lo_2);
        *(s16 *)((u8 *)arg0 + 0x36) = (s16) (*(s16 *)((u8 *)arg0 + 0x36) + temp_lo_2);
    }
    if (*(s16 *)(arg0 + 0x38) < *(s16 *)((u8 *)temp_v0 + 0xC)) {
        *(s8 *)((u8 *)arg0 + 0x2F) = 0x13;
        *(u16 *)((u8 *)arg0 + 0x44) = (u16) (*(u16 *)((u8 *)arg0 + 0x44) | 0x101);
        temp_lo_3 = *(s16 *)((u8 *)temp_v0 + 0xE) * *(s16 *)(arg0 + 0x38);
        *(s32 *)((u8 *)arg0 + 0x14) = 0x520003;
        *(s8 *)((u8 *)arg0 + 0x42) = temp_lo_3;
        *(s8 *)((u8 *)arg0 + 0x41) = temp_lo_3;
        *(s8 *)((u8 *)arg0 + 0x40) = temp_lo_3;
    }
    if (*(s16 *)(arg0 + 0x38) < *(s16 *)((u8 *)temp_v0 + 0x18)) {
        *(s16 *)((u8 *)arg0 + 0x32) = (s16) *(s16 *)((u8 *)temp_v0 + 0x1A);
        *(s16 *)((u8 *)temp_v0 + 0x18) = -0x270F;
    }
}

void func_151A25E0(u8 *arg0) {
    s16 temp_lo;
    u8 temp_lo_3;
    u8 *temp_v0 = arg0 + 0x50;

    if (*(s16 *)((u8 *)arg0 + 0x54) < *(s16 *)(arg0 + 0x38)) {
        *(s8 *)((u8 *)arg0 + 0x3F) = (s8) (*(s16 *)temp_v0 * (*(s16 *)(temp_v0 + 2) - *(s16 *)(arg0 + 0x38)));
    }
    if (*(s16 *)((u8 *)temp_v0 + 0xA) < *(s16 *)(arg0 + 0x38)) {
        temp_lo = *(s16 *)((u8 *)temp_v0 + 6) * (*(s16 *)((u8 *)temp_v0 + 8) - *(s16 *)(arg0 + 0x38));
        *(s16 *)((u8 *)arg0 + 0x36) = temp_lo;
        *(s16 *)((u8 *)arg0 + 0x34) = temp_lo;
    }
    if (*(s16 *)(arg0 + 0x38) < *(s16 *)((u8 *)temp_v0 + 0x10)) {
        *(s8 *)((u8 *)arg0 + 0x3F) = (s8) (*(s16 *)((u8 *)temp_v0 + 0x12) * *(s16 *)(arg0 + 0x38));
    }
    if (*(s16 *)(arg0 + 0x38) < *(s16 *)((u8 *)temp_v0 + 0x14)) {
        s16 temp_lo_2 = *(s16 *)((u8 *)temp_v0 + 0x16) * frameTicks;

        *(s16 *)((u8 *)arg0 + 0x34) = (s16) (*(s16 *)((u8 *)arg0 + 0x34) + temp_lo_2);
        *(s16 *)((u8 *)arg0 + 0x36) = (s16) (*(s16 *)((u8 *)arg0 + 0x36) + temp_lo_2);
    }
    if (*(s16 *)(arg0 + 0x38) < *(s16 *)((u8 *)temp_v0 + 0x18)) {
        *(s16 *)((u8 *)arg0 + 0x32) = (s16) *(s16 *)((u8 *)temp_v0 + 0x1A);
        *(s16 *)((u8 *)temp_v0 + 0x18) = -0x270F;
    }
    temp_lo_3 = *(s16 *)((u8 *)temp_v0 + 0xE) * *(s16 *)(arg0 + 0x38);
    *(s8 *)((u8 *)arg0 + 0x42) = temp_lo_3;
    *(s8 *)((u8 *)arg0 + 0x41) = temp_lo_3;
    *(s8 *)((u8 *)arg0 + 0x40) = temp_lo_3;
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

s32 func_151A26EC(Vec3f *arg0, Vec3f *arg1, Vec3f *arg2, f32 arg3, f32 arg4, f32 arg5,
                  s16 arg6, u8 arg7, s16 arg8, s16 arg9, s16 arg10, s8 arg11, u8 arg12,
                  u8 arg13, u8 arg14, u8 arg15, s32 arg16) {
    D3L26ECFade fade;
    u8 *result;
    D3L26ECDescriptor descriptor;
    s32 second;
    s32 first;

    if (arg8 <= 0) {
        arg8 = 1;
    }
    if (arg9 <= 0) {
        arg9 = 1;
    }
    fade.value0 = arg3;
    fade.period = arg9;
    fade.step = 0xFF / arg9;
    descriptor.field1E = arg8;
    descriptor.field20 = 0xFF / arg8;
    fade.field8 = arg10;
    fade.fieldA = arg11;
    descriptor.kind = 0x27;
    descriptor.field8 = 0x5203;
    descriptor.flags = 0x200005;
    descriptor.field4 = 0;
    descriptor.fieldC = 0;
    descriptor.field10 = 0;
    descriptor.lifetime = arg6;
    descriptor.color14[0] = arg12;
    descriptor.color14[1] = arg13;
    descriptor.color14[2] = arg14;
    descriptor.color14[3] = 0xFF;
    descriptor.color18[0] = 0xFF;
    descriptor.color18[1] = 0xFF;
    descriptor.color18[2] = 0xFF;
    descriptor.color18[3] = arg7;
    descriptor.alpha = 0xFF;
    descriptor.field2C = arg5;
    descriptor.field28 = arg5;
    descriptor.position = *arg0;
    descriptor.velocity = *arg1;
    descriptor.acceleration = *arg2;
    descriptor.field22 = 1;
    descriptor.field54 = arg4;
    descriptor.field24 = 1.0f;
    first = (func_150ADA20() & 1) ? 0x40 : 0;
    second = (func_150ADA20() & 1) ? 0x80 : 0;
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
extern u8 multiplayerActive;
s32 func_1513170C(u8 *, s32);

extern void (*D_8008F8E0[])(u8 *);

void func_151A2960(u8 *arg0, s32 arg1) {
    struct State {
        s16 threshold;
        s16 multiplier;
        s16 current;
        s8 callback_index;
    } *state;

    state = (struct State *)(arg0 + 0xB0);
    if (*(s16 *)(arg0 + 0x1A) < state->threshold) {
        *(s8 *)(arg0 + 0x2C) = state->multiplier * *(s16 *)(arg0 + 0x1A);
    }
    if (multiplayerActive == 0 && state->current != -1 && state->callback_index != -1 &&
        state->current >= *(s16 *)(arg0 + 0x1A)) {
        D_8008F8E0[state->callback_index](arg0);
        state->current = -1;
    }
    func_1513170C(arg0, arg1);
}
extern void func_151A2C24(s32, s32, s32, s32, f32, f32, f32, s32,
    f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_151A2A14(s32 arg0, s16 arg1, s16 arg2, f32 arg3, f32 arg4, f32 arg5, s32 arg6,
    f32 arg7, f32 arg8, f32 arg9, f32 arg10, s16 arg11, s16 arg12, s16 arg13,
    s16 arg14, s16 arg15, s16 arg16, s8 arg17, u8 arg18, s32 arg19) {
    func_151A2C24(arg0, 0, (s32)arg1, (s32)arg2, arg3, arg4, arg5, arg6,
        arg7, arg8, arg9, arg10, (s32)arg11, (s32)arg12, (s32)arg13,
        (s32)arg14, (s32)arg15, (s32)arg16, (s32)arg17, (s32)arg18, arg19, 1);
}
extern void func_151A2C24(s32, s32, s32, s32, f32, f32, f32, s32,
    f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

void func_151A2AD4(Vec3f *arg0, Vec3f *arg1, f32 arg2, f32 arg3, s32 arg4,
    f32 arg5, f32 arg6, f32 arg7, f32 arg8, s16 arg9, s16 arg10,
    s16 arg11, s16 arg12, s16 arg13, s16 arg14, s8 arg15, u8 arg16,
    s32 arg17) {
    func_151A2C24((s32)arg0, (s32)arg1, 0, 0, 0.0f, arg2, arg3, arg4,
        arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12, arg13,
        arg14, arg15, arg16, arg17, 0);
}
void func_151A2B84(void *arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4, void *arg5) {
    f32 temp_fv0;

    temp_fv0 = 1.0f - arg4;
    *(f32 *)((u8 *)arg5 + 0) = (f32) (*(f32 *)((u8 *)arg0 + 0) * temp_fv0);
    *(f32 *)((u8 *)arg5 + 4) = (f32) (*(f32 *)((u8 *)arg0 + 4) * temp_fv0);
    *(f32 *)((u8 *)arg5 + 8) = (f32) (*(f32 *)((u8 *)arg0 + 8) * temp_fv0);
}
/* Call context: yawPitchRadiusToVector: unique active project prototype */
void yawPitchRadiusToVector(s16, s16, f32, void *);

void func_151A2BD0(s32 arg0, s16 arg1, s16 arg2, f32 arg3, f32 arg4, void *arg5) {
    yawPitchRadiusToVector(arg1, arg2, (1.0f - arg4) * arg3, arg5);
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_1CE2F0/func_151A2C24.s")

typedef struct Game1CE2F0EmitterParticle {
    s32 field0;
    s32 field4;
    Vec3f position8;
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
    s32 field34;
    s32 field38;
    s16 field3C;
    s16 field3E;
    s16 field40;
    u8 fields42[23];
    s32 field5C;
    s32 field60;
    s16 field64;
    s16 field66;
    s16 field68;
    u8 field6A;
    f32 field6C;
    s8 fields70[4];
} Game1CE2F0EmitterParticle;

typedef struct Game1CE2F0EmitterOwner {
    u8 pad0;
    u8 field1;
    u8 pad2[0xA];
    u8 fieldC;
    u8 padD[0x2B];
    f32 field38;
    f32 field3C;
    Vec3f position40;
    Vec3f offset4C;
    u8 pad58[0x10];
    s32 flags68;
} Game1CE2F0EmitterOwner;

void func_15152B38(void *, s32, s32, void *);
extern f32 D_800A8D30;
extern f32 D_800A8D34;
extern f32 D_800A8D38;

void func_151A2F0C(Game1CE2F0EmitterOwner *arg0) {
    Game1CE2F0EmitterParticle descriptor;

    descriptor.field0 = 8;
    descriptor.field4 = 6;
    descriptor.position8 = arg0->position40;
    if (arg0->flags68 & 0x1000) {
        descriptor.position8.x += arg0->offset4C.x;
        descriptor.position8.y += arg0->offset4C.y;
        descriptor.position8.z += arg0->offset4C.z;
    }
    descriptor.field14 = (arg0->field38 + arg0->field3C) * 0.5f * D_800A8D30;
    descriptor.field18 = (arg0->field38 + arg0->field3C) * 0.5f * D_800A8D34;
    descriptor.field1C = D_800A8D38;
    descriptor.field20 = 0.0f;
    descriptor.field24 = 8.0f;
    descriptor.field28 = 10.0f;
    descriptor.field2C = 0;
    descriptor.field2E = 0xFF;
    descriptor.field30 = -0x40;
    descriptor.field32 = 0x56;
    descriptor.field34 = 3;
    descriptor.field38 = 1;
    descriptor.field3C = 0x11;
    descriptor.field3E = 0x12;
    descriptor.field40 = 1;
    descriptor.fields42[0] = 4;
    descriptor.fields42[1] = 2;
    descriptor.fields42[2] = 3;
    descriptor.fields42[3] = 0xFF;
    descriptor.fields42[4] = 0xC8;
    descriptor.fields42[5] = 0xC8;
    descriptor.fields42[6] = 0xFF;
    descriptor.fields42[7] = 0;
    descriptor.fields42[8] = 0x37;
    descriptor.fields42[9] = 0x37;
    descriptor.fields42[10] = 0;
    descriptor.fields42[11] = 0xFF;
    descriptor.fields42[12] = 0xFF;
    descriptor.fields42[13] = 0xFF;
    descriptor.fields42[14] = 0xFF;
    descriptor.fields42[15] = 0;
    descriptor.fields42[16] = 0;
    descriptor.fields42[17] = 0;
    descriptor.fields42[18] = 0;
    descriptor.fields42[19] = 0xFF;
    descriptor.fields42[20] = 0;
    descriptor.fields42[21] = 1;
    descriptor.fields42[22] = 0x24;
    descriptor.field5C = 0x200005;
    descriptor.field60 = 0x60600;
    descriptor.field64 = 7;
    descriptor.field66 = 0x24;
    descriptor.field68 = 1;
    descriptor.field6A = 0;
    descriptor.field6C = 1.0f;
    descriptor.fields70[0] = -1;
    descriptor.fields70[1] = 0;
    descriptor.fields70[2] = -1;
    descriptor.fields70[3] = -1;
    func_15152B38(&descriptor, (s32) arg0->fieldC, (s32) arg0->field1, arg0);
}
