#include "types.h"
#include "game_functions.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>

/*
 * Reviewed source unit: src/game/game_133190.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_callback_state_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_15105CE0
 * - func_151070F8
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct Game133190Color {
    u8 bytes[4];
} Game133190Color;

typedef struct Game133190Beam {
    s16 life;
    u8 enabled;
    u8 pad3;
    Vec3f position;
    Vec3f axis0;
    Vec3f axis1;
    Vec3f contact;
    s8 flag;
    u8 pad35[3];
    s32 count;
    f32 width;
    f32 scale;
    s16 lower;
    s16 upper;
    Game133190Color color;
    u8 mode;
    u8 pad4D[3];
} Game133190Beam;

typedef struct Game133190Subobject {
    u8 pad0[8];
    s32 field_8;
} Game133190Subobject;

typedef struct Game133190Target {
    u8 pad0[0x28];
    Game133190Subobject subobject;
} Game133190Target;

typedef struct Game133190Owner {
    struct127 *owner;
    u8 kind;
    u8 pad5;
    s16 first;
    s16 second;
    u8 padA[2];
} Game133190Owner;

typedef struct Game133190Attachment {
    struct127 *owner;
    u8 kind;
    u8 pad5[3];
    Vec3f offset;
    u8 transform;
    u8 pad15[3];
} Game133190Attachment;

typedef union Game133190Holder {
    Game133190Target *target;
    Game133190Owner aim;
    Game133190Attachment attach;
} Game133190Holder;

typedef struct Game133190Object {
    u8 pad0[0x10];
    Game133190Beam beam;
    Game133190Holder *holder;
    f32 step;
    s16 timer;
    u8 pad6A[2];
    void *ends[2];
    u8 cleared[0x10];
    s32 vertexBytes;
} Game133190Object;

typedef struct Game133190BeamConfig {
    f32 scaleBase, scaleRange, width, speedBase, speedRange;
    s16 spread, lower, upper, lifeBase, lifeRange;
    u8 pad1E[2];
    s32 countBase, countRange;
    u8 red, green, blue, alphaBase, alphaRange;
} Game133190BeamConfig;
typedef struct Game133190BeamChain {
    s32 count, index;
    Game133190Object *child;
    Vec3f *points;
    Game133190BeamConfig config;
} Game133190BeamChain;

typedef struct Game133190Spawner {
    u8 pad0;
    u8 type;
    u8 pad2[0xA];
    u8 generation;
    u8 flags;
    s16 timer;
    u8 pad10[0x18];
    Game133190BeamChain chain;
    u8 mode;
} Game133190Spawner;

void func_15106610(Game133190Object *arg0);
void func_15107A20(struct127 *arg0, s16 arg1, s16 arg2, Vec3f *arg3, Vec3f *arg4);
void func_15107F54(void *, u8, f32 *, f32 *);




typedef s32 (*Game133190EventCallback)(void *, u8 *);
extern Game133190EventCallback D_80088C10[];
extern s32 frameTicks;
void func_15106214(s32);




typedef struct Game133190EndpointDescriptor {
    u32 flags;
    s32 field04;
    u16 options;
    s16 lifetime;
    s32 callback0, callback1;
    u8 primary[4], secondary[4];
    u8 channel, kind;
    s16 field1E, field20, field22;
    f32 scale, width, height;
    Vec3i position, axis0, axis1;
    f32 field54;
    u32 flips;
    s32 field5C;
    u8 mode0, mode1;
    s8 field62, field63, field64;
    u8 field65, field66, pad67;
    s16 field68;
    u8 pad6A[2];
    f32 field6C;
} Game133190EndpointDescriptor;

void *func_10022EC0(void *, const void *, u32);
void func_100226F0(void *, s32);
extern Vec3i D_800A5480;
extern f32 D_800A2410, D_800A2414;

#if 0 /* CONKER_DEFERRED_CANDIDATE func_15105CE0 CURRENT (5420) */
Game133190Object *func_15105CE0(Game133190Beam *arg0, s32 arg1, u8 arg2, s32 arg3) {
    register s32 count;
    register u32 vectorBytes;
    u8 generation;
    register u8 index;
    Game133190Object *result;
    Game133190EndpointDescriptor descriptor;
    s32 secondFlip;

    generation = arg2;
    count = arg0->count;
    vectorBytes = (count + 2) * sizeof(Vec3i);
    result = func_15167A68(0x40, arg3, count * (u32)0x34 + vectorBytes + arg1 + 0x88, 1, generation, 1);
    if (result == NULL) {
        return NULL;
    }
    func_10022EC0((u8 *)result + 0x10, arg0, 0x50);
    result->holder = (Game133190Holder *)((u8 *)result + count * (u32)0x34 + vectorBytes + 0x88);
    result->step = 1.0f / (f32)(arg0->count + 1);
    result->timer = func_150ADA20() % (u32)(arg0->upper + 1) + arg0->lower;
    func_15106214((s32)result);
    func_15106610(result);
    result->ends[0] = NULL;
    result->ends[1] = NULL;
    func_100226F0(result->cleared, 0x10);
    result->vertexBytes = *(s32 *)((u8 *)result + 0x48) * 0x30 + 0x60;
    descriptor.kind = 0x2B;
    descriptor.options = 0x4404;
    descriptor.flags = 0x200005;
    descriptor.field04 = 0;
    descriptor.lifetime = 0x12C;
    descriptor.callback0 = 0;
    descriptor.callback1 = 0;
    descriptor.primary[0] = 0xFF;
    descriptor.primary[1] = 0xFF;
    descriptor.primary[2] = 0xFF;
    descriptor.primary[3] = 0xFF;
    descriptor.secondary[0] = arg0->color.bytes[0];
    descriptor.secondary[1] = arg0->color.bytes[1];
    descriptor.secondary[2] = arg0->color.bytes[2];
    descriptor.channel = 0xFF;
    descriptor.secondary[3] = arg0->color.bytes[3];
    descriptor.axis0 = D_800A5480;
    descriptor.axis1 = D_800A5480;
    descriptor.field1E = 1;
    descriptor.field20 = 0xFF;
    descriptor.field22 = 1;
    descriptor.flips = 0xC000;
    descriptor.mode0 = 6;
    descriptor.mode1 = 6;
    descriptor.field62 = -1;
    descriptor.field63 = -1;
    descriptor.field64 = -1;
    descriptor.field65 = 0;
    descriptor.field5C = 0;
    descriptor.field66 = 0xFF;
    descriptor.field68 = 0;
    descriptor.field54 = 0.0f;
    descriptor.scale = 1.0f;
    descriptor.field6C = D_800A2410;
    descriptor.height = arg0->scale * D_800A2414 * 200.0f;
    descriptor.width = descriptor.height;
    index = 0;
    do {
        secondFlip = 3;
        if (index == 0) {
            secondFlip = 0;
        }
        descriptor.position = *(Vec3i *)((u8 *)arg0 + secondFlip * 12 + 4);
        if (func_150ADA20() != 0) {
            vectorBytes = 0x40;
        } else {
            vectorBytes = 0;
        }
        if (func_150ADA20() != 0) {
            secondFlip = 0x80;
        } else {
            secondFlip = 0;
        }
        descriptor.flips = secondFlip | vectorBytes;
        *(result->ends + index) = func_15130280(&descriptor, 0, NULL, 0, generation, arg3);
        index++;
    } while (index < 2);
    return result;
}
#endif /* CONKER_DEFERRED_CANDIDATE func_15105CE0 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_133190/func_15105CE0.s")
void func_1510608C(Game133190Object *object) {
    Game133190EventCallback callback;
    u8 sp2B;

    /* Keep field reads inline: named index/pointer locals change IDO stack layout. */
    sp2B = 0;
    if (object->beam.flag != -1) {
        callback = D_80088C10[object->beam.flag];
        if ((callback != 0) && (callback(object, &sp2B) == 0)) {
            effectNodeDestroy(object);
        }
    }
    if (object->beam.enabled & 1) {
        object->beam.life = (s16)(object->beam.life - frameTicks);
        if (object->beam.life < 0) {
            effectNodeDestroy(object);
        }
    }
    if (sp2B != 0) {
        func_15106214((s32)object);
    }
    object->timer = (s16)(object->timer - frameTicks);
    if (object->timer < 0) {
        func_15106610(object);
        object->timer = (s16)(object->beam.lower + (func_150ADA20() % (u32)(object->beam.upper + 1)));
    }
    if (object->ends[0] != 0) {
        *(Vec3i *)((u8 *)object->ends[0] + 0x40) = *(Vec3i *)&object->beam.position;
    }
    if (object->ends[1] != 0) {
        *(Vec3i *)((u8 *)object->ends[1] + 0x40) = *(Vec3i *)&object->beam.contact;
    }
}
s32 func_151061E0(s32 arg0) {
    return arg0 + 0x88;
}
void *func_151061EC(Game133190Object *object) {
    s32 count;

    count = object->beam.count;
    return (void *)((s32)object + (count * 0x34) + 0x88);
}
/* Call context: func_151061E0: unique active project prototype */
/* Call context: func_151064B4: unique active project prototype */
/* Call context: func_151064DC: unique active project prototype */
/* Call context: func_15106510: unique active project prototype */
/* Call context: func_15106540: unique active project prototype */
/* Call context: func_15106558: unique active project prototype */
/* Call context: func_15106584: unique active project prototype */
/* Call context: func_151065BC: unique active project prototype */
/* Call context: func_151065EC: unique active project prototype */
f32 func_151064B4(f32);
f32 func_151064DC(f32);
f32 func_15106510(f32);
f32 func_15106540(f32);
f32 func_15106558(f32);
f32 func_15106584(f32);
f32 func_151065BC(f32);
f32 func_151065EC(f32);
s32 func_15146078(void *, void *, void *);

typedef struct Game133190CurvePoint {
    f32 t;
    f32 pos[3];
    f32 v10[3];
    f32 v1C[3];
    f32 v28[3];
} Game133190CurvePoint;

void func_15106214(s32 arg0) {
    Game133190CurvePoint *base;
    f32 step;
    Game133190CurvePoint *pt;
    s32 i;
    f32 t;
    f32 b0;
    f32 b1;
    f32 b2;
    f32 b3;
    f32 d0;
    f32 d1;
    f32 d2;
    f32 d3;

    base = (Game133190CurvePoint *)func_151061E0(arg0);
    step = *(f32 *)((u8 *)arg0 + 0x64);
    t = step;
    for (i = 0; i < *(s32 *)((u8 *)arg0 + 0x48); i++) {
        pt = &base[i];
        pt->t = t;
        b0 = func_151064B4(t);
        b1 = func_151064DC(t);
        b2 = func_15106510(t);
        b3 = func_15106540(t);
        d0 = func_15106558(t);
        d1 = func_15106584(t);
        d2 = func_151065BC(t);
        d3 = func_151065EC(t);
        pt->pos[0] = *(f32 *)((u8 *)arg0 + 0x14) * b0 + *(f32 *)((u8 *)arg0 + 0x20) * b1 + *(f32 *)((u8 *)arg0 + 0x2C) * b2 + *(f32 *)((u8 *)arg0 + 0x38) * b3;
        pt->pos[1] = *(f32 *)((u8 *)arg0 + 0x18) * b0 + *(f32 *)((u8 *)arg0 + 0x24) * b1 + *(f32 *)((u8 *)arg0 + 0x30) * b2 + *(f32 *)((u8 *)arg0 + 0x3C) * b3;
        pt->pos[2] = *(f32 *)((u8 *)arg0 + 0x1C) * b0 + *(f32 *)((u8 *)arg0 + 0x28) * b1 + *(f32 *)((u8 *)arg0 + 0x34) * b2 + *(f32 *)((u8 *)arg0 + 0x40) * b3;
        pt->v10[0] = *(f32 *)((u8 *)arg0 + 0x14) * d0 + *(f32 *)((u8 *)arg0 + 0x20) * d1 + *(f32 *)((u8 *)arg0 + 0x2C) * d2 + *(f32 *)((u8 *)arg0 + 0x38) * d3;
        pt->v10[1] = *(f32 *)((u8 *)arg0 + 0x18) * d0 + *(f32 *)((u8 *)arg0 + 0x24) * d1 + *(f32 *)((u8 *)arg0 + 0x30) * d2 + *(f32 *)((u8 *)arg0 + 0x3C) * d3;
        pt->v10[2] = *(f32 *)((u8 *)arg0 + 0x1C) * d0 + *(f32 *)((u8 *)arg0 + 0x28) * d1 + *(f32 *)((u8 *)arg0 + 0x34) * d2 + *(f32 *)((u8 *)arg0 + 0x40) * d3;
        if (func_15146078(pt->v10, pt->v1C, pt->v28) == 0) {
            pt->v1C[0] = 0.0f;
            pt->v1C[1] = 0.0f;
            pt->v1C[2] = 0.0f;
            pt->v28[0] = 0.0f;
            pt->v28[1] = 0.0f;
            pt->v28[2] = 0.0f;
        }
        t += step;
    }
}
f32 func_151064B4(f32 arg0) {
    f32 temp_fv1;

    temp_fv1 = 1.0f - arg0;
    return temp_fv1 * temp_fv1 * temp_fv1;
}
f32 func_151064DC(f32 arg0) {
    f32 temp_fv1;

    temp_fv1 = 1.0f - arg0;
    return 3.0f * arg0 * temp_fv1 * temp_fv1;
}
f32 func_15106510(f32 arg0) {
    return 3.0f * arg0 * arg0 * (1.0f - arg0);
}
f32 func_15106540(f32 arg0) {
    return arg0 * arg0 * arg0;
}
f32 func_15106558(f32 arg0) {
    f32 temp_fv1;

    temp_fv1 = 1.0f - arg0;
    return -3.0f * temp_fv1 * temp_fv1;
}
f32 func_15106584(f32 arg0) {
    return ((9.0f * arg0 * arg0) - (12.0f * arg0)) + 3.0f;
}
f32 func_151065BC(f32 arg0) {
    return (-9.0f * arg0 * arg0) + (6.0f * arg0);
}
f32 func_151065EC(f32 arg0) {
    return 3.0f * arg0 * arg0;
}
f32 func_150ADA68(void);

void func_15106610(Game133190Object *object) {
    Game133190CurvePoint *control;
    f32 *output;
    Game133190CurvePoint *curControl;
    f32 *curOutput;
    s32 i;
    u32 random;
    f32 sp54;
    f32 sp50;

    control = (Game133190CurvePoint *)func_151061E0((s32)object);
    output = func_151061EC(object);
    *(Vec3i *)output = *(Vec3i *)&object->beam.position;
    ((Vec3i *)output)[object->beam.count + 1] = *(Vec3i *)&object->beam.contact;
    for (i = 1, curOutput = output + 3, curControl = control; i < object->beam.count + 1; i++) {
        {
            f32 *dst = curOutput; // FAKE: scope-only dst/src aliases of the loop cursors
            Game133190CurvePoint *src = curControl;

            random = func_150ADA20();
            func_15143874((s16)(random & 0xFF), func_150ADA68() * object->beam.width, &sp50, &sp54);
            dst[0] = src->pos[0] + ((src->v28[0] * sp54) + (src->v1C[0] * sp50));
            dst[1] = src->pos[1] + ((src->v28[1] * sp54) + (src->v1C[1] * sp50));
            dst[2] = src->pos[2] + ((src->v28[2] * sp54) + (src->v1C[2] * sp50));
        }
        curOutput += 3;
        curControl++;
    }
}
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
void func_151D5D60(void *, s16, s32, void **, u8 *);
s32 func_15144B34(s32);
s32 func_15142E24(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
Gfx *func_15142C10(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *func_15142B7C(Gfx *, s32, s32);
Gfx *func_1513F4E4(Gfx *, u8, u8 *);
Gfx *func_15142FBC(Gfx *, s32, s32, u8 *);
extern u8 D_80090D70[];
extern s32 renderModePresets[][2];
extern s32 D_800D2C9C;

Gfx *func_151067B8(Gfx *gdl, Game133190Object *object, s16 view) {
    Vec3f *camera;
    Game133190Object *curve = object;
    Vtx_t *vtx;
    Vec3f delta;
    Vec3f toCamera;
    Vec3f normal;
    f32 lengthSquared;
    u8 flag;
    Vec3f *points;
    s32 i;
    Vec3f previous;

    func_151D5D60(object->cleared, view, object->vertexBytes, (void **)&vtx, NULL);
    if (vtx == NULL) {
        return gdl;
    }
    camera = (Vec3f *)func_15144B34(view);
    flag = 1;
    points = func_151061EC(object);
    gdl = (Gfx *)func_15142E24((s32)gdl, (s32)D_80090D70, 0, 0, 0, 0, 0x2C, 0, 0, &flag, 3);
    gdl = func_15142C10(gdl, object->beam.color.bytes[0], object->beam.color.bytes[1], object->beam.color.bytes[2], object->beam.color.bytes[3], &flag);
    gdl = func_15142B7C(gdl, 0x200005, 0x1F0600);
    gdl = func_1513F4E4(gdl, 0x44, &flag);
    gdl = func_15142FBC(gdl, D_800D2C9C | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20, renderModePresets[1][0] | renderModePresets[1][1], &flag);
    delta.x = points[1].x - points[0].x;
    delta.y = points[1].y - points[0].y;
    delta.z = points[1].z - points[0].z;
    toCamera.x = points[0].x - camera->x;
    toCamera.y = points[0].y - camera->y;
    toCamera.z = points[0].z - camera->z;
    normal.x = delta.y * toCamera.z - toCamera.y * delta.z;
    normal.y = delta.z * toCamera.x - toCamera.z * delta.x;
    normal.z = delta.x * toCamera.y - toCamera.x * delta.y;
    lengthSquared = normal.x * normal.x + normal.y * normal.y + normal.z * normal.z;
    if (lengthSquared > 0.0001f) {
        f32 scale = object->beam.scale / sqrtf(lengthSquared);

        normal.x *= scale;
        normal.y *= scale;
        normal.z *= scale;
    } else {
        normal.x = 0.0f;
        normal.y = 0.0f;
        normal.z = 0.0f;
    }
    vtx->ob[0] = points[0].x + normal.x;
    vtx->ob[1] = points[0].y + normal.y;
    vtx->ob[2] = points[0].z + normal.z;
    vtx->tc[0] = 0;
    vtx->tc[1] = 0;
    vtx++;
    vtx->ob[0] = points[0].x;
    vtx->ob[1] = points[0].y;
    vtx->ob[2] = points[0].z;
    vtx->tc[0] = 0x200;
    vtx->tc[1] = 0;
    vtx++;
    vtx->ob[0] = points[0].x - normal.x;
    vtx->ob[1] = points[0].y - normal.y;
    vtx->ob[2] = points[0].z - normal.z;
    vtx->tc[0] = 0x400;
    vtx->tc[1] = 0;
    vtx++;
    previous = points[0];
    for (i = 1; i < curve->beam.count + 2; i++) {
        Vec3f *point = &points[i];

        delta.x = previous.x - point->x;
        delta.y = previous.y - point->y;
        delta.z = previous.z - point->z;
        toCamera.x = point->x - camera->x;
        toCamera.y = point->y - camera->y;
        toCamera.z = point->z - camera->z;
        normal.x = delta.y * toCamera.z - toCamera.y * delta.z;
        normal.y = delta.z * toCamera.x - toCamera.z * delta.x;
        normal.z = delta.x * toCamera.y - toCamera.x * delta.y;
        lengthSquared = normal.x * normal.x + normal.y * normal.y + normal.z * normal.z;
        if (lengthSquared > 0.0001f) {
            f32 scale = object->beam.scale / sqrtf(lengthSquared);

            normal.x *= scale;
            normal.y *= scale;
            normal.z *= scale;
        } else {
            normal.x = 0.0f;
            normal.y = 0.0f;
            normal.z = 0.0f;
        }
        vtx->ob[0] = point->x - normal.x;
        vtx->ob[1] = point->y - normal.y;
        vtx->ob[2] = point->z - normal.z;
        vtx->tc[0] = 0;
        vtx->tc[1] = 0;
        vtx++;
        vtx->ob[0] = point->x;
        vtx->ob[1] = point->y;
        vtx->ob[2] = point->z;
        vtx->tc[0] = 0x200;
        vtx->tc[1] = 0;
        vtx++;
        vtx->ob[0] = point->x + normal.x;
        vtx->ob[1] = point->y + normal.y;
        vtx->ob[2] = point->z + normal.z;
        vtx->tc[0] = 0x400;
        vtx->tc[1] = 0;
        vtx++;
        gSPVertex(gdl++, vtx - 6, 6, 0);
        gSP1Triangle(gdl++, 0, 1, 3, 0);
        gSP1Triangle(gdl++, 1, 4, 3, 0);
        gSP1Triangle(gdl++, 1, 2, 5, 0);
        gSP1Triangle(gdl++, 1, 5, 4, 0);
        previous = *point;
    }
    return gdl;
}

typedef void (*Game133190Callback)(void *);
extern Game133190Callback D_80088C18[];
void func_151D5E30(void *);

void func_15106E78(Game133190Object *object) {
    Game133190Object *var_a1;
    Game133190Callback callback;
    void *end0;
    void *end1;

    var_a1 = object;
    callback = D_80088C18[var_a1->beam.mode];
    if (callback != 0) {
        callback(var_a1);
    }
    end0 = var_a1->ends[0];
    if (end0 != 0) {
        effectNodeDestroy(end0);
    }
    end1 = var_a1->ends[1];
    if (end1 != 0) {
        effectNodeDestroy(end1);
    }
    func_151D5E30(var_a1->cleared);
}
void func_15106EF8(Game133190Object *object) {
    func_15106E78(object);
    func_15169804(object);
}
void func_15106F24(Game133190Object *object) {
    func_15106E78(object);
    func_15169824(object);
}
extern void (*D_80088C28[])(void *, s32, u8, s32);

void func_15106F50(Game133190Object *object, s32 arg1, u8 arg2, s32 arg3) {
    void (*callback)(void *, s32, u8, s32);

    callback = D_80088C28[object->beam.mode];
    if (callback != 0) {
        callback(object, arg1, arg2, arg3);
    }
}
typedef struct Game133190FourTriples {
    Vec3i values[4];
} Game133190FourTriples;

typedef struct Game133190SpawnPacket {
    s32 count;
    s32 field44;
    s32 field48;
    s32 pad4C;
    Game133190FourTriples positions;
    u8 field80;
    u8 pad81[3];
} Game133190SpawnPacket;

void func_151070F8(s32, s16, s16, f32);

s32 func_15106F98(Vec3i *start, Vec3i *end,
                  s32 subdivisions, Game133190FourTriples *config, s32 roughness,
                  u8 mode, u8 generation, s32 type) {
    s32 result;
    Game133190SpawnPacket packet;
    u8 *object;

    packet.count = (1 << subdivisions) + 1;
    packet.field48 = 0;
    packet.field44 = 0;
    packet.positions = *config;
    packet.field80 = mode;
    result = func_15149130(0, -1, 0x3E, -1, 0, 0x30,
                           (packet.count * 0xC) + 0x48, generation, type);
    if (result != 0) {
        object = (u8 *)result + 0x28;
        func_10022EC0(object, &packet, 0x44);
        *(Vec3i **)(object + 0xC) = (Vec3i *)(object + 0x48);
        (*(Vec3i **)(object + 0xC))[0] = *start;
        (*(Vec3i **)(object + 0xC))[packet.count - 1] = *end;
        func_151070F8(result, 0, (s16)(packet.count - 1), *(f32 *)&roughness);
    }
    return result;
}
typedef struct Game133190Curve {
    u8 pad0[0xC];
    Vec3f *points;
} Game133190Curve;

void func_151070F8(s32 arg0, s16 first, s16 last, f32 roughness) {
    Game133190Curve *curve;
    s16 mid;
    Vec3f *lo;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 t;

    mid = 0x28; // FAKE: offset routed through mid keeps curve a register variable (uopt substitutes a param + constant def into each load)
    curve = (Game133190Curve *)(arg0 + mid);
    if (last - first < 2) {
        return;
    }
    mid = first + ((last - first) >> 1);
    lo = &curve->points[first];
    dx = curve->points[last].x - curve->points[first].x;
    dy = curve->points[last].y - curve->points[first].y;
    dz = curve->points[last].z - curve->points[first].z;
    t = func_150ADA68() * (roughness + roughness) + (0.5f - roughness);
    curve->points[mid].x = lo->x + dx * t;
    curve->points[mid].y = lo->y + dy * t;
    curve->points[mid].z = lo->z + dz * t;
    func_151070F8(arg0, first, mid, roughness);
    func_151070F8(arg0, mid, last, roughness);
}


typedef struct Game133190Contact {
    u8 pad0[8];
    Vec3f point;
    u8 pad14[0x45];
    u8 hit;
    u8 pad5A[0xA];
} Game133190Contact;



Game133190Object *func_15105CE0(Game133190Beam *, s32, u8, s32);
void func_15143794(s16, s16, f32, void *);

void func_151072BC(Game133190Spawner *spawner) {
    Game133190BeamChain *chain;
    Game133190Beam beam;
    Game133190Spawner *owner;
    Vec3f direction;
    Game133190BeamConfig *config;

    chain = &spawner->chain;
    if (spawner->chain.child == 0) {
        if (chain->index >= chain->count - 1) {
            spawner->timer = -1;
            spawner->flags |= 1;
            return;
        }
        owner = spawner;
        beam.enabled = 1;
        beam.flag = -1;
        config = &chain->config;
        beam.scale = func_150ADA68() * config->scaleRange + config->scaleBase;
        beam.width = config->width;
        beam.lower = config->lower;
        beam.upper = config->upper;
        beam.position = chain->points[chain->index];
        beam.contact = chain->points[chain->index + 1];
        func_15143794((s16)(func_150ADA20() & 0xFF),
            (s16)(func_150ADA20() % (u32)(config->spread + 1) - (config->spread >> 1) - 0x40),
            func_150ADA68() * config->speedRange + config->speedBase, &direction);
        beam.axis0.x = beam.position.x + direction.x;
        beam.axis0.y = beam.position.y + direction.y;
        beam.axis0.z = beam.position.z + direction.z;
        func_15143794((s16)(func_150ADA20() & 0xFF),
            (s16)(func_150ADA20() % (u32)(config->spread + 1) - (config->spread >> 1) - 0x40),
            func_150ADA68() * config->speedRange + config->speedBase, &direction);
        beam.axis1.x = beam.contact.x + direction.x;
        beam.axis1.y = beam.contact.y + direction.y;
        beam.axis1.z = beam.contact.z + direction.z;
        beam.color.bytes[0] = config->red;
        beam.color.bytes[1] = config->green;
        beam.color.bytes[2] = config->blue;
        beam.life = func_150ADA20() % (u32)(config->lifeRange + 1) + config->lifeBase;
        beam.color.bytes[3] = func_150ADA20() % (u32)(config->alphaRange + 1) + config->alphaBase;
        beam.mode = 1;
        beam.count = func_150ADA20() % (u32)(config->countRange + 1) + config->countBase;
        chain->child = func_15105CE0(&beam, 4, spawner->generation, spawner->type);
        if (chain->child != NULL) {
            func_10022EC0(chain->child->holder, &owner, 4U);
        }
        chain->index++;
    }
}

Game133190Holder *func_15107604(Game133190Object *arg0) {
    Game133190Holder *holder;
    Game133190Subobject *subobject = &arg0->holder->target->subobject;

    holder = arg0->holder;
    subobject->field_8 = 0;
    return holder;
}

void func_1510761C(Game133190Spawner *spawner) {
    Game133190Object **field_30 = &spawner->chain.child;

    if (*field_30 != 0) {
        effectNodeDestroy(*field_30);
    }
}
void func_1510764C(Game133190Spawner *spawner) {
    func_1510761C(spawner);
    func_1514933C(spawner);
}
void func_15107678(Game133190Spawner *spawner) {
    func_1510761C(spawner);
    func_15149368(spawner);
}
extern u8 D_80088C38;

void func_151076A4(Game133190Spawner *spawner, s32 arg1, u8 arg2) {
    u8 *handler;

    handler = &spawner->mode;
    if (*(void **)(((u8 (*)[4])&D_80088C38)[spawner->mode]) != 0) {
        (*(void (**)(void *, s32, u8))(((u8 (*)[4])&D_80088C38)[*handler]))(spawner, arg1, arg2);
    }
}

/* Pointer-leading ABI proved by raw actor dereference and independent caller. */
void func_15081690(void *, f32, f32, f32, f32, f32, f32, void *, f32, s32, s32, s32, s8, s32, s32);
void func_15107AE0(void *, void *, void *, void *);

Game133190Object *func_15107700(struct127 *actor, s16 first, s16 second, s16 life,
                              s32 count, f32 width, f32 scale, s16 lower,
                              s16 upper, Game133190Color *color, u8 generation, s32 type) {
    Game133190Owner owner;
    Game133190Object *result;
    Game133190Beam beam;
    Game133190Contact contact;
    Vec3f origin;

    if (actor->matrices == 0) {
        return 0;
    }
    owner.owner = actor;
    owner.kind = actor->unique_id;
    owner.first = first;
    owner.second = second;
    beam.life = (life == -1) ? 300 : life;
    {
        s8 enabled;

        if (life == -1) {
            enabled = 0;
        } else {
            enabled = 1;
        }
        beam.enabled = enabled;
        beam.flag = 0;
        beam.count = count;
        beam.width = width;
        beam.scale = scale;
        beam.lower = lower;
        beam.upper = upper;
        beam.color = *color;
        beam.mode = 2;
    }
    func_15107A20(actor, first, second, &beam.position, &origin);
    func_15081690(actor, beam.position.x, beam.position.y, beam.position.z,
                  beam.position.x - origin.x, beam.position.y - origin.y,
                  beam.position.z - origin.z, &contact, 0.0f, 0, 1, 1, -1, 0, 0);
    if (contact.hit == 0) {
        return 0;
    }
    beam.contact = contact.point;
    func_15107AE0(&beam.position, &beam.contact, &beam.axis0, &beam.axis1);
    result = func_15105CE0(&beam, 12, generation, type);
    if (result != 0) {
        func_10022EC0(result->holder, &owner, sizeof(owner));
    }
    return result;
}

void func_15169850(s32 arg0, u8 arg1, s32 arg2, s32 arg3, s32 arg4);

void func_151078E4(Game133190Object *object, s32 arg1, u8 arg2) {
    s32 temp_a2;

    temp_a2 = (s32)object->holder;
    func_15169850(arg1, (s32) arg2, temp_a2, temp_a2 + 4, (s32) object);
}

s32 func_15107924(Game133190Object *object, s8 *changed) {
    typedef struct { f32 x; f32 y; f32 z; } Vector;
    Game133190Holder *holder;
    struct127 *owner;
    Vector sp2C;

    holder = object->holder;
    owner = holder->aim.owner;
    if ((owner->interaction_state == 0) ||
        (owner->unique_id != holder->aim.kind)) {
        return 0;
    }
    *changed = 0;
    sp2C = *(Vector *)&object->beam.position;
    func_15107A20(owner, holder->aim.first,
                   holder->aim.second, &object->beam.position, 0);
    if ((sp2C.x != object->beam.position.x) ||
        (sp2C.y != object->beam.position.y) ||
        (sp2C.z != object->beam.position.z)) {
        *changed = 1;
        func_15107AE0(&object->beam.position, &object->beam.contact,
                      &object->beam.axis0, &object->beam.axis1);
    }
    return 1;
}

void func_15107A20(struct127 *actor, s16 first, s16 second, Vec3f *position, Vec3f *origin) {
    typedef struct { f32 values[3]; } Copy3;
    f32 sp2C[3];
    f32 sp28;
    f32 sp24;

    func_1515C244(actor, sp2C, &sp28, &sp24);
    func_15143794(first, second, sp28, position);
    position->y *= actor->unkF0;
    position->x += sp2C[0];
    position->y += sp2C[1];
    position->z += sp2C[2];
    if (origin != 0) {
        *(Copy3 *)origin = *(Copy3 *)sp2C;
    }
}

void func_15107AE0(void *arg0, void *arg1, void *arg2, void *arg3) {
    f32 *start = arg0;
    f32 *end = arg1;
    f32 *first = arg2;
    f32 *second = arg3;
    f32 dx;
    f32 dy;
    f32 dz;

    dx = end[0] - start[0];
    dy = end[1] - start[1];
    dz = end[2] - start[2];
    first[0] = start[0] + dx * 0.333f;
    first[1] = start[1] + dy * 0.333f;
    first[2] = start[2] + dz * 0.333f;
    second[0] = start[0] + dx * 0.6667f;
    second[1] = start[1] + dy * 0.6667f;
    second[2] = start[2] + dz * 0.6667f;
}
void func_151C329C(f32 *, u8, s32);

void func_15107B78(struct127 *actor, s16 first, s16 second, u8 arg3, s32 arg4) {
    f32 result[3];
    f32 offsets[3];
    f32 temp_1;
    f32 temp_2;

    if (actor->matrices != 0) {
        func_1515C244(actor, offsets, &temp_1, &temp_2);
        func_15143794(first, second, temp_1, result);
        result[1] = actor->unkF0 * result[1];
        result[0] = offsets[0] + result[0];
        result[1] = offsets[1] + result[1];
        result[2] = offsets[2] + result[2];
        func_151C329C(result, arg3, arg4);
    }
}


Game133190Object *func_15107C1C(void *actor, u8 transform, f32 *offset,
                               s16 first, s16 second, s16 life, s32 count,
                               f32 width, f32 scale, s16 lower, s16 upper,
                               Game133190Color *color, u8 generation, s32 type) {
    Game133190Attachment attachment;
    Game133190Object *result;
    Game133190Beam beam;
    Game133190Contact contact;
    Vec3f direction;
    s8 enabled;

    if (*(s32 *)((u8 *)actor + 0x1D4) == 0) {
        return 0;
    }
    attachment.owner = actor;
    attachment.kind = *(u8 *)((u8 *)actor + 0x3B);
    attachment.offset = *(Vec3f *)offset;
    attachment.transform = transform;
    if (life == -1) {
        beam.life = 300;
    } else {
        beam.life = life;
    }
    if (life == -1) {
        enabled = 0;
    } else {
        enabled = 1;
    }
    beam.enabled = enabled;
    beam.flag = 1;
    beam.count = count;
    beam.width = width;
    beam.scale = scale;
    beam.lower = lower;
    beam.upper = upper;
    beam.color = *color;
    beam.mode = 3;
    func_15107F54(actor, transform, offset, &beam.position.x);
    func_15143794(first, second, 1.0f, &direction);
    func_15081690(actor, beam.position.x, beam.position.y, beam.position.z,
                  direction.x, direction.y, direction.z,
                  &contact, 300.0f, 0, 1, 1, -1, 0, 0);
    if (contact.hit == 0) {
        beam.contact.x = beam.position.x;
        beam.contact.x += direction.x * 300.0f;
        beam.contact.y = beam.position.y;
        beam.contact.y += direction.y * 300.0f;
        beam.contact.z = beam.position.z;
        beam.contact.z += direction.z * 300.0f;
    } else {
        beam.contact = contact.point;
    }
    func_15107AE0(&beam.position, &beam.contact, &beam.axis0, &beam.axis1);
    result = func_15105CE0(&beam, 0x18, generation, type);
    if (result != 0) {
        func_10022EC0(result->holder, &attachment, sizeof(attachment));
    }
    return result;
}

s32 func_15107E48(u8 *object, s8 *changed) {
    typedef struct { f32 values[3]; } Copy3;
    u8 *owner;
    u8 *holder;
    f32 sp24[3];

    holder = (void *)(*(void **)((u8 *)object + 0x60));
    owner = (void *)(*(void **)((u8 *)holder + 0));
    if ((*(s32 *)((u8 *)owner + 0) == 0) || (*(u8 *)((u8 *)holder + 4) != *(u8 *)((u8 *)owner + 0x3B))) {
        return 0;
    }
    if (*(s32 *)((u8 *)owner + 0x1D4) == 0) {
        return 0;
    }
    *changed = 0;
    *(Copy3 *)sp24 = *(Copy3 *)(object + 0x14);
    func_15107F54(owner, *(u8 *)((u8 *)holder + 0x14), (f32 *) (holder + 8), (f32 *)(object + 0x14));
    if ((sp24[0] != *(f32 *)((u8 *)object + 0x14)) || (sp24[1] != *(f32 *)((u8 *)object + 0x18)) || (sp24[2] != *(f32 *)((u8 *)object + 0x1C))) {
        *changed = 1;
        func_15107AE0((f32 *)(object + 0x14), object + 0x38, object + 0x20, object + 0x2C);
    }
    return 1;
}
/* Call context: func_15143134: unique active project prototype */
void func_15143134(f32 *, f32 *, s32);

void func_15107F54(void *actor, u8 arg1, f32 *arg2, f32 *arg3) {
    func_15143134(arg2, arg3, *(s32 *)((u8 *)actor + 0x1D4) + (arg1 << 6));
}
void func_15107F98(Game133190Object *object, s32 arg1, u8 arg2) {
    s32 temp_a2;

    temp_a2 = (s32)object->holder;
    func_15169850(arg1, (s32) arg2, temp_a2, temp_a2 + 4, (s32) object);
}
