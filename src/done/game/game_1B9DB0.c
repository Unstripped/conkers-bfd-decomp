#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1B9DB0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_selected_particle_resource_groups.md
 */

s32 *func_1502B6BC(u32 *, s32, s32, s32, s32, s32);
void func_1510CE60(s32, s32, s32, s32, void *);
void displayListRelocate(s32, s32 *);
extern u8 displayListRefCounts[];
extern s32 displayListDependencies[];
extern s32 *displayListObjects[];

s32 displayListAcquire(s32 arg0) {
    s32 *object;

    if (displayListRefCounts[arg0] == 0) {
        object = func_1502B6BC(0, 0, 0, 2, 9, arg0);
        if (object == 0) {
            return 0;
        }
        func_1510CE60(*object, 0, 1, 0x3E, &displayListDependencies[arg0]);
        displayListRelocate(*object, object);
        displayListObjects[arg0] = object;
    } else {
        object = displayListObjects[arg0];
    }
    if (displayListRefCounts[arg0] != 0xFF) {
        displayListRefCounts[arg0]++;
    }
    return *object;
}
void func_100043B4(s32, s32); /* extern */

void displayListRelease(s32 arg0) {
    if (arg0 != 0x1E4) {
        if (displayListRefCounts[arg0] != 0) {
            displayListRefCounts[arg0] -= 1;
            if (displayListRefCounts[arg0] == 0) {
                func_1510D630(*(struct Game13AAE0ValueList **)((u8 *)&displayListDependencies + arg0 * 4));
                func_100043B4(*(s32 *)((u8 *)&displayListObjects + arg0 * 4), 4);
            }
        }
    }
}
