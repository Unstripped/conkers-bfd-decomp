#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_111670.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_state_resource_helpers.md
 *
 * TODO: Implement these source-unit functions:
 * - surfaceEffectSpawn
 * - func_150E4928
 * - effectBounceOffSurface
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

f32 func_15047D60(f32);
f32 func_15047C00(f32);
extern s16 surfaceEffectAreaOrigin[];
extern void *cameras;

void surfaceEffectAreaOriginUpdate(void) {
    s32 x;
    s32 y;
    s32 z;
    f32 zero = 0.0f;
    f32 horizontal;
    f32 depth;
    f32 trig;
    f32 cosine;
    f32 angle;

    x = (s32)*(f32 *)((u8 *)cameras + 0x2F8);
    y = (s32)*(f32 *)((u8 *)cameras + 0x2FC);
    z = (s32)*(f32 *)((u8 *)cameras + 0x300);
    angle = *(f32 *)((u8 *)cameras + 0x398);
    trig = func_15047D60(angle);
    cosine = func_15047C00(angle);
    horizontal = 500.0f * trig;
    depth = -500.0f * cosine;
    angle = *(f32 *)((u8 *)cameras + 0x3A0);
    trig = func_15047D60(angle);
    cosine = func_15047C00(angle);
    x = (s32)((f32)x + (zero + (depth * trig)));
    z = (s32)((f32)z + ((depth * cosine) - zero));
    y = (s32)((f32)y + horizontal);
    surfaceEffectAreaOrigin[0] = x;
    surfaceEffectAreaOrigin[2] = z;
    surfaceEffectAreaOrigin[1] = y;
}
/* Call context: func_1510F8CC: matched US definition in src/game/game_13BB20.c */
s32 func_1510F8CC(s32);

void surfaceEffectSpawn(f32, f32, f32, s32, s32, s32, s32); /* extern */
s32 collisionNearestGroundBelow(s32, s32, s32, s32 *);        /* extern */
extern s32 collisionTriangles;
extern s32 lastSlotTriangleCount;
extern s32 *triangleAttributes;

void surfaceEffectsSpawnRandom(s32 count) {
    s32 x;
    s32 y;
    s32 z;
    s32 baseX;
    s32 result;
    s32 baseZ;
    s32 index;
    s32 i;
    f32 limit;
    s32 surface;

    surface = 0;
    limit = -10000.0f;
    baseX = (s32) surfaceEffectAreaOrigin[0];
    baseZ = (s32) surfaceEffectAreaOrigin[2];
    for (i = 0; i < count; i++) {
        y = 10000;
        x = ((s32)randomU32() % 500) + baseX;
        z = ((s32)randomU32() % 500) + baseZ;
        y = collisionNearestGroundBelow(x, y, z, &surface);
        if ((limit != (f32) y) && (surface != 0)) {
            index = (s32) (surface - collisionTriangles) / 12;
            if ((index >= 0) && (index < lastSlotTriangleCount)) {
                result = func_1510F8CC(triangleAttributes[index]);
                if (result != 0) {
                    surfaceEffectSpawn((f32) x, (f32) y, (f32) z, 0, result, surface, 0xFF);
                }
            }
        }
    }
}
void surfaceEffectsUpdate(s32 arg0) {
    surfaceEffectAreaOriginUpdate();
    surfaceEffectsSpawnRandom(arg0 / 30);
}
typedef struct {
    u16 object, particle;
    u8 chance, secondary, minimum, range;
} GameE4550Material;

typedef struct {
    u8 pad00[0x84];
    u16 width, height;
    u8 pad88[4];
    s16 x, y, z, scaleX, scaleY;
    u8 pad96[2];
    s16 flags;
    u8 pad9A[6];
    u8 kind, padA1, type, padA3, alpha, padA5[3];
} GameE4550Packet;

void func_100226F0(void *, s32);
s32 func_151EF610(void);
void func_1516865C(u8 *, u8, u8, u8, u8);
void surfaceEffectSpawnSecondary(f32, f32, f32, s32, s32, s32, s32);
void func_15171D4C(f32, f32, f32, s32, s32, s32, f32, s32, s32, s32, s32, s32, s32, s32);
void func_15171F04(f32, f32, f32, s32, s16, u16, u8, s32, s32, s32, s32, u8, s32);
void func_151C329C(Vec3f *, u8, s32);
extern GameE4550Material surfaceMaterialEffects[];
extern u16 surfaceEffectObjectSizes[][2];
extern f32 surfaceEffectCountScale[];
extern u8 D_800D9963[];

void surfaceEffectSpawn(f32 x, f32 y, f32 z, s32 sizeClass,
                   s32 material, s32 surface, s32 slot) {
    s32 count;
    s32 lifetime;
    s32 special;
    s32 type;
    GameE4550Packet packet;

    lifetime = 120;
    special = 0;
    if (material & 0x8000) {
        material ^= 0x8000;
        special = 0x8000;
    }
    if (surfaceMaterialEffects[material].particle != 0) {
        count = surfaceMaterialEffects[material].minimum + func_151EF610() % surfaceMaterialEffects[material].range + 1;
        if (sizeClass != 1) lifetime = 30;
        type = surfaceMaterialEffects[material].particle;
        count = surfaceEffectCountScale[sizeClass] * count;
        if (type == 0x13) {
            func_15171D4C(x, y, z, 30, 0, 0x13, 0.0f,
                          0, count, 0xF, 0x55, 0, 0xFF, 0);
        } else if (surface != 0) {
            func_15171F04(x, y, z, surface, lifetime,
                          0xB5AD, type, count, 0, 0, 0, 0xFF, 0);
        } else {
            func_15171D4C(x, y, z, (s16)lifetime, 0xB5AD,
                          type, 0.0f, 0, count, 0, 0, 0, 0xFF, 0);
        }
    }
    type = surfaceMaterialEffects[material].secondary;
    if (type != 0) {
        surfaceEffectSpawnSecondary(x, y, z, type | special, sizeClass, surface, slot);
    }
    if (sizeClass != 0 && func_151EF610() % 100 < surfaceMaterialEffects[material].chance) {
        {
            Vec3f position;

            position.x = x;
            position.y = y + 20.0f;
            position.z = z;
            func_151C329C(&position, 0xFF, 1);
        }
        if (slot != 0xFF) D_800D9963[slot * 0x1C] = 100;
    } else if (slot != 0xFF) D_800D9963[slot * 0x1C] = 0;
    if (surfaceMaterialEffects[material].object != 0) {
        func_100226F0(&packet, 0xA8);
        packet.x = x;
        packet.y = y;
        packet.z = z;
        packet.type = 0xD;
        packet.kind = surfaceMaterialEffects[material].object;
        packet.width = surfaceEffectObjectSizes[sizeClass][0];
        packet.height = surfaceEffectObjectSizes[sizeClass][1];
        packet.flags = 0x2A00;
        packet.scaleX = 1;
        packet.scaleY = 1;
        packet.alpha = 0xFF;
        func_1516865C((u8 *)&packet, 0xB4, 0xB4, 0xB4, 0xFF);
        func_15168800(&packet, 0xFF, 0);
    }
}
typedef struct GameE4928State {
    u8 pad00[0x10];
    s16 x;
    u8 pad12[2];
    s16 z;
    u8 pad16[0xA];
    u8 *buffers[2];
    u8 pad28[0x18];
    s32 material;
    s32 *materials;
    u8 pad48[8];
    u16 radius;
    u8 pad52[6];
    u16 firstSurface;
} GameE4928State;

typedef struct GameE4928Vertex {
    s16 x, y, z;
    u8 other[10];
} GameE4928Vertex;

s32 func_150A43E0(s32, s32, s32, void *);
void func_150A44F0(s32, void *, s32);
void matrixTransformPoint(void *, f32, f32, f32, f32 *, f32 *, f32 *);
s32 func_151EF610(void);
extern f32 D_800A1128;
extern u8 drawBufferIndex;
extern u8 groundHits[];
extern s32 placedObjectCount, placedObjects;

#pragma GLOBAL_ASM("asm/nonmatchings/game_111670/func_150E4928.s")

extern s32 frameTicks;

typedef struct {
    u8 pad0[0x90];
    s32 f90;
    s16 f94;
    s16 f96;
    s16 f98;
    u8 pad9A[0xA2 - 0x9A];
    s16 fA2;
    s16 fA4;
    u8 padA6[0xB4 - 0xA6];
    u8 fB4;
} Game111670Fader;

void func_150E4CBC(Game111670Fader *a) {
    if (a->f90 < 9) {
        a->fA4 = (f32)(a->f90 * 90 / 9 * a->f96) * 0.00390625f;
    } else {
        a->fA4 = ((90 - (a->f90 * 90 - 810) / 600) * a->f96) * 0.00390625f;
        if (a->fB4 > frameTicks * 17) {
            a->fB4 -= frameTicks * 17;
        } else {
            a->f98 = -1;
        }
    }
    a->fA2 = (s32)(a->f94 * 14.0f) >> 8;
    if (a->f90 > 0x260) {
        a->f98 = -1;
    }
    a->f90 += frameTicks;
}
typedef struct GameE4E04Triangle {
    f32 values[3][3];
} GameE4E04Triangle;

typedef struct GameE4E04Packet {
    void *data;
    u8 pad04[8];
    s16 field0C, field0E;
    s16 x, y, z;
    s16 velocityX, velocityZ;
    u8 pad1A[5];
    s8 field1F;
    s16 velocityY;
    s16 field22;
    s16 field24, field26;
    s16 field28;
    s8 field2A;
    u8 pad2B;
    u8 red, green, blue, alpha;
    u8 pad30[4];
    s16 field34;
    u8 pad36[2];
} GameE4E04Packet;

void func_150440A0(void *, f32, f32, f32, f32, f32, f32, f32, f32, f32);
f32 randomUnitFloat(void);
void func_15049350();
void func_150E5558(f32, f32, f32, f32, f32, f32, s32, s32);
extern f32 trianglePlaneNormalX, trianglePlaneNormalY, trianglePlaneNormalZ;
extern u8 D_8009187C[], D_800918A0[], D_800918AC[], D_80090520[];
extern u8 D_800D9960[];
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
f32 fabsf(f32);
#pragma intrinsic(fabsf)

void surfaceEffectSpawnSecondary(f32 originX, f32 originY, f32 originZ, s32 secondaryType, s32 sizeClass, s32 surface, s32 slot) {
    f32 base;
    f32 range;
    f32 x;
    f32 y;
    f32 z;
    s32 noMatrix;
    s32 doubled;
    s32 i;
    GameE4E04Triangle triangle;
    f32 nx;
    f32 ny;
    f32 nz;
    f32 length;
    f32 speed;
    f32 matrix[16];
    GameE4E04Packet packet;
    f32 scale;
    s32 count;
    s32 ok;
    s32 skip;
    u8 angle;

    scale = 815.0f;
    ok = 1;
    count = 1;
    noMatrix = 0;
    doubled = 0;
    skip = 0;
    speed = scale;
    func_100226F0(&packet, 0x38);
    if (secondaryType & 0x8000) {
        skip = 1;
        secondaryType ^= 0x8000;
    }
    if (surface != 0) {
        for (i = 0; i < 3; i++) {
            triangle.values[i][0] = ((s16 **)surface)[i][0];
            triangle.values[i][1] = ((s16 **)surface)[i][1];
            triangle.values[i][2] = ((s16 **)surface)[i][2];
        }
        func_15049350(triangle);
        nx = -trianglePlaneNormalX;
        ny = -trianglePlaneNormalY;
        nz = -trianglePlaneNormalZ;
        length = sqrtf(nx * nx + ny * ny + nz * nz);
        if (length < 0.0001f) {
            return;
        }
        nx /= length;
        ny /= length;
        nz /= length;
        if (slot != 0xFF && fabsf(ny) < 0.9f) {
            func_150440A0(matrix, 0.0f, 0.0f, 0.0f, nx, ny, nz, 0.0f, 1.0f, 0.0f);
            matrixTransformPoint(matrix, 0.0f, 0.0f, 1.0f, (f32 *)(D_800D9960 + slot * 0x1C + 0x10),
                          (f32 *)(D_800D9960 + slot * 0x1C + 0x14), (f32 *)(D_800D9960 + slot * 0x1C + 0x18));
        } else {
            noMatrix = 1;
        }
    } else {
        noMatrix = 1;
    }
    if (slot != 0xFF && noMatrix != 0) {
        D_800D9963[slot * 0x1C] = 0;
    }
    if (skip != 0) {
        return;
    }
    packet.x = (s32)originX;
    packet.y = (s32)originY;
    packet.z = (s32)originZ;
    packet.red = 0xB4;
    packet.green = 0xB4;
    packet.blue = 0xB4;
    packet.alpha = 0xFF;
    packet.field1F = -1;
    packet.field34 = 0;
    packet.field0C = 0;
    packet.field0E = 0;
    base = (f32)surfaceEffectObjectSizes[sizeClass][1] * 95.0f * 0.00390625f;
    range = (f32)surfaceEffectObjectSizes[sizeClass][1] * 130.0f * 0.00390625f;
    if (secondaryType == 0x11) {
        packet.data = D_8009187C;
    } else if (secondaryType == 0xA) {
        packet.data = D_800918A0;
    } else if (secondaryType == 4 || secondaryType == 9) {
        packet.data = D_800918A0;
    } else if (secondaryType == 8) {
        packet.data = D_80090520;
        base = 180.0f;
        range = 200.0f;
    } else {
        packet.data = D_800918AC;
    }
    if (sizeClass == 2) {
        doubled = 1;
        packet.field22 = -0x175;
        count = 12;
        speed *= 0.5f * (f32)(func_151EF610() % 3 + 1);
    } else if (sizeClass == 0) {
        packet.field22 = -0xDA;
        count = 12;
        speed = scale * 0.5f;
    } else {
        packet.field22 = -0xDA;
    }
    while (count-- && ok) {
        f32 velocity;
        velocity = randomUnitFloat() * 957.0f + speed;
        angle = func_151EF610() % 256;
        if (doubled != 0) {
            velocity += velocity;
        }
        if (noMatrix != 0) {
            nx = func_15048A40(angle);
            ny = 1.0f;
            nz = func_150489B0(angle);
        } else {
            scale = func_15048A40(angle);
            matrixTransformPoint(matrix, scale * 0.5f, func_150489B0(angle) * 0.5f, 1.0f,
                          &nx, &ny, &nz);
        }
        x = 0.315f * nx;
        y = ny;
        z = 0.315f * nz;
        packet.field28 = func_151EF610() % 2 + 0x182;
        packet.velocityX = velocity * x;
        packet.velocityY = velocity * y;
        packet.velocityZ = velocity * z;
        func_151EF610();
        packet.field2A = 0xA;
        packet.field24 = randomUnitFloat() * range + base;
        packet.field26 = randomUnitFloat() * range + base;
        if (func_15167D84(&packet, 0, 0, -1, 0xFF, 0) == NULL) {
            ok = 0;
        }
    }
    if ((secondaryType == 4 || secondaryType == 9 || secondaryType == 5) && func_151EF610() % 5 == 0) {
        func_150E5558(originX, originY, originZ, nx, ny, nz, secondaryType, sizeClass);
    }
}
typedef struct Game111670Effect {
    f32 field0, field4, field8, fieldC;
    f32 angle[3], scale[3], position[3], velocity[3], acceleration[3];
    f32 field4C;
    s32 flags;
    s16 duration, kind;
    u8 field58, pad59[3];
    s32 field5C;
    u8 color[9], pad69, field6A, pad6B;
    s32 field6C;
    u8 field70, pad71;
    s16 field72, field74;
    u8 pad76[6];
} Game111670Effect;

void func_100226F0(void *, s32);
f32 func_150484A0(f32, f32);
s32 func_151EF610(void);
void *effectSpawn(void *, s32, s32, s32, u8, s32);

void func_150E5558(f32 x, f32 y, f32 z, f32 normalX,
                   f32 normalY, f32 normalZ, s32 type, s32 unused) {
    Game111670Effect packet;
    f32 pitch;
    register f32 yaw;
    f32 fraction, one;

    func_100226F0(&packet, 0x7C);
    if (normalY != 0.0f) {
        pitch = func_150484A0(normalX, normalY) * 57.295776f;
    } else {
        pitch = 90.0f;
    }
    if (normalZ != 0.0f) {
        yaw = func_150484A0(normalX, normalZ) * 57.295776f;
    } else {
        yaw = 90.0f;
    }
    one = 1.0f;
    packet.angle[1] = yaw;
    packet.angle[2] = pitch;
    packet.scale[0] = one;
    packet.scale[1] = one;
    packet.scale[2] = one;
    packet.field0 = one;
    packet.field8 = 0.17f;
    packet.fieldC = 0.17f;
    packet.position[0] = x;
    packet.position[1] = y;
    packet.position[2] = z;
    packet.angle[0] = 0.0f;
    if (type == 4) {
        packet.kind = 6;
        packet.field4 = 0.6f;
    } else if (type == 9) {
        packet.kind = 8;
        packet.field4 = 0.3f;
    } else {
        packet.kind = 7;
        packet.field4 = 0.3f;
    }
    packet.duration = func_151EF610() % 60 + 60;
    packet.flags = 0x29E9;
    fraction = randomUnitFloat();
    packet.field4C = -0.78f;
    yaw = fraction * 4.6f + 1.5f;
    packet.velocity[0] = yaw * normalX;
    packet.velocity[1] = -yaw * normalY;
    packet.velocity[2] = yaw * normalZ;
    packet.acceleration[0] = randomUnitFloat() * 6.0f + -3.0f;
    packet.acceleration[2] = randomUnitFloat() * 6.0f + -3.0f;
    fraction = randomUnitFloat() * 6.0f + -3.0f;
    packet.field58 = 0;
    packet.field5C = 0;
    packet.acceleration[1] = fraction;
    packet.color[0] = 0xFF;
    packet.color[1] = 1;
    packet.color[2] = 0;
    packet.color[3] = 3;
    packet.color[4] = 0;
    packet.color[5] = 0;
    packet.color[6] = 0;
    packet.color[7] = 0;
    packet.color[8] = 0;
    packet.field6A = 2;
    packet.field6C = 0;
    packet.field70 = 0;
    packet.field72 = 0x20;
    packet.field74 = 7;
    effectSpawn(&packet, 3, 0xFF, 0, 0xFF, 0);
}

typedef struct Game111670Point {
    f32 values[3];
} Game111670Point;

typedef struct Game111670Triangle {
    Game111670Point vertices[3];
} Game111670Triangle;

typedef struct Game111670PackedPoint {
    s16 values[3];
} Game111670PackedPoint;

typedef struct Game111670Motion {
    u8 pad0[0x10];
    f32 heightFactor, bounce;
    u8 pad18[0x24];
    f32 height;
    u8 pad40[4];
    f32 velocity[3], acceleration[3];
    u8 pad5C[4];
    u32 flags;
} Game111670Motion;

void vec3Subtract(void *, void *, void *);
void vec3Scale(void *, f32, void *);
f32 func_150AD900(f32 *, f32 *);
f32 func_150AD930(void *);
void func_15049350(Game111670Triangle);
extern f32 D_800A1160, D_800A1164, D_800A1168;

s32 effectBounceOffSurface(Game111670Motion *motion, s32 unused1, s32 unused2, s32 unused3,
                  f32 height, Game111670PackedPoint *vertices) {
    Game111670Triangle triangle;
    f32 value;
    f32 scalar;
    f32 factor;
    s32 i;

    motion->height = motion->heightFactor * D_800A1160 + height;
    if (motion->velocity[1] > -2.0f) {
        motion->velocity[0] = 0.0f;
        motion->flags &= ~0x6FU;
        motion->velocity[1] = 0.0f;
        motion->velocity[2] = 0.0f;
    } else {
        f32 velocity[3];
        Vec3f normal;
        f32 unit[3];

        if (vertices != 0) {
            for (i = 0; i != 3; i++) {
                triangle.vertices[i].values[0] = vertices[i].values[0];
                triangle.vertices[i].values[1] = vertices[i].values[1];
                triangle.vertices[i].values[2] = vertices[i].values[2];
            }
            func_15049350(triangle);
            normal.x = -trianglePlaneNormalX;
            normal.y = -trianglePlaneNormalY;
            normal.z = -trianglePlaneNormalZ;
            scalar = func_150AD930(&normal);
            if (D_800A1164 < scalar) {
                vec3Scale(&normal, 1.0f / scalar, unit);
                velocity[0] = motion->velocity[0];
                velocity[1] = motion->velocity[1];
                velocity[2] = motion->velocity[2];
                scalar = func_150AD900(unit, velocity);
                vec3Scale(unit, 2.0f * scalar, &normal);
                vec3Subtract(velocity, &normal, &normal);
                value = motion->bounce;
                factor = D_800A1168;
                motion->velocity[0] = value * normal.x * factor;
                motion->velocity[1] = value * normal.y;
                motion->velocity[2] = value * normal.z * factor;
            }
        } else {
            value = motion->bounce;
            motion->velocity[0] *= value;
            motion->velocity[1] = -motion->velocity[1] * value;
            motion->velocity[2] *= value;
        }
        value = motion->bounce;
        motion->acceleration[0] *= value;
        motion->acceleration[1] *= value;
        motion->acceleration[2] *= value;
    }
    return 1;
}
