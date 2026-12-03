#include "types.h"

/*
 * Reviewed source unit: src/game/game_323E0.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_single_function_units_up_to_256_bytes.md
 */

void func_100226F0(void *, s32);
extern u8 modelStreamBase[];
extern u8 modelInfoTable[];
extern u8 modelSharedBufferRefCounts[];
extern u8 modelUnloadCountdowns[];
extern u8 modelDataTable[];
extern u8 modelAnimationCounts[];
extern u8 modelVertexSegments[];
extern u8 modelSupportTriangles[];
extern u8 modelSavedTexCoords[];

void func_15004F30(void) {
    func_100226F0(modelStreamBase, 0x2EC);
    func_100226F0(modelInfoTable, 0x2EC);
    func_100226F0(modelSharedBufferRefCounts, 0xBB);
    func_100226F0(modelUnloadCountdowns, 0xBB);
    func_100226F0(modelDataTable, 0x2EC);
    func_100226F0(modelAnimationCounts, 0x176);
    func_100226F0(modelVertexSegments, 0x2EC);
    func_100226F0(modelSupportTriangles, 0x2EC);
    func_100226F0(modelSavedTexCoords, 0x2EC);
}
