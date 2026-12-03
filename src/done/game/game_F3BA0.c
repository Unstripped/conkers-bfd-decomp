#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_F3BA0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_paired_owner_streams.md
 */

struct GameF3BA0Owner;

/* Eased intensity of a spawned particle, kept inside it; the owner refreshes it every frame. */
typedef struct GameF3BA0State {
    struct GameF3BA0Owner *owner;
    u8 refreshed;
    f32 base;
    f32 range;
    f32 current;
    s16 timer;
    s16 basePeriod;
    s16 periodRange;
    f32 easing;
} GameF3BA0State;

typedef struct GameF3BA0Particle {
    u8 pad0[0x18];
    s32 flags;
    u8 pad1C[8];
    s32 level;
    u8 pad28[0x88];
    GameF3BA0State state;
} GameF3BA0Particle;

typedef struct GameF3BA0Ray {
    struct GameF3BA0Owner *source;
    u8 refreshed;
    u8 pad5[3];
    f32 groundY;
} GameF3BA0Ray;

typedef struct GameF3BA0Spawn {
    u8 pad0[0x58];
    GameF3BA0Ray ray;
} GameF3BA0Spawn;

/* The part of an owner node that holds its spawned child: a particle or a ray spawn. */
typedef struct GameF3BA0OwnerData {
    u8 pad0[0x14];
    GameF3BA0Particle *particle;
    GameF3BA0Spawn *spawn;
} GameF3BA0OwnerData;

/* Effect node that owns one spawned child. */
typedef struct GameF3BA0Owner {
    u8 pad0[0x18];
    struct127 *actor;
    u8 pad1C[0x18];
    f32 groundY;
    u8 pad38[0x20];
    GameF3BA0OwnerData data;
} GameF3BA0Owner;

s32 func_150C6D90(GameF3BA0Owner *);

void func_150C66F0(void *owner) {
    if (*(s32 *)((u8 *)owner + 0x6C) != 0) {
        GameF3BA0State *state = &((GameF3BA0Particle *)*(u8 **)((u8 *)owner + 0x6C))->state;

        state->refreshed = 1;
    } else {
        *(s32 *)((u8 *)owner + 0x6C) = func_150C6D90(owner);
    }
}

f32 randomUnitFloat();                                /* extern */
extern s32 frameTicks;

s8 func_150C673C(GameF3BA0Particle *particle) {
    s8 refreshed;
    GameF3BA0State *state;

    refreshed = 1;
    state = &particle->state;
    if (state->refreshed == 0) {
        refreshed = 0;
    }
    state->refreshed = 0;
    state->timer = state->timer - frameTicks;
    if (state->timer < 0) {
        state->timer = state->basePeriod + (randomU32() % (u32) (state->periodRange + 1));
        state->current = state->base + (state->range * randomUnitFloat());
    }
    particle->level += (s32) ((state->current - (f32) particle->level) * state->easing);
    return refreshed;
}

s32 func_150C682C(GameF3BA0Particle *particle) {
    GameF3BA0OwnerData *data;

    data = &particle->state.owner->data;
    data->particle = 0;
    particle->state.owner = 0;
    particle->flags |= 2;
    effectEmbeddedQuadSetCallbacks(particle, 0, 0);
    return 0;
}
s32 func_150C68C4(void *, void *);

void func_150C6870(void *owner) {
    s32 actor;

    actor = *(s32 *)((u8 *)owner + 0x18);
    if (*(s32 *)((u8 *)owner + 0x70) != 0) {
        GameF3BA0Ray *ray = &((GameF3BA0Spawn *)*(u8 **)((u8 *)owner + 0x70))->ray;

        ray->refreshed = 1;
    } else {
        *(s32 *)((u8 *)owner + 0x70) = func_150C68C4((void *)actor, owner);
    }
}
extern f32 D_800A0450;
extern f32 D_800A0454;
extern f32 D_800A0458;
s32 func_15045800(f32 *, u16, f32, void *);
void *func_10022EC0(void *, const void *, u32);

typedef struct GameF3BA0SpawnPacket {
    s32 field_0;
    s32 field_4;
    u8 field_8;
    u8 pad_9[3];
    void *owner;
    u8 field_10;
    u8 pad_11[3];
    f32 field_14;
    f32 field_18;
    f32 field_1C;
    f32 field_20;
    f32 field_24;
    s16 field_28;
    u8 field_2A;
    u8 field_2B;
    u8 field_2C;
    u8 field_2D;
} GameF3BA0SpawnPacket;

s32 func_150C68C4(void *actor, void *owner) {
    GameF3BA0SpawnPacket packet;
    GameF3BA0Ray ray;
    GameF3BA0Spawn *spawned;

    {
        f32 coordinates[3];

        ray.source = owner;
        ray.refreshed = 1;
        coordinates[0] = *(f32 *)((u8 *)actor + 0x14);
        coordinates[1] = *(f32 *)((u8 *)actor + 0x18) + D_800A0450;
        coordinates[2] = *(f32 *)((u8 *)actor + 0x1C);
        if (func_15045800(coordinates, 0, *(f32 *)((u8 *)actor + 0x18) - 100.0f,
                          (u8 *)owner + 0x34) != 0) {
            ray.groundY = *(f32 *)((u8 *)owner + 0x34);
        } else {
            ray.groundY = *(f32 *)((u8 *)actor + 0x18) + D_800A0454;
        }
    }
    packet.field_0 = 0;
    packet.field_4 = 0;
    packet.field_8 = *(u8 *)((u8 *)actor + 0x3B);
    packet.owner = actor;
    packet.field_10 = 0;
    packet.field_14 = 0.0f;
    packet.field_18 = 0.0f;
    packet.field_1C = 0.0f;
    packet.field_20 = 80.0f;
    packet.field_24 = D_800A0458;
    packet.field_28 = 0x12C;
    packet.field_2A = 0xA;
    packet.field_2B = 5;
    packet.field_2C = 2;
    packet.field_2D = 3;
    spawned = bloodDripCreate(&packet, 0xC, 0xFF, 0);
    if (spawned != 0) {
        func_10022EC0(&spawned->ray, &ray, sizeof(GameF3BA0Ray));
    }
    return (s32)spawned;
}
typedef struct GameF3BA0Burst {
    s32 flags, zero4;
    s16 texture, lifetime;
    s32 zeroC, zero10;
    u8 zero14, zero15, zero16, zero17, zero18, zero19, zero1A;
    u8 alpha, maximum, kind;
    s16 duration, period, zero22;
    f32 zero24, width, height;
    f32 x, y, z;
    f32 zero3C, zero40, zero44;
    f32 vx, vy, vz, rotation;
    s32 mode, unused5C;
    s8 field60, field61, field62, field63;
    u8 pad64[0xC];
} GameF3BA0Burst;

typedef struct GameF3BA0BurstMotion {
    f32 size;
    u8 mode0, mode1, count0, count1;
    f32 amount0, amount1, speed, damping;
    u8 mode2, mode3, count2, count3;
    f32 amount2, amount3, sourceScale;
} GameF3BA0BurstMotion;

void *func_151303BC(s32, u8, s32);
extern f32 D_800A045C, D_800A0460, D_800A0464, D_800A0468;
extern f32 D_800A046C, D_800A0470, D_800A0474, D_800A0478;

void func_150C6A08(f32 x, f32 y, f32 z, f32 directionX,
                  f32 arg4, f32 directionZ, void *source) {
    GameF3BA0Burst burst;
    void *spawned;
    GameF3BA0BurstMotion motion;
    burst.kind = 0x2F;
    burst.texture = 0xC01;
    burst.flags = 0x200005;
    burst.zero4 = 0;
    burst.zero1A = 0;
    burst.zero19 = 0;
    burst.zero18 = 0;
    burst.zero17 = 0;
    burst.zero16 = 0;
    burst.zero15 = 0;
    burst.zero14 = 0;
    burst.zero10 = 0;
    burst.zeroC = 0;
    burst.maximum = 0xFF;
    burst.zero22 = 0;
    burst.zero24 = 0.0f;
    burst.mode = 0x3207;
    burst.field60 = 5;
    burst.field61 = 5;
    burst.field62 = 4;
    burst.field63 = -1;
    burst.x = x;
    burst.y = y;
    burst.zero3C = 0.0f;
    burst.zero40 = 0.0f;
    burst.zero44 = 0.0f;
    burst.duration = 30;
    burst.period = 8;
    burst.z = z;
    motion.sourceScale = *(f32 *)((u8 *)source + 0x60);
    motion.speed = 4.0f;
    motion.damping = 0.25f;
    motion.mode0 = 0;
    motion.mode1 = 0;
    motion.mode2 = 0;
    motion.mode3 = 0;
    burst.vx = -directionX * 0.2f;
    burst.vy = 0.0f;
    burst.vz = -directionZ * 0.2f;
    if (randomU32() & 1) burst.mode |= 0x40;
    if (randomU32() & 1) burst.mode |= 0x80;
    burst.lifetime = randomU32() % 51U + 106;
    burst.alpha = randomU32() % 101U + 100;
    motion.size = burst.width = burst.height = randomUnitFloat() * 62.0f + 41.0f;
    motion.count0 = randomU32() % 5U + 4;
    motion.count1 = randomU32() % 5U + 4;
    motion.amount0 = (randomUnitFloat() * 0.25f + D_800A0460) * motion.size;
    motion.amount1 = (randomUnitFloat() * 0.25f + D_800A0464) * motion.size;
    motion.count2 = randomU32() % 5U + 4;
    motion.count3 = randomU32() % 5U + 4;
    motion.amount2 = (randomUnitFloat() * D_800A0468 + D_800A046C) * motion.size;
    motion.amount3 = (randomUnitFloat() * D_800A0470 + D_800A0474) * motion.size;
    burst.rotation = (randomUnitFloat() * 60.0f + 21.0f) * D_800A0478;
    spawned = func_151303BC((s32)&burst, 2, 0x28);
    if (spawned != NULL) func_10022EC0((u8 *)spawned + 0xA8, &motion, 0x28);
}
s32 func_150C6D1C(GameF3BA0Spawn *spawn) {
    s32 refreshed;

    refreshed = 1;
    if (spawn->ray.refreshed == 0) {
        refreshed = 0;
    }
    spawn->ray.refreshed = 0U;
    return refreshed;
}

void func_150C6D40(GameF3BA0Spawn *spawn) {
    GameF3BA0OwnerData *data;

    data = &spawn->ray.source->data;
    data->spawn = 0;
    func_151346EC(spawn);
}

void func_150C6D68(GameF3BA0Spawn *spawn) {
    GameF3BA0OwnerData *data;

    data = &spawn->ray.source->data;
    data->spawn = 0;
    func_1513470C(spawn);
}
typedef struct GameF3BA0Vector {
    f32 coordinates[3];
} GameF3BA0Vector;

typedef struct GameF3BA0ParticleDescriptor {
    s32 field0;
    s16 field4;
    u8 field6;
    u8 field7;
    s32 field8;
    s32 fieldC;
    u8 field10;
    u8 field11;
    u8 field12;
    u8 field13;
    u8 field14;
    u8 field15;
    u8 field16;
    u8 field17;
    s32 field18;
    u8 pad1C[6];
    s16 field22;
    s16 field24;
} GameF3BA0ParticleDescriptor;

void matrixTransformOffset(f32 *, f32 *, s32);
u8 func_151D8E20(void);
extern GameF3BA0Vector D_800887E0;
extern u8 D_800AB414[][3];

s32 func_150C6D90(GameF3BA0Owner *owner) {
    GameF3BA0Particle *result;
    GameF3BA0Vector position;
    struct127 *actor;

    result = 0;
    actor = owner->actor;
    if (actor->matrices) {
        GameF3BA0Vector anchor = D_800887E0;

        matrixTransformOffset(anchor.coordinates, position.coordinates,
                      (s32)actor->matrices);
    } else {
        position.coordinates[0] = actor->x_position;
        position.coordinates[1] = actor->y_position;
        position.coordinates[2] = actor->z_position;
    }
    {
    GameF3BA0Vector query;
    GameF3BA0ParticleDescriptor descriptor;
    GameF3BA0State state;
    f32 scale;
    u8 color;
    GameF3BA0Particle *particle;
    u32 secondRandom;
    u32 firstRandom;

    query.coordinates[0] = position.coordinates[0];
    query.coordinates[1] = position.coordinates[1] + 200.0f;
    query.coordinates[2] = position.coordinates[2];
    if (func_15045800(query.coordinates, 0, position.coordinates[1] - 200.0f,
                      &owner->groundY) != 0) {
        color = func_151D8E20();
        query.coordinates[1] = owner->groundY;
        scale = randomUnitFloat() * 100.0f + 200.0f;
        state.owner = owner;
        state.refreshed = 1;
        state.base = 26214.4f;
        state.range = 32768.0f;
        state.current = 0.0f;
        state.timer = 0;
        state.basePeriod = 10;
        state.periodRange = 10;
        state.easing = 0.231f;
        descriptor.fieldC = (s32)(state.base + state.range * 0.5f);
        descriptor.field6 = 0x38;
        descriptor.field0 = 0x20300;
        descriptor.field4 = 0x12C;
        descriptor.field10 = 0x96;
        descriptor.field8 = 0;
        descriptor.field11 = 0xFF;
        descriptor.field12 = D_800AB414[color][0];
        descriptor.field13 = D_800AB414[color][1];
        descriptor.field14 = D_800AB414[color][2];
        descriptor.field15 = 0xFF;
        descriptor.field18 = 0x440001;
        descriptor.field16 = 0;
        descriptor.field17 = 6;
        firstRandom = randomU32();
        secondRandom = randomU32();
        particle = func_1513C73C((s32)&descriptor, 9, 3, (s32)((u8 *)owner + 0x38),
                                 query.coordinates[0], query.coordinates[1], query.coordinates[2],
                                 scale, scale, (u8)(firstRandom & 0xFF),
                                 (u8)(((randomU32() & 1) * 2) + (secondRandom & 1)),
                                 0x20, *(u8 *)((u8 *)owner + 0xC), *(u8 *)((u8 *)owner + 1));
        result = particle;
        if (particle != 0) {
            func_10022EC0(&particle->state, &state, sizeof(GameF3BA0State));
        }
    }
    }
    return (s32)result;
}
