#include "types.h"
#include "game_functions.h"
#include "game_render_view.h"

/*
 * Reviewed source unit: src/game/effects/effects_sight.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_beta_sight.md
 *
 * TODO: Implement these source-unit functions:
 * - sightBeamSpawn
 * - func_151C9198
 * - sightFrameSpawn
 * - sightRingReticleSpawn
 * - sightLensReticleSpawn
 * - func_151CB110
 * - sightCrosshairSpawn
 * - func_151CC524
 * - func_151CC840
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct Sight71Parameters {
    s16 position[3];
    u8 pad06[2];
    s16 length;
    u8 pad0A[2];
    f32 rotationX, rotationY;
    u8 disabled;
    u8 pad15[3];
    u32 flags, colors, widths;
} Sight71Parameters;

void func_150A8050(void *, f32, f32, f32);
void matrixTransformPoint(void *, f32, f32, f32, f32 *, f32 *, f32 *);
s32 func_150AC9C0(f32, f32, f32, f32, f32, f32, void *, s16 *,
                  f32 *, f32 *, f32 *, f32 *, s32 *, void *, f32);
s32 sightBeamSpawn(f32 *, s16 *, f32 *, s16 *, void *, void *,
                  u8, u8, u8, u8, s16, s16, s16, u8, u8, u8,
                  u8, u8, u8, f32, f32, u8, u8, s32);
extern f32 D_800AAC38, D_800AAC3C;

s32 sightBeamSpawnFromScenePoint(Sight71Parameters *arg0) {
    Vec3f origin;
    Vec3f end;
    Vec3f direction;
    Vec3f reverse;
    Vec3f middle;
    f32 matrix[16];
    s32 hit;
    s32 secondHit;
    s16 triangle1[9], triangle2[9];
    f32 point1[3], point2[3];
    f32 distance1, distance2;
    s32 object1, object2;

    if (arg0->disabled == 1) {
        return 1;
    }
    origin.x = arg0->position[0];
    origin.y = arg0->position[1];
    origin.z = arg0->position[2];
    func_150A8050(matrix, arg0->rotationX, arg0->rotationY, 0.0f);
    matrixTransformPoint(matrix, 0.0f, (f32)arg0->length, 0.0f,
                  &end.x, &end.y, &end.z);
    end.x += origin.x;
    end.y += origin.y;
    end.z += origin.z;
    direction.x = end.x - origin.x;
    direction.y = end.y - origin.y;
    direction.z = end.z - origin.z;
    middle.x = direction.x * 0.5f + origin.x;
    middle.y = direction.y * 0.5f + origin.y;
    middle.z = direction.z * 0.5f + origin.z;
    reverse.x = -direction.x;
    reverse.y = -direction.y;
    reverse.z = -direction.z;
    hit = func_150AC9C0(middle.x, middle.y, middle.z,
                         reverse.x, reverse.y, reverse.z, 0,
                         triangle1, &point1[0], &point1[1], &point1[2],
                         &distance1, &object1, 0, 0.0f);
    secondHit = func_150AC9C0(middle.x, middle.y, middle.z,
                       direction.x, direction.y, direction.z, 0,
                       triangle2, &point2[0], &point2[1], &point2[2],
                       &distance2, &object2, 0, 0.0f);
    if ((hit == 0) || (secondHit == 0)) {
        return 1;
    }
    sightBeamSpawn(point1, triangle1, point2, triangle2, arg0, arg0,
                  arg0->colors & 0xFF,
                  (arg0->colors & 0xFF00) >> 8,
                  (arg0->colors & 0xFF0000) >> 16,
                  (arg0->flags & 0x01000000) >> 24,
                  arg0->flags & 0xFF,
                  (arg0->flags & 0xFF00) >> 8,
                  (arg0->flags & 0xFF0000) >> 16,
                  (arg0->flags & 0x02000000) >> 25,
                  (arg0->flags & 0x04000000) >> 26,
                  !((arg0->flags & 0x08000000) >> 27),
                  !((arg0->flags & 0x20000000) >> 29),
                  ((arg0->flags & 0x40000000) >> 30) ? 1 : 0,
                  (arg0->flags & 0x10000000) >> 28,
                  (f32)(arg0->widths & 0xFF) * D_800AAC38,
                  (f32)((arg0->widths & 0xFF00) >> 8) * D_800AAC3C,
                  !((arg0->flags & 0x80000000) >> 31), 255, 1);
    return 1;
}

typedef struct ESBGlowHeader {
    s8 kind, mode;
    s16 lifetime;
    s8 flag;
} ESBGlowHeader;

typedef struct ESBTriangle {
    s16 vertex[9];
} ESBTriangle;

typedef struct ESBBeamDescriptor {
    u8 kind, mode;
    u16 flags;
    s16 lifetime;
    u8 pad6[2];
    s32 callback0, callback1;
    u8 colors[4];
    f32 field14, field18;
    Vec3f start, end, delta;
    u32 options;
    u8 channels[4];
    s32 parameter;
    u8 pad4C[0xC];
} ESBBeamDescriptor;

typedef struct ESBBeamState {
    f32 values[10];
    void *owner;
    s32 glow;
    s32 pad30;
    s32 beam0, beam1;
    void *parts[6];
    f32 field54;
    u8 field58;
    ESBTriangle triangle1, triangle2;
    s16 field7E, field80, field82, field84;
    u8 flags;
    void *emitter;
    s32 hit1, hit2;
    u8 field94;
    f32 field98, field9C;
} ESBBeamState;

extern f32 D_800AAC40, D_800AAC44, D_800AAC48, D_800AAC4C;
extern u8 defaultVertexColors;
extern s32 currentLevel;
struct Sight8FCCVector;
void *func_10022EC0(void *, const void *, u32);
void collisionSelectSet(s32);
s32 collisionLeafAt(s32, s32);
f32 randomUnitFloat(void);
s32 vec3Normalize(f32 *, f32 *, f32 *, f32 *);
void func_151C9198(void **, f32 *, s16 *, f32 *, s32, u8, u8, u8, s32);
s32 func_151C8FCC(s32, struct Sight8FCCVector *, struct Sight8FCCVector *, u8, u8, u8, s32, u8, u8, s32);
s32 func_1516284C(u8 *, s32 *, s32, s32, s32, u8, u8, s32, u8, u8, s32);
void *func_1513D4B8(s32, s32, u8, u8, u8, u8, u8, s32, u8, s32);
s32 sightBeamSoundUpdate(void *, s32, s32, s32, s32, s32, s16 *);

s32 sightBeamSpawn(f32 *startPosition, s16 *startTriangle, f32 *endPosition, s16 *endTriangle, void *emitter, void *owner,
                  u8 red, u8 green, u8 blue, u8 glowEnabled, s16 arg10, s16 arg11, s16 arg12,
                  u8 arg13, u8 arg14, u8 arg15, u8 arg16, u8 arg17, u8 arg18,
                  f32 arg19, f32 arg20, u8 arg21, u8 arg22, s32 arg23) {
    void *effect;
    ESBBeamDescriptor desc;
    ESBBeamState state;
    s32 ipos[3];
    Vec3f reverse;

    collisionSelectSet(0);
    state.hit1 = collisionLeafAt((s32)startPosition[0], (s32)startPosition[2]);
    state.hit2 = collisionLeafAt((s32)endPosition[0], (s32)endPosition[2]);
    if ((state.hit1 == 0) || (state.hit2 == 0)) {
        return 0;
    }
    state.emitter = emitter;
    state.flags = (arg13 ? 1 : 0) | (arg14 ? 0 : 2) | (arg15 ? 4 : 0) |
                  (arg18 ? 8 : 0) | (arg21 ? 0x10 : 0);
    if (arg21 == 0) {
        *((u8 *)emitter + 0x14) = 1;
    }
    state.field98 = arg19;
    state.field9C = arg20;
    state.field94 = arg17;
    state.triangle1 = *(ESBTriangle *)startTriangle;
    state.triangle2 = *(ESBTriangle *)endTriangle;
    state.field82 = arg12;
    state.field84 = arg10 + arg11;
    state.field7E = arg10;
    state.field80 = arg11;
    state.values[2] = randomUnitFloat() * 1024.0f + -2560.0f + 2048.0f;
    state.values[0] = state.values[2];
    state.values[3] = randomUnitFloat() * 1024.0f + 1536.0f + 2048.0f;
    state.values[1] = state.values[3];
    state.values[4] = randomUnitFloat() * 768.0f + 768.0f;
    state.values[5] = randomUnitFloat() * 768.0f + 768.0f;
    state.values[6] = randomUnitFloat() * D_800AAC40;
    state.values[7] = randomUnitFloat() * D_800AAC44;
    state.values[8] = (randomUnitFloat() * 80.0f + 50.0f) * D_800AAC48;
    state.values[9] = (randomUnitFloat() * 80.0f + 50.0f) * D_800AAC4C;
    {
        u8 cmp;

        desc.delta.x = endPosition[0] - startPosition[0];
        desc.delta.y = endPosition[1] - startPosition[1];
        desc.delta.z = endPosition[2] - startPosition[2];
        reverse.x = -desc.delta.x;
        reverse.y = -desc.delta.y;
        reverse.z = -desc.delta.z;
        cmp = red < blue;
        func_151C9198((void **)&state.parts[0], startPosition, startTriangle, &reverse.x, state.hit1,
                      cmp, arg15, arg22, 0);
        func_151C9198((void **)&state.parts[3], endPosition, endTriangle, &desc.delta.x, state.hit2,
                      cmp, arg15, arg22, 0);
        if ((state.parts[0] == 0) || (state.parts[1] == 0) || (state.parts[2] == 0) ||
            (state.parts[3] == 0) || (state.parts[4] == 0) || (state.parts[5] == 0)) {
            if (state.parts[0] != 0) {
                effectNodeDestroy(state.parts[0]);
            }
            if (state.parts[1] != 0) {
                effectNodeDestroy(state.parts[1]);
            }
            if (state.parts[2] != 0) {
                effectNodeDestroy(state.parts[2]);
            }
            if (state.parts[3] != 0) {
                effectNodeDestroy(state.parts[3]);
            }
            if (state.parts[4] != 0) {
                effectNodeDestroy(state.parts[4]);
            }
            if (state.parts[5] != 0) {
                effectNodeDestroy(state.parts[5]);
            }
            return 0;
        }
    }
    state.field58 = 0;
    state.field54 = 0.0f;
    state.owner = owner;
    if (glowEnabled != 0) {
        ESBGlowHeader glow;

        ipos[0] = startPosition[0] + desc.delta.x * 0.5f;
        ipos[1] = startPosition[1] + desc.delta.y * 0.5f;
        ipos[2] = startPosition[2] + desc.delta.z * 0.5f;
        glow.kind = 2;
        glow.mode = 2;
        glow.lifetime = 0x12C;
        glow.flag = 0;
        state.glow = func_1516284C((u8 *)&glow, ipos, red, green, blue, 0xFF, 0, 0, 0x10, arg22, arg23);
    } else {
        state.glow = 0;
    }
    desc.kind = 0x59;
    desc.mode = 6;
    desc.flags = 0x5A03;
    desc.lifetime = 0x12C;
    desc.callback0 = 0;
    desc.callback1 = 0;
    desc.colors[0] = red;
    desc.colors[1] = green;
    desc.colors[2] = blue;
    desc.colors[3] = 0xFF;
    desc.field14 = 0.0f;
    desc.field18 = 20.0f;
    desc.start = *(Vec3f *)startPosition;
    desc.end = *(Vec3f *)endPosition;
    desc.options = ((currentLevel == 0x36) ? 0 : 0x02000000) | 0x006C0000 | 0x40000000;
    desc.channels[0] = 0xFF;
    desc.channels[1] = 0xFF;
    desc.channels[2] = 0;
    desc.channels[3] = 6;
    effect = func_1513D4B8((s32)&desc, (s32)&defaultVertexColors, 0x1A, 0, 0, 0x18, 0, 0xA0, arg22, arg23);
    if (effect != 0) {
        ESBBeamState *effectState;

        effectState = (ESBBeamState *)((u8 *)effect + 0x110);
        func_10022EC0(effectState, &state, 0xA0);
        {
            Vec3f unit;
            f32 length;
            f32 inverse;
            Vec3f p1;
            Vec3f p2;
            Vec3f p3;
            Vec3f p4;

            unit = desc.delta;
            if ((vec3Normalize(&unit.x, &unit.x, &length, &inverse) != 0) && (arg16 != 0)) {
                p1.x = startPosition[0] + unit.x * 20.0f;
                p1.y = startPosition[1] + unit.y * 20.0f;
                p1.z = startPosition[2] + unit.z * 20.0f;
                p2.x = unit.x * 500.0f + p1.x;
                p2.y = unit.y * 500.0f + p1.y;
                p2.z = unit.z * 500.0f + p1.z;
                p3.x = endPosition[0] - unit.x * 20.0f;
                p3.y = endPosition[1] - unit.y * 20.0f;
                p3.z = endPosition[2] - unit.z * 20.0f;
                p4.x = p3.x - unit.x * 500.0f;
                p4.y = p3.y - unit.y * 500.0f;
                p4.z = p3.z - unit.z * 500.0f;
                effectState->beam0 = func_151C8FCC((s32)effect, (struct Sight8FCCVector *)&p1,
                                                   (struct Sight8FCCVector *)&p2, red, green, blue,
                                                   state.hit1, arg15, arg22, arg23);
                effectState->beam1 = func_151C8FCC((s32)effect, (struct Sight8FCCVector *)&p3,
                                                   (struct Sight8FCCVector *)&p4, red, green, blue,
                                                   state.hit2, arg15, arg22, arg23);
            } else {
                effectState->beam0 = 0;
                effectState->beam1 = 0;
            }
        }
        if (effectState->glow != 0) {
            func_1000FA64(0x4D0, ipos[0], ipos[1], ipos[2], 0x1F40, 0xFA, 0x64, (void *)sightBeamSoundUpdate,
                          (s32)effectState, 0, 8, randomU32() & 0xFF);
        }
    }
    return (s32)effect;
}
void *func_10022EC0(void *, const void *, u32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
s32 cameraGetPosition(s32);
void segmentClosestPoint(void *, void *, void *, void *, f32 *);
void doubleBufferAcquire(void *, s16, s32, void **, u8 *);

typedef struct SightBeamVertex {
    s16 x, y, z, flag;
    s16 s, t;
    u8 color[4];
} SightBeamVertex;

typedef struct SightBeamLink {
    u8 pad0[2];
    s16 mask;
} SightBeamLink;

typedef struct SightBeamTexture {
    f32 s, t;
    u8 pad8[0x7E];
    u8 flags;
    u8 pad87[5];
    SightBeamLink *first;
    SightBeamLink *second;
} SightBeamTexture;

void *sightBeamBuildVertices(void *effect, s16 playerIndex) {
    SightBeamVertex *vertices;
    void *result;
    Vec3f *camera;
    Vec3f delta;
    Vec3f point;
    f32 nx, ny, nz;
    f32 dx, dy, dz;
    f32 lengthSquared;
    f32 scale;
    u8 fresh;
    SightBeamTexture *texture;

    texture = (SightBeamTexture *)((u8 *)effect + 0x110);
    if (!(*((u8 *)effect + 0x196) & 2)) {
        return NULL;
    }
    if (texture->flags & 4) {
        if (!(texture->first->mask & (1 << playerIndex)) && !(texture->second->mask & (1 << playerIndex))) {
            return NULL;
        }
    }
    doubleBufferAcquire((u8 *)effect + 0x100, playerIndex, 0x40, (void **)&vertices, &fresh);
    result = vertices;
    if (vertices != NULL) {
        if (fresh != 0) {
            func_10022EC0(*(u8 **)((u8 *)effect + playerIndex * 4 + 0x100), (u8 *)effect + 0xC0, 0x40);
            func_10022EC0(*(u8 **)((u8 *)effect + playerIndex * 4 + 0x100) + 0x40, (u8 *)effect + 0xC0, 0x40);
        }
    } else {
        return NULL;
    }
    camera = (Vec3f *)cameraGetPosition(playerIndex);
    delta.x = *(f32 *)((u8 *)effect + 0x40) - *(f32 *)((u8 *)effect + 0x34);
    delta.y = *(f32 *)((u8 *)effect + 0x44) - *(f32 *)((u8 *)effect + 0x38);
    delta.z = *(f32 *)((u8 *)effect + 0x48) - *(f32 *)((u8 *)effect + 0x3C);
    segmentClosestPoint((u8 *)effect + 0x34, &delta, camera, &point, NULL);
    dx = point.x - camera->x;
    dy = point.y - camera->y;
    dz = point.z - camera->z;
    nx = delta.y * dz - dy * delta.z;
    ny = delta.z * dx - dz * delta.x;
    nz = delta.x * dy - dx * delta.y;
    lengthSquared = nx * nx + ny * ny + nz * nz;
    if (lengthSquared == 0.0f) {
        nx = 0.0f;
        ny = 0.0f;
        nz = 0.0f;
    } else {
        scale = *(f32 *)((u8 *)effect + 0x30) / sqrtf(lengthSquared);
        nx *= scale;
        ny *= scale;
        nz *= scale;
    }
    vertices->x = (s32)(*(f32 *)((u8 *)effect + 0x40) - nx);
    vertices->y = (s32)(*(f32 *)((u8 *)effect + 0x44) - ny);
    vertices->z = (s32)(*(f32 *)((u8 *)effect + 0x48) - nz);
    vertices->s = (s32)texture->s;
    vertices->flag = 0;
    vertices++;
    vertices->x = (s32)(*(f32 *)((u8 *)effect + 0x34) - nx);
    vertices->y = (s32)(*(f32 *)((u8 *)effect + 0x38) - ny);
    vertices->z = (s32)(*(f32 *)((u8 *)effect + 0x3C) - nz);
    vertices->s = (s32)texture->t;
    vertices->flag = 0;
    vertices++;
    vertices->x = (s32)(*(f32 *)((u8 *)effect + 0x34) + nx);
    vertices->y = (s32)(*(f32 *)((u8 *)effect + 0x38) + ny);
    vertices->z = (s32)(*(f32 *)((u8 *)effect + 0x3C) + nz);
    vertices->s = (s32)texture->t;
    vertices->flag = 0;
    vertices++;
    vertices->x = (s32)(*(f32 *)((u8 *)effect + 0x40) + nx);
    vertices->y = (s32)(*(f32 *)((u8 *)effect + 0x44) + ny);
    vertices->z = (s32)(*(f32 *)((u8 *)effect + 0x48) + nz);
    vertices->s = (s32)texture->s;
    vertices->flag = 0;
    return result;
}
typedef struct SightOscillation {
    f32 x, y, centerX, centerY, radiusX, radiusY;
    f32 angleX, angleY, speedX, speedY;
    u8 pad28[4];
    void *animation;
    u8 pad30[0x10];
    void *objects[5];
    f32 phase;
    u8 alternate;
    u8 pad59[0x25];
    s16 activeTime;
    u8 pad80[2];
    s16 timer, period;
    u8 flags;
    u8 pad87;
    void *secondary;
    u8 pad8C[0xC];
    f32 brightnessAngle, brightnessSpeed;
} SightOscillation;

f32 func_150AD78C(f32);
f32 wrapAngle(f32);
extern f32 frameDelta, D_800AAC50, D_800AAC54;
extern s32 frameTicks;

s32 sightBeamUpdate(void *effect) {
    SightOscillation *state = (SightOscillation *)((u8 *)effect + 0x110);
    s16 period;
    void *object;
    void *object1;
    void *object2;
    void *object3;

    if (state->flags & 1) {
        period = state->period;
        state->timer += frameTicks;
        while (state->timer >= period) {
            state->timer -= period;
        }
        if (state->timer < state->activeTime) {
            state->flags |= 2;
        } else {
            state->flags &= 0xFFFD;
        }
    }
    if (state->flags & 2) {
        state->angleX += state->speedX * frameDelta;
        state->angleY += state->speedY * frameDelta;
        state->angleX = wrapAngle(state->angleX);
        state->angleY = wrapAngle(state->angleY);
        state->x = func_150AD78C(state->angleX) * state->radiusX + state->centerX;
        state->y = func_150AD78C(state->angleY) * state->radiusY + state->centerY;
        object = state->animation;
        if (object != NULL) {
            *((u8 *)*(void **)((u8 *)object + 0x14) + 9) = 0;
        }
        object = state->secondary;
        if (object != NULL && (state->flags & 0x10)) {
            *((u8 *)object + 0x14) = 0;
        }
    } else {
        object = state->animation;
        if (object != NULL) {
            *((u8 *)*(void **)((u8 *)object + 0x14) + 9) = 1;
        }
        object = state->secondary;
        if (object != NULL) {
            *((u8 *)object + 0x14) = 1;
        }
    }
    state->phase += D_800AAC50 * frameDelta;
    while (state->phase > 1.0f) {
        if (state->flags & 2) {
            state->alternate ^= 1;
        }
        state->phase -= 1.0f;
    }
    if (state->alternate != 0) {
        object = state->objects[0];
        *(u32 *)((u8 *)object + 0x60) &= 0xFFFDFFFF;
        object1 = state->objects[1];
        *(u32 *)((u8 *)object1 + 0x60) |= 0x20000;
        object2 = state->objects[3];
        *(u32 *)((u8 *)object2 + 0x60) &= 0xFFFDFFFF;
        object3 = state->objects[4];
        *(u32 *)((u8 *)object3 + 0x60) |= 0x20000;
    } else {
        object = state->objects[0];
        *(u32 *)((u8 *)object + 0x60) |= 0x20000;
        object1 = state->objects[1];
        *(u32 *)((u8 *)object1 + 0x60) &= 0xFFFDFFFF;
        object2 = state->objects[3];
        *(u32 *)((u8 *)object2 + 0x60) |= 0x20000;
        object3 = state->objects[4];
        *(u32 *)((u8 *)object3 + 0x60) &= 0xFFFDFFFF;
    }
    if (state->flags & 8) {
        *((u8 *)effect + 0x5C) = (u32)(func_150AD78C(state->brightnessAngle) * 112.5f + D_800AAC54);
        state->brightnessAngle = wrapAngle(state->brightnessAngle + state->brightnessSpeed * frameDelta);
    }
    return 1;
}
void func_151403A8();

void sightBeamNotifyActor(void *owner, s32 value) {
    struct {
        void *owner;
        s32 value;
    } message;

    if (owner != 0) {
        message.owner = owner;
        message.value = value;
        func_151403A8(&message.owner, 0x20, owner);
    }
}
s32 sightBeamHitsActor(u8 *, void *);
void sightBeamBurstDestroy();

void sightBeamMessage(void *effect, void *message, u8 messageType) {
    u8 *state = (u8 *)effect + 0x110;

    switch (messageType) {
    case 0x20:
        if ((state[0x86] & 0x10) && *(s32 *)(state + 0x28) == *(s32 *)((u8 *)message + 4) &&
            sightBeamHitsActor(*(u8 **)message, effect) != 0) {
            sightBeamBurstDestroy(*(s32 *)message, effect);
        }
        break;
    case 0x3A:
        if (*(s32 *)(state + 0x28) == *(s32 *)message) {
            switch (*((u8 *)message + 4)) {
            case 0:
                state[0x86] |= 2;
                break;
            case 1:
                state[0x86] &= 0xFFFD;
                break;
            case 2:
                sightBeamBurstDestroy(0, effect);
                break;
            }
        }
        break;
    }
}
s32 sightBeamSoundUpdate(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s16 *arg6) {
    void *temp_v0;

    temp_v0 = *(void **)((u8 *)arg0 + 0x18);
    if (!(*(u8 *)((u8 *)temp_v0 + 0x86) & 2)) {
        *arg6 = 0;
    }
    return 0;
}
extern u8 *modelInfoTable[];
void func_1507C3E0(void *, s16 *, s16 *, s16 *);
s32 func_151451F0(void *, void *, Vec3f *, f32, f32, Vec3f *, Vec3f *, f32 *, f32 *);

s32 sightBeamHitsActor(u8 *actor, void *effect) {
    f32 half;
    f32 radius;
    f32 sample;
    Vec3f start;
    f32 ratio;
    Vec3f clipped;
    f32 endX;
    f32 endY;
    f32 endZ;
    Vec3f direction;
    f32 length;
    Vec3f nearHit;
    Vec3f farHit;
    f32 nearT;
    f32 farT;
    s16 height;
    s16 width;
    s16 depth;

    if ((actor[4] < 0xBB) && (actor[4] != 0xFF)) {
        radius = *(f32 *)(actor + 0x14C) * (f32)*(s16 *)(modelInfoTable[actor[4]] + 0x1A);
    } else {
        radius = 50.0f;
    }
    func_1507C3E0(actor, &height, &width, &depth);
    sample = height;
    if (sample == 0.0f) {
        return 0;
    }
    half = sample * 0.5f;
    ratio = radius / half;
    start.x = *(f32 *)(actor + 0x14);
    start.y = *(f32 *)(actor + 0x18) + half;
    start.z = *(f32 *)(actor + 0x1C);
    clipped.x = *(f32 *)((u8 *)effect + 0x34);
    clipped.y = ((*(f32 *)((u8 *)effect + 0x38) - start.y) * ratio) + start.y;
    clipped.z = *(f32 *)((u8 *)effect + 0x3C);
    endX = *(f32 *)((u8 *)effect + 0x40);
    endY = ((*(f32 *)((u8 *)effect + 0x44) - start.y) * ratio) + start.y;
    endZ = *(f32 *)((u8 *)effect + 0x48);
    direction.x = endX - clipped.x;
    direction.y = endY - clipped.y;
    direction.z = endZ - clipped.z;
    {
        f32 inverse;

        if (vec3Normalize(&direction.x, &direction.x, &length, &inverse) == 0) {
            return 0;
        }
    }
    if (func_151451F0(&clipped, &direction, &start, radius, length,
                      &nearHit, &farHit, &nearT, &farT) != 0) {
        return 1;
    }
    return 0;
}
s32 func_10010F88(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
void func_150E7FEC(f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_15164F0C(u8, u8, void *, u8, s32);
void *func_151D8868(s8 *, s32, u8, s32);
s32 func_1505D024(void *, s32, u16, s32);
s32 lightEffectCreate(u8 *, s32 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_1514FBFC(void *, u8, s32);
extern s32 D_800AAC30[];
extern u8 D_1000EC24[];

typedef struct SightBurstTriangle {
    s16 values[9];
} SightBurstTriangle;

void sightBeamBurstDestroy(void *actor, void *effect) {
    typedef struct {
        s32 field00, field04;
        Vec3f position;
        f32 field14, field18, field1C, field20, field24, field28;
        s32 field2C, field30;
        f32 field34, field38, field3C, field40;
        s16 fields44[6];
        s8 field50;
    } Config;
    u8 *state = (u8 *)effect + 0x110;
    struct {
        Vec3f velocity;
        SightBurstTriangle triangle;
        f32 scale;
        Config config;
    } burst;
    s32 position[3];
    struct {
        u8 kind;
        s8 field1;
        s16 field2;
        s8 field4;
    } light;
    struct {
        s8 field0;
        s16 field2;
        s8 field4;
        s8 field5;
        s8 field6;
    } event;

    burst.scale = 491.0f;
    burst.config.field14 = 0.0605f;
    burst.config.field18 = 0.0523f;
    burst.config.field1C = 30.0f;
    burst.config.field20 = 83.0f;
    burst.config.field00 = 5;
    burst.config.field04 = 3;
    burst.config.field2C = 5;
    burst.config.field30 = 4;
    burst.config.fields44[0] = 0x12;
    burst.config.fields44[1] = 9;
    burst.config.fields44[2] = 0x64;
    burst.config.fields44[3] = 0x64;
    burst.config.fields44[4] = 0xC;
    burst.config.fields44[5] = 0xF;
    burst.config.field50 = 0;
    burst.config.field24 = 211.0f;
    burst.config.field28 = 150.0f;
    burst.config.field34 = 21.0f;
    burst.config.field38 = 0.698f;
    burst.config.field3C = -0.44500002f;
    burst.config.field40 = 0.441f;
    burst.config.position = *(Vec3f *)((u8 *)effect + 0x34);
    burst.velocity = *(Vec3f *)((u8 *)effect + 0x4C);
    burst.triangle = *(SightBurstTriangle *)(state + 0x5A);
    func_1514FBFC(&burst, *((u8 *)effect + 0xC), *((u8 *)effect + 1));
    burst.config.position = *(Vec3f *)((u8 *)effect + 0x40);
    burst.velocity.x = -*(f32 *)((u8 *)effect + 0x4C);
    burst.velocity.y = -*(f32 *)((u8 *)effect + 0x50);
    burst.velocity.z = -*(f32 *)((u8 *)effect + 0x54);
    burst.triangle = *(SightBurstTriangle *)(state + 0x6C);
    func_1514FBFC(&burst, *((u8 *)effect + 0xC), *((u8 *)effect + 1));
    position[0] = *(f32 *)((u8 *)effect + 0x34);
    position[1] = *(f32 *)((u8 *)effect + 0x38);
    position[2] = *(f32 *)((u8 *)effect + 0x3C);
    light.kind = 3;
    light.field1 = -1;
    light.field2 = (randomU32() % 9) + 0x11;
    light.field4 = 0;
    lightEffectCreate((u8 *)&light, position, (randomU32() % 9) + 5, 0xFF, 0x59, 0, 0xFF, 0, 0,
                  *((u8 *)effect + 0xC), *((u8 *)effect + 1));
    position[0] = *(f32 *)((u8 *)effect + 0x40);
    position[1] = *(f32 *)((u8 *)effect + 0x44);
    position[2] = *(f32 *)((u8 *)effect + 0x48);
    lightEffectCreate((u8 *)&light, position, (randomU32() % 9) + 5, 0xFF, 0x59, 0, 0xFF, 0, 0,
                  *((u8 *)effect + 0xC), *((u8 *)effect + 1));
    func_150E7FEC((randomUnitFloat() * 101.0f) + 55.0f, ((randomU32() % 66) + 0xBE) & 0xFF,
                  (s32)(state + 0x5A), (s32)((u8 *)effect + 0x34), -1, 1, 1, 0, 0, 0, *((u8 *)effect + 0xC), 0);
    func_150E7FEC((randomUnitFloat() * 101.0f) + 55.0f, ((randomU32() % 66) + 0xBE) & 0xFF,
                  (s32)(state + 0x6C), (s32)((u8 *)effect + 0x40), -1, 1, 1, 0, 0, 0, *((u8 *)effect + 0xC), 0);
    if (actor != NULL) {
        func_15164F0C(2, *(u8 *)(*(u8 **)((u8 *)actor + 0x318) + 0x23D), NULL, *((u8 *)effect + 0xC),
                      *((u8 *)effect + 1));
        event.field0 = 1;
        event.field2 = 0x28;
        event.field5 = 1;
        event.field4 = 8;
        event.field6 = -1;
        func_151D8868(&event.field0, 0, 0xFF, 0);
    }
    if (actor != NULL) {
        func_1505D024(actor, D_800AAC30[state[0x94]], 0, -1);
    }
    func_10010F88(0x2F5, 0x7FFF, (s16)(randomU32() % 500), 0, 0, *(f32 *)((u8 *)effect + 0x34),
                  *(f32 *)((u8 *)effect + 0x38), *(f32 *)((u8 *)effect + 0x3C), 0x7D0, 0x898);
    func_1000FA64(0x2F6, *(f32 *)((u8 *)effect + 0x40), *(f32 *)((u8 *)effect + 0x44), *(f32 *)((u8 *)effect + 0x48),
                  0x7FFF, 0x898, 0x7D0, D_1000EC24, 5, 0, 0, randomU32() % 500);
    effectNodeDestroy(effect);
}
void *func_10022EC0(void *, const void *, u32);
s32 func_151407D0();

typedef struct Sight8FCCVector { s32 words[3]; } Sight8FCCVector;
typedef struct Sight8FCCDescriptor {
    u8 kind, mode;
    u16 flags;
    s16 lifetime;
    u8 pad6[2];
    s32 callback0, callback1;
    u8 colors[4];
    f32 field14, field18;
    Sight8FCCVector position, direction;
    f32 scales[3];
    u32 options;
    u8 channels[4];
    s32 parameter;
    u8 pad4C[0xC];
} Sight8FCCDescriptor;

typedef struct Sight8FCCParameters {
    f32 values[9];
    u8 pad24[0x24];
    f32 multiplier;
    u8 pad4C[8];
    u8 states[5];
} Sight8FCCParameters;

s32 func_151C8FCC(s32 arg0, Sight8FCCVector *arg1, Sight8FCCVector *arg2,
                  u8 arg3, u8 arg4, u8 arg5, s32 arg6, u8 arg7,
                  u8 arg8, s32 arg9) {
    s32 result;
    Sight8FCCParameters parameters;
    Sight8FCCDescriptor descriptor;
    s32 owner;

    descriptor.position = *arg1;
    descriptor.direction = *arg2;
    owner = arg0;
    parameters.values[0] = 30.1f;
    parameters.values[1] = 30.1f;
    parameters.values[2] = 40.0f;
    parameters.values[3] = 40.0f;
    parameters.values[6] = 1.0f;
    parameters.values[4] = 0.0f;
    parameters.values[5] = 0.0f;
    parameters.values[7] = 0.3f;
    descriptor.kind = 0x15;
    descriptor.flags = 0x3403;
    descriptor.lifetime = 0x12C;
    descriptor.callback0 = 0;
    descriptor.callback1 = 0;
    descriptor.colors[0] = arg3;
    descriptor.colors[1] = arg4;
    descriptor.colors[2] = arg5;
    descriptor.colors[3] = 0xFF;
    descriptor.field14 = 0.0f;
    descriptor.field18 = 0.0f;
    descriptor.scales[0] = 1.0f;
    descriptor.scales[1] = 1.0f;
    descriptor.scales[2] = 1.0f;
    descriptor.options = (arg7 ? 0x01000000 : 0) | 0x024D2006 | 0x40000000;
    descriptor.channels[1] = 0xFF;
    descriptor.channels[0] = 0xFF;
    descriptor.channels[2] = 0;
    descriptor.channels[3] = 6;
    descriptor.mode = 3;
    parameters.states[0] = 0;
    parameters.states[1] = 0;
    parameters.states[2] = 0;
    parameters.states[3] = 0;
    parameters.multiplier = 1.0f;
    parameters.states[4] = 0;
    descriptor.parameter = arg6;
    parameters.values[8] = 0.000001f;
    result = func_151407D0(&parameters, 100, &descriptor, 0, 0, 0, 0, 1, arg8, arg9);
    if (result != 0) {
        func_10022EC0((void *)(result + 0x170), &owner, 4);
    }
    return result;
}
void *effectSpawn(void *, s32, s32, s32, u8, s32);
s32 triangleGetBasis(void *, void *, void *, void *);
void directionToYawPitch(void *, f32 *, f32 *);
extern f32 D_800AAC7C;

/* effectSpawnWithParams copies all 0x7C bytes into the spawned effect. */
typedef struct SightSpawnDescriptor {
    f32 scale0, scale1, field08, field0C;
    f32 pitch, yaw, roll;
    f32 scale[3];
    Sight8FCCVector position;
    f32 motion[7];
    s32 flags;
    s16 lifetime, kind;
    s8 field58;
    u8 pad59[3];
    s32 owner;
    u8 channels[8];
    s8 field68, field69, field6A;
    u8 pad6B;
    s32 field6C;
    s8 field70;
    u8 pad71;
    s16 field72, field74;
    u8 pad76[6];
} SightSpawnDescriptor;

typedef struct SightSpawnCommand {
    s16 id;
    s8 mode;
    u8 pad3;
    s32 value;
} SightSpawnCommand;

typedef struct SightSpawnCommands {
    s8 count;
    u8 pad1[3];
    SightSpawnCommand entries[2];
} SightSpawnCommands;

void func_151C9198(void **arg0, f32 *arg1, s16 *arg2, f32 *arg3, s32 arg4, u8 arg5, u8 arg6,
                   u8 arg7, s32 arg8) {
    Sight8FCCVector vector0, vector1, vector2;
    SightSpawnDescriptor descriptor;
    struct Game15F680TransformState *result;
    SightSpawnCommands commands;
    s32 offset;
    s32 flags;
    struct Game15F680TransformState *effect;

    if (triangleGetBasis(arg2, &vector0, &vector1, &vector2) != 0) {
        directionToYawPitch(&vector2, &descriptor.yaw, &descriptor.pitch);
        descriptor.scale0 = 1.0f;
        descriptor.scale1 = 1.0f;
        descriptor.scale[0] = 1.0f;
        descriptor.scale[1] = 1.0f;
        descriptor.scale[2] = 1.0f;
        descriptor.field0C = D_800AAC7C;
        descriptor.pitch += 90.0f;
        descriptor.field08 = D_800AAC7C;
        descriptor.roll = 0.0f;
        descriptor.position = *(Sight8FCCVector *)arg1;
        descriptor.motion[0] = 0.0f;
        descriptor.motion[1] = 0.0f;
        descriptor.motion[2] = 0.0f;
        descriptor.motion[3] = 0.0f;
        descriptor.motion[4] = 0.0f;
        descriptor.motion[5] = 0.0f;
        descriptor.motion[6] = 0.0f;
        if (arg6 != 0) {
            flags = 0x400;
        } else {
            flags = 0;
        }
        descriptor.flags = flags | 0x800 | 0x100 | 0x10000 | 0x4000 | 0x40000 | 0x80000;
        descriptor.lifetime = 0x12C;
        descriptor.kind = 0x36;
        descriptor.field58 = 0;
        descriptor.owner = arg4;
        descriptor.channels[0] = 0xFF;
        descriptor.channels[1] = 0;
        descriptor.channels[2] = 0;
        descriptor.channels[3] = 0;
        descriptor.channels[4] = 0;
        descriptor.channels[5] = 0;
        descriptor.channels[6] = 0;
        descriptor.channels[7] = 0;
        descriptor.field68 = 2;
        descriptor.field6A = 0;
        descriptor.field6C = 0;
        descriptor.field70 = 0;
        descriptor.field72 = 1;
        descriptor.field74 = 0xFF;
        descriptor.field69 = -1;
        result = effectSpawn(&descriptor, 3, 0xFF, 0, arg7, arg8);
        arg0[0] = result;
        if (result != 0) {
            for (offset = 0; offset < 2; offset++) {
                effect = arg0[0];
                func_15133760((s32)((u8 *)effect + offset * 0x40 + 0x90), effect);
            }
        }
        descriptor.field69 = 2;
        commands.count = 2;
        commands.entries[0].mode = 4;
        commands.entries[1].mode = 6;
        commands.entries[0].value = 0x3E;
        commands.entries[1].value = 0x3E;
        if (arg5) {
            commands.entries[0].id = 0x87;
            commands.entries[1].id = 0x88;
        } else {
            commands.entries[0].id = 0x8B;
            commands.entries[1].id = 0x8C;
        }
        descriptor.kind = 0x37;
        descriptor.field68 = 0;
        result = effectSpawn(&descriptor, 3, 0xFF, 0x14, arg7, arg8);
        arg0[1] = result;
        if (result != 0) {
            for (offset = 0; offset < 2; offset++) {
                effect = arg0[1];
                func_15133760((s32)((u8 *)effect + offset * 0x40 + 0x90), effect);
            }
            func_10022EC0((u8 *)arg0[1] + 0x170, &commands, 0x14);
        }
        descriptor.kind = 0x38;
        if (arg5) {
            commands.entries[0].id = 0x89;
            commands.entries[1].id = 0x8A;
        } else {
            commands.entries[0].id = 0x8D;
            commands.entries[1].id = 0x8E;
        }
        result = effectSpawn(&descriptor, 3, 0xFF, 0x14, arg7, arg8);
        arg0[2] = result;
        if (result != 0) {
            for (offset = 0; offset < 2; offset++) {
                effect = arg0[2];
                func_15133760((s32)((u8 *)effect + offset * 0x40 + 0x90), effect);
            }
            func_10022EC0((u8 *)arg0[2] + 0x170, &commands, 0x14);
        }
    }
}
void func_1000FD38(void *, void *, s32);

void sightBeamDestroy(void *effect) {
    u8 *state = (u8 *)effect + 0x110;

    if (*(s32 *)(state + 0x2C) != 0) {
        effectNodeDestroy(*(void **)(state + 0x2C));
        func_1000FD38((void *)sightBeamSoundUpdate, state, 0);
    }
    if (*(void **)(state + 0x34) != 0) {
        effectNodeDestroy(*(void **)(state + 0x34));
    }
    if (*(void **)(state + 0x38) != 0) {
        effectNodeDestroy(*(void **)(state + 0x38));
    }
    if (*(void **)(state + 0x3C) != 0) {
        effectNodeDestroy(*(void **)(state + 0x3C));
    }
    if (*(void **)(state + 0x40) != 0) {
        effectNodeDestroy(*(void **)(state + 0x40));
    }
    if (*(void **)(state + 0x44) != 0) {
        effectNodeDestroy(*(void **)(state + 0x44));
    }
    if (*(void **)(state + 0x48) != 0) {
        effectNodeDestroy(*(void **)(state + 0x48));
    }
    if (*(void **)(state + 0x4C) != 0) {
        effectNodeDestroy(*(void **)(state + 0x4C));
    }
    if (*(void **)(state + 0x50) != 0) {
        effectNodeDestroy(*(void **)(state + 0x50));
    }
    effectGeneratedQuadDestroyDefault((void *)effect);
}

void sightBeamDestroyFree(void *effect) {
    u8 *state = (u8 *)effect + 0x110;

    if (*(s32 *)(state + 0x2C) != 0) {
        effectNodeDestroy(*(void **)(state + 0x2C));
        func_1000FD38((void *)sightBeamSoundUpdate, state, 0);
    }
    if (*(void **)(state + 0x34) != 0) {
        effectNodeDestroy(*(void **)(state + 0x34));
    }
    if (*(void **)(state + 0x38) != 0) {
        effectNodeDestroy(*(void **)(state + 0x38));
    }
    if (*(void **)(state + 0x3C) != 0) {
        effectNodeDestroy(*(void **)(state + 0x3C));
    }
    if (*(void **)(state + 0x40) != 0) {
        effectNodeDestroy(*(void **)(state + 0x40));
    }
    if (*(void **)(state + 0x44) != 0) {
        effectNodeDestroy(*(void **)(state + 0x44));
    }
    if (*(void **)(state + 0x48) != 0) {
        effectNodeDestroy(*(void **)(state + 0x48));
    }
    if (*(void **)(state + 0x4C) != 0) {
        effectNodeDestroy(*(void **)(state + 0x4C));
    }
    if (*(void **)(state + 0x50) != 0) {
        effectNodeDestroy(*(void **)(state + 0x50));
    }
    effectGeneratedQuadDestroyFreeDefault((void *)effect);
}
s32 func_151C96DC(void *effect, s32 arg1) {
    s32 temp_v0;

    temp_v0 = *(s32 *)((u8 *)effect + 0x170);
    temp_v0 += 0x110;
    if (*(u8 *)(temp_v0 + 0x86) & 2) {
        return 1;
    }
    return 0;
}
void sightBeamSendCommand(s32 arg0, void *arg1) {
    struct {
        void *sp18;
        s8 sp1C;
    } sp;

    sp.sp18 = arg1;
    sp.sp1C = (s8)arg0;
    func_151403A8(&sp.sp18, 0x3A, arg1);
}

typedef struct EffectsSightTransform {
    u8 bytes[0x24];
} EffectsSightTransform;

typedef struct EffectsSightActor {
    u8 pad0[0x14];
    f32 x;
    u8 pad18[4];
    f32 z;
    u8 pad20[0x160];
    f32 y;
} EffectsSightActor;

s32 func_10010F88(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
void func_150E7FEC(f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 collisionFindGround(f32 *, u16, f32, void *);
void collisionHitFromState(EffectsSightTransform *, EffectsSightActor *);
void func_150E83AC(void *, s16, u8, s32);
void func_15136C3C(void *, u8, u8, u8, u8, u8, u8, s32);
void *func_151541B8(void *, f32, f32, f32, f32, u8, s32);
void func_151D5334(void *, f32, f32, f32, u8, u8, s32);
void func_151D5514(void *, u8, s32);

void func_151C9740(EffectsSightActor *actor, u8 arg1, s32 arg2) {
    Vec3f origin;
    Vec3f impact;
    u8 hit;
    u8 airborne;
    Vec3f query;
    union {
        EffectsSightTransform transform;
        f32 values[9];
    } collision;

    if (actor == NULL) {
        return;
    }
    origin.x = actor->x;
    origin.y = *(f32 *)((u8 *)actor + 0x18) + 135.0f;
    origin.z = actor->z;
    hit = 0;
    airborne = *(f32 *)((u8 *)actor + 0x2D8) != 0.0f;
    if (!airborne) {
        query.x = origin.x;
        query.y = origin.y;
        query.z = origin.z;
        collisionHitFromState(&collision.transform, actor);
        if (collisionFindGround(&query.x, 0, origin.y - 200.0f, &collision.transform) != 0 &&
            (collision.transform.bytes[0x1C] & 1)) {
            impact.x = query.x;
            hit = 1;
            impact.y = collision.values[0];
            impact.z = query.z;
            func_150E7FEC(randomUnitFloat() * 125.0f + 204.0f,
                (randomU32() % 101U + 0x9B) & 0xFF,
                (s32)&collision.values[1], (s32)&impact,
                randomU32() % 302U + 0x1F4, 0, 1, 0, 0, 0, arg1, 0);
        }
    }
    func_151D5404(&origin, 506.0f, 1013.0f, 0.000987166888f, 0xF, 0x14, arg1, arg2);
    func_151D5334(&origin, 506.0f, 1013.0f, 0.000987166888f, 5, arg1, arg2);
    func_151D5514(&origin, arg1, arg2);
    func_151D3FF4(&origin.x, arg1, arg2);
    func_150E83AC(hit ? &impact.x : &origin.x, (s16)(randomU32() % 62U + 0x78), arg1, arg2);
    func_151541B8(&origin, 2.0f * randomUnitFloat() + 8.0f, 2.4641099f,
        (f32)(randomU32() % 56U + 0xC8), 0.0f, arg1, arg2);
    if (!airborne) {
        func_15136C3C(actor, 0, 0, 1, 0, 0, arg1, arg2);
    }
    func_10010F88(0x60D, 0x7D00, 0, 0, 0, (s32)origin.x,
        (s32)origin.y, (s32)origin.z, 0x1F4, 0x3E8);
    if (airborne) {
        func_151C9AC0(actor, arg1, arg2);
    }
}


void func_151ABE40(Vec3f *, EffectsSightTransform *, s32, s32, s32);

void func_151C9AC0(EffectsSightActor *actor, u8 arg1, s32 arg2) {
    Vec3f position;
    EffectsSightTransform transform;

    position.x = actor->x;
    position.y = actor->y + 2.0f;
    position.z = actor->z;
    collisionHitFromState(&transform, actor);
    func_151ABE40(&position, &transform, 2, arg1, arg2);
}
s32 func_151C9B30(void *effect) {
    void *temp_v0 = *(void **)((u8 *)effect + 0x18);

    if (*(u8 *)((u8 *)temp_v0 + 0x6F) == 0) {
        *(u8 *)((u8 *)*(void **)((u8 *)effect + 0x14) + 9) = 0;
    } else {
        *(u8 *)((u8 *)*(void **)((u8 *)effect + 0x14) + 9) = 1;
    }
    return 1;
}
s32 func_151C9B64(void *effect, s8 *arg1) {
    void *temp_v0;

    temp_v0 = *(void **)((u8 *)effect + 0x188);
    if (*(u8 *)((u8 *)temp_v0 + 0x6F) == 0) {
        *arg1 = 1;
    } else {
        *(s32 *)((u8 *)effect + 0x58) = *(s32 *)((u8 *)effect + 0x58) & ~2;
        *arg1 = 0;
    }
    return 1;
}
struct SightSpawnOwner;
void sightRingReticleSpawn(u8 *, u8);
void sightLensReticleSpawn(u8 *, u8);
void func_151CCE94(struct SightSpawnOwner *);
void func_151CCD1C(void *, u8, u8, u8);
void func_151C9DE8(s32, u8, s8, u8, s32);
void sightDotReticleSpawn(u8 *, u8);
extern u8 D_800CBFA8[];
extern s32 maxPlayerIndex;
void sightFrameSpawn(s32, u8, u8, s8, u8);
void sightCrosshairSpawn(s32, u8, u8, s8, u8);
void func_151CC524(s32, u8, u8, u8, u8, u8);
void func_151CC840(s32, u8, u8, u8, u8, u8);
void sightDestroyForCamera(void *);

void sightCreateForCameraMode(u8 *camera, s32 mode) {
    s32 index;
    s32 kind;

    sightDestroyForCamera(camera);
    index = (*(u8 **)(camera + 0x3D0))[0x65];
    if (index != 0) {
        kind = D_800CBFA8[index * 0x32C];
        if (kind == 0x23 || kind == 0x8A) {
            mode = 0x1B;
        }
    }
    switch (mode) {
    case 0x23:
        sightFrameSpawn((s32)camera, 1, 1, -1, 0xFF);
        sightRingReticleSpawn(camera, 0);
        break;
    case 0x1F:
    case 0x29:
        sightFrameSpawn((s32)camera, 2, 1, -1, 0xFF);
        sightLensReticleSpawn(camera, 0);
        break;
    case 0xC:
    case 0x16:
        sightLensReticleSpawn(camera, 0);
        func_151CCE94((struct SightSpawnOwner *)camera);
        break;
    case 0x1B:
        if (currentLevel == 0x27) {
            func_151C9DE8((s32)camera, 1, -1, 0xFF, 1);
            break;
        }
        if (maxPlayerIndex == 0) {
            func_151CC524((s32)camera, 0xFF, 0, 0, 1, 0xFF);
            func_151CC840((s32)camera, 0xFF, 0, 0, 1, 0xFF);
        } else {
            func_151CCD1C(camera, 0xFF, 0, 0);
        }
        sightFrameSpawn((s32)camera, 3, 1, -1, 0xFF);
        sightCrosshairSpawn((s32)camera, 1, 1, -1, 0xFF);
        break;
    case 0x24:
        sightFrameSpawn((s32)camera, 0, 1, -1, 0xFF);
        sightRingReticleSpawn(camera, 0);
        break;
    case 0x12:
    case 0x18:
    case 0x38:
    case 0x3B:
        break;
    case 9:
    default:
        sightDotReticleSpawn(camera, 0);
        break;
    }
}
void func_150BDE90(s32, u8, s32);
void sightPanelSpawn(s32, u8, s8, u8);
extern s8 D_8008CD00;

void func_151C9DE8(s32 arg0, u8 arg1, s8 arg2, u8 arg3, s32 arg4) {
    sightFrameSpawn(arg0, 4, arg1, arg2, arg3);
    func_151CC524(arg0, 0, 0x32, 0xFF, arg1, arg3);
    func_151CC840(arg0, 0, 0x32, 0xFF, arg1, arg3);
    sightPanelSpawn(arg0, arg1, arg2, arg3);
    func_150BDE90(arg0, arg3, arg4);
    sightCrosshairSpawn(arg0, 2, arg1, arg2, arg3);
    if (currentLevel == 0x27) {
        D_8008CD00 = 1;
    }
}
void func_15160274(void *, u8);
void func_1515572C();
extern s8 D_8008CD00;

void sightDestroyForCamera(void *arg0) {
    void *sp24;

    sp24 = arg0;
    func_15160274((void *)(s32)&sp24, 0x21);
    func_1515572C((void *)(s32)&sp24, 0x21);
    func_151A561C((void *)(s32)&sp24, 0x21);
    func_151494E0((void *)(s32)&sp24, 0x21);
    D_8008CD00 = 0;
}
typedef struct SightESAVec4 {
    f32 v[4];
} SightESAVec4;
extern SightESAVec4 D_800AAC80;
extern SightESAVec4 D_800AAC90[];
extern SightESAVec4 D_800AACE0[];
extern f32 D_800AAD30[];
extern f32 D_800AAD44[];
extern f32 D_800AAD58[];
extern f32 D_800AAD6C[][2];
extern f32 D_800AAD94[][2];
extern f32 D_800AAE88;

typedef struct SightESAView {
    u8 pad[0x23D];
    u8 player;
} SightESAView;

void sightFrameSpawn(s32 arg0, u8 arg1, u8 arg2, s8 arg3, u8 arg4) {
    struct {
        f32 x;
        f32 y;
        f32 width;
        f32 height;
        u8 type;
        u8 pad11;
        s16 angle;
        s16 flags;
        s16 count;
        s16 color;
        u8 mode;
        u8 arg1;
        u8 arg2;
        u8 arg3;
        u8 time;
        u8 color0;
        u8 color1;
        u8 color2;
        u8 color3;
        u8 color4;
        s32 field24;
        s32 field28;
        s32 field2C;
        s32 field30;
        s32 field34;
        s32 field38;
        s32 field3C;
        u8 field40;
        u8 field41;
        u8 pad42[2];
        u8 field44;
        u8 pad45[0x13];
    } spawn;
    s32 mode;
    struct {
        s32 owner;
        f32 zero;
        f32 scale;
        u8 mode;
        u8 kind;
        u8 pad0E[10];
        f32 edgeA;
        f32 zero2;
        f32 edgeB;
        u8 pad24[4];
        f32 limit;
        SightESAVec4 colorA;
        SightESAVec4 colorB;
        f32 fade;
        u8 pad50[4];
        s8 sel;
        u8 pad55[3];
    } payload;
    void *object;

    payload.colorA = D_800AAC80;
    payload.colorB = D_800AAC90[arg1];
    payload.fade = D_800AAD44[arg1] - 1.0f;
    payload.zero = 0.0f;
    payload.kind = 0;
    payload.scale = 130.0f;
    payload.owner = arg0;
    if (arg3 == -1) {
        mode = 0;
    } else {
        mode = 4;
    }
    spawn.angle = 0x12C;
    spawn.count = 1;
    spawn.color = 0xFF;
    spawn.mode = 7;
    spawn.color0 = 0xFF;
    spawn.color1 = 0xFF;
    spawn.color2 = 0xFF;
    spawn.color3 = 0xFF;
    spawn.color4 = 0xFF;
    payload.mode = mode;
    payload.sel = arg3;
    spawn.field24 = 0;
    spawn.field28 = 0x200004;
    spawn.field2C = 0x1F0601;
    spawn.field38 = 0x80;
    spawn.field3C = 0x20;
    spawn.field40 = 0;
    spawn.field41 = 10;
    spawn.field44 = ((SightESAView *)arg0)->player;
    spawn.y = 0.0f;
    spawn.height = D_800AAD44[arg1];
    spawn.x = D_800AAD58[arg1];
    spawn.width = D_800AAD30[arg1];
    spawn.type = 0xFF;
    if (arg2) {
        mode = 0x40;
    } else {
        mode = 0;
    }
    spawn.flags = (mode | 0x10) | (1 << (((SightESAView *)arg0)->player + 0xB));
    spawn.field30 = 8;
    spawn.field34 = 0x54;
    payload.zero2 = 0.0f;
    payload.limit = D_800AAE88;
    payload.edgeA = D_800AAD6C[arg1][maxPlayerIndex == 1];
    payload.edgeB = D_800AAD94[arg1][maxPlayerIndex == 1];
    payload.kind = 3;
    spawn.arg1 = D_800AAC90[arg1].v[0];
    spawn.arg2 = D_800AAC90[arg1].v[1];
    spawn.arg3 = D_800AAC90[arg1].v[2];
    spawn.time = D_800AAC90[arg1].v[3];
    object = func_1515548C(&spawn, 8, 0, 0, 0x58, arg4, 1);
    if (object != NULL) {
        func_10022EC0((u8 *)object + 0x70, &payload, 0x58);
    }
    payload.kind = 0;
    spawn.width = D_800AAD30[arg1] + 2.0f;
    spawn.height = D_800AAD44[arg1] + 2.0f;
    spawn.arg1 = D_800AACE0[arg1].v[0];
    spawn.arg2 = D_800AACE0[arg1].v[1];
    spawn.arg3 = D_800AACE0[arg1].v[2];
    spawn.time = D_800AACE0[arg1].v[3];
    object = func_1515548C(&spawn, 0, 0, 0, 0x58, arg4, 0);
    if (object != NULL) {
        func_10022EC0((u8 *)object + 0x70, &payload, 0x58);
    }
}

extern f32 D_800AAE8C;
extern f32 D_800AAE90;
extern f32 D_800AAE94;
extern f32 D_800AAE98;

void sightRingReticleSpawn(u8 *arg0, u8 arg1) {
    struct {
        f32 x;
        f32 y;
        f32 width;
        f32 height;
        u8 type;
        u8 pad11;
        s16 angle;
        u16 flags;
        s16 count;
        s16 color;
        u8 mode;
        u8 arg1;
        u8 arg2;
        u8 arg3;
        u8 time;
        u8 color0;
        u8 color1;
        u8 color2;
        u8 color3;
        u8 color4;
        s32 field24;
        s32 field28;
        s32 field2C;
        s32 field30;
        s32 field34;
        s32 field38;
        s32 field3C;
        u8 field40;
        u8 field41;
        u8 pad42[2];
        u8 field44;
        u8 pad45[0x13];
    } spawn;
    struct {
        u8 *owner;
        f32 zero;
        f32 scale;
        u8 bytes[2];
        u8 pad0E[0xA];
        f32 field18;
        f32 field1C;
        f32 field20;
        f32 field24;
        f32 field28;
        u8 pad2C[0x30];
    } payload;
    void *object;

    payload.bytes[1] = 0;
    payload.bytes[0] = 0;
    spawn.height = 25.0f;
    spawn.width = 25.0f;
    payload.owner = arg0;
    payload.zero = 0.0f;
    payload.scale = 130.0f;
    if (maxPlayerIndex > 0) {
        spawn.type = 0x73;
    } else {
        spawn.type = 0x5D;
    }
    spawn.angle = 300;
    spawn.flags = (1 << (arg0[0x23D] + 11)) | 0x50;
    spawn.count = 1;
    spawn.color = 0xFF;
    spawn.mode = 7;
    spawn.arg1 = 0;
    spawn.arg2 = 0xFF;
    spawn.arg3 = 0;
    spawn.time = 0x82;
    spawn.color0 = 0xFF;
    spawn.color1 = 0xFF;
    spawn.color2 = 0xFF;
    spawn.color3 = 0xFF;
    spawn.color4 = 0xFF;
    spawn.field24 = 0;
    spawn.field28 = 0x200004;
    spawn.field2C = 0x1F0601;
    spawn.field30 = 8;
    spawn.field34 = 0x44;
    spawn.field38 = 0x80;
    spawn.field3C = 0x20;
    spawn.field40 = 0;
    spawn.field41 = 10;
    spawn.field44 = arg0[0x23D];
    spawn.flags &= ~6;
    spawn.flags |= 6;
    spawn.x = 25.0f;
    spawn.y = 25.0f;
    object = func_1515548C(&spawn, arg1 ? 4 : 0, 0, 0, 0x58, 0xFF, 1);
    if (object != NULL) {
        func_10022EC0((u8 *)object + 0x70, &payload, 0x58);
    }
    spawn.flags &= ~6;
    spawn.flags |= 4;
    spawn.x = -25.0f;
    spawn.y = 25.0f;
    object = func_1515548C(&spawn, arg1 ? 4 : 0, 0, 0, 0x58, 0xFF, 1);
    if (object != NULL) {
        func_10022EC0((u8 *)object + 0x70, &payload, 0x58);
    }
    spawn.flags &= ~6;
    spawn.flags |= 0; // ORIG: no-bit corner case; its hidden temps give andi t7 at 0x151CA8C8
    spawn.x = -25.0f;
    spawn.y = -25.0f;
    object = func_1515548C(&spawn, arg1 ? 4 : 0, 0, 0, 0x58, 0xFF, 1);
    if (object != NULL) {
        func_10022EC0((u8 *)object + 0x70, &payload, 0x58);
    }
    spawn.flags &= ~6;
    spawn.flags |= 2;
    spawn.x = 25.0f;
    spawn.y = -25.0f;
    object = func_1515548C(&spawn, arg1 ? 4 : 0, 0, 0, 0x58, 0xFF, 1);
    if (object != NULL) {
        func_10022EC0((u8 *)object + 0x70, &payload, 0x58);
    }
    {
        s32 i;

        spawn.x = 0.0f;
        spawn.y = 0.0f;
        spawn.height = 3.0f;
        spawn.width = 3.0f;
        spawn.type = 0x99;
        spawn.flags = (1 << (arg0[0x23D] + 11)) | 0x50;
        spawn.field30 = 8;
        spawn.field34 = 0x44;
        payload.field28 = D_800AAE8C;
        if (maxPlayerIndex == 1) {
            payload.field18 = -62.0f;
        } else {
            payload.field18 = -50.0f;
        }
        payload.field1C = 0.0f;
        if (maxPlayerIndex == 1) {
            payload.field20 = D_800AAE90;
        } else {
            payload.field20 = D_800AAE94;
        }
        i = 0;
        payload.field24 = 0.0f;
        do {
            object = func_1515548C(&spawn, 7, 0, 0, 0x58, 0xFF, 1);
            if (object != NULL) {
                func_10022EC0((u8 *)object + 0x70, &payload, 0x58);
            }
            payload.field24 += D_800AAE98;
            i++;
        } while (i != 12);
    }
}
extern void (*D_8008FC10[])(void *, void **, u8);

void sightSpriteMessage(void *effect, void **message, u8 messageType) {
    s32 type;
    void *other;
    void (*callback)(void *, void **, u8);

    type = messageType;
    if (type == 0x21) {
        if (*(void **)((u8 *)effect + 0x70) == *message) {
            void *owner = effect;

            effectNodeDestroy(owner);
        }
    } else if (type == 0) {
        other = *message;
        if (*(void **)((u8 *)effect + 0x70) == *(void **)((u8 *)other + 0x318)) {
            effectNodeDestroy(effect);
        }
    }
    callback = D_8008FC10[*(u8 *)((u8 *)effect + 0x7D)];
    if (callback != 0) {
        callback(effect, message, messageType);
    }
}
void *func_10022EC0(void *, const void *, u32);

void sightDotReticleSpawn(u8 *arg0, u8 arg1) {
    struct {
        f32 x;
        f32 y;
        f32 width;
        f32 height;
        u8 type;
        u8 pad11;
        s16 angle;
        s16 flags;
        s16 count;
        s16 color;
        u8 mode;
        u8 arg1;
        u8 arg2;
        u8 arg3;
        u8 time;
        u8 color0;
        u8 color1;
        u8 color2;
        u8 color3;
        u8 color4;
        s32 field24;
        s32 field28;
        s32 field2C;
        s32 field30;
        s32 field34;
        s32 field38;
        s32 field3C;
        u8 field40;
        u8 field41;
        u8 pad42[2];
        u8 field44;
        u8 pad45[0x13];
    } spawn;
    struct {
        u8 *owner;
        f32 zero;
        f32 scale;
        u8 bytes[2];
        u8 pad[0x4E];
    } payload;
    f32 multiplier;
    s32 mode;
    void *object;

    payload.owner = arg0;
    payload.zero = 0.0f;
    payload.bytes[1] = 0;
    payload.bytes[0] = 0;
    payload.scale = 130.0f;
    if (maxPlayerIndex > 0) {
        multiplier = 2.0f;
    } else {
        multiplier = 1.0f;
    }
    spawn.type = 100;
    spawn.angle = 300;
    spawn.height = multiplier * 12.0f;
    spawn.width = spawn.height;
    spawn.flags = (1 << (arg0[0x23D] + 11)) | 0x50;
    spawn.count = 1;
    spawn.color = 255;
    spawn.mode = 7;
    spawn.arg1 = 255;
    spawn.arg2 = 200;
    spawn.time = 130;
    spawn.color0 = 255;
    spawn.color1 = 255;
    spawn.arg3 = 0;
    spawn.color2 = 255;
    spawn.color3 = 255;
    spawn.color4 = 255;
    spawn.field24 = 0;
    spawn.field28 = 0x200004;
    spawn.field2C = 0x1F0601;
    spawn.field30 = 8;
    spawn.field34 = 0x44;
    spawn.field38 = 0x80;
    spawn.field3C = 0x20;
    spawn.field40 = 0;
    spawn.field41 = 10;
    spawn.x = 0.0f;
    spawn.y = 0.0f;
    spawn.field44 = arg0[0x23D];
    mode = arg1 ? 4 : 0;
    object = func_1515548C(&spawn, mode, 0, 0, 0x58, 0xFF, 1);
    if (object != 0) {
        func_10022EC0((u8 *)object + 0x70, &payload, 0x58);
    }
}
extern s32 framebufferWidth;
extern u8 multiplayerActive;

void sightLensReticleSpawn(u8 *arg0, u8 arg1) {
    struct {
        f32 x;
        f32 y;
        f32 width;
        f32 height;
        u8 type;
        u8 pad11;
        s16 angle;
        u16 flags;
        s16 count;
        s16 color;
        u8 mode;
        u8 arg1;
        u8 arg2;
        u8 arg3;
        u8 time;
        u8 color0;
        u8 color1;
        u8 color2;
        u8 color3;
        u8 color4;
        s32 field24;
        s32 field28;
        s32 field2C;
        s32 field30;
        s32 field34;
        s32 field38;
        s32 field3C;
        u8 field40;
        u8 field41;
        u8 pad42[2];
        u8 field44;
        u8 pad45[0x13];
    } spawn;
    struct {
        u8 *owner;
        f32 zero;
        f32 scale;
        u8 bytes[2];
        u8 pad[0x4E];
    } payload;
    struct {
        s8 type, color, flags;
        u8 pad03;
        s16 time;
        s8 enabled;
        u8 pad07;
    } icon;
    struct {
        u8 *owner;
        GameRenderView *screen;
        void *pixels;
        s32 x, y;
    } warp;
    void *object;

    payload.bytes[1] = 0;
    payload.bytes[0] = 0;
    spawn.height = 25.0f;
    spawn.width = 25.0f;
    payload.owner = arg0;
    payload.zero = 0.0f;
    payload.scale = 130.0f;
    if (maxPlayerIndex > 0) {
        spawn.type = 0x72;
    } else {
        spawn.type = 0x65;
    }
    spawn.angle = 300;
    spawn.flags = (1 << (arg0[0x23D] + 11)) | 0x50;
    spawn.count = 1;
    spawn.color = 0xFF;
    spawn.mode = 7;
    spawn.arg1 = 0;
    spawn.arg2 = 0xFF;
    spawn.arg3 = 0;
    spawn.time = 0x82;
    spawn.color0 = 0xFF;
    spawn.color1 = 0xFF;
    spawn.color2 = 0xFF;
    spawn.color3 = 0xFF;
    spawn.color4 = 0xFF;
    spawn.field24 = 0;
    spawn.field28 = 0x200004;
    spawn.field2C = 0x1F0601;
    spawn.field30 = 8;
    spawn.field34 = 0x44;
    spawn.field38 = 0x80;
    spawn.field3C = 0x20;
    spawn.field40 = 0;
    spawn.field41 = 10;
    spawn.field44 = arg0[0x23D];
    spawn.flags &= ~6;
    spawn.flags |= 6;
    spawn.x = 25.0f;
    spawn.y = 25.0f;
    object = func_1515548C(&spawn, arg1 ? 4 : 0, 0, 0, 0x58, 0xFF, 1);
    if (object != NULL) {
        func_10022EC0((u8 *)object + 0x70, &payload, 0x58);
    }
    spawn.flags &= ~6;
    spawn.flags |= 4;
    spawn.x = -25.0f;
    spawn.y = 25.0f;
    object = func_1515548C(&spawn, arg1 ? 4 : 0, 0, 0, 0x58, 0xFF, 1);
    if (object != NULL) {
        func_10022EC0((u8 *)object + 0x70, &payload, 0x58);
    }
    spawn.flags &= ~6;
    spawn.flags |= 0; // ORIG: no-bit corner case; its hidden temps give andi t8 at 0x151CAF4C
    spawn.x = -25.0f;
    spawn.y = -25.0f;
    object = func_1515548C(&spawn, arg1 ? 4 : 0, 0, 0, 0x58, 0xFF, 1);
    if (object != NULL) {
        func_10022EC0((u8 *)object + 0x70, &payload, 0x58);
    }
    spawn.flags &= ~6;
    spawn.flags |= 2;
    spawn.x = 25.0f;
    spawn.y = -25.0f;
    object = func_1515548C(&spawn, arg1 ? 4 : 0, 0, 0, 0x58, 0xFF, 1);
    if (object != NULL) {
        func_10022EC0((u8 *)object + 0x70, &payload, 0x58);
    }
    if (multiplayerActive == 0) {
        void *func_1515FF74(void *, s32, u8, s32);

        warp.owner = arg0;
        warp.screen = &renderViews[arg0[0x23D]];
        warp.x = (s32)(warp.screen->center_x - 12.0f);
        warp.y = (s32)(warp.screen->center_y - 12.0f) * framebufferWidth;
        icon.type = 0xE;
        icon.color = -1;
        icon.flags = 1;
        icon.time = 0x12C;
        icon.enabled = 1;
        object = func_1515FF74(&icon, 0x498, 0xFF, 1);
        if (object != NULL) {
            warp.pixels = (u8 *)object + 0x30;
            func_10022EC0((u8 *)object + 0x18, &warp, 0x14);
        }
    }
}

typedef struct SightWarpState {
    s32 field0;
    u8 *center;
    u16 *pixels;
    s32 rowOffset;
    s32 columnOffset;
} SightWarpState;

f32 func_15145A0C(f32, f32, f32);
f32 fabsf(f32);
#pragma intrinsic(fabsf)
extern u8 gamePaused, pauseRequested, D_800BEAC2;

void func_151CB110(u8 *arg0, void *arg1) {
    SightWarpState *state;
    u8 *center;
    s32 row;
    s32 dstOffset;
    f32 x;
    f32 y;
    f32 radius;
    f32 pad;
    f32 offset;
    s32 dst[4];
    f32 blend;
    s32 src[4];

    if ((gamePaused == 0) && (pauseRequested == 0)) {
        row = 0;
        if (D_800BEAC2 == 0) {
            state = (SightWarpState *)(arg0 + 0x18);
            center = state->center;
            {
                s32 srcOffset = state->rowOffset + state->columnOffset;

                dstOffset = 0;
                do {
                    func_10022EC0(state->pixels + dstOffset, (u16 *)arg1 + srcOffset, 0x30);
                    row++;
                    dstOffset += 0x18;
                    srcOffset += framebufferWidth;
                } while (row != 0x18);
            }
            for (y = -1.0f; y < 0.0f; y += 0.083333336f) {
                radius = func_15145A0C(fabsf(y), 1.0f, 1.0f);
                if (radius != 0) {
                    offset = y * 12.0f;
                    dst[1] = (s32)(*(f32 *)(center + 0x38) + offset) * framebufferWidth;
                    dst[3] = (s32)(*(f32 *)(center + 0x38) - offset) * framebufferWidth;
                    x = -radius;
                    while (x < 0.0f) {
                        f32 sampleX;
                        f32 sampleY;

                        blend = func_15145A0C(fabsf(x), radius, 1.0f / radius) * (1.0f - (1.0f - radius * 0.66931218f));
                        offset = x * 12.0f;
                        dst[0] = (s32)(*(f32 *)(center + 0x34) + offset);
                        dst[2] = (s32)(*(f32 *)(center + 0x34) - offset);
                        blend = 1.0f - blend;
                        sampleX = x * blend * 12.0f;
                        sampleY = y * blend * 12.0f;
                        src[0] = (s32)(sampleX + 12.0f);
                        src[1] = (s32)(sampleY + 12.0f) * 0x18;
                        src[2] = (s32)(12.0f - sampleX);
                        src[3] = (s32)(12.0f - sampleY) * 0x18;
                        *((u16 *)arg1 + dst[1] + dst[0]) = *(state->pixels + src[0] + src[1]);
                        *((u16 *)arg1 + dst[1] + dst[2]) = *(state->pixels + src[2] + src[1]);
                        *((u16 *)arg1 + dst[3] + dst[2]) = *(state->pixels + src[2] + src[3]);
                        *((u16 *)arg1 + dst[3] + dst[0]) = *(state->pixels + src[0] + src[3]);
                        x += 0.083333336f;
                    }
                }
            }
        }
    }
}

typedef struct SightActor {
    u8 pad0[0x318];
    void *field_318;
} SightActor;

typedef struct SightEffect {
    u8 pad0[0x18];
    SightActor *owner;
} SightEffect;

typedef struct SightMessage {
    SightActor *actor;
} SightMessage;

void func_151CB49C(SightEffect *effect, SightMessage *message, u8 messageType) {
    if (messageType == 0x21) {
        if (message->actor == effect->owner) {
            effectNodeDestroy(effect);
        }
    } else if (messageType == 0) {
        SightActor *actor = message->actor;

        if (actor->field_318 == effect->owner) {
            effectNodeDestroy(effect);
        }
    }
}
extern f32 D_800AAEA8;

void sightAlphaUpdate(void *effect) {
    f32 temp_fv1;
    f32 var_fv0;
    void *temp_v0;
    u8 *var_v0;

    temp_v0 = *(void **)((u8 *)effect + 0x70);
    if ((**(u16 **)((u8 *)temp_v0 + 0x36C) & 0x2000) &&
        (var_v0 = (u8 *)effect + 0x70,
         (*(u16 *)(*(u8 **)((u8 *)temp_v0 + 0x3D4) + 0x19E) == 0))) {
        var_fv0 = *(f32 *)(var_v0 + 8);
    } else {
        var_fv0 = 0.0f;
        var_v0 = (u8 *)effect + 0x70;
    }
    temp_fv1 = *(f32 *)(var_v0 + 4);
    *(f32 *)(var_v0 + 4) += (var_fv0 - temp_fv1) * D_800AAEA8;
    *(s8 *)((u8 *)effect + 0x2E) = (s8)(u32)*(f32 *)(var_v0 + 4);
}
typedef struct SightCrosshairPayload {
    u8 *owner;
    f32 alpha;
    f32 targetAlpha;
    u8 mode;
    u8 arg1;
    u8 side;
    u8 padF;
    f32 unk10;
    f32 unk14;
    f32 start;
    f32 unk1C;
    f32 scale;
    u8 pad24[0x30];
    s8 unk54;
    u8 pad55[3];
} SightCrosshairPayload;

typedef struct SightCrosshairSpawn {
    f32 x;
    f32 y;
    f32 width;
    f32 height;
    u8 type;
    u8 pad11;
    s16 angle;
    u16 flags;
    s16 count;
    s16 color;
    u8 mode;
    u8 arg1;
    u8 arg2;
    u8 arg3;
    u8 time;
    u8 color0;
    u8 color1;
    u8 color2;
    u8 color3;
    u8 color4;
    s32 field24;
    s32 field28;
    s32 field2C;
    s32 field30;
    s32 field34;
    s32 field38;
    s32 field3C;
    u8 field40;
    u8 field41;
    u8 pad42[2];
    u8 field44;
    u8 pad45[0x13];
} SightCrosshairSpawn;

extern f32 D_800AAD84[];
extern f32 D_800AADAC[];

void sightCrosshairSpawn(s32 arg0, u8 arg1, u8 arg2, s8 arg3, u8 arg4) {
    SightCrosshairSpawn spawn;
    s32 mode;
    SightCrosshairPayload payload;
    void *object;
    f32 alpha;

    alpha = 255.0f;
    payload.alpha = alpha;
    payload.targetAlpha = alpha;
    payload.arg1 = arg1;
    payload.owner = (u8 *)arg0;
    if (arg3 == -1) {
        mode = 0;
    } else {
        mode = 4;
    }
    payload.mode = mode;
    payload.unk54 = arg3;
    payload.unk14 = alpha;
    spawn.angle = 300;
    spawn.width = 49.0f;
    payload.unk10 = 0.0f;
    spawn.height = 18.0f;
    if (arg2) {
        mode = 0x40;
    } else {
        mode = 0;
    }
    spawn.flags = (mode | 0x32) | (1 << (((SightESAView *)arg0)->player + 11));
    spawn.count = 1;
    spawn.color = 255;
    spawn.mode = 7;
    spawn.arg1 = 255;
    spawn.arg2 = 255;
    spawn.arg3 = 255;
    spawn.color0 = 255;
    spawn.color1 = 255;
    spawn.color2 = 255;
    spawn.color3 = 255;
    spawn.color4 = 255;
    spawn.field24 = 0;
    spawn.field28 = 0x200004;
    spawn.field2C = 0x1F0601;
    spawn.field30 = 7;
    spawn.field34 = 0x22;
    spawn.field38 = 0x80;
    spawn.field3C = 0x20;
    spawn.field40 = 0;
    spawn.field41 = 7;
    spawn.field44 = ((SightESAView *)arg0)->player;
    payload.side = 0;
    spawn.time = 255;
    spawn.type = 0x7B;
    payload.unk1C = 0.0f;
    spawn.x = 88.0f;
    spawn.y = 91.0f;
    payload.start = D_800AAD84[maxPlayerIndex == 1];
    payload.scale = D_800AADAC[maxPlayerIndex == 1];
    object = func_1515548C(&spawn, 5, 0, 0, 0x58, arg4, 0);
    if (object != NULL) {
        func_10022EC0((u8 *)object + 0x70, &payload, 0x58);
    }
    spawn.time = 0;
    spawn.type = 0x7C;
    object = func_1515548C(&spawn, 5, 0, 0, 0x58, arg4, 0);
    if (object != NULL) {
        func_10022EC0((u8 *)object + 0x70, &payload, 0x58);
    }
    spawn.flags &= 0xFFFD;
    spawn.time = 255;
    spawn.type = 0x7B;
    payload.side = 1;
    spawn.x = -88.0f;
    spawn.y = 91.0f;
    object = func_1515548C(&spawn, 5, 0, 0, 0x58, arg4, 0);
    if (object != NULL) {
        func_10022EC0((u8 *)object + 0x70, &payload, 0x58);
    }
    spawn.time = 0;
    spawn.type = 0x7C;
    object = func_1515548C(&spawn, 5, 0, 0, 0x58, arg4, 0);
    if (object != NULL) {
        func_10022EC0((u8 *)object + 0x70, &payload, 0x58);
    }
}
void sightCrosshairPulseMessage(u8 *effect, u8 *message, u8 messageType) {
    u8 *temp_v0;

    temp_v0 = (void *)(effect + 0x70);
    if ((messageType == 0x37) && (*(u8 *)message == *(u8 *)((u8 *)temp_v0 + 0xE)) && (*(s32 *)((u8 *)message + 4) == *(s32 *)temp_v0)) {
        *(f32 *)((u8 *)temp_v0 + 0x10) = 0.0f;
        *(u8 *)((u8 *)temp_v0 + 0xC) = (u8) (*(u8 *)((u8 *)temp_v0 + 0xC) | 1);
        *(f32 *)((u8 *)temp_v0 + 0x14) = 0.0f;
    }
}
/* Call context: func_15047D60: unique active project prototype */
f32 func_15047D60(f32);
extern f32 D_800AAEAC;
extern f32 D_800AAEB0;
extern f32 D_800AAEB4;
extern f32 frameDelta;
f32 sightZoomLevel(void *);

s32 sightCrosshairUpdate(u8 *effect) {
    f32 temp_fa0;
    f32 temp_fv0;
    s32 temp_t2;
    f32 temp_fv1;
    u8 *temp_v1;

    temp_v1 = (void *)(effect + 0x70);
    temp_fv1 = (1.0f - (*(f32 *)((u8 *)temp_v1 + 0x20) * (sightZoomLevel(effect) - *(f32 *)((u8 *)temp_v1 + 0x18)))) * 75.0f;
    if (*(u8 *)((u8 *)temp_v1 + 0xC) & 1) {
        temp_fa0 = 91.0f + temp_fv1;
        *(f32 *)((u8 *)effect + 0x14) = (f32) ((func_15047D60(*(f32 *)((u8 *)temp_v1 + 0x10)) * ((112.0f + temp_fv1) - temp_fa0)) + temp_fa0);
        *(f32 *)((u8 *)temp_v1 + 0x10) = (f32) (*(f32 *)((u8 *)temp_v1 + 0x10) + (D_800AAEAC * frameDelta));
        if (D_800AAEB0 <= *(f32 *)((u8 *)temp_v1 + 0x10)) {
            *(f32 *)((u8 *)effect + 0x14) = temp_fa0;
            *(u8 *)((u8 *)temp_v1 + 0xC) = (u8) (*(u8 *)((u8 *)temp_v1 + 0xC) & 0xFFFE);
        }
    } else {
        *(f32 *)((u8 *)effect + 0x14) = (f32) (91.0f + temp_fv1);
    }
    if (*(u8 *)((u8 *)temp_v1 + 0xD) == 2) {
        *(f32 *)((u8 *)effect + 0x14) = (f32) (*(f32 *)((u8 *)effect + 0x14) - 20.0f);
    }
    temp_t2 = (u32) *(f32 *)((u8 *)temp_v1 + 0x14) & 0xFF;
    if (*(u8 *)((u8 *)effect + 0x20) == 0x7C) {
        *(s8 *)((u8 *)effect + 0x2E) = (s8) (0xFF - temp_t2);
    } else {
        *(s8 *)((u8 *)effect + 0x2E) = temp_t2;
    }
    temp_fv0 = *(f32 *)((u8 *)temp_v1 + 0x14);
    *(f32 *)((u8 *)temp_v1 + 0x14) += (255.0f - temp_fv0) * D_800AAEB4;
    return 1;
}
typedef struct SightEffect20 {
    u8 pad0[0x20];
    SightActor *owner;
} SightEffect20;

void func_151CBB6C(SightEffect20 *effect, SightMessage *message, u8 messageType) {
    if (messageType == 0x21) {
        if (message->actor == effect->owner) {
            effectNodeDestroy(effect);
        }
    } else if (messageType == 0) {
        SightActor *actor = message->actor;

        if (actor->field_318 == effect->owner) {
            effectNodeDestroy(effect);
        }
    }
}
void sinCosScaled(f32, f32, f32 *, f32 *);
extern f32 D_800AAEB8;


s32 func_151CBBE0(u8 *effect) {
    u8 *state = effect + 0x70;
    f32 value;
    f32 offset;

    value = sightZoomLevel(effect);
    if (value != *(f32 *)(state + 0x28)) {
        *(f32 *)(state + 0x28) = value;
        offset = *(f32 *)(state + 0x20) * (value - *(f32 *)(state + 0x18)) * D_800AAEB8;
        sinCosScaled(*(f32 *)(state + 0x24) + offset,
                      55.0f, (f32 *)(effect + 0x10), (f32 *)(effect + 0x14));
    }
    return 1;
}

s32 func_151CBC60(u8 *effect) {
    u8 *state = effect + 0x70;
    f32 value;
    f32 base;

    value = sightZoomLevel(effect);
    if (value != *(f32 *)(state + 0x28)) {
        base = *(f32 *)(state + 0x4C);
        *(f32 *)(state + 0x28) = value;
        *(f32 *)(effect + 0x1C) = base - *(f32 *)(state + 0x20) * (value - *(f32 *)(state + 0x18)) * base + 1.0f;
    }
    if (*(state + 0xC) & 2) {
        *(f32 *)(state + 0x50) -= frameDelta;
        value = *(f32 *)(state + 0x50);
        if (value <= 0.0f) {
            effect[0x2B] = *(f32 *)(state + 0x3C);
            effect[0x2C] = *(f32 *)(state + 0x40);
            effect[0x2D] = *(f32 *)(state + 0x44);
            effect[0x2E] = *(f32 *)(state + 0x48);
            *(state + 0xC) &= ~2;
        } else {
            effect[0x2B] = (*(f32 *)(state + 0x2C) - *(f32 *)(state + 0x3C)) * (value * 0.028571429f) + *(f32 *)(state + 0x3C);
            effect[0x2C] = (*(f32 *)(state + 0x30) - *(f32 *)(state + 0x40)) * (*(f32 *)(state + 0x50) * 0.028571429f) + *(f32 *)(state + 0x40);
            effect[0x2D] = (*(f32 *)(state + 0x34) - *(f32 *)(state + 0x44)) * (*(f32 *)(state + 0x50) * 0.028571429f) + *(f32 *)(state + 0x44);
            effect[0x2E] = (*(f32 *)(state + 0x38) - *(f32 *)(state + 0x48)) * (*(f32 *)(state + 0x50) * 0.028571429f) + *(f32 *)(state + 0x48);
        }
    }
    return 1;
}

extern f32 D_800AAEC0;
extern s32 D_800C3958;

typedef struct {
    u8 *object;
    u8 pad4[8];
    u8 flags;
    u8 padD[0xB];
    f32 lower;
    f32 upper;
    u8 pad20[0x34];
    s8 index;
} EffectsSightState1D4;

f32 sightZoomLevel(void *effect) {
    EffectsSightState1D4 *state = (EffectsSightState1D4 *)((u8 *)effect + 0x70);
    f32 value;
    f32 lower;
    f32 upper;

    if (state->flags & 4) {
        f32 scale = *(f32 *)((u8 *)D_800C3958 + state->index * 0x44 + 0x28) * D_800AAEC0;

        value = state->lower + (state->upper - state->lower) * scale;
        lower = state->lower;
    } else {
        value = (*(f32 *)(state->object + 0x1A0) + *(f32 *)(state->object + 0x19C)) * 0.5f;
        lower = state->lower;
    }
    if (value < lower) {
        value = lower;
    } else {
        upper = state->upper;
        if (upper < value) {
            value = upper;
        }
    }
    return value;
}
void sightFlashBroadcast(s32 owner) {
    s32 sp1C;

    sp1C = owner;
    func_1515572C(&sp1C, 0x46, owner);
}
typedef struct SightFlashPayload {
    s32 owner_word;
    u8 pad04[8];
    u8 flags;
    u8 selector;
    u8 pad0E[0x1E];
    f32 red;
    f32 green;
    f32 blue;
    f32 alpha;
    u8 pad3C[0x14];
    f32 timer;
} SightFlashPayload;

void sightFlashMessage(void *effect, void **message, u8 messageType) {
    SightFlashPayload *state;

    state = (SightFlashPayload *)((u8 *)effect + 0x70);
    if (messageType == 0x46) {
        if (*(s32 *)message == (*state).owner_word) { // FAKE: (*state). spelling of the field; state-> changes the compare codegen
            state->flags |= 2;
            state->timer = 35.0f;
            ((u8 *)effect)[0x2B] = (u8)(u32)state->red;
            ((u8 *)effect)[0x2C] = (u8)(u32)state->green;
            ((u8 *)effect)[0x2D] = (u8)(u32)state->blue;
            ((u8 *)effect)[0x2E] = (u8)(u32)state->alpha;
        }
    }
}
typedef struct SightTwinPayload {
    u8 *owner;
    f32 value_04;
    f32 value_08;
    u8 flags;
    u8 selector;
    u8 reserved_0E[0x4A];
} SightTwinPayload;

typedef struct SightTwinSpawn {
    f32 x, y, z, value_0C;
    u8 kind;
    u8 reserved_11;
    s16 lifetime;
    u16 flags;
    s16 value_16;
    s16 value_18;
    u8 value_1A, red, green, blue;
    u8 value_1E, value_1F, value_20, value_21, value_22, value_23;
    s32 value_24;
    u32 value_28;
    s32 value_2C, value_30, value_34, value_38, value_3C;
    u8 value_40, value_41;
    u8 reserved_42[2];
    u8 value_44;
    u8 reserved_45[3];
    f32 value_48, value_4C, value_50, value_54;
} SightTwinSpawn;

extern f32 D_800AAEC4;
extern f32 D_800AAEC8;
extern f32 D_800AAECC;
extern f32 D_800AAED0;

void func_151CC524(s32 arg0, u8 arg1, u8 arg2, u8 arg3,
                   u8 arg4, u8 arg5) {
    SightTwinSpawn spawn;
    void *object;
    SightTwinPayload payload;

    payload.value_04 = 0.0f;
    payload.selector = 0;
    payload.flags = 0;
    spawn.value_50 = 0.0f;
    spawn.value_54 = 0.0f;
    payload.owner = (u8 *)arg0;
    spawn.lifetime = 300;
    payload.value_08 = 130.0f;
    spawn.flags = ((arg4 != 0) ? 0x40 : 0) | 0x200 | 0x100 | 0x80 | 0x10 |
                  (1 << (((SightESAView *)arg0)->player + 11));
    spawn.value_16 = 1;
    spawn.value_18 = 255;
    spawn.value_1A = 7;
    spawn.red = arg1;
    spawn.green = arg2;
    spawn.blue = arg3;
    spawn.value_1E = 0x82;
    spawn.value_1F = 255;
    spawn.value_20 = 255;
    spawn.value_21 = 255;
    spawn.value_22 = 255;
    spawn.value_23 = 255;
    spawn.value_24 = 0;
    spawn.value_28 = 0x200004;
    spawn.value_2C = 0x1F0601;
    spawn.value_30 = 8;
    spawn.value_34 = 0x44;
    spawn.value_38 = 0x80;
    spawn.value_3C = 0x20;
    spawn.value_40 = 0;
    spawn.value_41 = 10;
    spawn.value_44 = ((SightESAView *)arg0)->player;
    spawn.kind = 0x9A;
    spawn.x = 0.0f;
    spawn.value_48 = D_800AAEC4;
    spawn.value_4C = 1.0f;
    spawn.z = 28.0f;
    spawn.value_0C = D_800AAEC8;
    spawn.y = -37.0f;
    object = func_1515548C(&spawn, 9, 0, 0, 0x58, arg5, 1);
    if (object != 0) {
        func_10022EC0((u8 *)object + 0x70, &payload, 0x58);
    }
    spawn.kind = 0x9B;
    spawn.y = 0.0f;
    spawn.value_48 = 1.0f;
    spawn.value_4C = D_800AAECC;
    spawn.z = D_800AAED0;
    spawn.value_0C = 28.0f;
    spawn.x = -37.0f;
    object = func_1515548C(&spawn, 9, 0, 0, 0x58, arg5, 1);
    if (object != 0) {
        func_10022EC0((u8 *)object + 0x70, &payload, 0x58);
    }
}
extern f32 D_800AAED4;
extern f32 D_800AAED8;

s32 func_151CC77C(void *effect) {
    u8 *temp_a3;
    u8 *temp_v0;
    u8 *temp_v1;
    void *saved_arg0; // FAKE: parameter copy used for the object accesses; arg0 directly changes register allocation
    f32 sp24;
    f32 sp20;
    f32 scaled;

    saved_arg0 = effect;
    temp_a3 = *(u8 **)((u8 *)effect + 0x70);
    temp_v1 = *(u8 **)(temp_a3 + 0x3D0);
    if (temp_v1 == 0) {
        return 0;
    }
    temp_v0 = *(u8 **)(temp_v1 + 0x31C);
    if (temp_v0 == 0) {
        return 0;
    }
    directionToYawPitch(temp_v0 + 0x130, &sp24, &sp20);
    if (*(u8 *)((u8 *)saved_arg0 + 0x20) == 0x9A) {
        scaled = -(sp24 * D_800AAED4 * 2560.0f);
        *(f32 *)((u8 *)saved_arg0 + 0x60) = 2.0f * scaled;
    } else {
        scaled = sp20 * D_800AAED8 * 2560.0f;
        *(f32 *)((u8 *)saved_arg0 + 0x64) = 2.0f * scaled;
    }
    return 1;
}
void func_151CC840(s32 arg0, u8 arg1, u8 arg2, u8 arg3, u8 arg4, u8 arg5) {
    SightTwinSpawn spawn;
    void *object;
    SightTwinPayload payload;

    payload.value_04 = 0.0f;
    payload.selector = 0;
    payload.flags = 0;
    payload.owner = (u8 *)arg0;
    spawn.lifetime = 300;
    payload.value_08 = 130.0f;
    spawn.flags = ((arg4 != 0) ? 0x40 : 0) | 0x10 | (1 << (((SightESAView *)arg0)->player + 11));
    spawn.value_16 = 1;
    spawn.value_18 = 255;
    spawn.value_1A = 7;
    spawn.red = arg1;
    spawn.green = arg2;
    spawn.blue = arg3;
    spawn.value_1E = 0xB4;
    spawn.value_1F = 255;
    spawn.value_20 = 255;
    spawn.value_21 = 255;
    spawn.value_22 = 255;
    spawn.value_23 = 255;
    spawn.value_24 = 0;
    spawn.value_28 = 0x200004;
    spawn.value_2C = 0x1F0601;
    spawn.value_30 = 8;
    spawn.value_34 = 0x44;
    spawn.value_38 = 0x80;
    spawn.value_3C = 0x20;
    spawn.value_40 = 0;
    spawn.value_41 = 10;
    spawn.x = 0.0f;
    spawn.y = 0.0f;
    spawn.value_44 = ((SightESAView *)arg0)->player;
    spawn.kind = 100;
    spawn.value_0C = 12.0f;
    spawn.z = 12.0f;
    object = func_1515548C(&spawn, 0, 0, 0, 0x58, arg5, 1);
    if (object != 0) {
        func_10022EC0((u8 *)object + 0x70, &payload, 0x58);
    }
    spawn.kind = 0x9D;
    spawn.flags &= ~6;
    spawn.flags |= 0; // ORIG: no-bit corner case; its hidden temps give andi t6 at 0x151CC9EC
    spawn.value_0C = 7.0f;
    spawn.z = 7.0f;
    spawn.x = 55.0f;
    spawn.y = 0.0f;
    object = func_1515548C(&spawn, 0, 0, 0, 0x58, arg5, 1);
    if (object != 0) {
        func_10022EC0((u8 *)object + 0x70, &payload, 0x58);
    }
    spawn.flags &= ~6;
    spawn.flags |= 2;
    spawn.x = -55.0f;
    spawn.y = 0.0f;
    object = func_1515548C(&spawn, 0, 0, 0, 0x58, arg5, 1);
    if (object != 0) {
        func_10022EC0((u8 *)object + 0x70, &payload, 0x58);
    }
    spawn.kind = 0x9C;
    spawn.flags &= ~6;
    spawn.flags |= 4;
    spawn.x = 0.0f;
    spawn.y = 55.0f;
    object = func_1515548C(&spawn, 0, 0, 0, 0x58, arg5, 1);
    if (object != 0) {
        func_10022EC0((u8 *)object + 0x70, &payload, 0x58);
    }
    spawn.flags &= ~6;
    spawn.flags |= 0; // ORIG: no-bit corner case; its hidden temps give andi t0 at 0x151CCB28
    spawn.x = 0.0f;
    spawn.y = -55.0f;
    object = func_1515548C(&spawn, 0, 0, 0, 0x58, arg5, 1);
    if (object != 0) {
        func_10022EC0((u8 *)object + 0x70, &payload, 0x58);
    }
    spawn.kind = 0x9E;
    spawn.flags |= 2;
    spawn.flags |= 4;
    spawn.value_0C = 6.0f;
    spawn.z = 6.0f;
    spawn.x = 44.0f;
    spawn.y = 44.0f;
    object = func_1515548C(&spawn, 0, 0, 0, 0x58, arg5, 1);
    if (object != 0) {
        func_10022EC0((u8 *)object + 0x70, &payload, 0x58);
    }
    spawn.flags &= ~6;
    spawn.flags |= 4;
    spawn.x = -44.0f;
    spawn.y = 44.0f;
    object = func_1515548C(&spawn, 0, 0, 0, 0x58, arg5, 1);
    if (object != 0) {
        func_10022EC0((u8 *)object + 0x70, &payload, 0x58);
    }
    spawn.flags &= ~6;
    spawn.flags |= 0; // ORIG: no-bit corner case; its hidden temps give andi t7 at 0x151CCC60
    spawn.x = -44.0f;
    spawn.y = -44.0f;
    object = func_1515548C(&spawn, 0, 0, 0, 0x58, arg5, 1);
    if (object != 0) {
        func_10022EC0((u8 *)object + 0x70, &payload, 0x58);
    }
    spawn.flags &= ~6;
    spawn.flags |= 2;
    spawn.x = 44.0f;
    spawn.y = -44.0f;
    object = func_1515548C(&spawn, 0, 0, 0, 0x58, arg5, 1);
    if (object != 0) {
        func_10022EC0((u8 *)object + 0x70, &payload, 0x58);
    }
}
typedef struct SightEffectPayload {
    void *owner;
    f32 zero;
    f32 scale;
    u8 bytes[2];
    u8 pad[0x4E];
} SightEffectPayload;

typedef struct SightEffectSpawn {
    f32 x;
    f32 y;
    f32 width;
    f32 height;
    u8 type;
    u8 pad11;
    s16 angle;
    s16 flags;
    s16 count;
    s16 color;
    u8 mode;
    u8 arg1;
    u8 arg2;
    u8 arg3;
    u8 time;
    u8 color0;
    u8 color1;
    u8 color2;
    u8 color3;
    u8 color4;
    s32 field24;
    s32 field28;
    s32 field2C;
    s32 field30;
    s32 field34;
    s32 field38;
    s32 field3C;
    u8 field40;
    u8 field41;
    u8 pad42[2];
    u8 field44;
    u8 pad45[3];
} SightEffectSpawn;

void *func_10022EC0(void *, const void *, u32);

void func_151CCD1C(void *arg0, u8 arg1, u8 arg2, u8 arg3) {
    SightTwinSpawn spawn;
    void *object;
    SightTwinPayload payload;

    payload.value_04 = 0.0f;
    payload.selector = 0;
    payload.flags = 0;
    payload.owner = (u8 *)arg0;
    spawn.lifetime = 0x12C;
    payload.value_08 = 130.0f;
    spawn.flags = (1 << (*(u8 *)((u8 *)arg0 + 0x23D) + 0xB)) | 0x50;
    spawn.value_16 = 1;
    spawn.value_18 = 0xFF;
    spawn.value_1A = 7;
    spawn.red = arg1;
    spawn.green = arg2;
    spawn.blue = arg3;
    spawn.value_1E = 0xB4;
    spawn.value_1F = 0xFF;
    spawn.value_20 = 0xFF;
    spawn.value_21 = 0xFF;
    spawn.value_22 = 0xFF;
    spawn.value_23 = 0xFF;
    spawn.value_24 = 0;
    spawn.value_28 = 0x200004;
    spawn.value_2C = 0x1F0601;
    spawn.value_30 = 8;
    spawn.value_34 = 0x44;
    spawn.value_38 = 0x80;
    spawn.value_3C = 0x20;
    spawn.value_40 = 0;
    spawn.value_41 = 0xA;
    spawn.x = 0.0f;
    spawn.y = 0.0f;
    spawn.value_44 = *(u8 *)((u8 *)arg0 + 0x23D);
    spawn.kind = 0xB4;
    spawn.z = 65.0f;
    spawn.value_0C = 65.0f;
    object = func_1515548C(&spawn, 0, 0, 0, 0x58, 0xFF, 1);
    if (object != 0) {
        func_10022EC0((u8 *)object + 0x70, &payload, 0x58);
    }
}
typedef struct SightSpawnOwner {
    u8 pad0[0x23D];
    u8 type;
} SightSpawnOwner;


void func_151CCE94(SightSpawnOwner *arg0) {
    void *object;
    SightSpawnOwner *owner;

    if (multiplayerActive != 0) {
        owner = arg0;
        object = func_151A4FD0(0, 0, 0, 0xFF, 0, arg0->type, 1, 4);
        if (object != 0) {
            func_10022EC0((u8 *)object + 0x20, &owner, sizeof(owner));
        }
    }
}
typedef struct SightPanelColors {
    u8 values[4];
} SightPanelColors;

typedef struct SightPanelPayload {
    u8 *owner;
    f32 alpha;
    f32 targetAlpha;
    u8 mode;
    u8 side;
    u8 padE[0xA];
    f32 start;
    f32 unk1C;
    f32 scale;
    u8 pad24[0x30];
    s8 unk54;
    u8 pad55[3];
} SightPanelPayload;

typedef struct SightPanelSpawn {
    f32 x;
    f32 y;
    f32 width;
    f32 height;
    u8 type;
    u8 pad11;
    s16 angle;
    u16 flags;
    s16 count;
    s16 color;
    u8 mode;
    u8 arg1;
    u8 arg2;
    u8 arg3;
    u8 time;
    u8 color0;
    u8 color1;
    u8 color2;
    u8 color3;
    u8 color4;
    s32 field24;
    s32 field28;
    s32 field2C;
    s32 field30;
    s32 field34;
    s32 field38;
    s32 field3C;
    u8 field40;
    u8 field41;
    u8 pad42[2];
    u8 field44;
    u8 pad45[3];
    f32 field48;
    f32 field4C;
    f32 field50;
    f32 field54;
} SightPanelSpawn;

extern SightPanelColors D_8008FC28;
extern f32 D_800AAD8C[];
extern f32 D_800AADB4[];

void sightPanelSpawn(s32 arg0, u8 arg1, s8 arg2, u8 arg3) {
    SightPanelSpawn spawn;
    void *object;
    SightPanelPayload payload;
    s32 mode;
    SightPanelColors colors;
    u8 side;
    u8 slot;
    s32 bits; // FAKE: one local reused for the spawn flags and the per-side bit

    payload.unk1C = 0.0f;
    payload.owner = (u8 *)arg0;
    payload.alpha = 0.0f;
    payload.start = D_800AAD8C[maxPlayerIndex == 1];
    payload.scale = D_800AADB4[maxPlayerIndex == 1];
    payload.targetAlpha = 130.0f;
    if (arg2 == -1) {
        mode = 0;
    } else {
        mode = 4;
    }
    payload.mode = mode;
    payload.unk54 = arg2;
    spawn.angle = 300;
    if (arg1) {
        bits = 0x40;
    } else {
        bits = 0;
    }
    spawn.flags = bits | 0x20 | 0x10;
    spawn.count = 1;
    spawn.color = 255;
    spawn.mode = 7;
    spawn.arg1 = 255;
    spawn.arg2 = 255;
    spawn.arg3 = 255;
    spawn.time = 255;
    spawn.color0 = 255;
    spawn.color1 = 255;
    spawn.color2 = 255;
    spawn.color3 = 255;
    spawn.color4 = 255;
    spawn.field24 = 0;
    spawn.field28 = 0x200004;
    spawn.field2C = 0x1F0601;
    spawn.field30 = 8;
    spawn.field34 = 0x13;
    spawn.field38 = 0x80;
    spawn.field3C = 0x20;
    spawn.field40 = 0;
    spawn.field41 = 0;
    spawn.field44 = ((u8 *)arg0)[0x23D];
    spawn.field48 = 1.0f;
    spawn.field4C = 1.0f;
    spawn.field50 = 0.0f;
    spawn.field54 = 0.0f;
    spawn.width = 35.75f;
    spawn.height = 16.0f;
    for (side = 0; side < 2; side++) {
        colors = D_8008FC28; // FAKE: per-iteration copy of the colour table; reading D_8008FC28 directly gives fdiff 1
        if (side) {
            spawn.y = 92.0f;
        } else {
            spawn.y = -90.0f;
        }
        if (side) {
            bits = 4;
        } else {
            bits = 0;
        }
        spawn.flags |= bits;
        if (side) {
            payload.side = 5;
        } else {
            payload.side = 4;
        }
        for (slot = 0; slot < 4; slot++) {
            spawn.x = slot * 71.5f + 35.75f - 143.0f;
            spawn.type = colors.values[slot];
            object = func_1515548C(&spawn, 0xB, 0, 0, 0x58, arg3, 1);
            if (object != NULL) {
                func_10022EC0((u8 *)object + 0x70, &payload, 0x58);
            }
        }
    }
}
f32 sightZoomLevel(void *);                          /* extern */

typedef struct SightUpdateFields {
    u8 pad0[0xD];
    u8 mode;
    u8 padE[0xA];
    f32 start;
    u8 pad1C[4];
    f32 scale;
} SightUpdateFields;

void sightPanelUpdate(u8 *arg0) {
    SightUpdateFields *state = (SightUpdateFields *)(arg0 + 0x70);
    f32 current;
    f32 offset;

    current = sightZoomLevel(arg0);
    offset = (1.0f - (current - state->start) * state->scale) * 75.0f;
    if (state->mode == 5) {
        *(f32 *)(arg0 + 0x14) = 92.0f + offset;
    } else if (state->mode == 4) {
        *(f32 *)(arg0 + 0x14) = -92.0f - offset;
    }
}
