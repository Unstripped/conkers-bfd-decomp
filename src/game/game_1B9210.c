#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1B9210.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_table_runs.md
 *
 * TODO: Implement these source-unit functions:
 * - func_1518BD60
 * - func_1518C0B8
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

f32 randomUnitFloat(void);
extern f32 D_800A7440;
extern s32 frameTicks;

typedef struct {
    u8 unknown00[12];
    s16 lifetime;
    s16 flags;
    s32 kind;
    u8 unknown14;
    u8 count;
    u8 unknown16[6];
} Game1B9210Spawn;

typedef struct {
    f32 vertical;
    f32 x;
    f32 zero;
    f32 z;
    f32 scale;
    u8 unknown14[4];
    u8 flags, color, alpha, opacity;
    u8 unknown1C[4];
} Game1B9210Motion;

typedef struct {
    s32 field00, field04, field08, field0C, field10, field14, field18;
    u8 field1C, field1D;
    u8 unknown1E[2];
} Game1B9210Setup;

typedef struct D8UBD60Actor {
    s32 first;
    u8 pad4[0x37];
    u8 field3B;
    u8 pad3C[0x148];
    u32 flags184;
    u8 pad188[0x24];
    s16 offsets[2][3];
    u8 pad1B8[0x1C];
    s32 field1D4;
} D8UBD60Actor;

typedef struct D8UBD60Owner {
    u8 field0;
    u8 field1;
    u8 pad2[0xA];
    u8 fieldC;
    u8 padD[3];
    f32 speedBase;
    f32 speedRange;
    f32 verticalBase;
    f32 verticalRange;
    s16 countRange;
    s16 angleRange;
    D8UBD60Actor *actor;
    u8 field28;
    u8 color;
    u8 flags;
    u8 pad2B;
    s32 timers[2];
    f32 x[2];
    f32 z[2];
} D8UBD60Owner;

typedef struct D8UBD60Link {
    D8UBD60Owner *owner;
    s8 index;
} D8UBD60Link;

void func_1518BD60(D8UBD60Owner *arg0) {
    u8 index;
    s32 pad;
    Game1B9210Spawn spawn;
    Game1B9210Motion motion;
    D8UBD60Link *link;
    Game1B9210Setup setup;
    f32 speed;
    f32 sine;
    f32 cosine;
    u32 angle;
    D8UBD60Actor *actor;

    for (index = 0; index < 2; index++) {
        arg0->timers[index] -= frameTicks;
        actor = arg0->actor;
        if (actor != NULL && actor->first != 0 && actor->field1D4 != 0 && actor->field3B == arg0->field28) {
            if (arg0->timers[index] < 0) {
                if (index == 0) {}  // FAKE: dead compare computes ucvt(index) at the block head, so uopt keeps it in s4 (move s4,s3 at 0xC4) for the link->index sb at 0x2B8
                angle = randomU32() % (arg0->angleRange + 1);
                sine = byteAngleSin(angle);
                cosine = byteAngleSin(angle - 0x40);
                speed = randomUnitFloat() * arg0->speedRange + arg0->speedBase;
                arg0->timers[index] = randomU32() % 23 + 5;
                setup.field00 = 0;
                setup.field04 = 1;
                setup.field08 = 0x160600;
                setup.field0C = 3;
                setup.field10 = 0x10;
                setup.field14 = 0x80;
                setup.field18 = 0x20;
                setup.field1C = 0;
                setup.field1D = 9;
                spawn.count = randomU32() % (arg0->countRange + 1) + 3;
                spawn.kind = 1;
                spawn.flags = 1;
                spawn.lifetime = randomU32() % 21 + 0x50;
                motion.color = arg0->color;
                motion.vertical = randomUnitFloat() * arg0->verticalRange + arg0->verticalBase;
                motion.x = speed * cosine;
                motion.zero = 0.0f;
                motion.z = speed * sine;
                motion.scale = 0.654f; // D_800A7440
                motion.flags = arg0->flags | 8;
                motion.alpha = 0xFF - (((arg0->actor->flags184 >> 5) & 3) << 6);
                motion.opacity = 0xFF;
                link = func_15147DA0(&spawn, &motion, spawn.count * 12 + 8, 5, 1, 0, 2, 1, 0, 0, 0, &setup, 0,
                                     arg0->fieldC, arg0->field1);
                if (link != NULL) {
                    link = (D8UBD60Link *)(*(u8 **)((u8 *)link + 0x98) + 0x48);
                    link->owner = arg0;
                    link->index = index;
                }
                actor = arg0->actor;
            }
            arg0->x[index] = actor->offsets[index][0];
            arg0->z[index] = arg0->actor->offsets[index][2];
        }
    }
}

typedef struct R4AVec3 {
    f32 x;
    f32 y;
    f32 z;
} R4AVec3;

typedef struct R4AActor {
    s32 first;
    u8 pad4[0x37];
    u8 field3B;
    u8 pad3C[0x170];
    s16 offsets[3];
    u8 pad1B2[6];
    s8 stickX;
    u8 pad1B9;
    s8 stickY;
    u8 pad1BB[0x19];
    s32 field1D4;
} R4AActor;

typedef struct R4AOwner {
    u8 pad0[0x24];
    R4AActor *actor;
    u8 field28;
    u8 pad29[0xB];
    f32 fx[2];
    f32 fz[2];
} R4AOwner;

typedef struct R4ARec {
    R4AVec3 pos;
    f32 w;
    u16 angle;
    u8 pad12[2];
} R4ARec;

typedef struct R4ALink {
    R4AOwner *owner;
    s8 index;
} R4ALink;

typedef struct R4AState {
    u8 pad0[4];
    f32 f4;
    u8 pad8[4];
    f32 fC;
    f32 f10;
    u8 pad14[4];
    u8 flags18;
    u8 pad19[7];
    u8 field20;
    u8 pad21[0x27];
    R4ALink link;
    R4AVec3 points[1];
} R4AState;

typedef struct R4AObj {
    u8 pad0[0x25];
    u8 count;
    u8 pad26[6];
    s8 num;
    s8 head;
    s8 tail;
    u8 pad2F[0x65];
    R4ARec *recs;
    R4AState *state;
} R4AObj;

extern f32 frameDelta;
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

s32 func_1518C0B8(R4AObj *arg0) {
    R4ARec *recs;
    R4AState *state;
    R4ALink *link;
    R4AVec3 *p;
    s32 i;
    R4AVec3 target;
    f32 a;
    f32 b;
    f32 len2;
    f32 dirX;
    f32 dirZ;
    u16 angle;
    u16 step;
    f32 sumX;
    f32 dx;
    f32 dz;
    f32 invDelta;

    recs = arg0->recs;
    state = arg0->state;
    link = &state->link;
    p = state->points;
    i = arg0->head;
    if (state->link.owner->actor == 0 || link->owner->actor->first == 0 || link->owner->actor->field1D4 == 0 ||
        link->owner->actor->field3B != link->owner->field28) {
        return 0;
    }
    target.x = (f32)*(s16 *)((u8 *)link->owner->actor + link->index * 6 + 0x1AC);
    target.y = (f32)*(s16 *)((u8 *)link->owner->actor + link->index * 6 + 0x1AE);
    target.z = (f32)*(s16 *)((u8 *)link->owner->actor + link->index * 6 + 0x1B0);
    a = (f32)link->owner->actor->stickX * 0.00390625f;
    b = (f32)link->owner->actor->stickY * 0.00390625f;
    len2 = a * a + b * b;
    if (len2 != 0) {
        f32 inv;

        inv = 1.0f / sqrtf(len2);
        dirX = a * inv;
        dirZ = b * inv;
    } else {
        dirX = 0.0f;
        dirZ = 0.0f;
    }
    while (i != arg0->tail) {
        recs[i].w -= state->f10 * frameDelta;
        p[i].x += state->f4 * frameDelta;
        p[i].y += recs[i].w;
        p[i].z += state->fC * frameDelta;
        recs[i].pos.x = target.x + p[i].x * dirZ + p[i].z * dirX;
        recs[i].pos.y = p[i].y + target.y;
        recs[i].pos.z = target.z + p[i].z * dirZ - p[i].x * dirX;
        i++;
        if (i == arg0->count) {
            i = 0;
        }
    }
    if (arg0->num < arg0->count - 1) {
        angle = 0;
        step = 0;

        if (arg0->num != 0) {
            step = 0x1000 / arg0->num;
        }
        recs[arg0->tail].pos = target;
        recs[arg0->tail].w = 0.0f;
        p[arg0->tail].x = 0.0f;
        p[arg0->tail].y = 0.0f;
        p[arg0->tail].z = 0.0f;
        arg0->num++;
        arg0->tail++;
        if (arg0->tail == arg0->count) {
            arg0->tail = 0;
        }
        i = arg0->head;
        while (i != arg0->tail) {
            recs[i].angle = angle;
            i++;
            angle += step;
            if (i == arg0->count) {
                i = 0;
            }
        }
    } else {
        f32 turn;

        invDelta = 1.0f / frameDelta;
        sumX = state->f4 * dirZ + state->fC * dirX;
        turn = state->fC * dirZ - state->f4 * dirX;
        dx = (target.x - link->owner->fx[link->index]) * invDelta;
        dz = (target.z - link->owner->fz[link->index]) * invDelta;

        state->f4 = sumX + dx;
        state->fC = turn + dz;
        if (state->flags18 & 0x17) {
            state->field20 = 3;
        } else {
            state->field20 = 2;
        }
    }
    return 1;
}

s32 func_1518C540(void *arg0) {
    s32 var_v1;
    void *temp_v0;

    temp_v0 = *(void **)((u8 *)arg0 + 0x98);
    var_v1 = *(s16 *)((u8 *)arg0 + 0x1C);
    var_v1 *= 8;
    if (var_v1 >= 0x100) {
        var_v1 = 0xFF;
    }
    *(s8 *)((u8 *)temp_v0 + 0x1B) = var_v1;
    if ((var_v1 & 0xFF) < 0) {
        return 0;
    }
    return 1;
}
typedef struct Game1B9210EffectPacket {
    u8 pad0[0x80];
    s32 field80;
    u8 pad84[6];
    s16 field8A;
    s16 field8C;
    s16 field8E;
    s16 field90;
    s16 field92;
    s16 field94;
    s16 field96;
    s16 field98;
    u8 pad9A[6];
    s8 fieldA0;
    s8 fieldA1;
    s8 fieldA2;
    u8 fieldA3;
    u8 fieldA4;
    u8 padA5[3];
} Game1B9210EffectPacket;

void func_1516865C(void *, u8, u8, u8, u8);

typedef struct Game18C69CPosition {
    f32 x;
    f32 y;
    f32 z;
    u8 padC[8];
} Game18C69CPosition;
s32 func_1518C57C(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4) {
    Game1B9210EffectPacket packet;
    u8 *effect;
    Game18C69CPosition *positions;

    effect = *(u8 **)(arg0 + 0x98);
    positions = *(Game18C69CPosition **)(arg0 + 0x94);
    packet.field80 = 0;
    packet.field8A = 0x100;
    packet.field8C = (s32)positions[*(s8 *)(arg0 + 0x2D)].x;
    packet.field8E = (s32)arg4;
    packet.field90 = (s32)positions[*(s8 *)(arg0 + 0x2D)].z;
    packet.field92 = packet.field94 = (randomU32() % 21U) + 0x23;
    packet.fieldA2 = -1;
    packet.fieldA0 = 0x12;
    packet.field98 = 0xC;
    packet.fieldA1 = 0;
    packet.field96 = (s32)arg4;
    func_1516865C(&packet, 0xFF, 0xFF, 0xFF, 0xFF);
    func_15168800(&packet, arg0[0xC], arg0[1]);
    effect[0x20] = 4;
    return 1;
}

u8 func_151D8E20(void);
void func_151DBCBC(u8, f32, s16, s32, f32 *, u8, s32);

s32 func_1518C69C(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4,
                   s32 arg5) {
    Game1B9210EffectPacket packet;
    u8 *effect;
    Game18C69CPosition *positions;

    effect = *(u8 **)(arg0 + 0x98);
    positions = *(Game18C69CPosition **)(arg0 + 0x94);
    packet.field80 = 0;
    packet.field8A = 0x100;
    packet.field8C = (s32)positions[*(s8 *)(arg0 + 0x2D)].x;
    packet.field8E = (s32)arg4;
    packet.field90 = (s32)positions[*(s8 *)(arg0 + 0x2D)].z;
    packet.field92 = packet.field94 = (randomU32() % 21U) + 0x23;
    packet.fieldA2 = -1;
    packet.fieldA0 = 0x12;
    packet.field98 = 0xC;
    packet.fieldA1 = 0;
    packet.field96 = (s32)arg4;
    func_1516865C(&packet, 0xFF, 0xFF, 0xFF, 0xFF);
    func_15168800(&packet, arg0[0xC], arg0[1]);
    effect[0x20] = 4;
    {
        u8 kind;
        f32 position[3];

        position[0] = positions[*(s8 *)(arg0 + 0x2D)].x;
        position[1] = arg4;
        position[2] = positions[*(s8 *)(arg0 + 0x2D)].z;
        kind = func_151D8E20();
        func_151DBCBC(kind, randomUnitFloat() * 40.0f + 100.0f, 0xFF,
                      arg5, position, arg0[0xC], arg0[1]);
    }
    return 1;
}

void func_1518C850(void *arg0, void *arg1, u8 arg2) {
    if (arg2 == 0x2D) {
        if (*(s32 *)arg1 == *(s32 *)((u8 *)arg0 + 0x24)) {
            *(s32 *)((u8 *)arg0 + 0x24) = *(s32 *)((u8 *)arg1 + 4);
            *(u8 *)((u8 *)arg0 + 0x28) = *(u8 *)((u8 *)arg1 + 9);
        } else if (*(s32 *)((u8 *)arg1 + 4) == *(s32 *)((u8 *)arg0 + 0x24)) {
            u8 *dst = arg0;

            *(s32 *)(dst + 0x24) = *(s32 *)arg1;
            *(u8 *)(dst + 0x28) = *(u8 *)((u8 *)arg1 + 8);
        }
    } else if (arg2 == 0) {
        s32 temp_v0 = *(s32 *)arg1;

        if ((temp_v0 == *(s32 *)((u8 *)arg0 + 0x24)) ||
            (*(u8 *)((u8 *)arg0 + 0x28) == *(u8 *)((u8 *)arg1 + 4))) {
            effectNodeDestroy(arg0);
        }
    }
}
