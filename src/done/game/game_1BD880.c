#include "types.h"

/*
 * Reviewed source unit: src/game/game_1BD880.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_final.md
 */

void lightFlickerStep(s32 arg0, s32 arg1);
s32 lightFollowActorPosition();

void func_151903D0(s32 arg0) {
    lightFlickerStep(arg0, arg0 + 0x20);
    lightFollowActorPosition(arg0, arg0 + 0x18);
}
