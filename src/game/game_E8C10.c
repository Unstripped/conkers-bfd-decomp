#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_E8C10.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dense_pointer_families_continued.md
 *
 * TODO: Implement these source-unit functions:
 * - func_150BBB5C
 * - func_150BD070
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct GameE8C10Particle {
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
    s8 field69;
    u8 field6A;
    u8 pad6B[0x1];
    s32 field6C;
    u8 field70;
    u8 pad71[0x1];
    s16 field72;
    s16 field74;
    u8 pad76[0x2];
    s32 field78;
} GameE8C10Particle;

f32 randomUnitFloat(void);
void *effectSpawn(void *, s32, s32, s32, u8, s32);
extern f32 D_8009FE94;
extern f32 D_8009FE98;
extern f32 D_8009FE9C;
extern f32 D_8009FEA0;
extern f32 D_8009FEA4;

s32 func_150BB760(u8 *arg0) {
    GameE8C10Particle particle;
    f32 width;
    f32 height;
    f32 sine;
    f32 cosine;
    f32 offsetX;
    f32 offsetZ;

    if (arg0[4] != 0x20) {
        return 1;
    }
    if (arg0 != NULL && *(s32 *)arg0 != 0 && *(s32 *)(arg0 + 0x1D4) != 0) {
        width = *(s16 *)(arg0 + 0xE4);
        height = *(s16 *)(arg0 + 0xE6);
        sine = byteAngleSin(*(u16 *)(arg0 + 0x76) >> 8);
        cosine = byteAngleSin((*(u16 *)(arg0 + 0x76) >> 8) + 0x40);
        offsetX = *(f32 *)(arg0 + 0x3C) * sine * 0.5f;
        offsetZ = *(f32 *)(arg0 + 0x3C) * cosine * 0.5f;
        particle.field56 = 1;
        particle.field50 = 0x29E9;
        particle.field58 = 0;
        particle.field5C = 0;
        particle.field60 = 0xFF;
        particle.field61 = 1;
        particle.field62 = 0;
        particle.field63 = 2;
        particle.field64 = 0;
        particle.field65 = 0;
        particle.field66 = 0;
        particle.field67 = 0;
        particle.field68 = 0;
        particle.field6A = 1;
        particle.field6C = (s32)arg0;
        particle.field1C = 1.0f;
        particle.field20 = 1.0f;
        particle.field24 = 1.0f;
        particle.field48 = 0.0f;
        particle.field4C = -1.0f;
        particle.field70 = arg0[0x3B];
        particle.field72 = 0x20;
        particle.field74 = 7;
        {
            u8 angle;
            f32 spreadSine;
            f32 spreadCosine;
            f32 distance;
            f32 spreadX;
            f32 spreadZ;
            u8 heading;
            f32 headingSine;
            f32 headingCosine;
            f32 speed;
            f32 velocityX;
            f32 velocityZ;
            f32 size;

            angle = randomU32();
            spreadSine = byteAngleSin(angle);
            spreadCosine = byteAngleSin(angle - 0x40);
            distance = randomUnitFloat() * width;
            spreadX = spreadSine * distance;
            spreadZ = -spreadCosine * distance;
            heading = (*(u16 *)(arg0 + 0x76) >> 8) - (randomU32() & 0x3F) - 0x20;
            headingSine = byteAngleSin(heading);
            headingCosine = byteAngleSin(heading - 0x40);
            speed = randomUnitFloat() * 5.0f + 3.0f;
            velocityX = headingCosine * speed;
            velocityZ = headingSine * speed;
            size = randomUnitFloat() * D_8009FE94 + D_8009FE98;
            distance = randomUnitFloat() * D_8009FE9C + D_8009FEA0;
            particle.field8 = size;
            particle.fieldC = distance;
            particle.field0 = (size + distance) * 0.5f;
            particle.field10 = randomUnitFloat() * 360.0f;
            particle.field14 = randomUnitFloat() * 360.0f;
            particle.field18 = randomUnitFloat() * 360.0f;
            particle.field28 = *(f32 *)(arg0 + 0x14) + spreadX;
            particle.field2C = *(f32 *)(arg0 + 0x18) + randomUnitFloat() * height + 4.0f;
            particle.field30 = *(f32 *)(arg0 + 0x1C) + spreadZ;
            particle.field34 = velocityX + offsetX;
            particle.field38 = randomUnitFloat() * 5.0f + 3.0f;
            particle.field3C = velocityZ + offsetZ;
            particle.field40 = 25.0f - randomUnitFloat() * 50.0f;
            particle.field44 = 25.0f - randomUnitFloat() * 50.0f;
            particle.field54 = (randomU32() & 0x1F) + 0x3C;
            particle.field4 = randomUnitFloat() * D_8009FEA4 + 0.25f;
            effectSpawn(&particle, 3, 0xFF, 0, 0xFF, 0);
        }
    }
}
typedef struct D9RDecalPacket {
    u8 pad0[0x80];
    s32 field80;
    u8 pad84[4];
    s16 field88;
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
    u8 padA3[5];
} D9RDecalPacket;

void func_1516865C(u8 *, u8, u8, u8, u8);
void *particleSpawn(f32 *, f32 *, f32, s16, u8, f32, s32, u8, f32, f32, u8, u8, s32, s16, s16, s32, u8, s32);
s32 func_10010F88(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);

s32 func_150BBB5C(u8 *arg0) {
    GameE8C10Particle particle;
    u8 alpha;
    D9RDecalPacket packet;
    f32 width;
    f32 height;
    s32 count;
    s32 total;
    f32 sine;
    f32 cosine;
    s8 j;
    f32 offsetX;
    f32 offsetZ;

    if (arg0[4] != 0x20) {
        return 1;
    }
    if (arg0 != NULL && *(s32 *)arg0 != 0) {
        width = *(s16 *)(arg0 + 0xE4);
        height = *(s16 *)(arg0 + 0xE6);
        count = (randomU32() & 3) + 6;
        total = (randomU32() & 3) + 0xA;
        sine = byteAngleSin(*(u16 *)(arg0 + 0x76) >> 8);
        cosine = byteAngleSin((*(u16 *)(arg0 + 0x76) >> 8) + 0x40);
        offsetX = *(f32 *)(arg0 + 0x3C) * sine * 0.5f;
        offsetZ = *(f32 *)(arg0 + 0x3C) * cosine * 0.5f;
        if (*(s32 *)(arg0 + 0x1D4) != 0) {
            alpha = 0xFF - ((u8)(*(u32 *)(arg0 + 0x184) >> 5) << 6); // FAKE: redundant (u8) burns the ugen ring temp the target skips
        } else {
            alpha = 0xFF;
        }
        packet.field8A = 0x80;
        packet.field88 = 0;
        packet.field8C = *(f32 *)(arg0 + 0x14);
        packet.field8E = *(f32 *)(arg0 + 0x180) + 60.0f;
        packet.field90 = *(f32 *)(arg0 + 0x1C);
        packet.field92 = width;
        packet.field94 = height;
        packet.field96 = *(f32 *)(arg0 + 0x180);
        packet.fieldA2 = -1;
        packet.fieldA0 = 0x2E;
        packet.field98 = 0x34;
        packet.field80 = alpha;
        packet.fieldA1 = 0;
        func_1516865C((u8 *)&packet, 0xFF, 0xFF, 0xFF, 0xFF);
        func_15168800(&packet, 0xFF, 0);
        particle.field56 = 1;
        particle.field54 = 0x78;
        particle.field50 = 0x29E9;
        particle.field58 = 0;
        particle.field5C = 0;
        particle.field60 = 0xFF;
        particle.field61 = 1;
        particle.field62 = 0;
        particle.field63 = 2;
        particle.field64 = 0;
        particle.field65 = 0;
        particle.field66 = 0;
        particle.field67 = 0;
        particle.field68 = 0;
        particle.field6A = 0;
        particle.field6C = 0;
        particle.field70 = 0;
        particle.field72 = 0x20;
        particle.field74 = 7;
        particle.field4 = 0.4f;
        particle.field1C = 1.0f;
        particle.field20 = 1.0f;
        particle.field24 = 1.0f;
        particle.field48 = 0.0f;
        particle.field4C = -1.5f;
        for (; count > 0; count--) {
            u8 angle;
            f32 spreadSine;
            f32 spreadCosine;
            f32 distance;
            f32 spreadX;
            f32 spreadZ;
            u8 heading;
            f32 headingSine;
            f32 headingCosine;
            f32 speed;
            f32 velocityX;
            f32 velocityZ;
            f32 sizeA;
            f32 sizeB;

            angle = randomU32();
            spreadSine = byteAngleSin(angle);
            spreadCosine = byteAngleSin(angle - 0x40);
            distance = randomUnitFloat() * width;
            spreadX = spreadSine * distance;
            spreadZ = -spreadCosine * distance;
            heading = randomU32();
            headingSine = byteAngleSin(heading);
            headingCosine = byteAngleSin(heading - 0x40);
            speed = randomUnitFloat() * 4.0f + 2.0f;
            velocityX = headingCosine * speed;
            velocityZ = headingSine * speed;
            sizeA = randomUnitFloat() * 0.03f + 0.03f;
            sizeB = randomUnitFloat() * 0.03f + 0.03f;
            particle.field8 = sizeA;
            particle.fieldC = sizeB;
            particle.field0 = (sizeA + sizeB) * 0.5f;
            particle.field10 = randomUnitFloat() * 360.0f;
            particle.field14 = randomUnitFloat() * 360.0f;
            particle.field18 = randomUnitFloat() * 360.0f;
            particle.field28 = *(f32 *)(arg0 + 0x14) + spreadX;
            particle.field2C = *(f32 *)(arg0 + 0x18) + randomUnitFloat() * height + 5.0f;
            particle.field30 = *(f32 *)(arg0 + 0x1C) + spreadZ;
            particle.field34 = offsetX + velocityX;
            particle.field38 = randomUnitFloat() * 7.0f + 13.0f;
            particle.field3C = offsetZ + velocityZ;
            particle.field40 = 25.0f - randomUnitFloat() * 50.0f;
            particle.field44 = 25.0f - randomUnitFloat() * 50.0f;
            effectSpawn(&particle, 3, 0xFF, 0, 0xFF, 0);
        }
        for (; total > 0; total--) {
            f32 position[3];
            f32 velocity[3];
            f32 speed;
            s16 angle;
            f32 sine;
            f32 cosine;
            f32 distance;

            distance = randomUnitFloat() * width;
            speed = randomUnitFloat() * 7.0f + 7.0f;
            angle = randomU32() & 0xFF;
            sine = byteAngleSin(angle);
            cosine = byteAngleSin(angle - 0x40);
            position[0] = *(f32 *)(arg0 + 0x14) + sine * distance;
            position[1] = *(f32 *)(arg0 + 0x18) + randomUnitFloat() * height + 5.0f;
            position[2] = *(f32 *)(arg0 + 0x1C) - cosine * distance;
            velocity[0] = cosine * speed + offsetX;
            velocity[1] = randomUnitFloat() * 9.0f + 15.0f;
            velocity[2] = sine * speed + offsetZ;
            particleSpawn(position, velocity, 1.6f, (randomU32() & 7) + 0x19,
                          (randomU32() & 0x7F) + 0x80,
                          randomUnitFloat() * 0.2f * width + 13.0f, (randomU32() & 3) + 2, 0,
                          1.0f, 1.0f, 1, 1, 0, 0x10, 0xF, 0, 0xFF, 0);
        }
        particle.field56 = 0;
        particle.field54 = (randomU32() & 0xF) + 0x10;
        particle.field4 = 0.6f;
        particle.field10 = *(f32 *)(arg0 + 0xB8);
        particle.field14 = *(f32 *)(arg0 + 0x40);
        particle.field18 = *(f32 *)(arg0 + 0xC4);
        particle.field50 = 0x39E8;
        particle.field1C = 1.0f;
        particle.field20 = 1.0f;
        particle.field24 = 1.0f;
        particle.field48 = 0.0f;
        particle.field4C = -1.6f;
        particle.field28 = *(f32 *)(arg0 + 0x14);
        particle.field2C = *(f32 *)(arg0 + 0x18);
        particle.field30 = *(f32 *)(arg0 + 0x1C);
        particle.field0 = *(f32 *)(arg0 + 0x14C) * 20.0f;
        particle.field8 = *(f32 *)(arg0 + 0x14C) * 2.0f;
        particle.field58 = 0;
        particle.field5C = 0;
        particle.field60 = 0xFF;
        particle.field61 = 1;
        particle.field62 = 0;
        particle.fieldC = particle.field8;
        particle.field63 = 0;
        particle.field64 = 0;
        particle.field65 = 0;
        particle.field66 = 0;
        particle.field67 = 0;
        particle.field68 = 0;
        particle.field6A = 0;
        particle.field6C = 0;
        particle.field70 = 0;
        particle.field72 = 0x10;
        particle.field74 = 0xF;
        for (j = 0; j < 2; j++) {
            f32 speed;
            s16 heading;
            s16 pitch;
            f32 headingSine;
            f32 headingCosine;
            f32 pitchSine;
            f32 pitchCosine;
            f32 horizontal;

            speed = *(f32 *)(arg0 + 0x150) * (randomUnitFloat() * 30.0f) + 10.0f;
            heading = randomU32() & 0x7F;
            pitch = -0x20 - (randomU32() & 0x1F);
            headingSine = byteAngleSin(heading);
            headingCosine = byteAngleSin(heading - 0x40);
            pitchSine = byteAngleSin(pitch);
            pitchCosine = byteAngleSin(pitch - 0x40);
            horizontal = speed * pitchSine;
            particle.field34 = horizontal * headingCosine + offsetX;
            particle.field38 = -speed * pitchCosine;
            particle.field3C = horizontal * headingSine + offsetZ;
            particle.field40 = 30.0f - randomUnitFloat() * 60.0f;
            particle.field44 = 30.0f - randomUnitFloat() * 60.0f;
            effectSpawn(&particle, 3, 0xFF, 0, 0xFF, 0);
        }
        func_10010F88(0xAA, 0x6590, 0, 0, 0, *(f32 *)(arg0 + 0x14), *(f32 *)(arg0 + 0x18),
                      *(f32 *)(arg0 + 0x1C), 0xC8, 0x7D0);
    }
}

s32 func_150BC488(u8 *arg0) {
    f32 width;
    s32 count;
    s32 ok;
    s32 total;
    s32 n;
    GameE8C10Particle particle;

    if (arg0[4] != 0x20) {
        return 1;
    }
    if (arg0 != NULL && *(s32 *)arg0 != 0) {
        width = *(s16 *)(arg0 + 0xE4);
        count = (randomU32() & 3) + 6;
        particle.field56 = 1;
        particle.field50 = 0x29E9;
        particle.field58 = 0;
        particle.field5C = 0;
        particle.field60 = 0xFF;
        particle.field61 = 1;
        particle.field62 = 0;
        particle.field63 = 2;
        particle.field64 = 0;
        particle.field65 = 0;
        particle.field66 = 0;
        particle.field67 = 0;
        particle.field68 = 0;
        particle.field6A = 0;
        particle.field6C = 0;
        particle.field70 = 0;
        particle.field72 = 0x20;
        particle.field74 = 7;
        ok = 1;
        particle.field1C = 1.0f;
        particle.field20 = 1.0f;
        particle.field24 = 1.0f;
        particle.field4 = 0.4f;
        particle.field48 = 0.0f;
        particle.field4C = -1.5f;
        while (count != 0 && ok != 0) {
            u8 angle;
            f32 spreadSine;
            f32 spreadCosine;
            f32 distance;
            f32 spreadX;
            f32 spreadZ;
            u8 heading;
            f32 headingSine;
            f32 headingCosine;
            f32 speed;
            f32 velocityX;
            f32 velocityZ;
            f32 velocityY;
            f32 sizeA;
            f32 sizeB;

            angle = randomU32();
            spreadSine = byteAngleSin(angle);
            spreadCosine = byteAngleSin(angle - 0x40);
            distance = randomUnitFloat() * width;
            spreadX = spreadSine * distance;
            spreadZ = -spreadCosine * distance;
            heading = randomU32();
            headingSine = byteAngleSin(heading);
            headingCosine = byteAngleSin(heading - 0x40);
            speed = randomUnitFloat() * 4.0f + 4.0f;
            velocityX = headingCosine * speed;
            velocityZ = headingSine * speed;
            velocityY = *(f32 *)(arg0 + 0x20) * 0.05f;
            sizeA = randomUnitFloat() * 0.04f + 0.02f;
            sizeB = randomUnitFloat() * 0.04f + 0.02f;
            particle.field8 = sizeA;
            particle.fieldC = sizeB;
            particle.field0 = (sizeA + sizeB) * 0.5f;
            particle.field10 = randomUnitFloat() * 360.0f;
            particle.field14 = randomUnitFloat() * 360.0f;
            particle.field18 = randomUnitFloat() * 360.0f;
            particle.field28 = *(f32 *)(arg0 + 0x14) + spreadX;
            particle.field2C = *(f32 *)(arg0 + 0x18);
            particle.field30 = *(f32 *)(arg0 + 0x1C) + spreadZ;
            particle.field34 = velocityX;
            particle.field38 = velocityY;
            particle.field3C = velocityZ;
            particle.field40 = 25.0f - randomUnitFloat() * 50.0f;
            particle.field44 = 25.0f - randomUnitFloat() * 50.0f;
            particle.field54 = (randomU32() & 0x3F) + 0x64;
            if (effectSpawn(&particle, 3, 0xFF, 0, 0xFF, 0) == NULL) {
                ok = 0;
            }
            count--;
        }
        {
            n = (randomU32() & 3) + 2;
            for (; n > 0; n--) {
                f32 position[3];
                f32 velocity[3];
                f32 speed;
                s16 angle;
                f32 sine;
                f32 cosine;

                speed = randomUnitFloat() * 7.0f + 7.0f;
                angle = randomU32() & 0xFF;
                sine = byteAngleSin(angle);
                cosine = byteAngleSin(angle - 0x40);
                position[0] = *(f32 *)(arg0 + 0x14);
                position[1] = *(f32 *)(arg0 + 0x18) + randomUnitFloat() * 5.0f;
                position[2] = *(f32 *)(arg0 + 0x1C);
                velocity[0] = cosine * speed;
                velocity[1] = 0.0f;
                velocity[2] = sine * speed;
                particleSpawn(position, velocity, 1.6f, (randomU32() & 7) + 0x19,
                              (randomU32() & 0x7F) + 0x80,
                              randomUnitFloat() * 0.2f * width + 5.0f, (randomU32() & 1) + 2, 0,
                              1.0f, 1.0f, 1, 1, 0, 0x10, 0xF, 0, 0xFF, 0);
            }
        }
        total = (randomU32() & 1) + (randomU32() & 1);
        if (total != 0) {
            s8 j;

            particle.field56 = 0;
            particle.field54 = (randomU32() & 0xF) + 0x10;
            particle.field4 = 0.6f;
            particle.field10 = *(f32 *)(arg0 + 0xB8);
            particle.field14 = *(f32 *)(arg0 + 0x40);
            particle.field18 = *(f32 *)(arg0 + 0xC4);
            particle.field50 = 0x39E8;
            particle.field1C = 1.0f;
            particle.field20 = 1.0f;
            particle.field24 = 1.0f;
            particle.field48 = 0.0f;
            particle.field4C = -1.6f;
            particle.field28 = *(f32 *)(arg0 + 0x14);
            particle.field2C = *(f32 *)(arg0 + 0x18);
            particle.field30 = *(f32 *)(arg0 + 0x1C);
            particle.field0 = *(f32 *)(arg0 + 0x14C) * 20.0f;
            particle.field8 = *(f32 *)(arg0 + 0x14C) * 2.0f;
            particle.field58 = 0;
            particle.field5C = 0;
            particle.field60 = 0xFF;
            particle.field61 = 1;
            particle.field62 = 0;
            particle.fieldC = particle.field8;
            particle.field63 = 0;
            particle.field64 = 0;
            particle.field65 = 0;
            particle.field66 = 0;
            particle.field67 = 0;
            particle.field68 = 0;
            particle.field6A = 0;
            particle.field6C = 0;
            particle.field70 = 0;
            particle.field72 = 0x10;
            particle.field74 = 0xF;
            for (j = 0; j < total; j++) {
                f32 speed;
                s16 heading;
                s16 pitch;
                f32 headingSine;
                f32 headingCosine;
                f32 pitchSine;
                f32 pitchCosine;
                f32 horizontal;

                speed = randomUnitFloat() * 5.0f + 8.0f;
                heading = randomU32() & 0x7F;
                pitch = 0x20 - (randomU32() & 0x3F);
                headingSine = byteAngleSin(heading);
                headingCosine = byteAngleSin(heading - 0x40);
                pitchSine = byteAngleSin(pitch);
                pitchCosine = byteAngleSin(pitch - 0x40);
                horizontal = speed * pitchSine;
                particle.field34 = horizontal * headingCosine;
                particle.field38 = -speed * pitchCosine;
                particle.field3C = horizontal * headingSine;
                particle.field40 = 30.0f - randomUnitFloat() * 60.0f;
                particle.field44 = 30.0f - randomUnitFloat() * 60.0f;
                effectSpawn(&particle, 3, 0xFF, 0, 0xFF, 0);
            }
        }
    }
}
s32 func_150BCBBC(u8 *arg0) {
    f32 width;
    f32 height;
    s32 count;
    s32 ok;
    GameE8C10Particle particle;

    if (arg0[4] != 0x20) {
        return 1;
    }
    if (arg0 != NULL && *(s32 *)arg0 != 0) {
        width = *(s16 *)(arg0 + 0xE4);
        height = *(s16 *)(arg0 + 0xE6);
        count = randomU32() & 1;
        particle.field56 = 1;
        particle.field54 = 0x96;
        particle.field50 = 0x29E9;
        particle.field58 = 0;
        particle.field5C = 0;
        particle.field60 = 0xFF;
        particle.field61 = 1;
        particle.field62 = 0;
        particle.field63 = 2;
        particle.field64 = 0;
        particle.field65 = 0;
        particle.field66 = 0;
        particle.field67 = 0;
        particle.field68 = 0;
        particle.field6A = 0;
        particle.field6C = 0;
        particle.field70 = 0;
        particle.field72 = 0x20;
        particle.field74 = 7;
        ok = 1;
        particle.field1C = 1.0f;
        particle.field20 = 1.0f;
        particle.field24 = 1.0f;
        particle.field4 = 0.3f;
        particle.field48 = 0.0f;
        particle.field4C = -1.0f;
        while (count != 0 && ok != 0) {
            u8 angle;
            f32 spreadSine;
            f32 spreadCosine;
            f32 distance;
            f32 spreadX;
            f32 spreadZ;
            f32 sizeA;
            s32 heading;
            f32 headingSine;
            f32 headingCosine;
            f32 speed;
            f32 velocityX;
            f32 velocityZ;

            angle = randomU32();
            spreadSine = byteAngleSin(angle);
            spreadCosine = byteAngleSin(angle - 0x40);
            distance = randomUnitFloat() * width;
            spreadX = spreadSine * distance;
            spreadZ = -spreadCosine * distance;
            distance = randomUnitFloat() * 0.03f + 0.01f;
            sizeA = randomUnitFloat() * 0.03f + 0.01f;
            if (randomU32() & 1) {
                heading = (u8)((*(u16 *)(arg0 + 0x76) >> 8) + (s32)(8 - (randomU32() & 0xF)));
            } else {
                heading = (u8)((*(u16 *)(arg0 + 0x76) >> 8) + (s32)(8 - (randomU32() & 0xF)) - 0x80);
            }
            headingSine = byteAngleSin(heading);
            headingCosine = byteAngleSin(heading - 0x40);
            speed = randomUnitFloat() * 5.0f + 3.0f;
            velocityX = headingCosine * speed;
            velocityZ = headingSine * speed;
            particle.field8 = distance;
            particle.fieldC = sizeA;
            particle.field0 = (distance + sizeA) * 0.5f;
            particle.field10 = randomUnitFloat() * 360.0f;
            particle.field14 = randomUnitFloat() * 360.0f;
            particle.field18 = randomUnitFloat() * 360.0f;
            particle.field28 = *(f32 *)(arg0 + 0x14) + spreadX;
            particle.field2C = *(f32 *)(arg0 + 0x18) + randomUnitFloat() * height + 4.0f;
            particle.field30 = *(f32 *)(arg0 + 0x1C) + spreadZ;
            particle.field34 = velocityX;
            particle.field38 = randomUnitFloat() * 5.0f + 3.0f;
            particle.field3C = velocityZ;
            particle.field40 = 25.0f - randomUnitFloat() * 50.0f;
            particle.field44 = 25.0f - randomUnitFloat() * 50.0f;
            if (effectSpawn(&particle, 3, 0xFF, 0, 0xFF, 0) == NULL) {
                ok = 0;
            }
            count--;
        }
    }
}
extern f32 D_8009FEF8;

s32 func_150BCFB8(void *arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4) {
    f32 temp_fv0;
    f32 temp_fv1;

    *(f32 *)((u8 *)arg0 + 0x3C) = (f32) ((*(f32 *)((u8 *)arg0 + 0x10) * D_8009FEF8) + arg4);
    if (-2.0f < (temp_fv0 = *(f32 *)((u8 *)arg0 + 0x48))) {
        *(f32 *)((u8 *)arg0 + 0x44) = 0.0f;
        *(s32 *)((u8 *)arg0 + 0x60) = (s32) (*(s32 *)((u8 *)arg0 + 0x60) & ~0x6F);
        *(f32 *)((u8 *)arg0 + 0x48) = 0.0f;
        *(f32 *)((u8 *)arg0 + 0x4C) = 0.0f;
    } else {
        temp_fv1 = *(f32 *)((u8 *)arg0 + 0x14);
        *(f32 *)((u8 *)arg0 + 0x44) = (f32) (*(f32 *)((u8 *)arg0 + 0x44) * temp_fv1);
        *(f32 *)((u8 *)arg0 + 0x48) = (f32) (-temp_fv0 * temp_fv1);
        *(f32 *)((u8 *)arg0 + 0x4C) = (f32) (*(f32 *)((u8 *)arg0 + 0x4C) * temp_fv1);
        *(f32 *)((u8 *)arg0 + 0x50) = (f32) (*(f32 *)((u8 *)arg0 + 0x50) * temp_fv1);
        *(f32 *)((u8 *)arg0 + 0x54) = (f32) (*(f32 *)((u8 *)arg0 + 0x54) * temp_fv1);
        *(f32 *)((u8 *)arg0 + 0x58) = (f32) (*(f32 *)((u8 *)arg0 + 0x58) * temp_fv1);
    }
    return 1;
}
#ifdef NON_MATCHING
typedef union D9RPointIds {
    u16 value;
    u8 bytes[2];
} D9RPointIds;

typedef struct D9RScenePoint {
    s16 x, y, z;
} D9RScenePoint;

typedef struct D9RSpawn {
    s32 field00, field04;
    s16 field08, lifetime;
    s32 field0C, field10;
    u8 colors[8];
    u8 field1C, field1D;
    s16 field1E, field20, field22;
    f32 field24, field28, field2C;
    Vec3f position, velocity, direction;
    f32 field54;
    s32 flags, field5C;
    s8 controls[6];
    u8 field66;
    u8 pad67;
    s16 field68;
    u8 pad6A[2];
    f32 field6C;
} D9RSpawn;

void scenePointVolumeRandomPoint(void *, void *);
void yawPitchRadiusToVector(s16, s16, f32, void *);
void *effectSpawnWithParams(void *, s32, s32, s32, s32, u8, s32);
void *func_10022EC0(void *, const void *, u32);
void func_151D5334(void *, f32, f32, f32, u8, u8, s32);
extern D9RPointIds D_8009FE90;
extern s32 scenePointTable;
extern Vec3f D_800A5480;

void func_150BD070(u8 arg0, s32 arg1) {
    D9RScenePoint *points[2];
    D9RPointIds ids;

    ids = D_8009FE90;
    points[0] = (D9RScenePoint *)(ids.bytes[0] * 0x34 + scenePointTable);
    points[1] = (D9RScenePoint *)(ids.bytes[1] * 0x34 + scenePointTable);
    {
        s16 i;
        GameE8C10Particle particle;

        i = randomU32() % 9U + 0xD;
        particle.field50 = 0x12DE8;
        particle.field56 = 1;
        particle.field58 = 0;
        particle.field5C = 0;
        particle.field60 = 0xFF;
        particle.field61 = 8;
        particle.field62 = 0;
        particle.field63 = 0;
        particle.field64 = 0;
        particle.field65 = 0;
        particle.field66 = 0;
        particle.field67 = 0;
        particle.field68 = 2;
        particle.field69 = -1;
        particle.field6A = 2;
        particle.field6C = 0;
        particle.field70 = 0;
        particle.field72 = 0xC;
        particle.field74 = 0x15;
        particle.field78 = 0;
        particle.field0 = 1.0f;
        particle.field4 = 1.0f;
        particle.field1C = 1.0f;
        particle.field20 = 1.0f;
        particle.field24 = 1.0f;
        particle.field44 = 0.0f;
        for (; i > 0; i--) {
            particle.field54 = randomU32() % 26U + 0x28;
            particle.field8 = particle.fieldC = randomUnitFloat() * 0.24700001f + 0.20300001f;
            particle.field10 = randomUnitFloat() * 360.0f;
            particle.field14 = randomUnitFloat() * 360.0f;
            particle.field18 = randomUnitFloat() * 360.0f;
            particle.field40 = randomUnitFloat() * 45.466003f + -22.733002f;
            particle.field48 = randomUnitFloat() * 45.466003f + -22.733002f;
            scenePointVolumeRandomPoint(points[randomU32() & 1], &particle.field28);
            yawPitchRadiusToVector(randomU32() % 31U - 0x54, randomU32() % 26U - 0x2D,
                                   randomUnitFloat() * 21.800001f + 30.2f, &particle.field34);
            particle.field4C = randomUnitFloat() * 1.1290001f + -1.909f;
            effectSpawnWithParams(&particle, 3, 0xFF, 0, 0, arg0, arg1);
        }
    }
    {
        s16 j;
        D9RSpawn packet;
        f32 value;
        void *result;

        j = randomU32() % 9U + 0x11;
        packet.field00 = 0x200005;
        packet.field04 = 0;
        packet.field08 = 0x5103;
        packet.field0C = 0;
        packet.field10 = 0;
        packet.colors[0] = 0xD4;
        packet.colors[1] = 0xAA;
        packet.colors[2] = 8;
        packet.colors[3] = 0xFF;
        packet.colors[4] = 0x15;
        packet.colors[5] = 4;
        packet.colors[6] = 0;
        packet.field1C = 0xFF;
        packet.field1D = 0x6C;
        packet.field1E = 0x23;
        packet.field20 = 7;
        packet.field24 = 1.012537f;
        packet.velocity = D_800A5480;
        packet.flags = 7 | ((randomU32() & 1) ? 0x40 : 0) | ((randomU32() & 1) ? 0x80 : 0) | 0xCE00 |
                       0x20000 | 0x800000;
        packet.field5C = 0;
        packet.controls[0] = 8;
        packet.controls[1] = 6;
        packet.controls[2] = 0x10;
        packet.controls[3] = -1;
        packet.controls[4] = -1;
        packet.controls[5] = 0;
        packet.field66 = 0xFF;
        packet.field68 = 0;
        packet.field6C = 0.0f;
        value = 0.917015f;
        for (; j > 0; j--) {
            packet.field22 = packet.lifetime = randomU32() % 31U + 0x1E;
            packet.colors[7] = randomU32() % 101U + 0x9B;
            packet.field28 = packet.field2C = randomUnitFloat() * 755.0f + 1262.0f;
            scenePointVolumeRandomPoint(points[randomU32() & 1], &packet.position);
            yawPitchRadiusToVector(randomU32() % 41U - 0x59, randomU32() % 51U - 0x40,
                                   randomUnitFloat() * 45.600002f + 18.800001f, &packet.direction);
            packet.field54 = randomUnitFloat() * 0.559f + -0.777f;
            result = func_15130280(&packet, 1, NULL, 4, arg0, arg1);
            if (result != NULL) {
                func_10022EC0((u8 *)result + 0xA8, &value, 4U);
            }
        }
    }
    {
        Vec3f origin;

        origin.x = points[0]->x;
        origin.y = points[0]->y;
        origin.z = points[0]->z;
        func_151D5334(&origin, 0.0f, 1000.0f, 0.001f, 5, arg0, arg1);
    }
    {
        Vec3f origin;

        origin.x = points[0]->x;
        origin.y = points[0]->y;
        origin.z = points[0]->z;
        func_151D5404(&origin, 506.0f, 1013.0f, 0.0009871669f, 0xF, 0x14, arg0, arg1);
    }
}
#else

#pragma GLOBAL_ASM("asm/nonmatchings/game_E8C10/func_150BD070.s")
#endif
void matrixTransformOffset(f32 *, f32 *, s32);
void func_1514C470(f32, f32, f32, f32, f32, f32, f32, s32, s32, f32, s32, u8);
extern f32 D_8009FF40[12];
extern f32 D_8009FF70[12];
extern f32 D_8009FFA0[12];

void func_150BD740(u8 *arg0, u8 arg1, s32 arg2) {
    f32 pointsA[12];
    f32 pointsB[12];
    f32 pointsC[12];
    s32 i;
    f32 direction1[3];
    f32 direction0[3];
    f32 *start0;
    f32 *end0;
    f32 width0;
    f32 *start1;
    f32 *end1;
    f32 width1;

    if (arg0 != 0) {
        if (*(s32 *)(arg0 + 0x1D4) != 0) {
            for (i = 0; i < 4; i++) {
                matrixTransformOffset(&D_8009FF40[i * 3], &pointsA[i * 3], *(s32 *)(arg0 + 0x1D4));
                matrixTransformOffset(&D_8009FF70[i * 3], &pointsB[i * 3], *(s32 *)(arg0 + 0x1D4));
                matrixTransformOffset(&D_8009FFA0[i * 3], &pointsC[i * 3], *(s32 *)(arg0 + 0x1D4));
            }
            direction0[0] = pointsC[6] - pointsB[6];
            direction0[1] = pointsC[7] - pointsB[7];
            direction0[2] = pointsC[8] - pointsB[8];
            start0 = &pointsA[6];
            end0 = &pointsA[9];
            width0 = (randomUnitFloat() * 6.0f) + 14.0f;
            func_1514C470(start0[0], start0[1], start0[2], end0[0], end0[1], end0[2],
                           width0, 0xD, 0, 0.0f, (s32)direction0, arg1);
            direction1[0] = pointsC[9] - pointsB[9];
            direction1[1] = pointsC[10] - pointsB[10];
            direction1[2] = pointsC[11] - pointsB[11];
            start1 = &pointsA[9];
            end1 = &pointsA[0];
            width1 = (randomUnitFloat() * 6.0f) + 14.0f;
            func_1514C470(start1[0], start1[1], start1[2], end1[0], end1[1], end1[2],
                           width1, 0xD, 0, 0.0f, (s32)direction1, arg1);
        }
    }
}
extern f32 D_8009FFD0, D_8009FFD4, D_8009FFD8, D_8009FFDC, D_8009FFE0, D_8009FFE4;

typedef struct GameE8C10Emission {
    s32 zero, enabled, flags, kind, field10, field14, field18;
    u8 byte1C, byte1D;
    u8 pad1E[6];
    f32 angle, dx, dy, dz, speed, height;
    u8 mode, category, alpha, random;
    u8 pad40[4];
    f32 x, y, z;
    s16 count, one;
    s32 active;
    u8 pad58;
    u8 variant;
} GameE8C10Emission;

s32 func_150BD954(s32 arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4,
                   f32 arg5, f32 arg6, f32 arg7, s32 arg8, s32 arg9,
                   f32 arg10, s32 arg11, f32 arg12, f32 *arg13, u8 arg14) {
    f32 *direction;
    f32 scale;
    GameE8C10Emission emission;

    emission.enabled = 1;
    emission.flags = 0x160600;
    emission.zero = 0;
    emission.kind = 3;
    emission.field10 = 0x10;
    emission.field14 = 0x80;
    emission.field18 = 0x20;
    emission.byte1C = 0;
    emission.byte1D = 9;
    emission.active = 1;
    emission.one = 1;
    emission.x = arg2;
    emission.y = arg3;
    emission.height = arg3;
    emission.category = 9;
    emission.alpha = 0xFF;
    emission.mode = 8;
    emission.z = arg4;
    direction = arg13;
    scale = ((randomUnitFloat() * 127.0f) + 85.0f) * D_8009FFD0;
    emission.dx = direction[0] * scale;
    emission.dy = direction[1] * scale;
    emission.dz = direction[2] * scale;
    emission.random = (randomU32() % 86U) + 0xB4;
    emission.variant = (randomU32() & 3) + 3;
    emission.count = (randomU32() % 31U) + 0x27;
    emission.angle = ((randomUnitFloat() * D_8009FFD4) + D_8009FFD8) * D_8009FFDC;
    emission.speed = ((randomUnitFloat() * 356.0f) + D_8009FFE0) * D_8009FFE4;
    func_15147DA0(&emission.x, &emission.angle, 0, 1, 0xB, 0, 0, 0, 0, 0, 0, &emission.zero, 0, arg14, 1);
    return 1;
}
s32 func_150BDB3C(void *arg0) {
    s32 temp_t6;
    void *temp_v0;

    temp_v0 = *(void **)((u8 *)arg0 + 0x98);
    temp_t6 = *(s16 *)((u8 *)arg0 + 0x1C) * 8;
    if (temp_t6 < (s32) *(u8 *)((u8 *)temp_v0 + 0x1B)) {
        *(u8 *)((u8 *)temp_v0 + 0x1B) = (u8) temp_t6;
    }
    return 1;
}
