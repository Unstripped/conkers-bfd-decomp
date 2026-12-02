#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_130240.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_segments_continued.md
 *
 * TODO: Implement these source-unit functions:
 * - func_15102EB8
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

void matrixTransformOffsets(s32 *, s32 *, s32, s32);
void *coreNodeFind(void *, s32, s32);
s32 func_1514654C(void *, s32, s32, void **, void **, s32);

s32 func_15102D90(void *arg0) {
    u8 *owner;
    u8 *link;
    void *sources[2];
    void *targets[2];
    s16 index;

    link = (u8 *)arg0 + 0x110;
    owner = *(u8 **)link;
    link[0x14] &= 0xFFFE;
    if ((link[4] != owner[0x3B]) || (*(s32 *)owner == 0)) {
        return 0;
    }
    if ((*(s32 *)(owner + 0x1D4) == 0) || ((owner[0x74] & 0xF) == 0xF)) {
        return 1;
    }
    sources[0] = (u8 *)arg0 + 0x34;
    sources[1] = (u8 *)arg0 + 0x40;
    targets[0] = link + 0x18;
    targets[1] = link + 0x24;
    index = *(s16 *)(link + 0xC);
    if (index != -1) {
        void *node = coreNodeFind(owner, index, 0);

        if (node == 0) {
            return 0;
        }
        if (func_1514654C(owner, (s32)node, *(s32 *)(link + 0x10),
                          sources, targets, 2) == 0) {
            return 0;
        }
    } else {
        matrixTransformOffsets((s32 *)sources, (s32 *)targets,
                      *(s32 *)(link + 8) + *(s32 *)(owner + 0x1D4), 2);
    }
    link[0x14] |= 1;
    return 1;
}

typedef struct Game130240Vertex {
    s16 x, y, z, flags;
    u8 attributes[8];
} Game130240Vertex;

typedef struct Game130240Ribbon {
    u8 pad0[0x14];
    u8 flags;
    u8 pad15[3];
    Vec3f start, end;
} Game130240Ribbon;

void *func_10022EC0(void *, const void *, u32);
s32 cameraGetPosition(s32);
void segmentClosestPoint(void *, void *, void *, void *, f32 *);
void doubleBufferAcquire(void *, s16, s32, void **, u8 *);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

/* A camera-facing ribbon segment rebuilt into its double-buffered quad vertices. */
typedef struct D8URibbonQuad {
    u8 pad0[0x2C];
    f32 halfWidth;
    f32 fraction;
    u8 pad34[0x8C];
    u8 vertexTemplate[0x40];
    void *buffers[4];
    Game130240Ribbon ribbon;
} D8URibbonQuad;

void *func_15102EB8(D8URibbonQuad *arg0, s16 arg1) {
    s32 camera;
    Vec3f endpoint;
    Vec3f direction;
    f32 scale;
    Vec3f closest;
    f32 sideX, sideY, sideZ;
    f32 x, y, z;
    Game130240Vertex *output;
    void *result;
    f32 parameter;
    f32 lengthSquared;
    u8 fresh;
    Game130240Ribbon *ribbon;

    camera = cameraGetPosition(arg1);
    ribbon = &arg0->ribbon;
    if (!(arg0->ribbon.flags & 1)) {
        return NULL;
    }
    doubleBufferAcquire(arg0->buffers, arg1, 0x40, (void **)&output, &fresh);
    result = output;
    if (output != NULL) {
        if (fresh != 0) {
            func_10022EC0(arg0->buffers[arg1], arg0->vertexTemplate, 0x40);
            func_10022EC0((u8 *)arg0->buffers[arg1] + 0x40, arg0->vertexTemplate, 0x40);
        }
    } else {
        return NULL;
    }
    endpoint.x = ribbon->start.x + (ribbon->end.x - ribbon->start.x) * arg0->fraction;
    endpoint.y = ribbon->start.y + (ribbon->end.y - ribbon->start.y) * arg0->fraction;
    endpoint.z = ribbon->start.z + (ribbon->end.z - ribbon->start.z) * arg0->fraction;
    direction.x = endpoint.x - ribbon->start.x;
    direction.y = endpoint.y - ribbon->start.y;
    direction.z = endpoint.z - ribbon->start.z;
    segmentClosestPoint(&ribbon->start, &direction, (void *)camera, &closest, &parameter);
    x = closest.x - ((f32 *)camera)[0];
    y = closest.y - ((f32 *)camera)[1];
    z = closest.z - ((f32 *)camera)[2];
    sideX = direction.y * z - y * direction.z;
    sideY = direction.z * x - z * direction.x;
    sideZ = direction.x * y - x * direction.y;
    lengthSquared = sideX * sideX + sideY * sideY + sideZ * sideZ;
    if (lengthSquared == 0.0f) {
        sideX = 0.0f;
        sideY = 0.0f;
        sideZ = 0.0f;
    } else {
        scale = arg0->halfWidth / sqrtf(lengthSquared);
        sideX *= scale;
        sideY *= scale;
        sideZ *= scale;
    }
    output->x = (s16)(s32)(ribbon->start.x + sideX);
    output->y = (s16)(s32)(ribbon->start.y + sideY);
    output->z = (s16)(s32)(ribbon->start.z + sideZ);
    output->flags = 0;
    output++;
    output->x = (s16)(s32)(endpoint.x + sideX);
    output->y = (s16)(s32)(endpoint.y + sideY);
    output->z = (s16)(s32)(endpoint.z + sideZ);
    output->flags = 0;
    output++;
    output->x = (s16)(s32)(endpoint.x - sideX);
    output->y = (s16)(s32)(endpoint.y - sideY);
    output->z = (s16)(s32)(endpoint.z - sideZ);
    output->flags = 0;
    output++;
    output->x = (s16)(s32)(ribbon->start.x - sideX);
    output->y = (s16)(s32)(ribbon->start.y - sideY);
    output->z = (s16)(s32)(ribbon->start.z - sideZ);
    output->flags = 0;
    return result;
}


typedef struct Game130240Descriptor {
    s32 flags;
    s32 field4;
    s16 field8;
    s16 fieldA;
    s32 fieldC;
    s32 field10;
    u8 color14[4];
    u8 color18[4];
    u8 alpha;
    u8 kind;
    s16 field1E;
    s16 field20;
    s16 field22;
    f32 field24;
    f32 field28;
    f32 field2C;
    Vec3f position;
    Vec3f velocity;
    Vec3f acceleration;
    f32 field54;
    s32 field58;
    s32 field5C;
    u8 field60;
    u8 field61;
    s8 field62;
    s8 field63;
    s8 field64;
    s8 field65;
    u8 field66;
    u8 pad67[9];
} Game130240Descriptor;

void *func_15130374(void *, u8, s32, u8, s32);
extern s32 D_80088BD0[];

void func_15103254(s16 arg0, u8 arg1, f32 arg2, Vec3f *arg3,
                   u8 arg4, u8 arg5, s32 arg6) {
    s32 index;
    Game130240Descriptor descriptor;
    s32 second;
    s32 first;

    index = randomU32() & 3;
    descriptor.kind = D_80088BD0[index];
    descriptor.field8 = 0x2203;
    descriptor.flags = 0x200005;
    descriptor.field4 = 0x20000;
    descriptor.fieldA = arg0 + 1;
    descriptor.fieldC = 0;
    descriptor.field10 = 0;
    descriptor.color14[0] = 0xFF;
    descriptor.color14[1] = 0xFF;
    descriptor.color14[2] = 0xFF;
    descriptor.color14[3] = 0xFF;
    descriptor.color18[0] = 0xFF;
    descriptor.color18[1] = 0xFF;
    descriptor.color18[2] = 0xFF;
    descriptor.color18[3] = arg1;
    descriptor.alpha = 0xFF;
    descriptor.field2C = arg2;
    descriptor.field28 = arg2;
    descriptor.position = *arg3;
    descriptor.field1E = 3;
    descriptor.field20 = 0x55;
    descriptor.field22 = 1;
    descriptor.velocity.x = 0.0f;
    descriptor.velocity.y = 0.0f;
    descriptor.velocity.z = 0.0f;
    descriptor.acceleration.x = 0.0f;
    descriptor.acceleration.y = 0.0f;
    descriptor.acceleration.z = 0.0f;
    descriptor.field54 = 0.0f;
    descriptor.field24 = 1.0f;
    first = (randomU32() & 1) ? 0x40 : 0;
    second = (randomU32() & 1) ? 0x80 : 0;
    descriptor.field58 = second | 1 | first | 0x8000 | 0x4000 | 0x200 | 0x40000 | 0x800000;
    descriptor.field60 = 6;
    descriptor.field61 = 8;
    descriptor.field62 = -1;
    descriptor.field63 = -1;
    descriptor.field64 = -1;
    descriptor.field65 = 0;
    descriptor.field66 = arg4;
    func_15130374(&descriptor, 1, 0, arg5, arg6);
}
