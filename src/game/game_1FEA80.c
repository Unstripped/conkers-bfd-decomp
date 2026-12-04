#include "types.h"
#include "game_functions.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>

/*
 * Reviewed source unit: src/game/game_1FEA80.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_recovered_pointer_helper_groups_final.md
 *
 * TODO: Implement these source-unit functions:
 * - func_151D15D0
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct Game1FEA80Vec2 {
    f32 x, z;
} Game1FEA80Vec2;

typedef struct Game1FEA80OwnerPacket {
    u8 *object;
    u8 objectType;
    u8 pad5[3];
    s32 spawned;
    Vec3f previousPosition;
    Vec3f currentPosition;
    Vec3f delta;
    f32 speed;
} Game1FEA80OwnerPacket;

typedef struct Game1FEA80Owner {
    u8 pad0[0x28];
    Game1FEA80OwnerPacket packet;
} Game1FEA80Owner;

typedef struct {
    Game1FEA80Owner *owner;
    f32 u;
    u8 alpha;
    u8 pad09[3];
    f32 limit;
    f32 widthBase;
    f32 widthScale;
    f32 alphaScale;
    f32 ownerScale;
} Game1FEA80TrailState;

typedef struct {
    Vec3f position;
    f32 length;
    f32 inverseLength;
    u8 alpha;
    u8 pad15[3];
    f32 u;
    f32 width;
    Game1FEA80Vec2 normal;
} Game1FEA80TrailPoint;

typedef struct Game1FEA80TrailActor {
    u8 pad00[0x10];
    Vec3f position;
    s16 field1C;
    u16 flags;
    u8 pad20[5];
    u8 capacity;
    u8 pad26[6];
    s8 count;
    s8 head;
    s8 tail;
    u8 pad2F[0x55];
    u8 buffers[0x10];
    Game1FEA80TrailPoint *points;
    Game1FEA80TrailState *state;
} Game1FEA80TrailActor;

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
extern f32 D_800AB0A8, D_800AB0AC;
extern s32 frameTicks;

s32 func_151D15D0(Game1FEA80TrailActor *actor) {
    Game1FEA80TrailState *state;
    Game1FEA80TrailPoint *points;
    Game1FEA80Owner *ownerBase;
    Game1FEA80TrailPoint *middle;
    Game1FEA80TrailPoint *current;
    f32 length;
    Game1FEA80OwnerPacket *owner;
    Game1FEA80TrailPoint *older;
    f32 previousInverse;
    Game1FEA80Vec2 nextDirection;
    Game1FEA80Vec2 previousDirection;
    s16 index, previous;
    f32 currentInverse;
    Game1FEA80Vec2 normal;
    f32 lengthSquared;

    state = actor->state;
    points = actor->points;
    ownerBase = state->owner;
    owner = &ownerBase->packet;
    if (frameTicks > 0) {
        actor->position = owner->currentPosition;
        actor->flags |= 4;
        {
            f32 wrapFloatRange(f32, f32, f32);

            current = points + actor->tail;
            current->position = actor->position;
            current->length = owner->speed;
            length = sqrtf(owner->delta.x * owner->delta.x +
                           owner->delta.z * owner->delta.z);
            if (length == 0) {
                current->inverseLength = 1.0f;
            } else {
                current->inverseLength = 1.0f / length;
            }
            current->width = 100.0f;
            current->u = state->u;
            current->alpha = 255;
            state->u += current->length * D_800AB0A8;
            state->u = wrapFloatRange(state->u, 8192.0f, 0);
            if (length != 0.0f) {
                currentInverse = current->inverseLength;
                current->normal.x = -owner->delta.z * currentInverse;
                current->normal.z = owner->delta.x * currentInverse;
            } else {
                current->normal.x = 0;
                current->normal.z = 0;
            }
        }
        actor->tail++;
        if (actor->tail == actor->capacity) actor->tail = 0;
        actor->count++;
        if (actor->tail == actor->head) {
            actor->head++;
            if (actor->head == actor->capacity) actor->head = 0;
            actor->count--;
        }
        if (actor->count >= 3) {
            index = actor->tail - 1;
            if (index < 0) index = actor->capacity - 1;
            index--;
            if (index < 0) index = actor->capacity - 1;
            previous = index - 1;
            if (previous < 0) previous = actor->capacity - 1;
            if (current->length != 0.0f) {
                middle = points + index;
                if (middle->length != 0.0f) {
                    older = points + previous;
                    currentInverse = current->inverseLength;
                    previousInverse = middle->inverseLength;
                    nextDirection.x = (current->position.x - middle->position.x) * currentInverse;
                    nextDirection.z = (current->position.z - middle->position.z) * currentInverse;
                    previousDirection.x = (older->position.x - middle->position.x) * previousInverse;
                    previousDirection.z = (older->position.z - middle->position.z) * previousInverse;
                    normal.x = -(nextDirection.z - previousDirection.z);
                    normal.z = nextDirection.x - previousDirection.x;
                    lengthSquared = normal.x * normal.x + normal.z * normal.z;
                    if (D_800AB0AC < lengthSquared) {
                        f32 inverse = 1.0f / sqrtf(lengthSquared);

                        normal.x *= inverse;
                        normal.z *= inverse;
                        middle->normal = normal;
                    } else {
                        middle->normal.x = 0;
                        middle->normal.z = 0;
                    }
                }
            }
        }
    }
    return 1;
}
s32 func_151D197C(Game1FEA80TrailActor *actor) {
    Game1FEA80TrailState *state;
    Game1FEA80TrailPoint *points;
    f32 total;
    f32 inverse;
    s32 count;

    state = actor->state;
    points = actor->points;
    if (state->owner != NULL) {
        u8 *model = state->owner->packet.object;

        state->ownerScale = *(f32 *)(model + 0x14C);
    }
    count = actor->count;
    if (count >= 2) {
        f32 limit;
        s32 index;
        s32 current;
        Game1FEA80TrailPoint *point;

        total = 0.0f;
        index = actor->tail - 1;
        if (index < 0) index = actor->capacity - 1;
        if (index != actor->head) {
            limit = state->limit;
            do {
                current = index;
                index--;
                if (index < 0) index = actor->capacity - 1;
                point = &points[current];
                total += point->length;
                if (limit < total) {
                    if (point->length != 0) {
                        Game1FEA80TrailPoint *next;
                        f32 ratio;
                        f32 nx, ny, nz;
                        f32 dx, dy, dz;

                        ratio = (total - limit) / point->length;
                        next = &points[index];
                        nx = next->position.x; ny = next->position.y; nz = next->position.z;
                        dx = nx - point->position.x; dy = ny - point->position.y; dz = nz - point->position.z;
                        next->position.x = nx - dx * ratio;
                        next->position.y = ny - dy * ratio;
                        next->position.z = nz - dz * ratio;
                        point->length *= 1.0f - ratio;
                    }
                    if (index != actor->head) {
                        do {
                            actor->head++;
                            if (actor->head == actor->capacity) {
                                actor->head = 0;
                            }
                            actor->count--;
                        } while (index != actor->head);
                    }
                    limit = state->limit;
                    total = limit;
                }
            } while (index != actor->head);
            count = actor->count;
        }
        inverse = total != 0 ? 1.0f / total : 0.0f;
    }
    if (count >= 2) {
        f32 remaining;
        f32 widthFactor;
        f32 alphaFactor;
        s32 index;

        index = actor->tail;
        remaining = total;
        widthFactor = state->widthScale * state->ownerScale * inverse;
        alphaFactor = state->alphaScale * inverse;
        do {
            Game1FEA80TrailPoint *point;

            index--;
            if (index < 0) index = actor->capacity - 1;
            point = &points[index];
            point->width = state->widthBase * state->ownerScale + remaining * widthFactor;
            point->alpha = remaining * alphaFactor;
            remaining -= point->length;
        } while (index != actor->head);
    }
    if ((actor->flags & 1) && (actor->flags & 8)) {
        state->alpha = actor->field1C * 6;
    }
    return 1;
}
typedef struct Game1FEA80RibbonVertex {
    s16 x, y, z;
    s16 flag;
    s16 s, t;
    u8 r, g, b, a;
} Game1FEA80RibbonVertex;

void *func_10022EC0(void *, const void *, u32);
void doubleBufferAcquire(void *, s16, s32, void **, u8 *);
s32 effectGfxSetTexture(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
Gfx *effectGfxSetGeometryMode(Gfx *, s32, s32);
Gfx *effectGfxSetCombine(Gfx *, u8, u8 *);
Gfx *effectGfxSetOtherMode(Gfx *, s32, s32, u8 *);
extern u8 D_80091430[];
extern s32 renderModePresets[][2];
extern s32 textureLutMode;

Gfx *func_151D1C98(Game1FEA80TrailActor *actor, Gfx *gdl, s16 viewIndex) {
    Game1FEA80TrailState *state;
    Vec3f next;
    Vec3f first;
    Game1FEA80TrailPoint *points;
    s32 index;
    s32 previous;
    u8 flag;
    u8 nextAlpha;
    f32 firstX;
    f32 firstZ;
    f32 nextX;
    f32 nextZ;
    f32 firstTexture;
    f32 nextTexture;
    u8 firstAlpha;
    Game1FEA80RibbonVertex *vtx;

    if (actor->count < 2)
        return gdl;
    state = actor->state;
    points = actor->points;
    doubleBufferAcquire(actor->buffers, viewIndex, (actor->capacity * 2 + 10) * sizeof(Game1FEA80RibbonVertex), (void **)&vtx, NULL);
    if (vtx == NULL)
        return gdl;
    flag = 1;
    gdl = (Gfx *)effectGfxSetTexture((s32)gdl, (s32)D_80091430, 0, 0, 0, 0, 0xBC, 0, 0, &flag, 3);
    gdl = effectGfxSetGeometryMode(gdl, 0x220005, 0x1D0600);
    gdl = effectGfxSetCombine(gdl, 0x4C, &flag);
    gdl = effectGfxSetOtherMode(gdl, textureLutMode | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20, renderModePresets[1][0] | renderModePresets[1][1], &flag);
    previous = actor->tail - 1;
    if (previous < 0) {
        previous = actor->capacity - 1;
    }
    index = previous - 1;
    if (index < 0) {
        index = actor->capacity - 1;
    }
    first = points[previous].position;
    firstX = points[previous].width * points[previous].normal.x;
    firstZ = points[previous].width * points[previous].normal.z;
    firstAlpha = (points[previous].alpha * state->alpha) >> 8;
    firstTexture = points[previous].u;
    next = points[index].position;
    nextX = points[index].width * points[index].normal.x;
    nextZ = points[index].width * points[index].normal.z;
    nextAlpha = (points[index].alpha * state->alpha) >> 8;
    nextTexture = points[index].u;
    vtx->x = first.x + firstX;
    vtx->y = first.y;
    vtx->z = first.z + firstZ;
    vtx->a = firstAlpha;
    vtx->t = firstTexture;
    vtx->s = 0x7FF;
    vtx->flag = 0;
    vtx++;
    vtx->x = first.x - firstX;
    vtx->y = first.y;
    vtx->z = first.z - firstZ;
    vtx->a = firstAlpha;
    vtx->t = firstTexture;
    vtx->s = 0;
    vtx->flag = 0;
    vtx++;
    do {
        vtx->x = next.x + nextX;
        vtx->y = next.y;
        vtx->z = next.z + nextZ;
        vtx->a = nextAlpha;
        vtx->t = nextTexture;
        vtx->s = 0x7FF;
        vtx->flag = 0;
        vtx++;
        vtx->x = next.x - nextX;
        vtx->y = next.y;
        vtx->z = next.z - nextZ;
        vtx->a = nextAlpha;
        vtx->t = nextTexture;
        vtx->s = 0;
        vtx->flag = 0;
        vtx++;
        gSPVertex(gdl++, vtx - 4, 4, 0);
        gSP2Triangles(gdl++, 0, 1, 2, 0, 1, 3, 2, 0);
        if (firstTexture < nextTexture) {
            func_10022EC0(vtx, vtx - 2, 0x20);
            vtx[-2].t -= 0x2000;
            vtx++;
            vtx[-2].t -= 0x2000;
            vtx++;
        }
        previous = index;
        index--;
        if (index < 0) {
            index = actor->capacity - 1;
        }
        if (previous != actor->head) {
            next = points[index].position;
            nextX = points[index].width * points[index].normal.x;
            firstTexture = points[previous].u;
            nextZ = points[index].width * points[index].normal.z;
            nextTexture = points[index].u;
            nextAlpha = (points[index].alpha * state->alpha) >> 8;
        }
    } while (previous != actor->head);
    return gdl;
}
typedef struct Game1FEA80Leaf {
    u8 pad0[0x30];
    s32 field_30;
} Game1FEA80Leaf;

typedef struct Game1FEA80Object {
    u8 pad0[0x98];
    Game1FEA80Leaf **field_98;
} Game1FEA80Object;

void func_151D223C(Game1FEA80Object *arg0) {
    register Game1FEA80Leaf **link = arg0->field_98;
    register Game1FEA80Leaf *leaf = *link;

    if (leaf) {
        leaf->field_30 = 0;
    }
}
void func_151D2258(Game1FEA80Object *arg0) {
    func_151D223C(arg0);
    func_151478F4(arg0);
}
void func_151D2284(Game1FEA80Object *arg0) {
    func_151D223C(arg0);
    func_15147928(arg0);
}
