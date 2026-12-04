#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_E4FF0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_radial_queue_render_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_150B7B40
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct D9ZActor {
    u8 pad0[0x14];
    f32 x, y, z;
    u8 pad20[0x1C];
    f32 scale;
    f32 field40;
    u8 pad44[0x32];
    u16 angle;
    u8 pad78[0x40];
    f32 fieldB8;
    u8 padBC[8];
    f32 fieldC4;
    u8 padC8[0x84];
    f32 field14C;
    f32 field150;
    u8 pad154[0x30];
    s32 field184;
    u8 pad188[0x4C];
    s32 matrices;
} D9ZActor;

typedef struct D9ZPacket {
    f32 field0, field4, field8, fieldC;
    Vec3f angle, scale, position, velocity, acceleration;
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
} D9ZPacket;

typedef struct D9ZBurst {
    Vec3f position;
    f32 sizeBase, sizeRange, growthBase, growthRange, speedBase, speedRange;
    s16 countBase, countRange, yawBase, yawRange, pitchBase, pitchRange;
    s16 fadeBase, fadeRange, lifeBase, lifeRange;
    u8 green, enabled, red, pad3B;
    s32 callbacks[6];
    u8 blue, alphaBase, alphaRange, pad57;
    s32 field58, field5C;
    s32 flags[7];
    u8 flag7C, flag7D, pad7E[2];
    s16 field80, field82;
    s32 field84;
} D9ZBurst;

extern Vec3f D_8009FD30, D_8009FD3C, D_8009FD48;
extern f32 D_8009FD54, D_8009FD58, D_8009FD5C, D_8009FD60, D_8009FD64;
void matrixTransformOffset(f32 *, f32 *, s32);
void collisionHitFromState(Game71820Hit *, void *);
s32 collisionFindGround(Vec3f *, u16, f32, Game71820Hit *);
void func_1514C678(f32, f32, f32, f32, s16, s16, s16, u8, s32, f32, s32, u8);
void *effectSpawn(void *, s32, s32, s32, u8, s32);
void func_15151A38(void *, u8, s32);
void func_150B82D0(f32 *, f32 *, f32 *, f32 *, u8, s32);
void func_150B85C0(Vec3f *, f32 *, f32 *, u8, s32);
f32 randomUnitFloat(void);
f32 sqrtf(f32);
f32 fabsf(f32);
#pragma intrinsic(sqrtf, fabsf)

typedef struct D9AHSide {
    f32 z, x;
} D9AHSide;

void func_150B7B40(D9ZActor *arg0, u8 arg1, s32 arg2) {
    Vec3f pts[2];
    Vec3f pos;
    s8 i;
    f32 sine;
    f32 cosine;
    f32 a;
    f32 b;
    D9ZPacket packet;
    f32 scale;
    s32 matrix;
    f32 factor;
    f32 horizontal;
    D9AHSide offset[1]; // FAKE: `offset->x` keeps cfe's written `product + offset` order (an `offset[1]` subscript is emitted first, swapping the add.s operands)
    Vec3f center;
    f32 height;
    f32 radius;
    f32 ratio;

    if (arg0 == NULL) {
        return;
    }
    if (arg0->matrices != 0) {
        matrixGetTranslation((void *)arg0->matrices, 4, &pts[0].x);
        matrixGetTranslation((void *)arg0->matrices, 5, &pts[1].x);
        matrixGetTranslation((void *)arg0->matrices, 0, &pos.x);
    } else {
        pos.x = arg0->x;
        pos.y = arg0->y;
        pos.z = arg0->z;
        pts[0].x = pos.x + 20.0f;
        pts[0].y = pos.y + 130.0f;
        pts[0].z = pos.z;
        pts[1].x = pos.x - 20.0f;
        pts[1].y = pos.y + 130.0f;
        pts[1].z = pos.z;
    }
    sine = byteAngleSin(arg0->angle >> 8);
    cosine = byteAngleSin((arg0->angle >> 8) + 0x40);
    scale = arg0->scale;
    offset->x = scale * sine;
    offset->z = scale * cosine;
    {
        Vec3f first;

    if (arg0->matrices != 0) {
        Vec3f second;
        f32 dx;
        f32 dy;
        f32 dz;

        matrix = arg0->matrices + 0x80;
        matrixTransformOffset(&D_8009FD30.x, &center.x, matrix);
        matrixTransformOffset(&D_8009FD3C.x, &first.x, matrix);
        matrixTransformOffset(&D_8009FD48.x, &second.x, matrix);
        dy = center.y - first.y;
        dx = second.x - first.x;
        dz = second.z - first.z;
        height = fabsf(dy);
        radius = sqrtf(dx * dx + dz * dz);
    } else {
        func_1515C244(arg0, &center, &radius, &height);
    }
    }
    if (radius) {
        ratio = height / radius;
    } else {
        ratio = 1.0f;
    }
    func_150B82D0(&center.x, &height, &radius, &ratio, arg1, arg2);
    func_150B85C0(&center, &height, &radius, arg1, arg2);
    {
        Game71820Hit hit;
        Vec3f ground;

        ground.x = center.x;
        ground.y = center.y + 100.0f;
        ground.z = center.z;
        collisionHitFromState(&hit, arg0);
        if (collisionFindGround(&ground, 0, center.y - 2000.0f, &hit) != 0) {
            ground.y = hit.height;
            func_1514C678(ground.x, ground.y + 31.0f, ground.z, radius, 0, 0xFF,
                          randomU32() % 11 + 0x1E, 0x19, 0, 0.0f, 0, arg1);
        }
    }
    packet.kind = 0;
    packet.duration = 0x12C;
    packet.field4 = D_8009FD54;
    packet.angle.x = arg0->fieldB8;
    packet.angle.y = arg0->field40;
    packet.angle.z = arg0->fieldC4;
    packet.scale.x = 1.0f;
    packet.scale.y = 1.0f;
    packet.scale.z = 1.0f;
    packet.flags = 0x197D;
    packet.field58 = 0;
    packet.field5C = 0;
    packet.color[0] = 0xFF;
    packet.color[1] = 1;
    packet.color[2] = 0;
    packet.color[3] = 1;
    packet.color[4] = 0;
    packet.color[5] = 1;
    packet.color[6] = 0;
    packet.color[7] = 0;
    packet.color[8] = 0;
    packet.field6A = 0;
    packet.field6C = 0;
    packet.field70 = 0;
    packet.field72 = 1;
    packet.field74 = 0xFF;
    packet.acceleration.z = 0.0f;
    packet.field4C = D_8009FD58;
    a = arg0->field14C;
    if (a > 1.0f) {
        a = 1.0f;
    }
    if (a < 0.5f) {
        a = 0.5f;
    }
    b = arg0->field150;
    if (b > 1.0f) {
        b = 1.0f;
    }
    if (b < 0.5f) {
        b = 0.5f;
    }
    packet.field0 = (28.0f * b + 28.0f * a) * 0.5f;
    packet.field8 = 3.0f * a;
    packet.fieldC = 3.0f * b;
    for (i = 0; i < 2; i++) {
        f32 speed;
        s16 yaw;
        f32 sinYaw;
        s16 pitch;
        f32 cosYaw;
        f32 sinPitch;
        f32 cosPitch;
        D9ZBurst burst;

        speed = randomUnitFloat() * 30.0f * arg0->field150 + 10.0f;
        yaw = randomU32() & 0x7F;
        pitch = -0x20 - (randomU32() & 0x1F);
        sinYaw = byteAngleSin(yaw);
        cosYaw = byteAngleSin(yaw - 0x40);
        sinPitch = byteAngleSin(pitch);
        cosPitch = byteAngleSin(pitch - 0x40);
        packet.position = pts[i];
        horizontal = speed * sinPitch;
        packet.velocity.x = horizontal * cosYaw + offset->x;
        packet.velocity.y = -speed * cosPitch;
        packet.velocity.z = horizontal * sinYaw + offset->z;
        packet.acceleration.x = 30.0f - randomUnitFloat() * 60.0f;
        packet.acceleration.y = 30.0f - randomUnitFloat() * 60.0f;
        effectSpawn(&packet, 3, 2, 0, arg1, 0);
        factor = (arg0->field14C + arg0->field150) * 0.5f / D_8009FD5C;
        burst.position = pts[i];
        burst.sizeBase = 3.0f * factor;
        burst.sizeRange = 3.0f * factor;
        burst.growthBase = D_8009FD60;
        burst.growthRange = D_8009FD64;
        burst.speedBase = 15.0f * factor;
        burst.speedRange = 10.0f * factor;
        burst.countBase = 4;
        burst.countRange = 4;
        burst.yawBase = 0;
        burst.yawRange = 0xFF;
        burst.pitchBase = -0x3F;
        burst.pitchRange = 0x4B;
        burst.fadeBase = 3;
        burst.fadeRange = 3;
        burst.lifeBase = 0x32;
        burst.lifeRange = 0x14;
        burst.green = 1;
        burst.enabled = 0x21;
        burst.red = 0x48;
        burst.callbacks[0] = 1;
        burst.callbacks[1] = 0;
        burst.callbacks[2] = 0;
        burst.callbacks[3] = 0;
        burst.callbacks[4] = 0;
        burst.callbacks[5] = 0;
        burst.blue = 0;
        burst.alphaBase = 0x9B;
        burst.alphaRange = 0x64;
        burst.field58 = 3;
        burst.field5C = 0xFF;
        burst.flags[0] = 0;
        burst.flags[1] = 0x220005;
        burst.flags[2] = 0x1D0600;
        burst.flags[3] = 1;
        burst.flags[4] = 0x3B;
        burst.flags[5] = 0x80;
        burst.flags[6] = 0x20;
        burst.flag7C = 0;
        burst.flag7D = 7;
        burst.field80 = 0xA;
        burst.field82 = 0x19;
        burst.field84 = arg0->field184;
        func_15151A38(&burst, arg1, arg2);
    }
}
void yawPitchRadiusToVector(s16, s16, f32, void *);
void *func_1518A3C0(Vec3f *, Vec3f *, f32, Vec3f *, Vec3f *, f32, f32, u8, s16, u8, s32, u8, s32);

void func_150B82D0(f32 *arg0, f32 *arg1, f32 *arg2, f32 *arg3, u8 arg4, s32 arg5) {
    s16 yaw;
    s16 pitch;
    Vec3f position;
    Vec3f rotation;
    Vec3f velocity;
    Vec3f acceleration;
    s32 count;

    count = (randomU32() % 26U) + 0x23;
    if (count > 0) {
        do {
            yaw = randomU32() & 0xFF;
            pitch = (randomU32() % 61U) - 0x3F;
            yawPitchRadiusToVector(yaw, pitch, *arg2, &position);
            position.y *= *arg3;
            position.x += arg0[0];
            position.y += arg0[1];
            position.z += arg0[2];
            rotation.x = randomUnitFloat() * 360.0f;
            rotation.y = randomUnitFloat() * 360.0f;
            rotation.z = randomUnitFloat() * 360.0f;
            yawPitchRadiusToVector(yaw, pitch,
                           (randomUnitFloat() * 1221.0f + 1806.0f) * 0.00999999978f,
                           &velocity);
            acceleration.x = (randomUnitFloat() * 3140.0f + -1570.0f) * 0.00999999978f;
            acceleration.y = 0.0f;
            acceleration.z = (randomUnitFloat() * 3140.0f + -1570.0f) * 0.00999999978f;
            func_1518A3C0(&position, &rotation,
                           (randomUnitFloat() * 104.0f + 78.0f) * 0.001f,
                           &velocity, &acceleration,
                           (randomUnitFloat() * 633.0f + -1064.0f) * 0.001f,
                           0.94253397f, 1, (randomU32() % 51U) + 0x4B,
                           0, 0, 0xFF, 1);
            count--;
        } while (count != 0);
    }
}

typedef struct GameE4FF0Descriptor {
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
    u8 pad66[0xA];
} GameE4FF0Descriptor;

void *func_15130374(s32, u8, s32, u8, s32);
extern f32 D_8009FD88;

void func_150B85C0(Vec3f *arg0, f32 *arg1, f32 *arg2, u8 arg3, s32 arg4) {
    GameE4FF0Descriptor descriptor;
    s32 second;
    s32 first;

    descriptor.kind = 0x29;
    descriptor.field8 = 0xE03;
    descriptor.flags = 0x200005;
    descriptor.field4 = 0;
    descriptor.fieldA = (randomU32() % 11U) + 0x23;
    descriptor.fieldC = 0;
    descriptor.field10 = 0;
    descriptor.color18[0] = 0xB0;
    descriptor.color18[1] = 0xA0;
    descriptor.color18[2] = 0x2A;
    descriptor.color14[0] = 0x40;
    descriptor.color14[1] = 0xB;
    descriptor.color14[2] = 0x6A;
    descriptor.color14[3] = 0xFF;
    descriptor.color18[3] = (randomU32() % 51U) + 0x64;
    descriptor.alpha = 0xFF;
    descriptor.field60 = 3;
    descriptor.field61 = 3;
    descriptor.field28 = *arg2 * 20.0f;
    descriptor.field2C = *arg1 * 20.0f;
    descriptor.position = *arg0;
    descriptor.velocity.x = 0.0f;
    descriptor.velocity.y = 0.0f;
    descriptor.velocity.z = 0.0f;
    descriptor.acceleration.x = 0.0f;
    descriptor.acceleration.y = 0.0f;
    descriptor.acceleration.z = 0.0f;
    descriptor.field54 = 0.0f;
    first = (randomU32() & 1) ? 0x40 : 0;
    second = (randomU32() & 1) ? 0x80 : 0;
    descriptor.field58 = second | 0xE01 | first | 0x8000 | 0x4000;
    descriptor.field62 = -1;
    descriptor.field63 = -1;
    descriptor.field1E = 0x19;
    descriptor.field20 = 0xA;
    descriptor.field22 = 0x28;
    descriptor.field64 = -1;
    descriptor.field65 = 0;
    descriptor.field24 = D_8009FD88;
    func_15130374((s32)&descriptor, 1, 0, arg3, arg4);
}
void *func_10022EC0(void *, const void *, u32);
extern f32 D_8009FD8C;
extern f32 D_8009FD90;
extern f32 D_8009FD94;
extern f32 D_8009FD98;
extern f32 D_8009FD9C;
extern f32 D_8009FDA0;

s32 func_150B879C(s32 arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4,
                  s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9,
                  s32 arg10, s32 arg11, s32 arg12, s32 arg13, s32 arg14) {
    f32 extra;
    s16 angle;
    GameE4FF0Descriptor descriptor;
    void *object;
    s32 second;
    s32 first;

    descriptor.kind = 0x29;
    descriptor.field8 = 0xE03;
    descriptor.flags = 0x200005;
    descriptor.field4 = 0;
    extra = D_8009FD8C;
    descriptor.fieldA = (randomU32() & 0xF) + 0x19;
    descriptor.fieldC = 0;
    descriptor.field10 = 0;
    descriptor.color18[0] = 0xB0;
    descriptor.color18[1] = 0xA0;
    descriptor.color18[2] = 0x2A;
    descriptor.color14[0] = 0x40;
    descriptor.color14[1] = 0xB;
    descriptor.color14[2] = 0x6A;
    descriptor.color14[3] = 0xFF;
    descriptor.color18[3] = (randomU32() % 71U) + 0x3C;
    descriptor.alpha = 0xFF;
    descriptor.field60 = 3;
    descriptor.field61 = 3;
    descriptor.field28 = descriptor.field2C = (randomUnitFloat() * D_8009FD90 + D_8009FD94) * D_8009FD98;
    descriptor.position.x = arg2;
    descriptor.position.y = arg3;
    descriptor.position.z = arg4;
    descriptor.velocity.x = 0.0f;
    descriptor.velocity.y = 0.0f;
    descriptor.velocity.z = 0.0f;
    angle = arg8;
    yawRadiusToXZOffset(angle, (randomUnitFloat() * 154.0f + 205.0f) * D_8009FD9C,
                   &descriptor.acceleration.x, &descriptor.acceleration.z);
    descriptor.acceleration.y = 0.0f;
    descriptor.field54 = 0.0f;
    first = (randomU32() & 1) ? 0x40 : 0;
    if (randomU32() & 1) {
        second = 0x80;
    } else {
        second = 0;
    }
    descriptor.field58 = second | 0xE05 | first | 0x8000 | 0x4000;
    descriptor.field62 = 0xA;
    descriptor.field63 = -1;
    descriptor.field1E = 0x1C;
    descriptor.field20 = 9;
    descriptor.field22 = 0x19;
    descriptor.field64 = -1;
    descriptor.field65 = 0;
    descriptor.field24 = D_8009FDA0;
    object = func_15130374((s32)&descriptor, 1, 4, (u8)arg14, 1);
    if (object != 0) {
        func_10022EC0((u8 *)object + 0xA8, &extra, 4);
    }
    return 1;
}
