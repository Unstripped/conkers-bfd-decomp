#include "types.h"

/*
 * Reviewed source unit: src/game/game_1E6260.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_isolated_selectors_and_calls.md
 *
 * TODO: Implement these source-unit functions:
 * - func_151B8DB0
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct T1DVec3 {
    f32 x, y, z;
} T1DVec3;

typedef struct T1DOsc {
    f32 out, amp, phase, speed, targetAmp, targetSpeed, timer, ampRate, speedRate;
} T1DOsc;

typedef struct T1DBurst {
    f32 first, second, width, height;
    T1DVec3 angles, scale, position, velocity, acceleration;
    f32 scalar4C;
    s32 flags;
    s16 life, kind;
    u8 byte58, pad59[3];
    s32 word5C;
    u8 colors[9], pad69, variant, pad6B;
    void *parent;
    u8 parentKind, pad71;
    s16 value72, value74;
} T1DBurst;

typedef struct T1DPayload {
    void *owner;
    s32 zero;
    f32 value;
} T1DPayload;

typedef struct T1DLamp {
    u8 pad0[0x18];
    T1DPayload data;
} T1DLamp;

typedef struct T1DLight {
    u8 mode, intensity;
    s16 lifetime;
    u8 kind, pad5[3];
} T1DLight;

typedef struct T1DDesc {
    u8 kind, mode;
    u16 flags;
    s16 lifetime;
    u8 pad6[2];
    s32 callback0, callback1;
    u8 colors[4];
    f32 field14, field18;
    T1DVec3 position, direction, scales;
    u32 options;
    u8 channels[4];
    s32 parameter;
    u8 field98, pad99[0xB];
} T1DDesc;

typedef struct T1DParams {
    f32 values[9];
    s32 handles[4];
    s32 links[4];
    s32 count;
    f32 multiplier;
    s16 angles[4];
    u8 colors[4];
    u8 state;
    s8 mode;
} T1DParams;

void *func_10022EC0(void *, const void *, u32);
f32 randomUnitFloat(void);
void collisionSelectSet(s32);
s32 collisionLeafAt(s32, s32);
void *effectSpawn(void *, s32, s32, s32, u8, s32);
s32 func_151407D0();
void *lightNodeCreate(void *, s32, s32, u8, s32);
extern T1DVec3 D_800AA4E0[];
extern f32 D_800AA528[];

/* Own .rodata: D_800AA540..D_800AA560 = 17.316f 0.088f 6.2831855f 43.3f 30.2f 0.2f 0.8f 0.6f 1e-06f (the pool starts here, ahead of the
 * 0.0234f of func_151B9214 at 0x800AA564); D_800AA4E0/D_800AA528 are the const tables before them. */
void func_151B8DB0(void *arg0, u8 arg1, u8 arg2, s32 arg3) {
    u8 *spawned;
    u8 *lamp;
    T1DBurst burst;
    T1DOsc osc;
    T1DLight light;
    T1DPayload payload;
    u8 *dst;

    osc.out = 0.0f;
    osc.amp = 17.316f;
    osc.targetAmp = 17.316f;
    osc.phase = randomUnitFloat() * 6.2831855f;
    osc.speed = 0.088f;
    osc.targetSpeed = 0.088f;
    burst.first = 1.0f;
    burst.second = 1.0f;
    burst.scale.x = 1.0f;
    burst.scale.y = 1.0f;
    burst.scale.z = 1.0f;
    osc.timer = 0.0f;
    osc.ampRate = 0.0f;
    osc.speedRate = 0.0f;
    burst.angles.x = 0.0f;
    burst.angles.y = 0.0f;
    burst.angles.z = 0.0f;
    burst.width = burst.height = D_800AA528[arg1];
    burst.position = D_800AA4E0[arg1];
    burst.life = 0x12C;
    burst.kind = 0x22;
    burst.velocity.x = 0.0f;
    burst.velocity.y = 0.0f;
    burst.velocity.z = 0.0f;
    burst.acceleration.x = 0.0f;
    burst.acceleration.y = 0.0f;
    burst.acceleration.z = 0.0f;
    burst.scalar4C = 0.0f;
    collisionSelectSet(0);
    burst.word5C = collisionLeafAt((s32)burst.position.x, (s32)burst.position.z);
    burst.flags = (burst.word5C ? 0x400 : 0) | 0x800 | 0x100;
    burst.byte58 = 0;
    burst.colors[0] = 0xFF;
    burst.colors[1] = 9;
    burst.colors[2] = 0;
    burst.colors[3] = 0;
    burst.colors[4] = 0;
    burst.colors[5] = 0;
    burst.colors[6] = 0;
    burst.colors[7] = 0;
    burst.colors[8] = 4;
    burst.variant = 2;
    burst.parent = 0;
    burst.parentKind = 0;
    burst.value72 = 1;
    burst.value74 = 0xFF;
    spawned = effectSpawn(&burst, 3, 0xFF, 0x24, arg2, arg3);
    if (spawned != 0) {
        {
            T1DOsc *state = (T1DOsc *)(spawned + 0x170);

            func_10022EC0(state, &osc, sizeof(T1DOsc));
        }
        payload.owner = spawned;
        payload.zero = 0;
        payload.value = 1.0f / D_800AA528[arg1];
        light.mode = 0;
        light.intensity = 7;
        light.lifetime = 0x12C;
        light.kind = 0x12;
        lamp = lightNodeCreate(&light, (s32)arg0, 0xC, arg2, arg3);
        if (lamp != 0) {
            dst = lamp + 0x18;
            func_10022EC0(dst, &payload, 0xC);
            {
                T1DParams params;
                T1DDesc desc;

                params.values[1] = D_800AA528[arg1] * 43.3f;
                params.values[0] = params.values[1];
                params.values[3] = D_800AA528[arg1] * 30.2f;
                params.values[2] = params.values[3];
                params.values[4] = 0.2f;
                params.values[5] = 0.25f;
                params.values[6] = 0.8f;
                params.values[7] = 0.6f;
                params.values[8] = 0.000001f;
                params.handles[0] = -1;
                params.links[0] = -1;
                params.handles[1] = -1;
                params.links[1] = -1;
                params.handles[2] = -1;
                params.links[2] = -1;
                params.handles[3] = -1;
                params.links[3] = -1;
                params.count = 0;
                params.multiplier = 1.0f;
                params.angles[0] = 0;
                params.angles[1] = 0;
                params.angles[2] = 0;
                params.angles[3] = 0;
                params.colors[0] = 0;
                params.colors[1] = 0;
                params.colors[2] = 0;
                params.colors[3] = 0;
                params.state = 0;
                params.mode = -1;
                desc.kind = 0x69;
                desc.mode = 3;
                desc.flags = 0x3403;
                desc.lifetime = 0x12C;
                desc.callback0 = 0;
                desc.callback1 = 0;
                desc.colors[0] = 0xFF;
                desc.colors[1] = 0xFF;
                desc.colors[2] = 0xFF;
                desc.colors[3] = 0xFF;
                desc.field14 = 100.0f;
                desc.field18 = 100.0f;
                desc.position = burst.position;
                desc.direction.x = burst.position.x;
                desc.direction.y = burst.position.y - 500.0f;
                desc.direction.z = burst.position.z;
                desc.scales.x = 1.0f;
                desc.scales.y = 1.0f;
                desc.scales.z = 1.0f;
                desc.options = 0x1CD2006;
                desc.channels[0] = 0xFF;
                desc.channels[1] = 0xFF;
                desc.channels[2] = 0;
                desc.channels[3] = 6;
                desc.parameter = burst.word5C;
                desc.field98 = 0xFF;
                *(s32 *)(dst + 4) = func_151407D0(&params, 0x60, &desc, 0, 0, 0, 0, -1, arg2, arg3);
            }
        }
    }
}

/* Call context: func_15047D60: unique active project prototype */
f32 func_15047D60(f32);
f32 wrapAngle(f32);                             /* extern */
extern f32 frameDelta;

typedef struct {
    f32 out;
    f32 amp;
    f32 phase;
    f32 speed;
    f32 targetAmp;
    f32 targetSpeed;
    f32 timer;
    f32 ampRate;
    f32 speedRate;
} Osc151B9214;

s32 func_151B9214(u8 *arg0) {
    Osc151B9214 *s;

    s = (Osc151B9214 *)(arg0 + 0x170);
    s->phase += s->speed * frameDelta;
    s->phase = wrapAngle(s->phase);
    s->out = func_15047D60(s->phase) * s->amp;
    if (s->timer > 0.0f) {
        s->timer -= frameDelta;
        s->speed += s->speedRate * frameDelta;
        s->amp = s->amp + s->ampRate * frameDelta;
    } else {
        s->speed += (s->targetSpeed - s->speed) * 0.0234f;
        s->amp += (s->targetAmp - s->amp) * 0.0234f;
    }
    return 1;
}
