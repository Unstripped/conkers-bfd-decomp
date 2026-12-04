#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_121A20.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_secondary_stream_families.md
 *
 * TODO: Implement these source-unit functions:
 * - func_150F48D0
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct Game121A20NestedState {
    u8 pad0[0x24];
    u8 flags;
} Game121A20NestedState;

typedef struct Game121A20State {
    u8 pad0[0x71];
    u8 field71;
    u8 pad72[0xFE];
    Game121A20NestedState nested170;
} Game121A20State;

void *func_10022EC0(void *, const void *, u32);

typedef struct {
    f32 field00, field04, field08, field0C;
    Vec3f angles, scale, position, velocity;
    f32 field40, field44, field48, field4C;
    s32 flags;
    s16 lifetime, kind;
    u8 field58;
    u8 unknown59[3];
    s32 field5C;
    u8 field60, field61, field62, field63, field64, field65;
    u8 field66, field67, field68;
    s8 field69;
    u8 field6A, unknown6B;
    s32 field6C;
    u8 field70, unknown71;
    s16 field72, field74;
    u8 unknown76[2];
    s32 field78;
} Game121A20Descriptor;

typedef struct {
    f32 duration;
    Vec3f position;
    f32 angle, rate, cosine, sine, radius;
    u8 flags;
} Game121A20Motion;

f32 randomUnitFloat(void);
f32 func_15047C00(f32);
f32 func_15047D60(f32);
s32 vec3Normalize(f32 *, f32 *, f32 *, f32 *);
void *effectSpawnWithParams(void *, s32, s32, s32, s32, u8, s32);

void func_150F4570(Vec3f *start, Vec3f *end, u8 kind,
                   f32 speed, f32 inverseSpeed, f32 size, u8 arg6, s32 arg7, u8 arg8, s32 arg9) {
    Game121A20Descriptor descriptor;
    Vec3f direction;
    Vec3f delta;
    f32 length;
    f32 inverse;
    Game121A20Motion motion;
    u8 *result;

    delta.x = end->x - start->x;
    delta.y = end->y - start->y;
    delta.z = end->z - start->z;
    if (vec3Normalize(&delta.x, &direction.x, &length, &inverse) != 0) {
        motion.flags = (arg6 != 0 ? 1 : 0) | (arg7 != 0 ? 2 : 0);
        motion.duration = length * inverseSpeed;
        motion.position = *start;
        motion.angle = randomUnitFloat() * 6.2831855f;
        motion.rate = randomUnitFloat() * 0.2f + 0.080000006f;
        if (randomU32() & 1) {
            motion.rate = -motion.rate;
        }
        motion.radius = randomUnitFloat() * 21.0f + 13.0f;
        {
            f32 angle = randomUnitFloat() * 6.2831855f;
            motion.cosine = func_15047C00(angle);
            motion.sine = func_15047D60(angle);
        }
        descriptor.field00 = 1.0f;
        descriptor.field04 = 1.0f;
        descriptor.field0C = size;
        descriptor.field08 = size;
        descriptor.angles.x = randomUnitFloat() * 360.0f;
        descriptor.angles.y = randomUnitFloat() * 360.0f;
        descriptor.angles.z = randomUnitFloat() * 360.0f;
        descriptor.scale.x = 1.0f;
        descriptor.scale.y = 1.0f;
        descriptor.scale.z = 1.0f;
        descriptor.position = *start;
        descriptor.velocity.x = direction.x * speed;
        descriptor.velocity.y = direction.y * speed;
        descriptor.velocity.z = direction.z * speed;
        descriptor.field40 = randomUnitFloat() * 21.903002f + -10.951501f;
        descriptor.field44 = 0.0f;
        descriptor.field48 = randomUnitFloat() * 21.903002f + -10.951501f;
        descriptor.flags = 0x14900;
        descriptor.lifetime = 0x12C;
        descriptor.kind = kind;
        descriptor.field58 = 8;
        descriptor.field60 = 0xFF;
        descriptor.field61 = 0x16;
        descriptor.field5C = 0;
        descriptor.field62 = 7;
        descriptor.field63 = 0;
        descriptor.field64 = 0;
        descriptor.field65 = 0;
        descriptor.field66 = 0;
        descriptor.field67 = 0;
        descriptor.field68 = 2;
        descriptor.field69 = -1;
        descriptor.field6A = 2;
        descriptor.field6C = 0;
        descriptor.field70 = 0;
        descriptor.field72 = 1;
        descriptor.field74 = 0xFF;
        descriptor.field4C = 0.0f;
        descriptor.field78 = arg7;
        result = effectSpawnWithParams(&descriptor, 3, 0xFF, 0, 0x28, arg8, arg9);
        if (result != NULL) {
            func_10022EC0(result + 0x170, &motion, 0x28U);
        }
    }
}
/* Call context: sinCosScaled: unique active project prototype */
void sinCosScaled(f32, f32, f32 *, f32 *);
extern f32 frameDelta;

typedef struct D6JGame121A20Particle {
    u8 pad0[0x20];
    Vec3f rotation;
    u8 pad2C[0xC];
    Vec3f position;
    Vec3f velocity;
    Vec3f spin;
    u8 pad5C[0x114];
    Game121A20Motion motion;
} D6JGame121A20Particle;

s32 func_150F48D0(D6JGame121A20Particle *particle) {
    Game121A20Motion *motion;

    motion = &particle->motion;
    motion->duration -= frameDelta;
    if (motion->duration <= 0.0f) {
        return 0;
    }
    {
        f32 offsetY;
        f32 offsetX;

        sinCosScaled(motion->angle, motion->radius, &offsetX, &offsetY);
        motion->angle += motion->rate * frameDelta;
        motion->position.x += particle->velocity.x * frameDelta;
        motion->position.y += particle->velocity.y * frameDelta;
        motion->position.z += particle->velocity.z * frameDelta;
        particle->position.x = motion->position.x + offsetX * motion->cosine;
        particle->position.y = motion->position.y + offsetY;
        particle->position.z = motion->position.z - offsetX * motion->sine;
    }
    particle->rotation.x += particle->spin.x * frameDelta;
    particle->rotation.y += particle->spin.y * frameDelta;
    particle->rotation.z += particle->spin.z * frameDelta;
    // ORIG: no return on this path; v0 still holds motion (non-zero) at 0x150F4A28
}

typedef struct GameF4A38Actor {
    u8 pad0[0x38];
    Vec3f position;
    u8 pad44[0x2C];
    u8 opacity;
    u8 pad71[0x17];
    u32 sound;
    u8 pad8C[0xE4];
    Game121A20NestedState nested;
} GameF4A38Actor;

s32 cameraGetPosition(s32);
void func_1000F9D4(s32, s32, s32, s32);
s32 func_10010F88(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
extern f64 D_800A1A88, D_800A1A90;

s32 func_150F4A38(GameF4A38Actor *actor) {
    Game121A20NestedState *nested = &actor->nested;
    f32 distance;
    u32 handle;

    if ((nested->flags & 1) || (nested->flags & 2)) {
        Vec3f delta;
        Vec3f *camera;

        camera = (Vec3f *) cameraGetPosition(0);
        delta.x = actor->position.x - camera->x;
        delta.y = actor->position.y - camera->y;
        delta.z = actor->position.z - camera->z;
        distance = vec3Length(&delta);
    }
    if (nested->flags & 1) {
        if (distance < 500.0f) {
            actor->opacity = 0;
        } else if (distance < 1200.0f) {
            actor->opacity = (u32) ((f64) (distance - 500.0f) * D_800A1A88 * D_800A1A90);
        } else {
            actor->opacity = 255;
        }
    }
    if ((nested->flags & 2) && !(nested->flags & 4)) {
        handle = actor->sound >> 16;
        if (handle != 0) {
            func_1000F9D4(handle & 0xFFFF, (s16) (s32) actor->position.x,
                         (s16) (s32) actor->position.y, (s16) (s32) actor->position.z);
        } else if (distance < 200.0f) {
            handle = func_10010F88(actor->sound & 0xFFFF,
                (u16) ((randomU32() & 0x3FFF) + 0x4000), 0, 0, -1,
                (s32) actor->position.x, (s32) actor->position.y, (s32) actor->position.z,
                10000, 20000);
            actor->sound |= handle << 16;
        }
    }
    return 1;
}


void func_150F4CFC(Game121A20State *effect, u8 message, u8 messageType) {
    Game121A20NestedState *nested = &effect->nested170;

    if (messageType == 0x4E) {
        effect->field71 = 0;
        nested->flags |= 5;
    } else if (messageType == 0x4F) {
        effectNodeDestroy((u8 *)effect);
    }
}

void func_150F4D5C(s32 owner, s8 callback, u8 group, u8 arg3, s32 arg4) {
    struct {
        s32 field_0;
        f32 field_4;
        s8 field_8;
        u8 field_9;
        u8 padA[2];
    } packet;
    u8 *temp_v0;

    packet.field_0 = owner;
    packet.field_4 = 0.0f;
    packet.field_8 = callback;
    packet.field_9 = group;
    temp_v0 = effectTimedCreate(0x12C, -1, 0x56, -1, 0, 0, 0xC, (s32) arg3, arg4);
    if (temp_v0 != 0) {
        func_10022EC0(temp_v0 + 0x28, &packet, 0xC);
    }
}
typedef struct GameF4DECState {
    u8 *owner;
    f32 pending;
    s8 callback;
    u8 group;
    u8 padA[2];
} GameF4DECState;

typedef struct GameF4DECChoices {
    u8 count;
    u8 pad1[3];
    u8 *kinds;
    f32 *scales;
} GameF4DECChoices;

void func_150F4570(Vec3f *, Vec3f *, u8, f32, f32, f32, u8, s32, u8, s32);
extern GameF4DECChoices D_80088B20[];
extern s32 (*D_80088B38[])(void);

void func_150F4DEC(u8 *effect) {
    GameF4DECChoices *choices;
    GameF4DECState *state;
    Vec3f *camera;
    Vec3f first;
    Vec3f second;
    f32 speed;
    s32 index;
    s32 base;
    Vec3f swap;

    state = (GameF4DECState *)(effect + 0x28);
    if (state->callback != -1 && D_80088B38[state->callback]() == 0) return;
    state->pending += (0.051000003f + randomUnitFloat() * 0.15300001f) * frameDelta;
    if (state->pending > 1.0f) {
        camera = (Vec3f *)cameraGetPosition(state->owner[0x23D]);
        base = (*(f32 *)(state->owner + 0x380) + 180.0f) * 0.7111111f;
        do {
            yawRadiusToXZOffset(base + 0x15, randomUnitFloat() * 381 + 254.0f, &first.x, &first.z);
            first.y = randomUnitFloat() * 212.0f + -133.0f;
            first.x += camera->x;
            first.y += camera->y;
            first.z += camera->z;
            yawRadiusToXZOffset(base - 0x15, randomUnitFloat() * 381 + 254.0f, &second.x, &second.z);
            second.y = randomUnitFloat() * 212.0f + -133.0f;
            second.x += camera->x;
            second.y += camera->y;
            second.z += camera->z;
            if (randomU32() & 1) {
                swap = first;
                first = second;
                second = swap;
            }
            choices = &D_80088B20[state->group];
            index = ((u32)randomU32() % choices->count) & 0xFF;
            speed = randomUnitFloat() * 10.0f + 5.0f;
            func_150F4570(&first, &second, choices->kinds[index * 2 + 1], speed, 1.0f / speed,
                         choices->scales[index] * (randomUnitFloat() * 0.075f + 0.075f),
                         0, 0, effect[0xC], effect[1]);
            state->pending -= 1.0f;
        } while (state->pending > 1.0f);
    }
}
