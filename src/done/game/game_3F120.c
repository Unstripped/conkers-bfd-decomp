#include "types.h"

/*
 * Reviewed source unit: src/game/game_3F120.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_small_multi_function_units.md
 */

void func_15103800(void);
extern s32 scenePointSlots[3];

void func_15011C70(void) {
    scenePointSlots[0] = 0;
    scenePointSlots[1] = 0;
    scenePointSlots[2] = 0;
    func_15103800();
}
void func_15011CA0(void) {
    func_15103800();
}
void func_15195AA8(s32, s32, s32, s32, s32, s32, s32, s32);

extern s32 D_800902E4;
extern s32 levelAssetCommands;
extern s32 D_800B0E04;

void func_15011CC0(void) {
    func_15195AA8(levelAssetCommands, D_800902E4, 0, -1, 0, 0, 0, 4);
    func_15195AA8(D_800B0E04, D_800902E4, 0, -1, 0, 1, 0, 4);
}
