#include "types.h"

/*
 * Reviewed source unit: src/game/game_193130.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 *
 * TODO: Implement these source-unit functions:
 * - func_15165C80
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

f32 func_150AD780(f32);
f32 func_150AD78C(f32);
extern f32 D_800A6C70;
extern s32 frameTicks;

void func_15165C80(f32 *angleRef, u8 *vertices, f32 radius, f32 *speedRef,
                   f32 upper, f32 lower, u8 *indices, u8 indexCount) {
    f32 sine;
    f32 cosine;
    f32 vertical;
    s32 x;
    s32 y;
    f32 speed;
    s32 i;
    s32 pad;
    f32 angle;
    f32 limit;
    f32 position;

    position = *angleRef;
    angle = position * D_800A6C70;
    speed = *speedRef;
    sine = func_150AD78C(angle);
    vertical = sine * radius;
    cosine = func_150AD780(angle);
    x = (s16)(cosine * radius);
    y = (s16)vertical;
    indexCount = indexCount >> 1;
    for (i = 0; i < indexCount; i++) {
        *(s16 *)(vertices + indices[i] * 16) = -x;
        *(s16 *)(vertices + indices[i] * 16 + 2) = y;
        *(s16 *)(vertices + indices[i + indexCount] * 16) = x;
        *(s16 *)(vertices + indices[i + indexCount] * 16 + 2) = y;
    }
    *angleRef += speed * frameTicks;
    position = *angleRef;
    limit = upper;
    if (limit <= position) {
        *speedRef = -speed;
        *angleRef = limit;
    } else {
        limit = lower;
        if (position <= limit) {
            *speedRef = -speed;
            *angleRef = limit;
        }
    }
}
