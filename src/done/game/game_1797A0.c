#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1797A0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_particle_emitter_groups.md
 */

typedef s32 (*Game1797A0Callback)(s32, s16, f32, f32, f32, f32,
                                  f32, f32, s32, s32, f32, s32, f32, s32, s32);
extern Game1797A0Callback emitterCallbacks[];

void func_1514C2F0(f32 centerX, f32 centerY, f32 centerZ, f32 radius,
                   u8 startAngle, s8 angleStep, s16 count, u8 callbackIndex, s32 arg8,
                   f32 arg9, s32 arg10, u8 arg11) {
    f32 sine;
    f32 cosine;
    f32 x;
    f32 y;
    f32 z;
    Game1797A0Callback callback;
    u8 angle = startAngle;
    s16 index;

    for (index = 0; index < count; index++, angle += angleStep) {
        y = centerY;
        sine = byteAngleSin(angle - 0x40);
        cosine = byteAngleSin(angle);
        x = radius * sine + centerX;
        z = radius * cosine + centerZ;
        callback = emitterCallbacks[callbackIndex];
        if (callback != 0 &&
            callback(1, index, x, y, z, centerX, centerY, centerZ,
                     angle, startAngle, radius, arg8, arg9, arg10, arg11) == 0) {
            return;
        }
    }
}
void func_1514C470(f32 startX, f32 startY, f32 startZ, f32 endX,
                   f32 endY, f32 endZ, f32 arg6, s32 callbackIndex, s32 arg8,
                   f32 arg9, s32 arg10, u8 arg11) {
    f32 x;
    f32 y;
    f32 z;
    Vec3f step;
    s16 index;
    f32 inverse;

    index = 0;
    if (!(arg6 < 2.0f)) {
        if ((s32)arg6 & 1) {
            inverse = 1.0f / (arg6 - 1.0f);
            step.x = (endX - startX) * inverse;
            step.y = (endY - startY) * inverse;
            step.z = (endZ - startZ) * inverse;
        } else {
            inverse = 1.0f / (arg6 - 1.0f);
            step.x = (endX - startX) * inverse;
            step.y = (endY - startY) * inverse;
            step.z = (endZ - startZ) * inverse;
        }
        x = startX;
        y = startY;
        z = startZ;
        do {
            if (emitterCallbacks[(u8)callbackIndex] != 0 &&
                emitterCallbacks[(u8)callbackIndex](0, index, x, y, z, startX, startY, startZ,
                         0, 0, 0.0f, arg8, arg9, arg10, arg11) == 0) {
                return;
            }
            arg6 -= 1.0f;
            x += step.x;
            index++;
            y += step.y;
            z += step.z;
        } while (arg6 > 0.0f);
    }
}

void func_1514C678(f32 centerX, f32 centerY, f32 centerZ, f32 radius,
                   s16 angleFrom, s16 angleTo, s16 count, u8 callbackIndex, s32 arg8,
                   f32 arg9, s32 arg10, u8 arg11) {
    f32 sine;
    f32 cosine;
    f32 x;
    f32 y;
    f32 z;
    s16 range;
    s16 low;
    Game1797A0Callback callback;
    u8 angle;
    s16 index;

    if (angleTo < angleFrom) {
        range = angleFrom - angleTo + 1;
        low = angleTo;
    } else {
        range = angleTo - angleFrom + 1;
        low = angleFrom;
    }
    for (index = 0; index < count; index++) {
        y = centerY;
        angle = randomU32() % range + low;
        sine = byteAngleSin(angle - 0x40);
        cosine = byteAngleSin(angle);
        x = radius * sine + centerX;
        z = radius * cosine + centerZ;
        callback = emitterCallbacks[callbackIndex];
        if (callback != 0 &&
            callback(2, index, x, y, z, centerX, centerY, centerZ, angle, angleFrom, radius,
                     arg8, arg9, arg10, arg11) == 0) {
            return;
        }
    }
}
void func_1514C858(f32 centerX, f32 centerY, f32 centerZ, f32 radius,
                   s16 baseAngle, s16 pitchFrom, s16 pitchTo, s16 count, u8 callbackIndex,
                   s32 arg9, f32 arg10, s32 arg11, u8 arg12) {
    f32 baseCosine;
    f32 baseSine;
    f32 sine;
    f32 cosine;
    f32 x;
    f32 y;
    f32 z;
    s16 range;
    s16 low;
    u8 angle;
    s16 index;

    baseCosine = byteAngleSin(baseAngle - 0x40);
    baseSine = byteAngleSin(baseAngle);
    if (pitchTo < pitchFrom) {
        range = pitchFrom - pitchTo + 1;
        low = pitchTo;
    } else {
        range = pitchTo - pitchFrom + 1;
        low = pitchFrom;
    }
    for (index = 0; index < count; index++) {
        angle = randomU32() % range + low;
        cosine = byteAngleSin(angle - 0x40);
        sine = byteAngleSin(angle);
        x = radius * baseCosine * sine + centerX;
        y = centerY - radius * cosine;
        z = radius * baseSine * sine + centerZ;
        if (emitterCallbacks[callbackIndex] != 0 &&
            emitterCallbacks[callbackIndex](3, index, x, y, z, centerX, centerY, centerZ, angle, baseAngle, radius,
                     arg9, arg10, arg11, arg12) == 0) {
            return;
        }
    }
}
