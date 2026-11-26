// func_151A11E4 (src/game/game_1CE2F0.c): stage 5-6 (parked NON_MATCHING in .scratch/R5C/game_1CE2F0.c): full=254 text=254 reloc=0 shape=84; frame 0x110 + callee-saved set match, loop structure matches. Diff: half var (s16 half) is coloured t0/ring temp not a2 (target sll a2,v1,16; sra T,a2,16; move a2,T ... mtc1 a2 then li a2,0x22; mine hoists li a2,0x22 early so uopt cannot use a2), half0 store/reload at 0xBA, ring-name shift t0 skipped, ny/nz held as f32 n[2] (array = memory slot, plain locals reload into f20/f22), last float block order (vel CSE). Key spellings: u8 rx = rand()&0xFF gives target move/andi/move; (s32) cast on f32->u8 low bytes avoids cfc1; assign-expr (ramp.fadeEnd = L - q) inside the division.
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

void func_151A11E4(u8 *arg0) {
    s32 unusedTop; // FAKE: frame word above the descriptor
    Game1CE2F0Particle particle;
    Game1CE2F0Ramp ramp;
    Game1CE2F0Burst *burst;
    u8 rx, ry;
    s16 span;
    f32 inv;
    f32 dist;
    f32 nx;
    void *result;
    f32 n[2];
    f32 sinA, cosA, sinB, cosB;
    s32 q;
    s16 half;

    *(f32 *)(arg0 + 0x38) += *(f32 *)(arg0 + 0x3C) * D_800BE9A4;
    burst = (Game1CE2F0Burst *)(arg0 + 0x28);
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
            rx = func_150ADA20() & 0xFF;
            ry = func_150ADA20() & 0xFF;
            cosA = func_151423D8(rx - 0x40);
            sinA = func_151423D8(rx);
            cosB = func_151423D8(ry - 0x40);
            sinB = func_151423D8(ry);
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
            q = particle.lifetime >> 2;
            ramp.fadeStep = 0xFF / (particle.lifetime - (ramp.fadeEnd = particle.lifetime - q));
            ramp.half0 = particle.lifetime >> 1;
            ramp.spanStep = span / (particle.lifetime - ramp.half0);
            ramp.quarter = q;
            ramp.quarterStep = 0xFF / (s16)q;
            half = particle.lifetime >> 1;
            ramp.halfStep = span / half;
            ramp.half2 = half;
            ramp.life0 = particle.lifetime;
            ramp.life1 = particle.lifetime;
            ramp.half1 = half;
            particle.x = burst->x;
            particle.y = burst->y;
            particle.z = burst->z;
            particle.lowX = (s32)(burst->x * 256.0f);
            particle.lowY = (s32)(burst->y * 256.0f);
            particle.lowZ = (s32)(burst->z * 256.0f);
            inv = 1.0f / half;
            ramp.velX = (nx - burst->x) * inv;
            ramp.velY = (n[0] - burst->y) * inv;
            ramp.velZ = (n[1] - burst->z) * inv;
            ramp.fracX = (s32)((nx - burst->x) * inv * 256.0f) & 0xFF;
            ramp.fracY = (s32)((n[0] - burst->y) * inv * 256.0f) & 0xFF;
            ramp.fracZ = (s32)((n[1] - burst->z) * inv * 256.0f) & 0xFF;
            result = func_15167D84(&particle, 0, 0x22, -1, arg0[0xC], arg0[1]);
            if (result != NULL) {
                func_10022EC0((u8 *)result + 0x50, &ramp, 0x22);
            }
            burst->count -= 1.0f;
        } while (burst->count > 1.0f);
    }
}
