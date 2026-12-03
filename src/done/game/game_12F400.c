#include "types.h"
#include "game_functions.h"
#include <PR/mbi.h>

/*
 * Reviewed source unit: src/game/game_12F400.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dense_pointer_families.md
 */

void *func_10022EC0(void *, const void *, u32);
s32 triangleGetBasis(void *, void *, void *, void *);
void doubleBufferAcquire(void **, s16, s32, void **, u8 *);
s32 vec3Normalize(f32 *, f32 *, f32 *, f32 *);

/* A ground quad rebuilt into its double-buffered vertices from a source triangle. */
typedef struct Game12F400Quad {
    u8 pad0[0x2C];
    f32 halfWidth;
    f32 halfLength;
    f32 position[3];
    u8 pad40[0x80];
    Vtx_t vertexTemplate[4];
    void *buffers[4];
    u8 flags;
    u8 pad111;
    s16 triangle[3][3];
} Game12F400Quad;

void *func_15101F50(Game12F400Quad *arg0, s16 arg1) {
    s32 pad;
    Vtx_t *vertices;
    Vtx_t *result;
    f32 first[3];
    f32 second[3];
    u8 fresh;

    doubleBufferAcquire(arg0->buffers, arg1, 0x40, (void **)&vertices, &fresh);
    result = vertices;
    if (vertices != NULL) {
        if (fresh != 0) {
            func_10022EC0(arg0->buffers[arg1], arg0->vertexTemplate, 0x40U);
            func_10022EC0((u8 *)arg0->buffers[arg1] + 0x40, arg0->vertexTemplate, 0x40U);
        }
    } else {
        return NULL;
    }
    if (!(arg0->flags & 1)) {
        return NULL;
    }
    if (triangleGetBasis(arg0->triangle, first, second, NULL) == 0) {
        return NULL;
    }
    vec3Normalize(first, first, NULL, NULL);
    vec3Normalize(second, second, NULL, NULL);
    first[0] *= arg0->halfWidth;
    first[1] *= arg0->halfWidth;
    first[2] *= arg0->halfWidth;
    second[0] *= arg0->halfLength;
    second[1] *= arg0->halfLength;
    second[2] *= arg0->halfLength;
    vertices[0].ob[0] = (s32)(second[0] + (arg0->position[0] - first[0]));
    vertices[0].ob[1] = (s32)(second[1] + (arg0->position[1] - first[1]));
    vertices[0].ob[2] = (s32)(second[2] + (arg0->position[2] - first[2]));
    vertices[0].flag = 0;
    vertices[1].ob[0] = (s32)(second[0] + (first[0] + arg0->position[0]));
    vertices[1].ob[1] = (s32)(second[1] + (first[1] + arg0->position[1]));
    vertices[1].ob[2] = (s32)(second[2] + (first[2] + arg0->position[2]));
    vertices[1].flag = 0;
    vertices[2].ob[0] = (s32)((arg0->position[0] + first[0]) - second[0]);
    vertices[2].ob[1] = (s32)((arg0->position[1] + first[1]) - second[1]);
    vertices[2].ob[2] = (s32)((arg0->position[2] + first[2]) - second[2]);
    vertices[2].flag = 0;
    vertices[3].ob[0] = (s32)((arg0->position[0] - first[0]) - second[0]);
    vertices[3].ob[1] = (s32)((arg0->position[1] - first[1]) - second[1]);
    vertices[3].ob[2] = (s32)((arg0->position[2] - first[2]) - second[2]);
    vertices[3].flag = 0;
    return result;
}
typedef struct Game12F400Animation {
    u8 pad0[0x24];
    u8 *linked24, *linked28, *linked2C;
    u8 pad30[4];
    u8 *linked34;
    f32 field38, field3C, field40;
    u8 pad44[0xC];
    f32 angle, rate, rotation, velocity, targetVelocity, velocityRange;
    f32 timer, timerRange, velocityBlend;
    f32 alpha, targetAlpha, alphaBase, alphaRange, alphaTimer, alphaTimerRange, alphaBlend;
} Game12F400Animation;

f32 wrapAngle(f32);
f32 randomUnitFloat(void);
extern f32 frameDelta;

s32 func_151022AC(u8 *arg0) {
    Game12F400Animation *state;
    u8 *scaleLink;
    u8 *particleLink;
    Game12F400Animation *child;

    state = (Game12F400Animation *)(arg0 + 0x110);
    state->angle += state->rate * frameDelta;
    state->angle = wrapAngle(state->angle);
    state->rotation += state->velocity * frameDelta;
    while (state->rotation > 32767.0f) {
        state->rotation -= 65536.0f;
    }
    while (state->rotation < -32768.0f) {
        state->rotation += 65536.0f;
    }
    state->timer -= frameDelta;
    if (state->timer < 0.0f) {
        state->timer = randomUnitFloat() * state->timerRange;
        state->targetVelocity = randomUnitFloat() * (2.0f * state->velocityRange) - state->velocityRange;
    }
    state->velocity += (state->targetVelocity - state->velocity) * state->velocityBlend;
    state->field38 += (state->field3C - state->field38) * state->field40;
    if (state->linked28 != NULL) {
        scaleLink = state->linked28;
        *(f32 *)(scaleLink + 0x2C) = *(f32 *)(scaleLink + 0x30) =
            (randomUnitFloat() * 0.2f + 0.4f) * state->field38;
    }
    state->alphaTimer -= frameDelta;
    if (state->alphaTimer < 0.0f) {
        state->alphaTimer = randomUnitFloat() * state->alphaTimerRange;
        state->targetAlpha = randomUnitFloat() * state->alphaRange + state->alphaBase;
    }
    state->alpha += (state->targetAlpha - state->alpha) * state->alphaBlend;
    arg0[0x5C] = state->alpha;
    if (state->linked28 != NULL) {
        state->linked28[0x5C] = arg0[0x5C];
    }
    if (state->linked24 != NULL) {
        state->linked24[0x2B] = arg0[0x5C];
    }
    if (state->linked2C != NULL) {
        particleLink = state->linked2C;
        (*(u8 **)(particleLink + 0x14))[0x2F] = (randomU32() & 3) + 2;
    }
    if (state->linked34 != NULL) {
        child = (Game12F400Animation *)state->linked34;
        child->field38 = child->field3C = randomUnitFloat() * 10.0f + 120.0f;
    }
    return 1;
}

/* Call context: func_15047D60: unique active project prototype */
f32 func_15047D60(f32);
f32 wrapAngle(f32);                             /* extern */

s32 func_151025F4(u8 *arg0, s32 arg1) {
    f32 second;
    f32 *state;
    f32 first;

    state = (f32 *)(arg0 + 0xA8);
    first = func_15047D60(state[6]);
    second = func_15047D60(state[7]);
    state[0] = state[4] * first + state[2];
    state[1] = state[5] * second + state[3];
    state[6] += state[8] * frameDelta;
    state[7] += state[9] * frameDelta;
    state[6] = wrapAngle(state[6]);
    state[7] = wrapAngle(state[7]);
    return 1;
}
typedef struct {
    u8 pad0[0x78];
    u8 field78;
} Game12F400Inner;

typedef struct {
    u8 pad0[4];
    u8 type;
    u8 pad5[0x317];
    Game12F400Inner *inner;
} Game12F400Object;

s32 func_15100600(void *, void *, void *, u8, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
extern u8 D_800A21A0[];
extern u8 D_800A21F4[];
extern u8 D_800A2248[];
extern f32 D_800A233C;

s32 func_151026BC(Game12F400Object *arg0, s16 arg1, u8 arg2, u8 arg3, u8 arg4, s32 arg5) {
    s32 offset;
    s32 var_t0;
    s32 var_v1;

    if (arg0 == 0) {
        return 0;
    }
    switch (arg0->type) {
    case MODEL_SHC_SOLDIER:
    case MODEL_RODENT:
    case MODEL_SHC_SOLDIER_VARIANT:
        var_v1 = 0x32;
        var_t0 = 0xFF;
        break;
    case MODEL_TEDIZ:
    case MODEL_TEDIZ_AMMUNITION_BELT:
    case MODEL_TEDIZ_VARIANT_1:
    case MODEL_TEDIZ_VARIANT_2:
    case MODEL_TEDIZ_VARIANT_3:
        var_v1 = 0xFF;
        var_t0 = 0;
        break;
    default:
        if (arg0->inner->field78 == 0x3B) {
            var_v1 = 0xFF;
            var_t0 = 0;
        } else {
            var_v1 = 0x32;
            var_t0 = 0xFF;
        }
        break;
    }
    offset = arg2 * 0xC;
    return func_15100600(arg0, D_800A21A0 + offset, D_800A21F4 + offset, D_800A2248[arg2],
                         arg1, var_v1, var_t0, 0, 20.0f, 20, 4.0f, D_800A233C,
                         arg3, arg4, arg5);
}
void effectBroadcastGeneratedQuadMessage();

void func_151027E8(void *arg0) {
    struct {
        void *sp18;
        u8 sp1C;
    } sp;

    sp.sp18 = arg0;
    sp.sp1C = *(u8 *)((u8 *)arg0 + 0x3B);
    effectBroadcastGeneratedQuadMessage(&sp.sp18, 0x1A, arg0);
}
typedef struct Game12F400DeepState {
    u8 pad0[0x197];
    u8 active;
} Game12F400DeepState;

typedef struct Game12F400LinkedState {
    u8 pad0[0x31C];
    Game12F400DeepState *deep;
} Game12F400LinkedState;

typedef struct Game12F400Link {
    Game12F400LinkedState *linked;
    u8 pad4[0x1E];
    u8 selector;
} Game12F400Link;

typedef struct Game12F400ControlState {
    u8 pad0[0x110];
    Game12F400Link link;
} Game12F400ControlState;

typedef struct Game12F400State {
    u8 pad0[0xD0];
    Game12F400ControlState *control;
    u8 flags;
} Game12F400State;

s32 func_1510281C(Game12F400State *arg0, s16 arg1) {
    Game12F400Link *link;
    Game12F400LinkedState *linked;

    link = &arg0->control->link;
    if (arg1 == link->selector) {
        linked = link->linked;
        if ((linked == 0) || (linked->deep->active != 0)) {
            return 0;
        }
    }
    if (!(arg0->flags & 1)) {
        return 0;
    }
    return 1;
}
s32 func_15102884(void *arg0, s32 arg1) {
    if (!(*(u8 *)((u8 *)arg0 + 0xAC) & 1)) {
        return 0;
    }
    return 1;
}

typedef struct Game12F400WideState {
    u8 pad0[0x170];
    Game12F400ControlState *control;
    u8 flags;
} Game12F400WideState;

s32 func_151028AC(Game12F400WideState *arg0, s16 arg1) {
    Game12F400Link *link;
    Game12F400LinkedState *linked;

    link = &arg0->control->link;
    if (arg1 == link->selector) {
        linked = link->linked;
        if ((linked == 0) || (linked->deep->active != 0)) {
            return 0;
        }
    }
    if (!(arg0->flags & 1)) {
        return 0;
    }
    return 1;
}
