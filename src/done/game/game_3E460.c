#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_3E460.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_medium_single_function_units.md
 */

void *func_10003C40(s32, s32, s32, s32);
void collisionSelectSet(s32);
s32 collisionLeafAt(s32, s32);
s32 func_15195AA8(s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 D_80090310;
extern s32 D_80090314;
extern s32 levelAssetCommands;
extern s32 D_800B0E04;
extern s32 *textureScrollControls;
extern s32 D_800D9A40;

void func_15010FB0(void) {
    textureScrollControls = func_10003C40(0x10, 1, 0, 0);
    textureScrollControls[0] = func_15195AA8(D_800B0E04, D_80090310, 1, -1, 0, 1, 0, 0);
    textureScrollControls[1] = func_15195AA8(levelAssetCommands, D_80090314, 0, -1, 0, 0, 0, 0);
    textureScrollControls[2] = (s32)func_15195FB0(placedObjectFindById(0xFA), D_80090310, 1, -1, 0, 0, 0);
    textureScrollControls[3] = (s32)func_15195FB0(placedObjectFindById(0xF9), D_80090310, 1, -1, 0, 0, 0);
    collisionSelectSet(0);
    D_800D9A40 = collisionLeafAt(0x1500, 0x700);
}
