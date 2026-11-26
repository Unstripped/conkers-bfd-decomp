// func_151A1FB4 (src/game/game_1CE2F0.c): stage 3: full=85 text=85 reloc=0 shape=74 (scored parked); same family as func_151A11E4/1998 drafts (u8 rx=rand()&0xFF, (s32) cast low bytes, trig f32 locals, q/half s32 vars giving a0/v1). All instructions match modulo store/mflo scheduling inside the ramp block (target interleaves sh with the second div) and frame: target 0x100 vs ours 0x108 (particle at 0xC4 with a 4-byte pad above, ramp at 0xA8; ours has 17 local words below the ramp vs 14: three words too many, block-scoping rx/ry/dist or trig floats does not reduce the frame, an extra top-declared s32 adds 4). Not parked: frame mismatch.
typedef struct Game1CE2F0Particle {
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
} Game1CE2F0Particle;

typedef struct Game1CE2F0Ramp {
    s16 fadeStep, life0, fadeEnd, spanStep, life1, half0, half1;
    s16 velX, velY, velZ, fracX, fracY, fracZ;
    s16 quarter, quarterStep, half2, halfStep;
} Game1CE2F0Ramp;

typedef struct Game1CE2F0Burst {
    f32 x, y, z;
    f32 spread;
    f32 count;
    s16 pad14, pad16;
    s16 lifeMin, lifeRange;
    s16 spanMin, spanRange;
} Game1CE2F0Burst;

extern u8 D_80090B60[];
extern u8 D_80090D34[];
extern f32 D_800BE9A4;
void *func_10022EC0(void *, const void *, u32);
f32 func_150ADA68(void);

typedef struct Game1CE2F0SparkRamp {
    s16 fadeStep, life0, fadeEnd, spanStep, life1, half0, half1, halfStepA;
    s16 quarter, quarterStep, half2, extra, halfLate, jitter;
} Game1CE2F0SparkRamp;

typedef struct Game1CE2F0SparkBurst {
    f32 x, y, z;
    f32 spread;
    f32 count;
    s16 pad14, pad16;
    s16 lifeMin, lifeRange;
    s16 spanMin, spanRange;
    s16 extraMin, extraRange;
} Game1CE2F0SparkBurst;

void func_151A1FB4(u8 *arg0) {
    Game1CE2F0Particle particle;
    Game1CE2F0SparkRamp ramp;
    Game1CE2F0SparkBurst *burst;
    u8 rx, ry;
    s16 span;
    f32 dist;
    f32 nx, ny, nz;
    void *result;
    f32 sinA, cosA, sinB, cosB;
    s32 q, half;

    *(f32 *)(arg0 + 0x38) += *(f32 *)(arg0 + 0x3C) * D_800BE9A4;
    burst = (Game1CE2F0SparkBurst *)(arg0 + 0x28);
    if (*(f32 *)(arg0 + 0x38) > 1.0f) {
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
        particle.step = 0x7D0;
        particle.size = 0x7D0;
        do {
            rx = func_150ADA20() & 0xFF;
            ry = func_150ADA20() & 0xFF;
            cosA = func_151423D8(rx - 0x40);
            sinA = func_151423D8(rx);
            cosB = func_151423D8(ry - 0x40);
            sinB = func_151423D8(ry);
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
            q = particle.lifetime >> 2;
            half = particle.lifetime >> 1;
            ramp.fadeEnd = particle.lifetime - q;
            ramp.fadeStep = 0xFF / (particle.lifetime - ramp.fadeEnd);
            ramp.half0 = half;
            ramp.spanStep = span / (particle.lifetime - (s16)half);
            ramp.half1 = half;
            ramp.halfStepA = 0xFF / half;
            ramp.quarter = q;
            ramp.quarterStep = 0xFF / q;
            ramp.half2 = half;
            ramp.life0 = particle.lifetime;
            ramp.life1 = particle.lifetime;
            ramp.extra = func_150ADA20() % (u32)(burst->extraRange + 1) + burst->extraMin;
            ramp.halfLate = particle.lifetime >> 1;
            ramp.jitter = func_150ADA20() % 81U + 0x50;
            particle.x = nx;
            particle.y = ny;
            particle.z = nz;
            particle.lowX = (s32)(nx * 256.0f);
            particle.lowY = (s32)(ny * 256.0f);
            particle.lowZ = (s32)(nz * 256.0f);
            result = func_15167D84(&particle, 0, 0x1C, -1, arg0[0xC], arg0[1]);
            if (result != NULL) {
                func_10022EC0((u8 *)result + 0x50, &ramp, 0x1C);
            }
            burst->count -= 1.0f;
        } while (burst->count > 1.0f);
    }
}
