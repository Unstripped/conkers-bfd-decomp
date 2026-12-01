#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_19EDA0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 *
 * TODO: Implement these source-unit functions:
 * - func_151718F0
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

void func_1516D4E8(s16, s16, s16, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, s16, s16, u8, s16, s32, s32, u8, s32);

typedef struct Game19EDA0Color {
    u8 red, green, blue;
} Game19EDA0Color;

typedef struct Game19EDA0ColorTable {
    Game19EDA0Color entries[1];
} Game19EDA0ColorTable;

extern Game19EDA0ColorTable D_8008CC20;

void func_151718F0(f32 x, f32 y, f32 z, f32 radius, s32 baseSize, f32 sizeRange,
                   s32 colorIndex, s32 count, u8 arg8, s32 arg9) {
    f32 sine;
    f32 posZ;
    f32 speed;
    f32 cosine;
    s32 velX;
    s32 velZ;
    s32 velZHigh;
    s32 velZLow;
    s32 size;
    s32 angle;
    s32 i;
    s32 step;
    s32 active;
    s32 angleByte;
    f32 posX;
    s32 velXHigh;
    s32 velXLow;
    s16 posY;
    Game19EDA0ColorTable colors;

    colors = D_8008CC20;
    if (count != 0) {
        step = 0xFFFF / count;
        angle = 0;
        for (i = 0; i < count; i++) {
            angleByte = (angle >> 8) & 0xFF;
            sine = func_15048A40(angleByte);
            cosine = func_150489B0(angleByte);
            posZ = radius * cosine + z;
            velZ = (s32)(200.0f * cosine);
            velZHigh = (velZ >> 8) & 0xFF;
            velZLow = velZ & 0xFF;
            speed = (f32)(randomU32() & 0xFFFF) * 0.000015258789f + 100.0f;
            size = (s32)((f32)(randomU32() & 0xFFFF) * sizeRange + (f32)baseSize);
            active = (randomU32() & 0xF) + 0xA;
            posX = radius * sine + x;
            posY = y;
            velX = (s32)(200.0f * sine);
            velXHigh = (velX >> 8) & 0xFF;
            velXLow = velX & 0xFF;
            func_1516D4E8((s16)posX, posY, (s16)posZ, 0xD, 0,
                          colors.entries[colorIndex].red, colors.entries[colorIndex].green,
                          colors.entries[colorIndex].blue, 0, 0, 0, 0, 2, velXHigh, velXLow,
                          velZHigh, velZLow, 0, 0, 5, 0, 0, 0, (s16)size, (s16)size,
                          active, (s32)speed, 0, 0, arg8, arg9);
            angle += step;
        }
    }
}
extern void func_150AEEB0(u8 *arg0, u8 arg1);
extern void func_10010154(s32 arg0, u8 *arg1, s32 arg2, s32 arg3, s32 arg4);
extern void func_150BD740(u8 *arg0, u8 arg1, s32 arg2);
extern void func_150CDBB0(u8 *arg0, u8 arg1, s32 arg2);

void func_15171BF4(u8 *arg0, u8 arg1) {
    switch (arg0[4]) {
    case 0x13:
    case 0x23:
        func_150AEEB0(arg0, arg1);
        func_10010154(0x69, arg0, 0x7D00, 0xC8, 0x7D0);
        break;
    case 0x1E:
        func_150BD740(arg0, arg1, 1);
        break;
    case 0x54:
        func_150CDBB0(arg0, arg1, 1);
        break;
    }
}
