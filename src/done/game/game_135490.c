#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_135490.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_continued.md
 */

s32 func_150859AC(s16, s16);
s32 commandDispatchResult(s32, s32, s32, s32);

void func_15107FE0(void *arg0) {
    u8 *state;

    state = arg0;
    if (func_150859AC(*(u8 *)(*(u8 **)(state + 0x3D0) + 0x127), 1) == 9) {
        cameraPopState(arg0, 2);
        if (cameraPushState(arg0, 8, 0, *(s32 *)(state + 0x134), 3) != 0) {
            *(s16 *)(state + 0x73C) = 0;
            *(s32 *)(state + 0x84) |= 0x1300000;
            *(s32 *)(state + 0x84) = *(s32 *)(state + 0x84) & ~4;
            cameraUpdateTargetYawDelta(arg0);
        }
        *(f32 *)(state + 0x348) = 150.0f;
        *(f32 *)(state + 0x34C) = 150.0f;
        *(f32 *)(state + 0x374) = 340.0f;
        *(f32 *)(state + 0x190) = -6.0f;
        *(s32 *)(state + 0x5F0) |= 0x800;
    } else {
        *(s32 *)(state + 0x5F0) &= ~0x800;
    }
    if ((commandDispatchResult(1, 0x401A, 6, 0x9000) != 0) ||
        (commandDispatchResult(1, 0x401B, 6, 0x9000) != 0)) {
        *(s32 *)(state + 0x84) |= 0x10000;
    } else {
        *(s32 *)(state + 0x84) &= 0xFFFEFFFF;
    }
}
