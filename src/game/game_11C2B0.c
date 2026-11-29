#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_11C2B0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_segments_extended.md
 */

void matrixTransformOffset(f32 *, f32 *, s32);
s32 lightEffectCreate(u8 *, s32 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 func_150EEF80(void *, u8, u8, s32);
extern u8 D_800A15F0[];
extern u8 D_800A1638[];
extern u8 D_800A163C[];

void func_150EEE00(void *arg0, u8 arg1) {
    typedef struct { u8 beforeFlags[0x94]; s32 flags; } ActorFlags;
    struct {
        s32 position[3];
        struct { u8 kind; s8 index; s16 life; u8 flags; } descriptor;
        f32 transformed[3];
    } work;

    if (!(D_800A163C[arg1] & ((ActorFlags *)arg0)->flags)) {
        func_150EEF80(arg0, arg1, 0xFF, 1);
        if (*(s32 *)((u8 *)arg0 + 0x1D4) != 0) {
            matrixTransformOffset((f32 *)&D_800A15F0[arg1 * 0xC], work.transformed,
                           (u32)*(s32 *)((u8 *)arg0 + 0x1D4) + (D_800A1638[arg1] << 6));
            work.descriptor.kind = 3;
            work.descriptor.index = -1;
            work.descriptor.life = (randomU32() % 3U) + 4;
            work.descriptor.flags = 0;
            work.position[0] = (s32)work.transformed[0];
            work.position[1] = (s32)work.transformed[1];
            work.position[2] = (s32)work.transformed[2];
            lightEffectCreate((u8 *)&work.descriptor, work.position, 0xFF, 0xFF,
                           0xFF, 0xFF, 0xFF, 0, 0, 0xFF, 1);
            func_150F0A24(work.transformed);
        }
    }
}
void func_151403A8(void *, u8);

void func_150EEF40(void *arg0, u8 arg1) {
    struct {
        void *field0;
        u8 field4;
        u8 field5;
    } sp18;

    sp18.field0 = arg0;
    sp18.field4 = *(u8 *)((u8 *)arg0 + 0x3B);
    sp18.field5 = arg1;
    func_151403A8(&sp18, 0x43);
}
typedef struct R183640SpawnPacket {
    u8 kind;
    u8 mode;
    u16 flags;
    s16 lifetime;
    u8 pad06[2];
    s32 callback0;
    s32 callback1;
    u8 colors[4];
    f32 scale[2];
    Vec3f position;
    Vec3f direction;
    Vec3f size;
    u32 options;
    u8 channels[4];
    s32 parameter;
    u8 field4C;
    u8 pad4D[3];
    s32 field50;
    s16 field54;
    s16 field56;
} R183640SpawnPacket;

typedef struct R183640BeamLink {
    u8 *actor;
    u8 group;
    u8 pad05[3];
    u8 *target;
    u8 targetGroup;
    u8 slot;
    u8 pad0E[2];
    f32 phase10;
    f32 phase14;
    u8 flags;
    u8 pad19[3];
    void *trails[2];
    void *timer;
    s32 spark;
    void *effect;
    Vec3f direction;
    f32 distance;
    f32 inverse;
} R183640BeamLink;

typedef struct R183640TrailDesc {
    s16 lifetime;
    s16 count;
    f32 field04;
    f32 field08;
    u8 timed;
    u8 pad0D[3];
    f32 field10;
    u8 colour[4];
    f32 field18;
    u8 mode;
    s8 type;
    u8 pad1E[2];
    f32 field20[10];
    f32 field48;
    u8 field4C;
    u8 pad4D[3];
} R183640TrailDesc;

typedef struct R183640TrailOwner {
    u8 *actor;
    u8 group;
    u8 pad05[3];
    void *beam;
    u8 index;
    u8 pad0D[3];
} R183640TrailOwner;

typedef struct R183640TimerData {
    void *beam;
    f32 value;
} R183640TimerData;

void *func_10022EC0(void *, const void *, u32);
f32 randomUnitFloat(void);
void *findActorByUniqueId(u8);
void *func_1513D2F0(s32, s32, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);
void *func_151A7950(u8 *, s32, u8, s32);
s32 func_150EFEC8(u8 *, u8, u8, u8, u8, s32, u8, s32);
s32 func_150F0198(u8, u8, u8, u8, s32, u8, s32);
extern Vec3f D_800A5480;
extern u8 defaultVertexColors;
extern f32 D_800A1818;

s32 func_150EEF80(void *arg0, u8 arg1, u8 arg2, s32 arg3) {
    void *beam;
    R183640SpawnPacket packet;
    R183640BeamLink link;
    R183640BeamLink *state;

    if (arg0 == NULL) {
        return 0;
    }
    if (arg1 >= 2) {
        return 0;
    }
    link.phase10 = randomUnitFloat() * 6.2831855f;
    link.phase14 = randomUnitFloat() * 6.2831855f;
    link.actor = arg0;
    link.group = ((u8 *)arg0)[0x3B];
    link.target = findActorByUniqueId(0x12);
    link.targetGroup = 0x12;
    link.slot = arg1;
    link.direction = D_800A5480;
    link.flags = 0;
    link.distance = 0.0f;
    link.inverse = 1.0f;
    packet.kind = 0x94;
    packet.mode = 7;
    packet.flags = 0x2203;
    packet.lifetime = 0x12C;
    packet.callback0 = 0;
    packet.callback1 = 0;
    packet.colors[0] = 0xFF;
    packet.colors[1] = 0xFF;
    packet.colors[2] = 0xFF;
    packet.colors[3] = 0xFF;
    packet.scale[1] = 1.0f;
    packet.size.x = 0.0f;
    packet.size.y = 0.0f;
    packet.size.z = 0.0f;
    packet.scale[0] = 100.0f;
    packet.position = D_800A5480;
    packet.direction = D_800A5480;
    packet.options = 0x046C0008;
    packet.channels[0] = 0xFF;
    packet.channels[1] = 0xFF;
    packet.channels[2] = 0;
    packet.channels[3] = 7;
    packet.parameter = 0;
    packet.field4C = 0xFF;
    packet.field50 = 0;
    packet.field54 = 1;
    packet.field56 = 0xFF;
    beam = func_1513D2F0((s32)&packet, (s32)&defaultVertexColors, 0x1D, 0, 0, 0x1C, 0, 0, 0, 0x44, arg2, arg3);
    if (beam != NULL) {
        state = (R183640BeamLink *)((u8 *)beam + 0x110);
        func_10022EC0(state, &link, sizeof(link));
        {
        R183640TrailDesc trail;
        R183640TrailOwner owner;
        R183640TimerData timerData;

        trail.lifetime = 0x12C;
        trail.count = 9;
        trail.field04 = 1.0f;
        trail.field08 = 1.0f;
        trail.timed = 0;
        trail.field10 = D_800A1818;
        trail.colour[0] = 0xFF;
        trail.colour[1] = 0xDC;
        trail.colour[2] = 0xA0;
        trail.colour[3] = 0xC8;
        trail.field18 = 40.0f;
        trail.mode = 0;
        trail.type = -1;
        trail.field20[0] = 0.0f;
        trail.field20[1] = 0.0f;
        trail.field20[2] = 0.0f;
        trail.field20[3] = 0.0f;
        trail.field20[4] = 0.0f;
        trail.field20[5] = 0.0f;
        trail.field20[6] = 0.0f;
        trail.field20[7] = 0.0f;
        trail.field20[8] = 0.0f;
        trail.field20[9] = 0.0f;
        trail.field48 = 1.0f;
        owner.actor = arg0;
        owner.group = ((u8 *)arg0)[0x3B];
        owner.beam = beam;
        trail.field4C = 1;
        for (owner.index = 0; owner.index < 2; owner.index++) {
            state->trails[owner.index] = func_151A7950((u8 *)&trail, 0x10, arg2, arg3);
            if (state->trails[owner.index] != NULL) {
                func_10022EC0(*(void **)((u8 *)state->trails[owner.index] + 0x60), &owner, sizeof(owner));
            }
        }
        timerData.beam = beam;
        timerData.value = 0.0f;
        if ((state->timer = effectTimedCreate(0x12C, -1, 0x22, -1, 0, 0x20, 8, arg2, arg3)) != NULL) {
            func_10022EC0((u8 *)state->timer + 0x28, &timerData, sizeof(timerData));
        }
        state->spark = func_150EFEC8(arg0, arg1, 0xFF, 0xD9, 0xA0, (s32)beam, arg2, arg3);
        state->effect = (void *)func_150F0198(0x46, 0xFF, 0x82, 0, (s32)beam, arg2, arg3);
        }
    }
    return (s32)beam;
}
typedef struct Game11C2B0Effect {
    u8 pad0[9];
    u8 hidden;
    u8 padA[4];
    s16 position[3];
} Game11C2B0Effect;

typedef struct Game11C2B0EffectOwner {
    u8 pad0[0x14];
    Game11C2B0Effect *sprite;
} Game11C2B0EffectOwner;

typedef struct Game11C2B0Link {
    u8 *actor;
    u8 group;
    u8 pad5[3];
    u8 *target;
    u8 targetGroup;
    u8 slot;
    u8 padE[2];
    f32 phase10;
    f32 phase14;
    u8 flags;
    u8 pad19[0x13];
    Game11C2B0EffectOwner *effect;
    Vec3f direction;
    f32 distance;
    f32 inverse;
} Game11C2B0Link;

typedef struct Game11C2B0Beam {
    u8 pad0[0x2C];
    f32 width;
    u8 pad30[4];
    Vec3f start;
    Vec3f end;
    u8 pad4C[0x10];
    u8 alpha;
    u8 pad5D[0xB3];
    Game11C2B0Link link;
} Game11C2B0Beam;

typedef struct Game11C2B0Hit {
    void *object;
    u8 pad4[0x55];
    u8 count;
    u8 pad5A[0xA];
} Game11C2B0Hit;

f32 func_15047D60(f32);
f32 wrapAngle(f32);
s32 vec3Normalize(f32 *, f32 *, f32 *, f32 *);
void func_15081690(void *, f32, f32, f32, f32, f32, f32, void *, f32, s32, s32, s32, s8, s32, s32);
s32 func_1505D024(void *, s32, u16, s32);
extern f32 D_800A181C;
extern f32 D_800A1820;
extern f32 frameDelta;
extern u8 actors[];

s32 func_150EF38C(Game11C2B0Beam *arg0) {
    Game11C2B0Link *link;
    u8 *actor;
    u8 *target;
    s16 *position;
    Game11C2B0Hit hit;
    f32 angle;
    void *object;

    link = &arg0->link;
    actor = link->actor;
    target = link->target;
    if (link->group != actor[0x3B] || *(s32 *)actor == 0 || actor[4] == 0xFF) {
        return 0;
    }
    if (link->targetGroup != target[0x3B] || *(s32 *)target == 0) {
        return 0;
    }
    if (*(s32 *)(actor + 0x94) & D_800A163C[link->slot]) {
        return 0;
    }
    link->flags &= ~1;
    if (*(s32 *)(actor + 0x1D4) != 0) {
        matrixTransformOffset((f32 *)&D_800A15F0[link->slot * 0xC], &arg0->start.x,
                      *(s32 *)(actor + 0x1D4) + (D_800A1638[link->slot] << 6));
        arg0->end.x = ((Vec3f *)(target + 0x14))->x;
        arg0->end.y = ((Vec3f *)(target + 0x14))->y;
        arg0->end.z = ((Vec3f *)(target + 0x14))->z;
        link->direction.x = arg0->end.x - arg0->start.x;
        link->direction.y = arg0->end.y - arg0->start.y;
        link->direction.z = arg0->end.z - arg0->start.z;
        if (vec3Normalize(&link->direction.x, &link->direction.x, &link->distance, &link->inverse) != 0) {
            link->flags |= 1;
        }
    }
    link->phase10 += D_800A181C * frameDelta;
    angle = wrapAngle(link->phase10);
    link->phase10 = angle;
    arg0->width = func_15047D60(angle) * 5.0f + 16.0f;
    link->phase14 += D_800A1820 * frameDelta;
    angle = wrapAngle(link->phase14);
    link->phase14 = angle;
    arg0->alpha = func_15047D60(angle) * 25.0f + 230.0f;
    if (link->flags & 1) {
        if (link->effect != NULL) {
            link->effect->sprite->hidden = 0;
            position = link->effect->sprite->position;
            position[0] = arg0->start.x;
            position[1] = arg0->start.y;
            position[2] = arg0->start.z;
        }
        func_15081690(actor, arg0->start.x, arg0->start.y, arg0->start.z,
                      link->direction.x, link->direction.y, link->direction.z,
                      &hit, link->distance, 1, 0, 1, 4, 0, 0);
        if (hit.count >= 2) {
            object = hit.object;
            func_1502EA98(object, 0xFF, 0, 0, 0x90, 0, 1);
            func_1505D024(object, 0xA0038, 0, (actor - actors) / 0x32C);
        }
    } else if (link->effect != NULL) {
        link->effect->sprite->hidden = 1;
    }
    return 1;
}
s32 func_150EF784(void *arg0, s32 arg1, s32 arg2) {
    if (*(u8 *)((u8 *)arg0 + 4) == 0x28) {
        return 1;
    }
    return 0;
}
