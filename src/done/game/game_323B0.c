#include "types.h"

/*
 * Reviewed source unit: src/game/game_323B0.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_small_multi_function_units.md
 */

extern s32 coreNodeHead;
extern s8 D_800C4000;

void func_15004F00(void) {
    coreNodeHead = 0;
}
void func_15004F10(void) {
    D_800C4000 = 0xF;
}
