#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_FE9E0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons.md
 *
 * TODO: Implement these source-unit functions:
 * - func_150D1530
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

s32 commandDispatchResult(s32, ...);
extern f32 D_800A08D0, D_800A08D4;
extern s32 currentLevel;

void func_150D1530(u8 *actor) {
    if (*(s32 *)(actor + 0x2C) != 0x40) {
        if (*(s32 *)(actor + 0x5F0) & 0x80) {
            f32 fraction;
            f32 vertical;
            f32 amount;
            s32 result;

            fraction = *(f32 *)(*(u8 **)(actor + 0x3D0) + 0x3C);
            fraction = (fraction < 0.0f) ? 0.0f : ((fraction > 170.0f) ? 170.0f : fraction);
            fraction *= D_800A08D0;
            if (cameraPushState(actor, 8, 0, *(s32 *)(actor + 0x134), 3)) {
                *(s32 *)(actor + 0x84) |= 0x01300080;
                *(s32 *)(actor + 0x84) &= ~6;
                *(s16 *)(actor + 0x1B4) = 1;
                *(s16 *)(actor + 0x1E0) = 2;
            }
            *(f32 *)(actor + 0x374) = -194.0f * fraction + 280.0f;
            vertical = 34.0f * fraction + 75.0f;
            *(f32 *)(actor + 0x348) = vertical;
            *(f32 *)(actor + 0x34C) = vertical;
            if (currentLevel == 0x32) {
                result = commandDispatchResult(4, actor[0x23D] | 0x2000, 0xAC, 0x4027, 0x4035, 0x4036, 0x4037);
            } else {
                result = commandDispatchResult(5, actor[0x23D] | 0x2000, 0xAC, 0x400A, 0x400B, 0x400C, 0x400D, 0x400E);
            }
            if (result) {
                *(s32 *)(actor + 0x84) |= 0x10000000;
            } else {
                if ((*(u8 **)(actor + 0x3D0))[0x81]) {
                    *(f32 *)(actor + 0x190) = -30.0f;
                } else {
                    *(f32 *)(actor + 0x190) = 123.0f;
                }
                *(s32 *)(actor + 0x84) &= ~0x10000000;
            }
            amount = D_800A08D4 * fraction + 10.0f;
            *(f32 *)(actor + 0x1A8) = amount;
            *(f32 *)(actor + 0x1A4) = amount;
            if (actor[0x23C]) {
                *(f32 *)(actor + 0x1A4) = *(f32 *)(actor + 0x1A4); // ORIG: reloads and rewrites 0x1A4 unchanged (lwc1 at 0x150D1770, swc1 at 0x150D1778)
                *(f32 *)(actor + 0x1A8) = *(f32 *)(actor + 0x1A8); // ORIG: reloads and rewrites 0x1A8 unchanged (lwc1 at 0x150D1774, swc1 at 0x150D177C)
            }
        } else if (cameraPopState(actor, 3)) {
            *(f32 *)(actor + 0x1A8) = 0.0f;
            *(f32 *)(actor + 0x1A4) = 0.0f;
            *(f32 *)(actor + 0x190) = 0.0f;
        }
        if (currentLevel == 0x32) {
            if (commandDispatchResult(1, 0x4039, 6, 0x9000)) {
                *(s32 *)(actor + 0x84) |= 0x1000;
            } else {
                *(s32 *)(actor + 0x84) &= ~0x1000;
            }
        }
    }
}
