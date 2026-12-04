#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_10C170.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 *
 * TODO: Implement these source-unit functions:
 * - func_150DECC0
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct D9FSpawnParams {
    f32 scale[4];
    Vec3f rotation;
    Vec3f size;
    Vec3f position;
    Vec3f velocity;
    Vec3f field40;
    f32 field4C;
    s32 field50;
    s16 field54;
    s16 field56;
    u8 field58;
    u8 pad59[3];
    s32 field5C;
    u8 colour[9];
    u8 pad69;
    s8 field6A;
    u8 pad6B;
    s32 field6C;
    u8 field70;
    u8 pad71;
    s16 field72;
    s16 field74;
    u8 pad76[2];
    s32 field78;
} D9FSpawnParams;

typedef struct D9FEmitter {
    s16 count;
    u8 pad2[2];
    Vec3f position;
    s16 field10;
    u8 pad12[2];
    f32 radius;
    s16 pitchBase, pitchRange;
    s16 yawBase, yawRange;
    f32 speedBase, speedRange;
    f32 upBase, upRange;
    Vec3f direction;
    f32 sizeBase, sizeRange;
    f32 spinBase, spinRange;
    f32 rollBase, rollRange;
    u8 spawn, alternate;
    s16 first, last;
} D9FEmitter;

void *func_10022EC0(void *, const void *, u32);
void *effectSpawnWithParams(void *, s32, s32, s32, s32, u8, s32);
void func_151A6F00(D9FEmitter *, u8, u8, s32);
void *func_151541B8(void *, f32, f32, f32, f32, u8, s32);
void func_151D5334(void *, f32, f32, f32, u8, u8, s32);
void func_151D5514(f32 *, u8, s32);
f32 randomUnitFloat(void);
extern struct108 *cameras;
extern s32 renderPlayerIndex;
extern Vec3f D_800A5480;
extern Vec3f D_800A0D60[15];
extern f32 D_800A0E14[15];
extern f32 D_800A0E50[15];
extern f32 D_800A0E8C[15];
extern f32 D_800A0EC8[15];
extern f32 D_80088960[];
extern f32 D_8008896C[];

void func_150DECC0(Vec3f *pos, u8 arg1, s32 arg2) {
    s32 angle;
    s32 i;

    angle = cameras[renderPlayerIndex].viewYawDegrees * 0.71111113f;
    {
        D9FSpawnParams params;
        u8 kind;

        params.scale[0] = 15.0f;
        params.scale[1] = 0.2f;
        params.scale[3] = 1.0f;
        params.scale[2] = 1.0f;
        params.rotation = D_800A5480;
        params.size.x = 1.0f;
        params.size.y = 1.0f;
        params.size.z = 1.0f;
        params.field40.y = 0.0f;
        params.field50 = 0x29E9;
        params.field58 = 0;
        params.field5C = 0;
        params.colour[0] = 0xFF;
        params.colour[1] = 0xD;
        params.colour[2] = 0;
        params.colour[3] = 0xA;
        params.colour[4] = 0;
        params.colour[5] = 0;
        params.colour[6] = 0;
        params.colour[7] = 0;
        params.colour[8] = 2;
        params.field6A = 2;
        params.field6C = 0;
        params.field70 = 0;
        params.field72 = 0x23;
        params.field74 = 7;
        params.field78 = 0;
        params.velocity.x = 0.0f;
        params.velocity.z = 0.0f;
        for (i = 0; i < 15; i++) {
            kind = D_800A0EC8[i];
            params.position.x = D_800A0D60[i].x + pos->x;
            params.position.y = D_800A0D60[i].y + pos->y;
            params.position.z = D_800A0D60[i].z + pos->z;
            params.velocity.y = D_80088960[kind] + randomUnitFloat() * D_8008896C[kind];
            params.field40.x = D_800A0E8C[i] * D_800A0E50[i] * 0.019000001f;
            params.field40.z = D_800A0E8C[i] * D_800A0E14[i] * 0.019000001f;
            params.field4C = randomUnitFloat() * 0.208f + -1.0320001f;
            params.field54 = randomU32() % 111 + 130;
            if (randomU32() & 1) {
                params.field56 = 0xC4;
            } else {
                params.field56 = 0xC5;
            }
            effectSpawnWithParams(&params, 3, 0xFF, 0, 0, arg1, arg2);
        }
    }
    func_15165F80(-1, pos->x, pos->y, pos->z, 30, 50, 0, arg1, arg2);
    func_151D5404(pos, 506.0f, 1013.0f, 0.0009871669f, 15, 20, arg1, arg2);
    func_151D5334(pos, 506.0f, 1013.0f, 0.0009871669f, 5, arg1, arg2);
    func_151D5514(&pos->x, arg1, arg2);
    func_151D3FF4(&pos->x, arg1, arg2);
    {
        D9FEmitter emitter;
        f32 random;

        random = randomUnitFloat();
        func_151541B8(pos, random * 4.0f + 12.0f, 1.6409999f, randomU32() % 56 + 200, 0.0f, arg1, arg2);
        emitter.count = (randomU32() & 3) + 3;
        emitter.field10 = 0xBE;
        emitter.radius = 250.0f;
        emitter.pitchBase = angle - 0x40;
        emitter.pitchRange = 0x80;
        emitter.yawBase = -0x3F;
        emitter.yawRange = 0x5A;
        emitter.position = *pos;
        emitter.speedBase = 5.0f;
        emitter.speedRange = 10.0f;
        emitter.upBase = 15.0f;
        emitter.upRange = 15.0f;
        emitter.direction.x = 0.0f;
        emitter.direction.y = 0.0f;
        emitter.direction.z = 0.0f;
        emitter.sizeBase = 0.25f;
        emitter.sizeRange = 0.5f;
        emitter.spinBase = -0.7f;
        emitter.spinRange = -0.62f;
        emitter.rollBase = -5.0f;
        emitter.rollRange = 10.0f;
        emitter.spawn = 1;
        emitter.alternate = 1;
        emitter.first = 100;
        emitter.last = 50;
        func_151A6F00(&emitter, 0, arg1, arg2);
    }
    {
        Vec3f position;
        void *created;

        position = *pos;
        created = effectTimedCreate(0xF, 8, -1, -1, 1, 0, 0xC, arg1, arg2);
        if (created != NULL) {
            func_10022EC0((u8 *)created + 0x28, &position, sizeof(Vec3f));
        }
    }
}

extern s32 func_1504697C(Vec3f *, u16, f32, Game71820Hit *);
extern void func_150E83AC(Vec3f *, s16, u8, s32);
void effectScatterOnGround(Vec3f *, f32, f32, f32 *, s32, u8, s32, u8, s32);

void func_150DF334(void *arg0) {
    Vec3f *position;
    Game71820Hit hit;
    u8 flag;
    Vec3f alternate;
    Vec3f start;
    Vec3f result;

    flag = 0;
    position = (Vec3f *)((u8 *)arg0 + 0x28);
    start.x = position->x;
    start.y = position->y + 500.0f;
    start.z = position->z;
    if (func_1504697C(&start, 0, start.y - 1000.0f, &hit) != 0) {
        alternate.x = position->x;
        alternate.y = hit.height;
        alternate.z = position->z;
        flag = 1;
    }
    func_150E83AC(flag ? &alternate : position, (s16)((randomU32() % 62U) + 0x78),
                  *(u8 *)((u8 *)arg0 + 0xC), *(u8 *)((u8 *)arg0 + 1));
    result = *(flag ? &alternate : position);
    result.y += 500.0f;
    effectScatterOnGround(&result, result.y - 1000.0f, 250.0f, &hit.height, (randomU32() % 3U) + 3, 1, 0,
                  *(u8 *)((u8 *)arg0 + 0xC), *(u8 *)((u8 *)arg0 + 1));
}
typedef struct Game10C170Particle {
    Vec3f position;
    f32 field0C;
    f32 field10;
    f32 field14;
    f32 field18;
    f32 field1C;
    s16 field20;
    s16 field22;
    s16 field24;
    u8 field26;
    u8 field27;
    u8 field28;
    u8 field29;
    s16 field2A;
    u8 field2C;
    u8 field2D;
    u8 field2E;
    u8 field2F;
    s32 field30;
    u8 field34;
    f32 field38;
    f32 field3C;
    f32 field40;
    f32 field44;
} Game10C170Particle;

void *func_15149550(f32 *, u8, u8, u8, u8, s32);

void func_150DF4B8(Vec3f *arg0, s32 arg1, s32 arg2, u8 arg3, s32 arg4) {
    Game10C170Particle particle;
    f32 firstScale;
    f32 secondScale;
    s32 count;

    particle.position = *arg0;
    firstScale = randomUnitFloat() * 0.5f + 1.0f;
    secondScale = randomUnitFloat() * 0.5f + 1.0f;
    particle.field0C = 22.6f * firstScale;
    particle.field14 = 13.786f * firstScale;
    particle.field10 = 57.969f * secondScale;
    particle.field18 = 42.714f * secondScale;
    particle.field1C = 118.763f * secondScale;
    particle.field20 = 0x6231; particle.field22 = 0x1A4D;
    particle.field24 = randomU32() % 151 + 150;
    particle.field26 = 0;
    particle.field27 = 0;
    particle.field28 = 0;
    particle.field29 = 0xFF;
    particle.field2A = 1;
    particle.field2C = randomU32() % 156 + 100;
    particle.field2D = 0xFF;
    particle.field2E = 0;
    particle.field2F = 1;
    particle.field30 = 0;
    particle.field34 = 0xF;
    particle.field38 = 0.0f;
    particle.field3C = 10000.0f;
    particle.field40 = 0.045f;
    particle.field44 = 0.7f;
    func_15149550(&particle.position.x, 10, 0, 0, arg3, arg4);
    count = randomU32() % 3 + 1;
    for (; count > 0; count--) {
        yawRadiusToXZOffset(randomU32() & 0xFF, 30.0f, &particle.position.x, &particle.position.z);
        particle.position.x += arg0->x;
        particle.position.z += arg0->z;
        firstScale = randomUnitFloat() * 0.5f + 0.75f;
        secondScale = randomUnitFloat() * 0.5f + 0.75f;
        particle.field0C = 22.6f * firstScale;
        particle.field14 = 13.786f * firstScale;
        particle.field10 = 57.969f * secondScale;
        particle.field18 = 42.714f * secondScale;
        particle.field1C = 118.763f * secondScale;
        particle.field24 = randomU32() % 151 + 150;
        particle.field2C = randomU32() % 156 + 100;
        particle.field2F = 0;
        func_15149550(&particle.position.x, 10, 0, 0, arg3, arg4);
    }
}
