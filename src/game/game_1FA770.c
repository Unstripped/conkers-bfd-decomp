#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1FA770.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dense_pointer_families_continued.md
 *
 * TODO: Implement these source-unit functions:
 * - func_151CD4C0
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

void *func_10022EC0(void *, const void *, u32);

typedef struct Game1FA770Packet {
    void *field_0;
    s32 field_4;
    s32 field_8;
    s8 field_C;
    u8 padD[3];
} Game1FA770Packet;

s32 func_151CD2C0(void *arg0, u8 arg1, s32 arg2) {
    s32 result;
    Game1FA770Packet packet;

    packet.field_0 = arg0;
    packet.field_4 = *(s32 *)((u8 *)arg0 + 0x18);
    packet.field_8 = 0;
    packet.field_C = (s8) *(s32 *)((u8 *)arg0 + 0x1C);
    result = (s32)effectTimedCreate(0x12C, -1, -1, -1, 0, 0x1E, 0x10, (s32) arg1, arg2);
    if (result != 0) {
        func_10022EC0((void *)(result + 0x28), &packet, 0x10);
    }
    return result;
}
void func_151CD35C(s32 index) {
    s32 payload;

    if ((index >= 0) && (index < 4)) {
        payload = index;
        func_151494E0(&payload, 0x17);
    }
}
void func_151CD394(s32 index) {
    s32 payload;

    if ((index >= 0) && (index < 4)) {
        payload = index;
        func_151494E0(&payload, 0x18);
    }
}
typedef struct Game1FA770DispatchState {
    void *object;
    s32 id;
    void *handle;
    u8 field_C;
} Game1FA770DispatchState;

typedef struct Game1FA770DispatchOwner {
    u8 pad0;
    u8 field_1;
    u8 pad2[0xA];
    u8 field_C;
    u8 padD[0x1B];
    Game1FA770DispatchState state;
} Game1FA770DispatchOwner;

s32 func_151CD4C0(void *, u8, s32, u8, s32);
typedef struct Game1FA770Object Game1FA770Object;
void func_151CE47C(Game1FA770Object *);

void func_151CD3CC(Game1FA770DispatchOwner *effect, s32 *payload, u8 message) {
    s32 event = message;
    Game1FA770DispatchState *state = &effect->state;
    if (event == 0x17) {
        s32 id = state->id;

        if ((id == *payload) && (state->handle == 0)) {
            state->handle = (void *)func_151CD4C0(state->object, state->field_C, id, effect->field_C, effect->field_1);
            *(s8 *)((u8 *)state->object + 0x14) = 0;
        }
    } else if (event == 0x18) {
        if (state->id == *payload) {
            void *handle = state->handle;

            if (handle != 0) {
                func_151CE47C(handle);
            }
        }
    } else if ((event == 0x23) && (state->id == *payload)) {
        state->handle = 0;
        *(s8 *)((u8 *)state->object + 0x14) = 1;
    }
}
typedef struct Game1CD4C0Source {
    s16 x;
    s16 y;
    s16 z;
    s16 vertical;
    s16 delta;
} Game1CD4C0Source;

typedef struct Game1CD4C0Locals {
    f32 values[18];
    s32 id;
    u8 shade;
    u8 pad4D[3];
    f32 position[3];
    s16 duration;
    s16 count;
    s32 mode;
    u8 layer;
    s8 kind;
    u8 pad66[2];
    s32 zero;
} Game1CD4C0Locals;

void *func_15147A80(void *, void *, s32, s32, s32, s32, s32, s32, s32, u8, s32);
extern f32 D_800AAFB4;
extern f32 D_800AAFB8;
extern f32 D_800AAFBC;

s32 func_151CD4C0(void *arg0, u8 arg1, s32 arg2, u8 arg3,
                   s32 arg4) {
    Game1CD4C0Source *source;
    Game1CD4C0Locals locals;
    f32 vertical;

    source = arg0;
    vertical = (f32)source->vertical;
    locals.kind = 0x23;
    locals.position[0] = (f32)source->x;
    locals.position[1] = (f32)(source->y + source->delta);
    locals.position[2] = (f32)source->z;
    locals.duration = 0x12C;
    locals.count = 0x34;
    locals.mode = 0xB;
    locals.values[17] = (f32)source->y;
    locals.values[0] = vertical * 0.125f;
    locals.values[1] = vertical * 0.125f;
    locals.values[2] = 0.0f;
    locals.values[4] = D_800AAFB4;
    locals.values[3] = 0.0f;
    locals.values[5] = D_800AAFB8;
    locals.values[9] = vertical * 0.875f;
    locals.values[6] = locals.position[0];
    locals.values[7] = locals.position[2];
    locals.values[13] = locals.values[9];
    locals.values[10] = vertical * 0.0625f;
    locals.values[11] = 0.0f;
    locals.values[12] = D_800AAFBC;
    locals.values[16] = 0.0f;
    locals.id = arg2;
    locals.values[14] = -16384.0f;
    locals.values[15] = -16384.0f;
    locals.values[8] = 0.0f;
    locals.shade = arg1;
    locals.zero = 0;
    locals.layer = 7;
    arg0 = func_15147A80(locals.position, (void *)0x50, 0x1C,
                           9, 9, 9, 0, 0, 0, arg3, arg4);
    if (arg0 != 0) {
        func_10022EC0(*(void **)((u8 *)arg0 + 0x98), locals.values, 0x50);
    }
    return (s32)arg0;
}
typedef struct Game1FA770Particle {
    f32 x;
    f32 y;
    u8 pad08[4];
    f32 velocity;
    u8 pad10[0xC];
} Game1FA770Particle;

extern f32 frameDelta;

s32 func_151CD674(u8 *effect) {
    u8 *owner;
    Game1FA770Particle *particles;
    Game1FA770Particle *particle;
    s32 cursor;
    f32 velocity;
    f32 gravity;
    f32 acceleration;
    f32 step;
    f32 travel;
    f32 squared;

    owner = *(u8 **)(effect + 0x98);
    particles = *(Game1FA770Particle **)(effect + 0x94);
    if ((*(s8 *)(effect + 0x2C) < 2) && (*(u16 *)(effect + 0x1E) & 8)) {
        return 0;
    }
    cursor = *(s8 *)(effect + 0x2E);
    if (cursor != *(s8 *)(effect + 0x2D)) {
        gravity = -0.25500003f;
        acceleration = -0.12750001f;
        do {
            cursor--;
            if (cursor < 0) {
                cursor = effect[0x25] - 1;
            }
            particle = &particles[cursor];
            velocity = particle->velocity;
            step = frameDelta;
            travel = velocity * step;
            squared = step * step;
            particle->y = particle->y + (travel + acceleration * squared);
            particle->velocity = (f32)velocity + gravity * frameDelta;
            if (particle->y < *(f32 *)(owner + 0x44)) {
                if (cursor != *(s8 *)(effect + 0x2D)) {
                    do {
                        *(s8 *)(effect + 0x2D) += 1;
                        if (effect[0x25] == *(s8 *)(effect + 0x2D)) {
                            *(s8 *)(effect + 0x2D) = 0;
                        }
                        *(s8 *)(effect + 0x2C) -= 1;
                    } while (cursor != *(s8 *)(effect + 0x2D));
                }
                particles[*(s8 *)(effect + 0x2D)].y = *(f32 *)(owner + 0x44);
            }
        } while (cursor != *(s8 *)(effect + 0x2D));
    }
    *(Vec3i *)(effect + 0x54) = *(Vec3i *)(effect + 0x10);
    return 1;
}
/* Call context: func_15047D60: unique active project prototype */
f32 func_15047D60(f32);
f32 randomUnitFloat();                                /* extern */
f32 wrapAngle(f32);                             /* extern */

typedef struct D9LTrailXZ {
    f32 x;
    f32 z;
} D9LTrailXZ;

typedef struct D9LTrailState {
    f32 radiusX;
    f32 radiusZ;
    f32 angleX;
    f32 angleZ;
    f32 speedX;
    f32 speedZ;
    D9LTrailXZ position;
    f32 time;
    f32 widthBase;
    f32 widthRange;
    f32 widthAngle;
    f32 widthSpeed;
    f32 width;
    f32 previousT;
    f32 t;
    f32 pending;
    f32 floorY;
    s32 id;
    u8 texture;
} D9LTrailState;

typedef struct D9LTrailPoint {
    Vec3f position;
    f32 velocity;
    f32 width;
    s16 alpha;
    u8 pad16[2];
    f32 t;
} D9LTrailPoint;

typedef struct D9LTrail {
    u8 pad0[0x10];
    Vec3f position;
    u8 pad1C[2];
    u16 flags;
    u8 pad20[5];
    u8 capacity;
    u8 pad26[6];
    s8 count;
    s8 start;
    s8 end;
    u8 pad2F[0x55];
    void *buffer;
    u8 pad88[0xC];
    D9LTrailPoint *points;
    D9LTrailState *state;
} D9LTrail;

s32 func_151CD7BC(D9LTrail *trail) {
    D9LTrailState *state;
    D9LTrailPoint *points;
    f32 inv;
    f32 time;
    f32 timeStep;
    f32 dz;
    f32 dx;
    D9LTrailXZ position;
    f32 width;
    f32 t;
    f32 dWidth;
    D9LTrailPoint *point;
    f32 stepX;
    f32 dT;
    f32 stepZ;
    f32 stepWidth;
    f32 stepT;

    state = trail->state;
    points = trail->points;
    state->angleX += state->speedX * frameDelta;
    state->angleZ += state->speedZ * frameDelta;
    state->angleX = wrapAngle(state->angleX);
    state->angleZ = wrapAngle(state->angleZ);
    state->widthAngle += state->widthSpeed * frameDelta;
    state->widthAngle = wrapAngle(state->widthAngle);
    state->pending += 0.273013f * frameDelta;
    state->t += (10220.0f + randomUnitFloat() * 9434.0f) * 0.01f * frameDelta;
    while (state->t >= 16384.0f) {
        state->t -= 16384.0f;
    }
    if (state->pending > 1.0f) {
        inv = 1.0f / state->pending;
        time = state->time + frameDelta;
        timeStep = -(time * inv);
        position = state->position;
        dx = func_15047D60(state->angleX) * state->radiusX + trail->position.x - state->position.x;
        dz = func_15047D60(state->angleZ) * state->radiusZ + trail->position.z - state->position.z;
        dWidth = func_15047D60(state->widthAngle) * state->widthRange + state->widthBase - state->width;
        dT = state->t - state->previousT;
        width = state->width;
        t = state->t;
        if (state->pending > 1.0f) {
            stepX = dx * inv;
            stepZ = dz * inv;
            stepWidth = dWidth * inv;
            stepT = dT * inv;
            do {
                point = &points[trail->end];
                point->position.x = position.x;
                point->position.y = trail->position.y;
                point->position.z = position.z;
                point->velocity = -3.772f;
                point->width = width;
                point->alpha = 0xFF;
                point->t = t;
                point->position.y += point->velocity * frameDelta + -0.12750001f * (frameDelta * frameDelta);
                point->velocity += -0.25500003f * frameDelta;
                width += stepWidth;
                t += stepT;
                trail->end++;
                if (trail->end == trail->capacity) {
                    trail->end = 0;
                }
                trail->count++;
                if (trail->end == trail->start) {
                    trail->start++;
                    if (trail->start == trail->capacity) {
                        trail->start = 0;
                    }
                    trail->count--;
                }
                position.x += stepX;
                position.z += stepZ;
                time += timeStep;
                state->pending -= 1.0f;
            } while (state->pending > 1.0f);
        }
        state->position = position;
        state->width = width;
        state->previousT = t;
        state->time = time;
    }
    return 1;
}

f32 fabsf(f32);
#pragma intrinsic (fabsf)

s32 func_151CDB94(void *effect) {
    u8 *base;
    s32 prev;
    s32 i;
    u8 *first;
    u8 *entry;
    f32 span;
    f32 inv;
    f32 diff;
    f32 scale;
    f32 ratio;

    base = *(u8 **)((u8 *)effect + 0x94);
    if (*(s8 *)((u8 *)effect + 0x2C) <= 0) {
        return 1;
    }
    prev = *(s8 *)((u8 *)effect + 0x2E) - 1;
    if (prev < 0) {
        prev = *(u8 *)((u8 *)effect + 0x25) - 1;
    }
    first = *(s8 *)((u8 *)effect + 0x2D) * 0x1C + base;
    span = fabsf(*(f32 *)(prev * 0x1C + base + 4) - *(f32 *)(first + 4));
    if (span == 0.0f) {
        return 1;
    }
    inv = 1.0f / span;
    scale = inv * 10.0f;
    i = *(s8 *)((u8 *)effect + 0x2D);
    do {
        entry = i * 0x1C + base;
        diff = *(f32 *)(entry + 4) - *(f32 *)(first + 4);
        *(s16 *)(entry + 0x14) = 0xFF;
        if (diff < span * 0.19700001f) {
            ratio = inv * 5.076142f;
            *(s16 *)(entry + 0x14) = (u32)(diff * ratio * 255.0f) & 0xFF;
        } else if (span - span * 0.1f < diff) {
            *(s16 *)(entry + 0x14) = (u32)((span - diff) * scale * 255.0f) & 0xFF;
        }
        i++;
        if (i >= *(u8 *)((u8 *)effect + 0x25)) {
            i = 0;
        }
    } while (i != *(s8 *)((u8 *)effect + 0x2E));
    return 1;
}
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>

typedef struct D9LTrailVertex {
    s16 x, y, z;
    s16 flag;
    s16 s, t;
    u8 r, g, b, a;
} D9LTrailVertex;

void doubleBufferAcquire(void **, s16, s32, void **, u8 *);
s32 effectGfxSetTexture(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
Gfx *effectGfxSetCombine(Gfx *, u8, u8 *);
Gfx *effectGfxSetGeometryMode(Gfx *, s32, s32);
Gfx *effectGfxSetOtherMode(Gfx *, s32, s32, u8 *);
extern s32 D_800AAEE0[];
extern s32 effectTextureDescriptors[][3];
extern s32 renderModePresets[][2];
extern s32 textureLutMode;
extern f32 cameraAngleSine[];
extern f32 cameraAngleCosine[];

Gfx *func_151CDE20(D9LTrail *trail, Gfx *gdl, s16 viewIndex) {
    D9LTrailVertex *vtx;
    s32 index;
    s32 last;
    u8 flag;
    f32 xOffset;
    f32 zOffset;
    Vec3f next;
    Vec3f previous;
    D9LTrailState *state;
    D9LTrailPoint *points;

    if (trail->count >= 2) {
        doubleBufferAcquire(&trail->buffer, viewIndex, (trail->capacity * 2 + 10) * sizeof(D9LTrailVertex),
                            (void **)&vtx, NULL);
        if (vtx != NULL) {
            state = trail->state;
            points = trail->points;
            flag = 1;
            gdl = (Gfx *)effectGfxSetTexture((s32)gdl, (s32)effectTextureDescriptors[D_800AAEE0[state->texture]],
                                             0, 0, 0, 0, D_800AAEE0[state->texture], 0, 0, &flag, 3);
            gdl = effectGfxSetCombine(gdl, 0x4E, &flag);
            gdl = effectGfxSetGeometryMode(gdl, 0x200005, 0x1F0600);
            gdl = effectGfxSetOtherMode(gdl, textureLutMode | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20,
                                        renderModePresets[3][0] | renderModePresets[3][1], &flag);
            if (trail->flags & 2) {
                index = trail->end - 1;
                if (index < 0) {
                    index = trail->capacity - 1;
                }
                previous = trail->position;
                last = index;
            } else {
                last = trail->end - 1;
                if (last < 0) {
                    last = trail->capacity - 1;
                }
                index = last - 1;
                if (index < 0) {
                    index = trail->capacity - 1;
                }
                previous = points[last].position;
            }
            next = points[index].position;
            zOffset = cameraAngleSine[viewIndex] * points[last].width;
            xOffset = cameraAngleCosine[viewIndex] * points[last].width;
            vtx->x = previous.x + xOffset;
            vtx->y = previous.y;
            vtx->z = previous.z - zOffset;
            vtx->s = 0;
            vtx->t = points[last].t;
            vtx->r = 0xFF;
            vtx->g = 0xFF;
            vtx->b = 0xFF;
            vtx->a = points[last].alpha;
            vtx->flag = 0;
            vtx++;
            vtx->x = previous.x - xOffset;
            vtx->y = previous.y;
            vtx->z = previous.z + zOffset;
            vtx->s = 0x7FF;
            vtx->t = points[last].t;
            vtx->r = 0xFF;
            vtx->g = 0xFF;
            vtx->b = 0xFF;
            vtx->a = points[last].alpha;
            vtx->flag = 0;
            vtx++;
            do {
                zOffset = cameraAngleSine[viewIndex] * points[index].width;
                xOffset = cameraAngleCosine[viewIndex] * points[index].width;
                vtx->x = next.x + xOffset;
                vtx->y = next.y;
                vtx->z = next.z - zOffset;
                vtx->s = 0;
                vtx->t = points[index].t;
                vtx->r = 0xFF;
                vtx->g = 0xFF;
                vtx->b = 0xFF;
                vtx->a = points[index].alpha;
                vtx->flag = 0;
                vtx++;
                vtx->x = next.x - xOffset;
                vtx->y = next.y;
                vtx->z = next.z + zOffset;
                vtx->s = 0x7FF;
                vtx->t = points[index].t;
                vtx->r = 0xFF;
                vtx->g = 0xFF;
                vtx->b = 0xFF;
                vtx->a = points[index].alpha;
                vtx->flag = 0;
                vtx++;
                gSPVertex(gdl++, vtx - 4, 4, 0);
                gSP1Triangle(gdl++, 0, 1, 2, 0);
                gSP1Triangle(gdl++, 1, 3, 2, 0);
                if (points[last].t < points[index].t) {
                    func_10022EC0(vtx, vtx - 2, 0x20);
                    vtx[-2].t -= 0x4000;
                    vtx++;
                    vtx[-2].t -= 0x4000;
                    vtx++;
                }
                last = index;
                index--;
                if (index < 0) {
                    index = trail->capacity - 1;
                }
                previous = points[last].position;
                next = points[index].position;
            } while (last != trail->start);
        }
    }
    return gdl;
}
struct Game1FA770Object {
    u8 pad0[0x1E];
    volatile u16 flags;
    u8 pad20[0x10];
    s8 field_30;
};

void func_151CE47C(Game1FA770Object *effect) {
    effect->field_30 = 0;
    *(u16 *)&effect->flags &= 0xFFFD;
    effect->flags = *(u16 *)&effect->flags | 8;
}
void func_151CE49C(void *effect) {
    s32 payload;
    u8 *state;

    state = *(u8 **)((u8 *)effect + 0x98);
    payload = *(s32 *)(state + 0x48);
    func_151494E0(&payload, 0x23);
    func_151478F4(effect);
}
void func_151CE4DC(void *effect) {
    s32 payload;
    u8 *state;

    state = *(u8 **)((u8 *)effect + 0x98);
    payload = *(s32 *)(state + 0x48);
    func_151494E0(&payload, 0x23);
    func_15147928(effect);
}
void *func_151CE634(s32);
void func_1515C1A0(void *, void *, f32 *, f32 *);
s32 func_1505D024(void *, s32, u16, s32);

typedef struct {
    f32 position[3];
    u8 unkC[0x10];
} Game1FA770TrailPoint;

void func_151CE51C(void *actor, void *arg1) {
    f32 position[3];
    f32 radius;
    f32 height;
    u8 *obj;

    obj = func_151CE634(*(s32 *)((u8 *)arg1 + 0x18));
    if (obj != 0) {
        func_1515C1A0(actor, position, &radius, &height);
        if (*(u16 *)(obj + 0x1E) & 8) {
            f32 bottom;
            f32 level;

            bottom = position[1] - height;
            if (*(s8 *)(obj + 0x2C) > 0) {
                s32 index;
                Game1FA770TrailPoint *points;

                index = *(s8 *)(obj + 0x2E) - 1;
                if (index < 0) {
                    index = obj[0x25] - 1;
                }
                points = *(Game1FA770TrailPoint **)(obj + 0x94);
                level = points[index].position[1];
            } else {
                return;
            }
            if (bottom <= level) {
                func_1505D024(actor, 0x60019, 0, -1);
            }
        } else {
            f32 top;
            f32 level;

            top = position[1] + height;
            if (*(s8 *)(obj + 0x2C) > 0) {
                Game1FA770TrailPoint *points;

                points = *(Game1FA770TrailPoint **)(obj + 0x94);
                level = points[*(s8 *)(obj + 0x2D)].position[1];
            } else {
                return;
            }
            if (level <= top) {
                func_1505D024(actor, 0x60019, 0, -1);
            }
        }
    }
}
extern s32 D_800A5760[];
extern u8 effectListHeads[];

void *func_151CE634(s32 id) {
    u8 i;
    s32 j;
    u8 *node;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            for (node = ((u8 **)&effectListHeads[j * 0x1A0])[D_800A5760[i]]; node != 0; node = *(u8 **)(node + 8)) {
                if (*(s32 *)(node + 0x20) == 0xB) {
                    u8 *owner = *(u8 **)(node + 0x98);

                    if (id == *(s32 *)(owner + 0x48)) {
                        return node;
                    }
                }
            }
        }
    }
    return 0;
}
