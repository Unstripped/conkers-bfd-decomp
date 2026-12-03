#include "types.h"
#include "game_functions.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>

/*
 * Reviewed source unit: src/game/game_204660.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_render_effect_lifecycles.md
 *
 * TODO: Implement these source-unit functions:
 * - func_151D7CD0
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

void *func_10022EC0(void *, const void *, u32);

s32 func_151D71B0(s16 duration, u8 arg1, u8 selector, f32 threshold,
                  s32 extraSize, u8 arg5, s32 arg6) {
    void *result;
    struct {
        s32 field0;
        u8 field4;
        s8 field5;
        f32 vector8[3];
        f32 value14;
    } packet;

    packet.field0 = 0;
    packet.field5 = 0;
    packet.vector8[0] = 0.0f;
    packet.vector8[1] = 0.0f;
    packet.vector8[2] = 0.0f;
    packet.value14 = threshold;
    packet.field4 = selector;
    result = effectTimedCreate((s16)duration, -1, 0x42, -1,
                            (s32)arg1, 0x36, extraSize + 0x18,
                            (s32)arg5, arg6);
    if (result != 0) {
        func_10022EC0((u8 *)result + 0x28, &packet, 0x18);
    }
    return (s32)result;
}
extern s32 (*D_8008FCA0[])(void *);
void func_151D7830(void *);
void func_151D77C8();

void func_151D7264(void *effect) {
    struct {
        s32 active;
        u8 pad4;
        u8 flags;
        u8 pad6[2];
        Vec3f position;
        f32 threshold;
    } *link;
    Vec3f previous;
    u8 flag;
    Vec3f delta;

    link = (void *)((u8 *)effect + 0x28);
    previous = link->position;
    flag = link->flags & 1;
    if (D_8008FCA0[*(u8 *)((u8 *)effect + 0x2C)](effect) == 0) {
        *(s16 *)((u8 *)effect + 0xE) = -1;
        *(u8 *)((u8 *)effect + 0xD) |= 1;
        return;
    }
    if (link->flags & 1) {
        if (flag != 0) {
            delta.x = link->position.x - previous.x;
            delta.y = link->position.y - previous.y;
            delta.z = link->position.z - previous.z;
            if (vec3Length(&delta) < link->threshold) {
                if (link->active == 0) {
                    func_151D7830(effect);
                }
            } else {
                func_151D77C8(effect);
            }
        } else {
            func_151D77C8(effect);
        }
    } else {
        func_151D77C8(effect);
    }
}
extern void (*D_8008FCA4[])(void *, s32, u8);

void func_151D73A8(void *effect, s32 payload, u8 message) {
    u8 *selector;

    selector = (u8 *)effect + 0x2C;
    if (D_8008FCA4[*selector] != 0) {
        D_8008FCA4[*selector](effect, payload, message);
    }
}
void func_151D77C8();

void func_151D7404() {
    func_151D77C8();
}

void func_151D7424(void *effect) {
    func_151D7404(effect);
    effectNodeDestroyWithViewBuffers(effect);
}

void func_151D7450(void *effect) {
    func_151D7404(effect);
    effectNodeFreeWithViewBuffers(effect);
}

void func_151D747C(void *actor) {
    struct {
        void *sp18;
        u8 sp1C;
    } sp;

    sp.sp18 = actor;
    sp.sp1C = *(u8 *)((u8 *)actor + 0x3B);
    func_151494E0(&sp, 0x3D);
}
void *func_10022EC0(void *, const void *, u32);
s32 func_151D71B0(s16, u8, u8, f32, s32, u8, s32);

typedef struct Game204660D74B0Packet {
    void *owner;
    u8 field34;
    u8 field35;
    s8 field36;
    u8 pad37;
} Game204660D74B0Packet;

void func_151D74B0(void *actor, u8 mountIndex, s8 callbackIndex, u8 arg3, s32 arg4) {
    Game204660D74B0Packet packet;
    s32 timedEffect;

    packet.owner = actor;
    packet.field34 = *(u8 *)((u8 *)actor + 0x3B);
    packet.field35 = mountIndex;
    packet.field36 = callbackIndex;
    timedEffect = func_151D71B0(0x12C, 0, 0, 12.0f, 8, (s32)arg3, arg4);
    if (timedEffect != 0) {
        func_10022EC0((void *)(timedEffect + 0x40), &packet, 8);
    }
}
void func_15149514(s32, u8, s32, s32, s32);

void func_151D7538(void *effect, void *payload, u8 message) {
    u8 *link;

    link = (u8 *)effect + 0x40;
    if (message == 0x3D) {
        if (*(s32 *)link == *(s32 *)payload) {
            goto hit;
        }
        if (link[4] == ((u8 *)payload)[4]) {
        hit:
            effectNodeDestroy(effect);
        }
    } else {
        func_15149514((s32) payload, message, (s32) link, (s32) (link + 4), (s32) effect);
    }
}
void matrixTransformOffset(f32 *, f32 *, s32);
extern s32 (*D_8008FCA8[])(void *);
extern f32 D_800AB280[];
extern u8 D_800AB2D4[];

typedef struct {
    u8 *object;
    u8 unk4;
    u8 unk5;
    s8 unk6;
    u8 pad7;
} Game204660LinkPacket;

typedef struct {
    u8 pad0[5];
    u8 flags;
    u8 pad6[2];
    f32 vector[3];
} Game204660FlagLink;

s32 func_151D75C4(void *effect) {
    Game204660LinkPacket *packet;
    u8 *object;
    Game204660FlagLink *link;

    link = (Game204660FlagLink *)((u8 *)effect + 0x28);
    packet = (Game204660LinkPacket *)((u8 *)effect + 0x40);
    object = packet->object;
    if (*(s32 *)object == 0 || packet->unk4 != object[0x3B]) {
        return 0;
    }
    if ((*(s32 *)(object + 0x1D4)) == 0) {
        link->flags &= ~1;
        return 1;
    }
    if (*(u8 **)(object + 0x31C) != 0 &&
        (*(u8 **)(object + 0x31C))[0x197] != 0 &&
        *(s32 *)(object + 0x318) != 0) {
        link->flags &= ~1;
        return 1;
    }
    if (object[7] != 0xFF) {
        link->flags &= ~1;
        return 1;
    }
    matrixTransformOffset((f32 *)((u8 *)D_800AB280 + packet->unk5 * 0xC), link->vector,
                  (*(s32 *)(object + 0x1D4)) + (D_800AB2D4[packet->unk5] << 6));
    link->flags |= 1;
    if (packet->unk6 != -1) {
        return D_8008FCA8[packet->unk6](effect);
    }
    return 1;
}
s32 func_151D7724(u8 *effect) {
    u8 *state = effect + 0x28;
    u8 *owner = *(u8 **)(effect + 0x40);

    if ((*(s32 *)(owner + 0x94) & 2) || (*(u16 *)(owner + 0x84) == 4) ||
        (*(u16 *)(owner + 0x84) == 0xA) || (*(u16 *)(owner + 0x84) == 0xC)) {
        state[5] &= ~1;
    }
    return 1;
}
s32 func_151D7770(void *effect) {
    u8 *actor;
    u8 *link;

    actor = (void *)(*(void **)((u8 *)effect + 0x40));
    link = (void *)((u8 *)effect + 0x28);
    if (*(u16 *)((u8 *)actor + 0x84) == 0) {
        link[5] &= ~1;
    }
    return 1;
}
s32 func_151D779C(void *effect) {
    u8 *actor;
    u8 *link;
    u8 unused;

    actor = (void *)(*(void **)((u8 *)effect + 0x40));
    link = (void *)((u8 *)effect + 0x28);
    if (*(u8 *)((u8 *)actor + 0xAD) != 0) {
        link[5] &= ~1;
    }
    return 1;
}
typedef struct Game204660ActorState {
    s32 active;
} Game204660ActorState;

typedef struct Game204660Actor {
    u8 pad0[0x1C];
    s16 timer;
    u16 flags;
    u8 pad20[0x10];
    s8 mode;
    u8 pad31[0x67];
    Game204660ActorState * volatile state;
} Game204660Actor;

typedef struct Game204660ActorContext {
    u8 pad0[0x28];
    Game204660Actor *actor;
} Game204660ActorContext;

void func_151D77C8(Game204660ActorContext *effect) {
    Game204660ActorState *state;
    Game204660Actor **actorRef;
    s32 timer;

    actorRef = &effect->actor;
    if (*actorRef != 0) {
        timer = 0x14;
        state = (*actorRef)->state;
        (*actorRef)->mode = 0;
        (*actorRef)->flags &= 0xFFFD;
        (*actorRef)->flags |= 8;
        (*actorRef)->flags |= 1;
        (*actorRef)->timer = timer;
        state->active = 0;
        *actorRef = 0;
    }
}
void *func_15147A80(void *, void *, s32, s32, s32, s32, s32, s32, s32, u8, s32);

typedef struct Game204660Spawn {
    Vec3i position;
    s16 fieldC;
    s16 fieldE;
    s32 field10;
    u8 field14;
    u8 field15;
    u8 pad16[2];
    s32 field18;
} Game204660Spawn;

typedef struct Game204660Link {
    void *owner;
    Vec3i position;
    f32 offset[3];
} Game204660Link;

void func_151D7830(void *effect) {
    void *result;
    struct {
        Game204660Spawn spawn;
        Game204660Link link;
    } locals;
    Vec3i *source;

    locals.link.owner = effect;
    source = (Vec3i *)((u8 *)effect + 0x30);
    locals.link.position = *source;
    locals.link.offset[0] = 0.0f;
    locals.link.offset[1] = 0.0f;
    locals.link.offset[2] = 0.0f;
    locals.spawn.field15 = 0x19;
    locals.spawn.position = *source;
    locals.spawn.fieldC = 0x12C;
    locals.spawn.fieldE = 0x76;
    locals.spawn.field10 = 0x12;
    locals.spawn.field14 = 4;
    locals.spawn.field18 = 0;
    result = func_15147A80(&locals.spawn, (void *)0x20, 0x1C, 0xD,
                           0x10, 0x10, 0, 0, 0,
                           *(u8 *)((u8 *)effect + 0xC),
                           *(u8 *)((u8 *)effect + 1));
    if (result != 0) {
        source = *(Vec3i **)((u8 *)result + 0x98);
        func_10022EC0(source, &locals.link, 0x1C);
        *(void **)((u8 *)effect + 0x28) = result;
    }
}
extern f32 frameDelta;
void func_151D8718(void *, f32 *, f32);

s32 func_151D792C(void *effect) {
    u8 *points;

    points = *(u8 **)((u8 *)effect + 0x94);
    if ((*(s8 *)((u8 *)effect + 0x2C) < 2) &&
        (*(u16 *)((u8 *)effect + 0x1E) & 8)) {
        return 0;
    } else {
        s32 index = *(s8 *)((u8 *)effect + 0x2E);

        while (index != *(s8 *)((u8 *)effect + 0x2D)) {
            u8 *point;

            index--;
            if (index < 0) {
                index = *(u8 *)((u8 *)effect + 0x25) - 1;
            }
            point = points + (index * 0x1C);
            func_151D8718(point, (f32 *)(point + 0xC), frameDelta);
        }
    }
    if (*(s8 *)((u8 *)effect + 0x2C) > 0) {
        *(Vec3i *)((u8 *)effect + 0x54) =
            *(Vec3i *)((u8 (*)[0x1C])points)[*(s8 *)((u8 *)effect + 0x2D)];
    } else {
        *(f32 *)((u8 *)effect + 0x54) = 0.0f;
        *(f32 *)((u8 *)effect + 0x58) = 0.0f;
        *(f32 *)((u8 *)effect + 0x5C) = 0.0f;
    }
    return 1;
}
typedef struct Game204660TrailOwner {
    u8 unknown0[0x2D];
    u8 flags;
    u8 unknown2E[2];
    Vec3f position;
} Game204660TrailOwner;

typedef struct Game204660TrailState {
    Game204660TrailOwner *owner;
    Vec3f previous;
    f32 time;
    f32 phase;
    f32 scroll;
} Game204660TrailState;

typedef struct Game204660TrailPoint {
    Vec3f position;
    f32 velocity;
    f32 value10;
    u8 active;
    u8 unknown15[3];
    f32 value18;
} Game204660TrailPoint;

typedef struct Game204660Trail {
    u8 unknown0[0x10];
    Vec3f position;
    u8 unknown1C[9];
    u8 capacity;
    u8 unknown26[6];
    s8 count;
    s8 start;
    s8 end;
    u8 unknown2F[0x65];
    Game204660TrailPoint *points;
    Game204660TrailState *state;
} Game204660Trail;

s32 func_151D7A38(Game204660Trail *trail) {
    Game204660TrailState *state;
    Game204660TrailPoint *points;
    Vec3f endpoint;
    Game204660TrailOwner *owner;
    f32 phase;
    f32 reciprocal;
    f32 xDifference;
    f32 yDifference;
    f32 zDifference;
    f32 time;
    f32 timeStep;
    Vec3f position;
    f32 xStep;
    f32 yStep;
    f32 zStep;

    state = trail->state;
    points = trail->points;
    owner = state->owner;
    if (!(owner->flags & 1)) {
        return 0;
    }
    endpoint = owner->position;
    trail->position = endpoint;
    state->phase += 0.25f * frameDelta;
    phase = state->phase;
    if (phase > 1.0f) {
        reciprocal = 1.0f / phase;
        time = state->time + frameDelta;
        position = state->previous;
        xDifference = endpoint.x - state->previous.x;
        yDifference = endpoint.y - state->previous.y;
        zDifference = endpoint.z - state->previous.z;
        timeStep = time * reciprocal;
        xStep = xDifference * reciprocal;
        yStep = yDifference * reciprocal;
        zStep = zDifference * reciprocal;
        do {
            Game204660TrailPoint *point = &points[trail->end];
            point->position = position;
            point->velocity = 0.0f;
            point->value10 = 0.0f;
            point->active = 0;
            point->value18 = 0.0f;
            func_151D8718(point, &point->velocity, time);
            trail->end++;
            time -= timeStep;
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
            position.x += xStep;
            position.y += yStep;
            position.z += zStep;
            state->phase -= 1.0f;
        } while (state->phase > 1.0f);
        state->previous = position;
        state->time = time;
    }
    return 1;
}
f32 wrapFloatRange(f32, f32, f32);
extern f32 D_800AB2DC, D_800AB2E0, D_800AB2E4, D_800AB2E8;

s32 func_151D7CD0(Game204660Trail *trail) {
    f32 fraction;
    f32 reciprocal;
    f32 total;
    f32 measuredLength;
    f32 limit;
    Vec3f delta;
    f32 distance;
    f32 alpha;
    f32 unit;
    f32 fadeStart;
    f32 fadeSpan;
    f32 fadeDistance;
    f32 fadeScale;
    Vec3f *previous;
    Game204660TrailPoint *points;
    Game204660TrailState *state;
    s32 index;
    s32 walkIndex;
    s32 fadeIndex;

    unit = 1.0f;
    state = trail->state;
    points = trail->points;
    if (trail->count >= 2) {
        total = 0.0f;
        limit = 80.0f;
        index = trail->end;
        if (*(u16 *)((u8 *)trail + 0x1E) & 2) {
            previous = &trail->position;
        } else {
            index--;
            if (index < 0) {
                index = trail->capacity - 1;
            }
            previous = &points[index].position;
        }
        do {
            Game204660TrailPoint *point;

            index--;
            if (index < 0) {
                index = trail->capacity - 1;
            }
            point = &points[index];
            delta.x = point->position.x - previous->x;
            delta.y = point->position.y - previous->y;
            delta.z = point->position.z - previous->z;
            measuredLength = vec3Length(&delta);
            total += measuredLength;
            point->value10 = measuredLength;
            if (total > limit) {
                if (point->value10 != 0) {
                    reciprocal = unit / point->value10;
                    fraction = (total - limit) * reciprocal;
                    point->position.x -= delta.x * fraction;
                    point->position.y -= delta.y * fraction;
                    point->position.z -= delta.z * fraction;
                    point->value10 = point->value10 * (unit - fraction);
                }
                total = limit;
                while (index != trail->start) {
                    trail->start++;
                    if (trail->start == trail->capacity) {
                        trail->start = 0;
                    }
                    trail->count--;
                }
            }
            previous = &point->position;
        } while (index != trail->start);
    }
    if (trail->count >= 2) {
        state->scroll += -41.0f * frameDelta;
        state->scroll = wrapFloatRange(state->scroll, D_800AB2DC, -16384.0f);
        distance = 0.0f;
        walkIndex = trail->end;
        do {
            Game204660TrailPoint *point;

            walkIndex--;
            if (walkIndex < 0) {
                walkIndex = trail->capacity - 1;
            }
            point = &points[walkIndex];
            distance += point->value10;
            point->value18 = wrapFloatRange(state->scroll + distance * D_800AB2E0, D_800AB2E4, -16384.0f);
        } while (walkIndex != trail->start);
    }
    if (trail->count >= 2) {
        alpha = 60.0f;
        fadeDistance = 0.0f;
        fadeStart = total * D_800AB2E8;
        fadeIndex = trail->end;
        fadeSpan = total - fadeStart;
        fadeScale = unit / fadeSpan;
        do {
            Game204660TrailPoint *point;

            fadeIndex--;
            if (fadeIndex < 0) {
                fadeIndex = trail->capacity - 1;
            }
            point = &points[fadeIndex];
            if (fadeStart < fadeDistance) {
                f32 remainder = fadeDistance - fadeStart;

                if (fadeSpan < remainder) {
                    remainder = fadeSpan;
                }
                point->active = (fadeSpan - remainder) * fadeScale * alpha;
            } else {
                point->active = 60;
            }
            fadeDistance += point->value10;
        } while (fadeIndex != trail->start);
    }
    return 1;
}

typedef struct Game204660TrailVertex {
    s16 x, y, z;
    s16 flag;
    s16 s, t;
    u8 r, g, b, a;
} Game204660TrailVertex;

void doubleBufferAcquire(void *, s16, s32, void **, u8 *);
s32 effectGfxSetTexture(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
Gfx *effectGfxSetGeometryMode(Gfx *, s32, s32);
Gfx *effectGfxSetCombine(Gfx *, u8, u8 *);
Gfx *effectGfxSetOtherMode(Gfx *, s32, s32, u8 *);
extern u8 D_80090CD4[];
extern s32 renderModePresets[][2];
extern s32 textureLutMode;
extern f32 cameraAngleSine[];
extern f32 cameraAngleCosine[];

Gfx *func_151D80C4(Game204660Trail *trail, Gfx *gdl, s16 viewIndex) {
    Game204660TrailState *state;
    Vec3f next;
    Vec3f previous;
    s32 index;
    s32 last;
    Game204660TrailPoint *points;
    u8 flag;
    u8 previousAlpha;
    u8 alpha;
    f32 xOffset;
    f32 zOffset;
    f32 previousS;
    f32 s;
    u8 scale;
    Game204660TrailVertex *vtx;

    if (trail->count < 2) {
        return gdl;
    }
    points = trail->points;
    state = trail->state;
    doubleBufferAcquire((u8 *)trail + 0x84, viewIndex, (trail->capacity * 2 + 10) * sizeof(Game204660TrailVertex), (void **)&vtx, NULL);
    if (vtx == NULL) {
        return gdl;
    }
    flag = 1;
    gdl = (Gfx *)effectGfxSetTexture((s32)gdl, (s32)D_80090CD4, 0, 0, 0, 0, 0x1F, 0, 0, &flag, 0x3E);
    gdl = effectGfxSetGeometryMode(gdl, 0x200005, 0x1F0600);
    gdl = effectGfxSetCombine(gdl, 0x4C, &flag);
    gdl = effectGfxSetOtherMode(gdl, textureLutMode | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20, renderModePresets[1][0] | renderModePresets[1][1], &flag);
    if (*(u16 *)((u8 *)trail + 0x1E) & 2) {
        index = trail->end - 1;
        if (index < 0) {
            index = trail->capacity - 1;
        }
        previous = trail->position;
        previousAlpha = 0;
        previousS = *(f32 *)((u8 *)state + 0x18);
    } else {
        s32 cursor;

        cursor = trail->end - 1;
        if (cursor < 0) {
            cursor = trail->capacity - 1;
        }
        index = cursor - 1;
        if (index < 0) {
            index = trail->capacity - 1;
        }
        previous = points[cursor].position;
        previousAlpha = points[cursor].active;
        previousS = points[cursor].value18;
    }
    next = points[index].position;
    xOffset = cameraAngleCosine[viewIndex] * 5.5f;
    zOffset = cameraAngleSine[viewIndex] * 5.5f;
    alpha = points[index].active;
    s = points[index].value18;
    if (*(u16 *)((u8 *)trail + 0x1E) & 8) {
        scale = (u8)(*(s16 *)((u8 *)trail + 0x1C) * 12);
    } else {
        scale = 0xFF;
    }
    previousAlpha = (previousAlpha * scale) >> 8;
    vtx->x = previous.x + xOffset;
    vtx->y = previous.y;
    vtx->z = previous.z - zOffset;
    vtx->s = previousS;
    vtx->t = 0x800;
    vtx->r = 0xFF;
    vtx->g = 0xFF;
    vtx->b = 0xFF;
    vtx->a = previousAlpha;
    vtx->flag = 0;
    vtx++;
    vtx->x = previous.x - xOffset;
    vtx->y = previous.y;
    vtx->z = previous.z + zOffset;
    vtx->s = previousS;
    vtx->t = 0;
    vtx->r = 0xFF;
    vtx->g = 0xFF;
    vtx->b = 0xFF;
    vtx->a = previousAlpha;
    vtx->flag = 0;
    vtx++;
    do {
        alpha = (alpha * scale) >> 8;
        vtx->x = next.x + xOffset;
        vtx->y = next.y;
        vtx->z = next.z - zOffset;
        vtx->s = s;
        vtx->t = 0x800;
        vtx->r = 0xFF;
        vtx->g = 0xFF;
        vtx->b = 0xFF;
        vtx->a = alpha;
        vtx->flag = 0;
        vtx++;
        vtx->x = next.x - xOffset;
        vtx->y = next.y;
        vtx->z = next.z + zOffset;
        vtx->s = s;
        vtx->t = 0;
        vtx->r = 0xFF;
        vtx->g = 0xFF;
        vtx->b = 0xFF;
        vtx->a = alpha;
        vtx->flag = 0;
        vtx++;
        gSPVertex(gdl++, vtx - 4, 4, 0);
        gSP1Triangle(gdl++, 0, 1, 2, 0);
        gSP1Triangle(gdl++, 1, 3, 2, 0);
        if (s < previousS) {
            func_10022EC0(vtx, vtx - 2, 0x20);
            vtx[-2].s -= 0x8000;
            vtx++;
            vtx[-2].s -= 0x8000;
            vtx++;
        }
        last = index;
        index--;
        if (index < 0) {
            index = trail->capacity - 1;
        }
        next = points[index].position;
        alpha = points[index].active;
        previousS = points[last].value18;
        s = points[index].value18;
    } while (last != trail->start);
    return gdl;
}
extern f32 D_800AB2EC;
extern f32 D_800AB2F0;

void func_151D8718(void *point, f32 *velocity, f32 deltaTime) {
    f32 previousVelocity;

    previousVelocity = *velocity;
    *velocity += D_800AB2EC * deltaTime;
    *(f32 *)((u8 *)point + 4) = (f32) (*(f32 *)((u8 *)point + 4) + ((previousVelocity * deltaTime) + (D_800AB2F0 * (deltaTime * deltaTime))));
}
void func_151D8764(void *effect) {
    void **link = *(void ***)((u8 *)effect + 0x98);
    void *leaf = *link;

    if (leaf) {
        *(s32 *)((u8 *)leaf + 0x28) = 0;
    }
}
/* Call context: func_151D8764: unique active project prototype */
void func_151D8780(void *effect) {
    func_151D8764(effect);
    func_151478F4(effect);
}
/* Call context: func_151D8764: unique active project prototype */
void func_151D87AC(void *effect) {
    func_151D8764(effect);
    func_15147928(effect);
}
