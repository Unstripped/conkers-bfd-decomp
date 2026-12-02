#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_EE710.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_directly_called_families.md
 *
 * TODO: Implement these source-unit functions:
 * - func_150C1260
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct {
    f32 field0;
    f32 field4;
    f32 field8;
    f32 fieldC;
    f32 field10;
    f32 field14;
    f32 field18;
    f32 field1C;
    f32 field20;
    f32 field24;
    f32 field28;
    f32 field2C;
    f32 field30;
    f32 field34;
    f32 field38;
    f32 field3C;
    f32 field40;
    f32 field44;
    f32 field48;
    f32 field4C;
    s32 field50;
    s16 field54;
    s16 field56;
    u8 field58;
    u8 pad59[0x3];
    s32 field5C;
    u8 field60;
    u8 field61;
    u8 field62;
    u8 field63;
    u8 field64;
    u8 field65;
    u8 field66;
    u8 field67;
    u8 field68;
    u8 pad69[0x1];
    u8 field6A;
    u8 pad6B;
    void *owner;
    u8 field70;
    u8 pad71[0x1];
    s16 field72;
    s16 field74;
    u8 pad76[0x2];
} FootParticle;

typedef struct {
    u8 pad0[0x3B];
    u8 channel;
    u8 pad3C[0x110];
    f32 scaleX, scaleY;
    u8 pad154[0x2C];
    f32 height;
    u8 pad184[0x50];
    s32 transform;
} FootActor;

void *effectSpawn(void *, s32, s32, s32, u8, s32);
void func_1514C2F0(f32, f32, f32, f32, u8, s8, s16, u8, s32, f32, s32, u8);
f32 randomUnitFloat(void);

/* Raw callers select foot 0 or 1 and supply the active actor. */
void func_150C1260(FootActor *arg0, u8 arg1) {
    Vec3f position;
    s32 index;
    f32 average;
    f32 radius;
    FootParticle packet;
    f32 speed;
    f32 cosine;
    f32 sine;
    f32 size;
    s32 count;
    s32 direction;
    void *result;
    u8 angle;

    average = (arg0->scaleX + arg0->scaleY) * 0.5f;
    if (arg0 != NULL && arg0->transform != 0) {
        switch (arg1) {
        case 0:
            index = 0xD;
            break;
        case 1:
            index = 0x11;
            break;
        }
        matrixGetTranslation((void *)arg0->transform, index, &position.x);
        radius = average * 80.0f;
        func_1514C2F0(position.x, arg0->height, position.z, radius, 0, 0x10, 0x10, 0, 0,
                      radius * 4.0f, 0, 0xFF);
        func_15165F80(-1, (s32)position.x, (s32)((f32)(s32)arg0->height + 2.0f),
                      (s32)position.z, 0xB, 0x13, 0, 0xFF, 0);
        packet.field56 = 5;
        packet.field50 = 0x29E8;
        packet.field58 = 0;
        packet.field5C = 0;
        packet.field60 = 0xFF;
        packet.field61 = 1;
        packet.field62 = 0;
        packet.field63 = 0;
        packet.field64 = 0;
        packet.field65 = 0;
        packet.field66 = 0;
        packet.field67 = 0;
        packet.field68 = 0;
        packet.field6A = 1;
        packet.owner = arg0;
        packet.field1C = 1.0f;
        packet.field20 = 1.0f;
        packet.field24 = 1.0f;
        packet.field4 = 0.4f;
        packet.field48 = 0.0f;
        packet.field4C = -0.9f;
        packet.field70 = arg0->channel;
        packet.field72 = 0x10;
        packet.field74 = 0xF;
        count = (randomU32() & 7) + 5;
        direction = count - 1;
        if (count != 0) {
            do {
                angle = randomU32() & 0xFF;
                speed = (randomUnitFloat() * 0.9f + 0.1f) * 18.0f * average;
                cosine = byteAngleSin(angle - 0x40);
                sine = byteAngleSin(angle);
                packet.field54 = (randomU32() & 0x1F) + 0xF;
                packet.field28 = radius * cosine + position.x;
                packet.field2C = arg0->height + 2.0f;
                packet.field30 = radius * sine + position.z;
                packet.field34 = speed * cosine;
                packet.field38 = speed;
                packet.field3C = speed * sine;
                size = (randomUnitFloat() * 0.9f + 0.1f) * average * 2.23f;
                packet.field8 = size;
                packet.fieldC = size;
                packet.field0 = size;
                packet.field10 = randomUnitFloat() * 360.0f;
                packet.field14 = randomUnitFloat() * 360.0f;
                packet.field18 = randomUnitFloat() * 360.0f;
                packet.field40 = 25.0f - randomUnitFloat() * 50.0f;
                packet.field44 = 25.0f - randomUnitFloat() * 50.0f;
                result = effectSpawn(&packet, 3, 0xFF, 4, 0xFF, 0);
                if (result != NULL) {
                    *(f32 *)((u8 *)result + 0x170) = arg0->height;
                }
            } while (direction--);
        }
    }
}

