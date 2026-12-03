#include "types.h"
#include "game_functions.h"
#include "game_path.h"

/*
 * Reviewed source unit: src/game/game_43D00.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_loader_transfer_emission_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_150169A0
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

/* Raw 1502B7F0 consumes count-selected word varargs and returns its size word. */
s32 func_1502B7F0(s32 *, s32, ...);
extern u8 modelSoundTableCount;
extern u16 modelSoundTableModelIds[];
extern s32 D_800BE5A8[];
extern u8 *actorDescriptors;
extern u8 actorDescriptorCount;

void modelSoundTablesCollect(void) {
    s32 i;
    s32 j;
    s32 found;
    s32 size;
    s32 id;

    modelSoundTableCount = 0;
    size = 0;
    for (i = 0; i < actorDescriptorCount; i++) {
        id = *(u8 *)((s32)actorDescriptors + i * 0x30 + 4);
        found = 0;
        for (j = 0; j < modelSoundTableCount; j++) {
            if (id == modelSoundTableModelIds[j]) {
                found = 1;
                break;
            }
        }
        if (found) {
            continue;
        }
        if (id < 0xBB) {
            func_1502B7F0(&size, 2, 0x12, id);
        }
        if (size != 0) {
            D_800BE5A8[modelSoundTableCount] = size;
            modelSoundTableModelIds[modelSoundTableCount] = id;
            modelSoundTableCount++;
        }
    }
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_43D00/func_150169A0.s")
void *func_10003C40(s32, s32, s32, s32);
void func_100226F0(void *, s32);
extern s8 playerActorCount;
extern u8 D_800D2101;
extern u8 *pathPointCounts;
typedef struct Game43D00Entry {
    s32 offset;
    s32 kind;
} Game43D00Entry;

void func_15017114(s32 arg0) {
    s32 index;
    s32 data;
    s32 count;

    data = 0;
    count = actorDescriptorCount;
    pathPointTables = func_10003C40(count * sizeof(*pathPointTables), 1, 0, 0);
    pathPointCounts = func_10003C40(count * sizeof(*pathPointCounts), 1, 0, 0);
    func_100226F0(pathPointTables, count * sizeof(*pathPointTables));
    func_100226F0(pathPointCounts, count * sizeof(*pathPointCounts));
    for (index = 0; index < playerActorCount; index++) {
        pathPointTables[index] = func_10003C40(0x10, 1, 2, 0);
        func_100226F0(pathPointTables[index], 0x10);
        pathPointCounts[index] = 2;
    }
    if (func_1502B7F0(&data, 2, 0x10, arg0) != 0) {
        for (index = D_800D2101; index < actorDescriptorCount; index++) {
            if (((Game43D00Entry *)data)[index - D_800D2101].offset != 0) {
                pathPointCounts[index] = ((Game43D00Entry *)data)[index - D_800D2101].kind;
                pathPointTables[index] = (void *)(((Game43D00Entry *)data)[index - D_800D2101].offset + data);
            }
        }
    }
}
