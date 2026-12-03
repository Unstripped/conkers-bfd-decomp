#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1028F0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dense_pointer_families_continued.md
 *
 * TODO: Implement these source-unit functions:
 * - func_150D54C8
 * - func_150D5A6C
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

void *func_10022EC0(void *, const void *, u32);
typedef struct Game1028F0D5440Packet {
    void *owner;
    u8 type;
    u8 pad5[3];
    f32 value;
} Game1028F0D5440Packet;

void func_150D5440(void *actor, u8 arg1, s32 arg2) {
    Game1028F0D5440Packet packet;
    u8 *effect;

    packet.owner = actor;
    packet.type = *(u8 *)((u8 *)actor + 0x3B);
    packet.value = 0.0f;
    effect = effectTimedCreate(0x12C, -1, 0x38, -1, 0, 0x28, 0xC, (s32)arg1, arg2);
    if (effect != 0) {
        func_10022EC0((void *)(effect + 0x28), &packet, 0xC);
    }
}
f32 randomUnitFloat();
extern f32 frameDelta;
extern Vec3f D_800A5480;
void sinCosScaled(f32, f32, f32 *, f32 *);

typedef struct T2BState {
    u8 *target;
    u8 type;
    u8 pad5[3];
    f32 pending;
} T2BState;

typedef struct T2BParticle {
    s32 flags, field4;
    s16 kind, duration;
    s32 fieldC, field10;
    u8 color0[4], color1[4];
    u8 field1C, field1D;
    s16 field1E, field20, field22;
    f32 field24, size0, size1;
    Vec3f position;
    Vec3f field3C;
    Vec3f field48;
    f32 field54;
    s32 flags58;
    s32 field5C;
    u8 field60, field61;
    s8 field62, field63, field64;
    u8 field65, field66;
    u8 pad67;
} T2BParticle;

void func_150D54C8(void *arg0) {
    T2BState *state;
    u8 *obj;
    u8 bit;
    f32 side;
    T2BParticle packet;
    f32 sc[2];
    f32 dist;
    f32 vel;
    u8 *ground;
    f32 pad;
    f32 tx;
    f32 tz;
    s32 flip1;
    s32 flip2;
    obj = *(u8 **)((u8 *)arg0 + 0x28);
    state = (T2BState *)((u8 *)arg0 + 0x28);
    if ((*(s32 *)obj == 0) || (state->type != obj[0x3B])) {
        *(s16 *)((u8 *)arg0 + 0xE) = -1;
        return;
    }
    if ((*(f32 *)(obj + 0x28) < 8.0f) && ((*(s32 *)(obj + 0x184) & 0x1F) == 0xE)) {
        state->pending += (3.0000002f + randomUnitFloat() * 1) * frameDelta; // ORIG: target multiplies the random value by a loaded 1.0f (lui 0x3F80 at 0x150D5570, mul.s at 0x150D5580); x * 1.0f folds away
        if (state->pending > 1.0f) {
            if (func_1515C0F8((void *)obj, &ground) == 0) {
                ground = (void *)&D_800A5480;
            }
            sinCosScaled(*(f32 *)(obj + 0x40) * 0.017453292f, 1.0f, &sc[0], &sc[1]);
            tx = sc[1];
            tz = -sc[0];
            packet.field1D = 0x28;
            packet.kind = 0x2203;
            packet.flags = 0x200005;
            packet.color0[0] = 0xFF;
            packet.color0[1] = 0xFF;
            packet.color0[2] = 0xFF;
            packet.color0[3] = 0xFF;
            packet.color1[0] = 0xFF;
            packet.color1[1] = 0xFF;
            packet.color1[2] = 0xFF;
            packet.field4 = 0;
            packet.fieldC = 0;
            packet.field10 = 0;
            packet.field1C = 0xFF;
            packet.field1E = 5;
            packet.field20 = 0x33;
            packet.field22 = 1;
            packet.field24 = 1.0f;
            packet.flags58 = 0x84C207;
            packet.field60 = 6;
            packet.field61 = 8;
            packet.field62 = -1;
            packet.field63 = -1;
            packet.field64 = -1;
            packet.field65 = 0;
            packet.field5C = 0;
            packet.field66 = 0xFF;
            packet.field3C.x = 0.0f;
            packet.field3C.y = 0.0f;
            packet.field3C.z = 0.0f;
            do {
                bit = randomU32() & 1;
                dist = randomUnitFloat();
                vel = randomUnitFloat();
                side = bit ? 35.0f : -35.0f;
                packet.position.x = (sc[0] * 180.0f) * dist + ((*(f32 *)(obj + 0x14) + tx * side) - (sc[0] * 180.0f) * 0.5f);
                packet.position.y = *(f32 *)(obj + 0x180);
                packet.position.z = (sc[1] * 180.0f) * dist + ((*(f32 *)(obj + 0x1C) + tz * side) - (sc[1] * 180.0f) * 0.5f);
                packet.field48.x = (bit ? (vel = vel * 2.907f + 6.0000005f) : -(vel = vel * 2.907f + 6.00000048f)) * tx - *(f32 *)ground * 0.564f; // ORIG: the else arm loads a second pool word with the same bits (lwc1 D_800A0A4C at 0x150D57B8; the bit arm reads D_800A0A48 at 0x150D57A4)
                if (sc == 0) {}  // FAKE: deadsweep dead statement (steers uopt; replace with natural C)
                packet.field48.y = 3.1560001f * vel;
                packet.field48.z = (bit ? vel : -vel) * tz - *(f32 *)(ground + 8) * 0.56400001f; // ORIG: loads a second 0.564f pool word with the same bits (lwc1 D_800A0A58 at 0x150D580C; the x row reads D_800A0A50 at 0x150D57C8)
                packet.duration = (randomU32() % 10U) + 0x1F;
                packet.color1[3] = (randomU32() % 76U) + 0xB4;
                packet.size0 = packet.size1 = randomUnitFloat() * 364.0f + 111.0f;
                packet.field54 = randomUnitFloat() * 0.157f + -2.111f;
                packet.flags58 &= ~0xC0;
                flip1 = (randomU32() & 1) ? 0x80 : 0;
                if (randomU32() & 1) {
                    flip2 = 0x40;
                } else {
                    flip2 = 0;
                }
                packet.flags58 = (u32)packet.flags58 | (u32)(flip2 | flip1);
                func_15130280(&packet, 1, 0, 0, *(u8 *)((u8 *)arg0 + 0xC), *(u8 *)((u8 *)arg0 + 1));
                state->pending -= 1.0f;
            } while (state->pending > 1.0f);
        }
    }
}
void func_150D596C(void *effect, void *payload, u8 message) {
    u8 *state;
    s32 source;

    state = (u8 *)effect + 0x28;
    if ((message == 0) || (message == 0x2F) || (message == 3)) {
        source = *(s32 *)payload;
        if ((source == *(s32 *)state) || (*(u8 *)(state + 4) == *(u8 *)((u8 *)payload + 4))) {
            effectNodeDestroy(effect);
        }
    } else if (message == 0x2D) {
        if (*(s32 *)payload == *(s32 *)state) {
            *(s32 *)state = *(s32 *)((u8 *)payload + 4);
            *(u8 *)(state + 4) = *(u8 *)((u8 *)payload + 9);
        } else if (*(s32 *)((u8 *)payload + 4) == *(s32 *)state) {
            *(s32 *)state = *(s32 *)payload;
            *(u8 *)(state + 4) = *(u8 *)((u8 *)payload + 8);
        }
    }
}
void func_150D5A2C(void *effect) {
    effectNodeDestroyWithViewBuffers(effect);
}
void func_150D5A4C(void *effect) {
    effectNodeFreeWithViewBuffers(effect);
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_1028F0/func_150D5A6C.s")
void *func_151541B8(void *, f32, f32, f32, f32, u8, s32);

void func_150D6388(f32 *position, u8 arg1, s32 arg2) {
    struct {
        f32 value;
        u32 random;
    } locals;

    locals.value = randomUnitFloat();
    locals.random = randomU32();
    func_151541B8(position, (locals.value * 4.0f) + 15.0f, 1.37457f,
                 (f32)((locals.random % 56U) + 0xC8), 0.0f, arg1, arg2);
}
void *func_15154884(void *, f32, f32, f32, u8, s32);
extern f32 D_800A0AB0;
extern f32 D_800A0AB4;

void func_150D6434(s32 position, u8 arg1, s32 arg2) {
    f32 rand3;
    f32 rand2;
    f32 rand1;

    rand1 = randomUnitFloat();
    rand2 = randomUnitFloat();
    rand3 = randomUnitFloat();
    func_15154884((void *)position, (rand1 * 3.0f) + 8.0f,
                  (rand2 * D_800A0AB0) + D_800A0AB4,
                  (rand3 * 50.0f) + 100.0f, arg1, arg2);
}
extern s32 maxPlayerIndex;
extern s8 playerActorCount;
extern f32 D_800A0AB8;
extern f32 D_800A0ABC;
extern f32 D_800A0AC0;
extern f32 D_800A0AC4;
extern f32 D_800A0AC8;

void func_150D64E8(void *arg0, f32 *arg1) {
    *(s32 *)arg0 = 6;
    *(s32 *)((u8 *)arg0 + 4) = 3;
    *arg1 = D_800A0AB8;
    *(f32 *)((u8 *)arg0 + 0x14) = D_800A0ABC;
    *(f32 *)((u8 *)arg0 + 0x18) = D_800A0AC0;
    *(f32 *)((u8 *)arg0 + 0x1C) = 150.0f;
    *(f32 *)((u8 *)arg0 + 0x20) = 105.0f;
    *(f32 *)((u8 *)arg0 + 0x24) = 396.0f;
    *(f32 *)((u8 *)arg0 + 0x28) = 612.0f;
    *(s32 *)((u8 *)arg0 + 0x2C) = 4;
    *(s32 *)((u8 *)arg0 + 0x30) = 3;
    *(f32 *)((u8 *)arg0 + 0x34) = 25.0f;
    *(f32 *)((u8 *)arg0 + 0x38) = D_800A0AC4;
    *(f32 *)((u8 *)arg0 + 0x3C) = -2.0f;
    *(f32 *)((u8 *)arg0 + 0x40) = D_800A0AC8;
    *(s16 *)((u8 *)arg0 + 0x44) = 0x14;
    *(s16 *)((u8 *)arg0 + 0x46) = 0x1E;
    *(s16 *)((u8 *)arg0 + 0x48) = 0x64;
    *(s16 *)((u8 *)arg0 + 0x4A) = 0x64;
    *(s16 *)((u8 *)arg0 + 0x4C) = 0xC;
    *(s16 *)((u8 *)arg0 + 0x4E) = 0x14;
    if ((maxPlayerIndex >= 2) || (playerActorCount >= 8)) {
        *(s8 *)((u8 *)arg0 + 0x50) = -1;
        return;
    }
    *(s8 *)((u8 *)arg0 + 0x50) = 0;
}
void *func_151A5D58(f32, u8, s32, f32 *, s16, u8, u8, u8, s32);

void func_150D65F0(s32 arg0, s32 position, u8 arg2, s32 arg3) {
    struct {
        f32 value;
        u32 random_value;
        u32 final_random;
    } locals;

    locals.value = randomUnitFloat();
    locals.random_value = randomU32();
    locals.final_random = randomU32();
    func_151A5D58((locals.value * 100.0f) + 150.0f,
                  (locals.random_value % 71U) + 0x82,
                  arg0, (f32 *)position, (locals.final_random % 31U) + 0x32,
                  0, 1, (u32)arg2, arg3);
}
void screenFlashSpawn(s32, s32, s32, s32, s32, s32, s32, s32);

void func_150D66A4(u8 arg0, u8 arg1, s32 arg2) {
    u32 time;
    u32 value;

    value = randomU32();
    time = randomU32();
    screenFlashSpawn(0xFF, 0xFF, 0xFF, ((value % 56U) + 0xC8) & 0xFF, (time % 6U) + 0x19, (s32) arg0, (s32) arg1, arg2);
}
