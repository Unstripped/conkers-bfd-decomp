#include "types.h"
#include "game_functions.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>

/*
 * Reviewed source unit: src/game/game_1D4E00.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_model_owner_mode_cores.md
 *
 * TODO: Implement these source-unit functions:
 * - func_151A7950
 * - func_151A7A90
 * - func_151A8624
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

void *func_10022EC0(void *, const void *, u32);
void func_100226F0(void *, s32);

typedef struct Game1D4E00Colour { u8 bytes[4]; } Game1D4E00Colour;
typedef struct Game1D4E00Descriptor {
    s16 lifetime;
    s16 count;
    f32 field04;
    f32 field08;
    u8 timed;
    u8 pad0D[3];
    f32 field10;
    Game1D4E00Colour colour;
    f32 field18;
    u8 mode;
    s8 type;
    u8 pad1E[2];
    f32 field20[10];
    f32 field48;
    u8 field4C;
    u8 pad4D[3];
} Game1D4E00Descriptor;

typedef struct D5B2Trail {
    u8 pad0[0x10];
    Game1D4E00Descriptor desc; /* 0x10: copy of the 0x50-byte descriptor */
    f32 (*end)[6];      /* 0x60 */
    f32 (*points)[6];   /* 0x64 */
    f32 timer;          /* 0x68 */
    u8 buffers[0x10];   /* 0x6C */
    s32 size;           /* 0x7C */
    f32 data[1][6];     /* 0x80 */
} D5B2Trail;

void *func_151A7950(Game1D4E00Descriptor *desc, s32 extraSize, u8 arg2, s32 arg3) {
    D5B2Trail *trail;

    trail = func_15167A68(0x2D, arg3, desc->count * sizeof(f32[6]) + extraSize + 0x80, 1, arg2, 1);
    if (trail == 0) {
        return 0;
    }
    func_10022EC0(&trail->desc, desc, sizeof(Game1D4E00Descriptor));
    trail->points = trail->data;
    trail->end = trail->points + desc->count;
    trail->timer = 0.0f;
    trail->points[0][0] = 0.0f;
    trail->points[0][1] = 0.0f;
    trail->points[0][2] = 0.0f;
    trail->points[desc->count - 1][0] = 0.0f;
    trail->points[desc->count - 1][1] = 0.0f;
    trail->points[desc->count - 1][2] = 1.0f;
    func_100226F0(trail->buffers, 0x10);
    trail->size = (trail->desc.count << 6) + 0x140;
    return trail;
}
typedef struct {
    u8 pad0[0x64];
    f32 (*points)[6];
} Game1D4E00Curve;

f32 randomUnitFloat(void);
void func_151A8340(Game1D4E00Curve *, s16, s16, f32, s16);
void vec3Cross(void *, void *, void *);
extern s32 (*D_8008F940[])(Game1D4E00Curve *);
extern s32 (*D_8008F948[])(Game1D4E00Curve *);
extern f32 frameDelta;
extern s32 frameTicks;

#if 0 /* CONKER_DEFERRED_CANDIDATE func_151A7A90 CURRENT (1970) */
void effectNodeDestroy(s32);
void func_151A7A90(Game1D4E00Curve *arg0) {
    Game1D4E00Curve *countOwner;
    struct { u8 expired; } state;
    Vec3f cross;
    Vec3f axis;
    Vec3f delta;
    f32 (*point)[6];
    f32 x, y, z;
    s32 callbackIndex;

    countOwner = arg0;
    state.expired = 0;
    if (arg0->pad0[0x1C] & 1) {
        *(s16 *)((u8 *)arg0 + 0x10) -= frameTicks;
        if (*(s16 *)((u8 *)arg0 + 0x10) < 0) {
            state.expired = 1;
        }
    }
    callbackIndex = *(s8 *)((u8 *)arg0 + 0x2C);
    if (callbackIndex != -1 && state.expired == 0) {
        state.expired = D_8008F940[callbackIndex](arg0) == 0;
    }
    callbackIndex = *(s8 *)((u8 *)arg0 + 0x2D);
    if (callbackIndex != -1 && state.expired == 0) {
        state.expired = D_8008F948[callbackIndex](arg0) == 0;
    }
    if (state.expired == 0) {
        *(f32 *)((u8 *)arg0 + 0x68) -= frameDelta;
        if (*(f32 *)((u8 *)arg0 + 0x68) < 0.0f) {
            func_151A8340(arg0, 0, (s16)(*(s16 *)((u8 *)arg0 + 0x12) - 1),
                          *(f32 *)((u8 *)arg0 + 0x20), 100);
            *(f32 *)((u8 *)arg0 + 0x68) = randomUnitFloat() * *(f32 *)((u8 *)arg0 + 0x18) + *(f32 *)((u8 *)arg0 + 0x14);
        }
        if (arg0->pad0[0x1C] & 2) {
            delta.x = *(f32 *)((u8 *)arg0 + 0x3C) - *(f32 *)((u8 *)arg0 + 0x30);
            delta.y = *(f32 *)((u8 *)arg0 + 0x40) - *(f32 *)((u8 *)arg0 + 0x34);
            delta.z = *(f32 *)((u8 *)arg0 + 0x44) - *(f32 *)((u8 *)arg0 + 0x38);
            axis = *(Vec3f *)((u8 *)arg0 + 0x48);
            vec3Cross(&delta, &axis, &cross);
            cross.x *= *(f32 *)((u8 *)arg0 + 0x58);
            cross.y *= *(f32 *)((u8 *)arg0 + 0x58);
            cross.z *= *(f32 *)((u8 *)arg0 + 0x58);
            callbackIndex = 0;
            point = arg0->points;
            if (*(s16 *)((u8 *)arg0 + 0x12) > 0) {
                do {
                    x = (*point)[0];
                    y = (*point)[1];
                    z = (*point)[2];
                    callbackIndex++;
                    point++;
                    point[-1][3] = *(f32 *)((u8 *)arg0 + 0x30) + x * cross.x + y * axis.x + z * delta.x;
                    point[-1][4] = *(f32 *)((u8 *)arg0 + 0x34) + x * cross.y + y * axis.y + z * delta.y;
                    point[-1][5] = *(f32 *)((u8 *)arg0 + 0x38) + x * cross.z + y * axis.z + z * delta.z;
                } while (callbackIndex < *(s16 *)((u8 *)countOwner + 0x12));
            }
        }
    }
    if (state.expired != 0) {
        effectNodeDestroy((s32)arg0);
    }
}
#endif /* CONKER_DEFERRED_CANDIDATE func_151A7A90 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_1D4E00/func_151A7A90.s")
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
s32 effectGfxSetTexture(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
s32 cameraGetPosition(s32);
void segmentClosestPoint(void *, void *, void *, void *, f32 *);
void doubleBufferAcquire(void *, s16, s32, void **, u8 *);
Gfx *effectGfxSetCombine(Gfx *, u8, u8 *);
Gfx *effectGfxSetGeometryMode(Gfx *, s32, s32);
Gfx *effectGfxSetEnvColor(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *effectGfxSetOtherMode(Gfx *, s32, s32, u8 *);
extern u8 D_80090D70[];
extern s32 renderModePresets[][2];
extern s32 textureLutMode;

typedef struct {
    u8 pad0[0xC];
    Vec3f pos;
} Game1D4E00Point;

typedef struct {
    u8 pad0[0x12];
    s16 count;
    u8 pad14[8];
    u8 flags;
    u8 pad1D[7];
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    f32 width;
    u8 pad2C[0x38];
    Game1D4E00Point *points;
    u8 pad68[4];
    u8 buffers[0x10];
    s32 size;
} Game1D4E00Bolt;



Gfx *func_151A7D6C(Gfx *gdl, Game1D4E00Bolt *effect, s16 viewIndex) {
    Game1D4E00Bolt *self = effect; // FAKE: redundant alias of effect in its own register s4 (move s4,s3 at 0x454) for the loop-count reload lh 0x12(s4)
    Vtx_t *vtx;
    Vec3f dir;
    Vec3f closest;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 nx;
    f32 ny;
    f32 nz;
    f32 *camera;
    f32 lenSq;
    u8 changed;
    s16 last;
    f32 scale;
    s16 i;
    f32 parameter;
    s16 j;
    Vec3f *a;
    Vec3f *b;

    if (effect->flags & 2) {
        doubleBufferAcquire(effect->buffers, viewIndex, effect->size, (void **)&vtx, NULL);
        if (vtx != NULL) {
            camera = (f32 *)cameraGetPosition(viewIndex);
            changed = 1;
            last = effect->count - 1;
            j = 0;
            i = 1;
            gdl = (Gfx *)effectGfxSetTexture((s32)gdl, (s32)D_80090D70, 0, 0, 0, 0, 0x2C, 0, 0, &changed, 3);
            gdl = effectGfxSetGeometryMode(gdl, 0x200005, 0x1F0600);
            gdl = effectGfxSetEnvColor(gdl, effect->r, effect->g, effect->b, effect->a, &changed);
            gdl = effectGfxSetCombine(gdl, 0x19, &changed);
            gdl = effectGfxSetOtherMode(gdl, textureLutMode | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20, renderModePresets[3][0] | renderModePresets[3][1], &changed);
            dir.x = effect->points[0].pos.x - effect->points[last].pos.x;
            dir.y = effect->points[0].pos.y - effect->points[last].pos.y;
            dir.z = effect->points[0].pos.z - effect->points[last].pos.z;
            segmentClosestPoint(&effect->points[last].pos, &dir, camera, &closest, &parameter);
            dx = camera[0] - closest.x;
            dy = camera[1] - closest.y;
            dz = camera[2] - closest.z;
            nx = dir.y * dz - dy * dir.z;
            ny = dir.z * dx - dz * dir.x;
            nz = dir.x * dy - dx * dir.y;
            lenSq = nx * nx + ny * ny + nz * nz;
            if (lenSq == 0.0f) {
                nx = 0.0f;
                ny = 0.0f;
                nz = 0.0f;
            } else {
                scale = effect->width / sqrtf(lenSq);
                nx *= scale;
                ny *= scale;
                nz *= scale;
            }
            for (; i < self->count; i++, j++) {
                b = &effect->points[i].pos;
                a = &effect->points[j].pos;
                vtx->ob[0] = a->x + nx;
                vtx->ob[1] = a->y + ny;
                vtx->ob[2] = a->z + nz;
                vtx->tc[0] = 0;
                vtx->tc[1] = 0;
                vtx->cn[0] = 0xFF;
                vtx->cn[1] = 0xFF;
                vtx->cn[2] = 0xFF;
                vtx->cn[3] = 0xFF;
                vtx->flag = 0;
                vtx++;
                vtx->ob[0] = a->x - nx;
                vtx->ob[1] = a->y - ny;
                vtx->ob[2] = a->z - nz;
                vtx->tc[0] = 0x3C0;
                vtx->tc[1] = 0;
                vtx->cn[0] = 0xFF;
                vtx->cn[1] = 0xFF;
                vtx->cn[2] = 0xFF;
                vtx->cn[3] = 0xFF;
                vtx->flag = 0;
                vtx++;
                vtx->ob[0] = b->x - nx;
                vtx->ob[1] = b->y - ny;
                vtx->ob[2] = b->z - nz;
                vtx->tc[0] = 0x3C0;
                vtx->tc[1] = 0x3C0;
                vtx->cn[0] = 0xFF;
                vtx->cn[1] = 0xFF;
                vtx->cn[2] = 0xFF;
                vtx->cn[3] = 0xFF;
                vtx->flag = 0;
                vtx++;
                vtx->ob[0] = b->x + nx;
                vtx->ob[1] = b->y + ny;
                vtx->ob[2] = b->z + nz;
                vtx->tc[0] = 0;
                vtx->tc[1] = 0x3C0;
                vtx->cn[0] = 0xFF;
                vtx->cn[1] = 0xFF;
                vtx->cn[2] = 0xFF;
                vtx->cn[3] = 0xFF;
                vtx->flag = 0;
                vtx++;
                gSPVertex(gdl++, vtx - 4, 4, 0);
                gSP1Triangle(gdl++, 0, 1, 2, 0);
                gSP1Triangle(gdl++, 0, 2, 3, 0);
            }
        }
    }
    return gdl;
}



void func_151A8340(Game1D4E00Curve *curve, s16 first, s16 last, f32 amp, s16 depth) {
    s16 middle;

    if (last - first < 2) {
        return;
    }
    if (depth <= 0) {
        return;
    }
    {
        f32 dx;
        f32 dy;
        f32 dz;
        f32 *a;

        {
            f32 *b;

            a = &curve->points[first][0];
            middle = first + ((last - first) >> 1);
            b = curve->points[last];
            dx = b[0] - curve->points[first][0];
            dy = b[1] - curve->points[first][1];
            dz = b[2] - curve->points[first][2];
        }
        curve->points[middle][0] = (a[0] + dx * 0.5f) + (randomUnitFloat() * (amp + amp) + -amp);
        curve->points[middle][1] = (a[1] + dy * 0.5f) + (randomUnitFloat() * (amp + amp) + -amp);
        curve->points[middle][2] = a[2] + dz * 0.5f;
    }
    func_151A8340(curve, first, middle, amp, depth - 1);
    func_151A8340(curve, middle, last, amp, depth - 1);
}

void func_151A8560(s32 effect) {
    effectAttachmentViewBuffersRelease(effect + 0x6C, effect);
}
typedef struct {
    u8 pad_0[0x5C];
    u8 field_5C;
} Game1D4E00State;

void func_151A8560(s32);
extern void (*D_8008F94C[])(s32);

void func_151A8584(s32 effect) {
    Game1D4E00State *state = (Game1D4E00State *)effect;

    if (D_8008F94C[state->field_5C] != NULL) {
        D_8008F94C[state->field_5C](effect);
    }
    func_151A8560(effect);
    effectNodeDestroyDefault((void *)effect);
}
extern void (*D_8008F958[])(s32);

void func_151A85D4(s32 effect) {
    Game1D4E00State *state = (Game1D4E00State *)effect;

    if (D_8008F958[state->field_5C] != NULL) {
        D_8008F958[state->field_5C](effect);
    }
    func_151A8560(effect);
    effectNodeFree((void *)effect);
}
typedef struct Game1D4E00Owner {
    s32 active;
    u8 type;
    u8 pad5[0xF];
    Vec3f position;
    u8 pad20[0x1B];
    u8 generation;
    u8 pad3C[0x198];
    u8 *transform;
} Game1D4E00Owner;

typedef struct {
    void *owner;
    u8 generation;
    u8 pad05[3];
    Vec3f position;
    u8 style;
    u8 pad15[3];
    Vec3f offset;
    u8 flag24;
    u8 flag25;
    u8 pad26[2];
} Game1D4E00OwnerData;

extern f32 D_800A8DE0;

void *func_151A8624(Game1D4E00Owner *actor, Vec3f *position, u8 style, s16 lifetime,
                   f32 arg4, f32 arg5, Game1D4E00Colour *colour, f32 arg7,
                   Vec3f *offset, u8 mode, u8 arg10, s8 type,
                   s32 extraSize, u8 arg13, s32 arg14) {
    D5B2Trail *result;
    Game1D4E00Descriptor descriptor;
    Game1D4E00OwnerData owner;
    u8 timed;

    if (actor == 0) {
        return 0;
    }
    if (mode >= 2) {
        mode = 0;
    }
    owner.position = *position;
    owner.style = style;
    owner.flag25 = 0;
    owner.owner = actor;
    owner.generation = actor->generation;
    owner.flag24 = arg10;
    if (offset != 0) {
        owner.offset = *offset;
    } else {
        owner.offset.x = 0.0f;
        owner.offset.y = 0.0f;
        owner.offset.z = 0.0f;
    }
    if (lifetime == -1) {
        descriptor.lifetime = 300;
    } else {
        descriptor.lifetime = lifetime;
    }
    descriptor.count = 9;
    descriptor.field04 = arg4;
    descriptor.field08 = arg5;
    if (lifetime == -1) {
        timed = 0;
    } else {
        timed = 1;
    }
    descriptor.timed = timed;
    descriptor.field10 = D_800A8DE0;
    descriptor.colour = *colour;
    descriptor.field18 = arg7;
    if (mode != 0 && mode == 1) { // ORIG: both arms store 1 (sb at 0x151A8764 and 0x151A876C)
        descriptor.mode = 1;
    } else {
        descriptor.mode = 1;
    }
    descriptor.field20[0] = 0.0f;
    descriptor.field20[1] = 0.0f;
    descriptor.field20[2] = 0.0f;
    descriptor.field20[3] = 0.0f;
    descriptor.field20[4] = 0.0f;
    descriptor.field20[5] = 0.0f;
    descriptor.field20[6] = 0.0f;
    descriptor.field20[7] = 0.0f;
    descriptor.field20[8] = 0.0f;
    descriptor.field20[9] = 0.0f;
    descriptor.type = type;
    descriptor.field4C = 2;
    descriptor.field48 = 1.0f;
    result = func_151A7950(&descriptor, extraSize + 0x28, arg13, arg14);
    if (result != 0) {
        func_10022EC0(result->end, &owner, sizeof(owner));
    }
    return result;
}
typedef struct Game1D4E00Beam {
    u8 pad0[0x1C];
    u8 flags;
    u8 pad1D[0x13];
    Vec3f position;
    Vec3f endpoint;
    Vec3f perpendicular;
    f32 length;
    f32 inverse_length;
    u8 pad5C[4];
    Game1D4E00OwnerData *owner_data;
} Game1D4E00Beam;

s32 func_150AC9C0(f32, f32, f32, f32, f32, f32, void *, s16 *, f32 *, f32 *, f32 *, f32 *, s32 *, void *, f32);
void matrixTransformOffset(f32 *, f32 *, s32);
s32 func_15145C90(s32);
s32 func_15146078(void *, void *, void *);

s32 func_151A87F8(Game1D4E00Beam *effect) {
    Game1D4E00OwnerData *data;
    Game1D4E00Owner *owner;

    data = effect->owner_data;
    owner = data->owner;
    if (owner->active == 0 || owner->generation != data->generation || owner->type == 0xFF) {
        return 0;
    }
    if (owner->transform != 0) {
        Vec3f delta;

        matrixTransformOffset(&data->position.x, &effect->position.x, (s32)owner->transform + (data->style << 6));
        if (!(data->flag25 & 1)) {
            s32 hit;
            f32 dx;
            f32 dy;
            f32 dz;

            dx = effect->position.x - (owner->position.x + data->offset.x);
            dy = effect->position.y - (owner->position.y + data->offset.y);
            dz = effect->position.z - (owner->position.z + data->offset.z);
            if (func_150AC9C0(effect->position.x, effect->position.y, effect->position.z, dx, dy, dz, 0, 0, &effect->endpoint.x, &effect->endpoint.y, &effect->endpoint.z, 0, &hit, 0, 0.0f) != 0) {
                if (func_15145C90(hit) != 0) {
                    data->flag25 |= 1;
                } else {
                    effect->flags &= ~2;
                    return 1;
                }
            } else {
                effect->flags &= ~2;
                return 1;
            }
        }
        delta.x = effect->endpoint.x - effect->position.x;
        delta.y = effect->endpoint.y - effect->position.y;
        delta.z = effect->endpoint.z - effect->position.z;
        effect->length = vec3Length(&delta);
        if (effect->length != 0.0f) {
            Vec3f scratch;

            effect->inverse_length = 1.0f / effect->length;
            func_15146078(&delta, &scratch, &effect->perpendicular);
            effect->flags |= 2;
        } else {
            effect->flags &= ~2;
        }
    } else {
        effect->flags &= ~2;
    }
    return 1;
}
typedef void (*Game1D4E00Callback)(void *, s32, u8);

extern Game1D4E00Callback D_8008F964[];

void func_151A8A20(void *effect, s32 payload, u8 message) {
    Game1D4E00Callback handler;
    u8 variant;

    variant = *(u8 *)((u8 *)effect + 0x5C);
    if (variant >= 3) {
        variant = 0;
    }
    handler = D_8008F964[variant];
    if (handler != 0) {
        handler(effect, payload, message);
    }
}

void func_151A8A78(void *effect, void *payload, u8 arg2) {
    s32 sourceId;
    s32 temp_t6;
    s32 currentId;
    void *link;

    temp_t6 = arg2;
    link = *(void **)((u8 *)effect + 0x60);
    if (temp_t6 == 0) {
        currentId = *(s32 *)payload;
        if ((currentId == *(s32 *)link) || (*(u8 *)((u8 *)payload + 4) == *(u8 *)((u8 *)link + 4))) {
            effectNodeDestroy(effect);
        }
    } else if (temp_t6 == 0x2D) {
        sourceId = *(s32 *)payload;
        if (sourceId == *(s32 *)link) {
            *(s32 *)link = *(s32 *)((u8 *)payload + 4);
            *(u8 *)((u8 *)link + 4) = *(u8 *)((u8 *)payload + 9);
            return;
        }
        if (*(s32 *)((u8 *)payload + 4) == *(s32 *)link) {
            *(s32 *)link = sourceId;
            *(u8 *)((u8 *)link + 4) = *(u8 *)((u8 *)payload + 8);
        }
    }
}
