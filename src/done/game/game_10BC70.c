#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_10BC70.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_table_runs.md
 */

typedef union Game10BC70Pair {
    s32 value[2];
    f32 f[2];
} Game10BC70Pair;

typedef struct Game10BC70SpawnPacket {
    u8 field0;
    s8 field1;
    s16 field2;
    s16 field4;
    u8 pad6[2];
    s32 field8;
    s32 fieldC;
    u8 colour[4];
    f32 scale[2];
    Vec3f position;
    Vec3f rotation;
    f32 size[3];
    s32 field40;
    u8 field44;
    u8 field45;
    u8 field46;
    u8 field47;
    s32 field48;
    u8 field4C;
    u8 pad4D[3];
    s32 field50;
    s16 field54;
    s16 field56;
} Game10BC70SpawnPacket;

typedef struct Game10BC70Motion {
    Vec3f velocity;
    f32 duration;
    Vec3f side;
    Vec3f forward;
} Game10BC70Motion;

typedef struct Game10BC70Link {
    s16 timer;
    u8 pad2[2];
    s32 source;
    s32 target;
} Game10BC70Link;

typedef struct Game10BC70Emitter {
    u8 pad0;
    u8 flags01;
    u8 pad2[0xA];
    u8 flags0C;
    u8 padD[0x1B];
    Game10BC70Link link;
} Game10BC70Emitter;

void *func_10022EC0(void *, const void *, u32);
f32 randomUnitFloat(void);
void *effectQuadCreate(s32, s32, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);
void scenePointVolumeRandomPoint(s32, void *);
s32 vec3Normalize(f32 *, f32 *, f32 *, f32 *);
extern Game10BC70Pair D_800A0D00;
extern f32 D_800A0D58;
extern u8 defaultVertexColors;
extern Vec3f D_800A5480;
extern s32 frameTicks;

void func_150DE7C0(Game10BC70Emitter *arg0) {
    Game10BC70Link *link;
    Vec3f target;
    Vec3f delta;
    f32 length;
    f32 unused;
    f32 base;
    Game10BC70Motion motion;
    Game10BC70SpawnPacket packet;
    Game10BC70Pair kinds;
    void *result;
    f32 speed;

    link = &arg0->link;
    link->timer -= frameTicks;
    if (link->timer < 0) {
        kinds = D_800A0D00;
        packet.field0 = *(kinds.value + (randomU32() & 1));
        scenePointVolumeRandomPoint(link->source, &packet.position);
        scenePointVolumeRandomPoint(link->target, &target);
        delta.x = target.x - packet.position.x;
        delta.y = target.y - packet.position.y;
        delta.z = target.z - packet.position.z;
        vec3Normalize(&delta.x, &motion.velocity.x, &length, &unused);
        speed = (randomUnitFloat() * 30.0f) + 25.0f;
        base = speed;
        if (packet.field0 == 0xBF) {
            speed = base * D_800A0D58;
        }
        motion.velocity.x *= speed;
        motion.velocity.y *= speed;
        motion.velocity.z *= speed;
        motion.duration = length / speed;
        motion.forward.x = delta.x;
        motion.forward.y = 0.0f;
        motion.forward.z = delta.z;
        vec3Normalize(&motion.forward.x, &motion.forward.x, 0, 0);
        motion.side.x = -motion.forward.z;
        motion.side.y = 0.0f;
        motion.side.z = motion.forward.x;
        packet.rotation = D_800A5480;
        packet.field1 = 0;
        packet.field2 = 0x3B03;
        packet.field4 = 0x12C;
        packet.field8 = 0;
        packet.fieldC = 0;
        packet.colour[0] = 0xFF;
        packet.colour[1] = 0xFF;
        packet.colour[2] = 0xFF;
        packet.colour[3] = 0xFF;
        randomUnitFloat();
        packet.scale[1] = 706.0f;
        packet.scale[0] = 706.0f;
        packet.rotation = D_800A5480;
        packet.field40 = 0x065C0000;
        packet.field44 = 0xFF;
        packet.field45 = 0xFF;
        packet.field46 = 0;
        packet.field47 = 7;
        packet.field48 = 0;
        packet.field4C = 0xFF;
        packet.field50 = 0;
        packet.field54 = 1;
        packet.field56 = 0xFF;
        packet.size[0] = 1.0f;
        packet.size[1] = 1.0f;
        packet.size[2] = 1.0f;
        result = effectQuadCreate((s32)&packet, (s32)&defaultVertexColors, 0x28, 0, 0,
                               0x26, 0, 3, 0xFF, 0x28, arg0->flags0C, arg0->flags01);
        if (result != 0) {
            func_10022EC0((u8 *)result + 0x110, &motion, sizeof(motion));
        }
        link->timer = (randomU32() % 201U) + 0xC8;
    }
}
extern f32 frameDelta;

s32 func_150DEACC(void *arg0) {
    *(f32 *)((u8 *)arg0 + 0x34) = (f32) ((*(f32 *)((u8 *)arg0 + 0x110) * frameDelta) + *(f32 *)((u8 *)arg0 + 0x34));
    *(f32 *)((u8 *)arg0 + 0x38) = (f32) ((*(f32 *)((u8 *)arg0 + 0x114) * frameDelta) + *(f32 *)((u8 *)arg0 + 0x38));
    *(f32 *)((u8 *)arg0 + 0x3C) = (f32) ((*(f32 *)((u8 *)arg0 + 0x118) * frameDelta) + *(f32 *)((u8 *)arg0 + 0x3C));
    *(f32 *)((u8 *)arg0 + 0x11C) = (f32) (*(f32 *)((u8 *)arg0 + 0x11C) - frameDelta);
    if (*(f32 *)((u8 *)arg0 + 0x11C) < 0.0f) {
        return 0;
    }
    return 1;
}
s32 effectQuadVerticesFromAxes(s32, s32, s32, s16);
extern s32 maxPlayerIndex;
extern void *cameras;

s32 func_150DEB58(s32 arg0, s16 arg1) {
    if (*(f32 *)(((u8 *)cameras + (maxPlayerIndex * 0x9A0)) + 0x388) < 5.0f) {
        return 0;
    }
    return effectQuadVerticesFromAxes(arg0, arg0 + 0x120, arg0 + 0x12C, arg1);
}
