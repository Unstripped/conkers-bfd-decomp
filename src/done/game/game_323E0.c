#include "types.h"

/*
 * Reviewed source unit: src/game/game_323E0.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_single_function_units_up_to_256_bytes.md
 */

void func_100226F0(void *, s32);
extern u8 modelStreamBase[];
extern u8 modelInfoTable[];
extern u8 D_800D1F80[];
extern u8 D_800D2040[];
extern u8 modelDataTable[];
extern u8 D_800C5A90[];
extern u8 D_800C5C08[];
extern u8 D_800C6070[];
extern u8 D_800C6360[];

void func_15004F30(void) {
    func_100226F0(modelStreamBase, 0x2EC);
    func_100226F0(modelInfoTable, 0x2EC);
    func_100226F0(D_800D1F80, 0xBB);
    func_100226F0(D_800D2040, 0xBB);
    func_100226F0(modelDataTable, 0x2EC);
    func_100226F0(D_800C5A90, 0x176);
    func_100226F0(D_800C5C08, 0x2EC);
    func_100226F0(D_800C6070, 0x2EC);
    func_100226F0(D_800C6360, 0x2EC);
}
