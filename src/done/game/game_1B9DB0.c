#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1B9DB0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_selected_particle_resource_groups.md
 */

s32 *func_1502B6BC(u32 *, s32, s32, s32, s32, s32);
void textureResourceLoadDisplayList(s32, s32, s32, s32, void *);
void displayListRelocate(s32, s32 *);
extern u8 displayListRefCounts[];
extern struct Game13AAE0ValueList *displayListDependencies[];
extern s32 *displayListObjects[];

s32 displayListAcquire(s32 asset) {
    s32 *object;

    if (displayListRefCounts[asset] == 0) {
        object = func_1502B6BC(0, 0, 0, 2, 9, asset);
        if (object == NULL) {
            return 0;
        }
        textureResourceLoadDisplayList(*object, 0, 1, 0x3E, &displayListDependencies[asset]);
        displayListRelocate(*object, object);
        displayListObjects[asset] = object;
    } else {
        object = displayListObjects[asset];
    }
    if (displayListRefCounts[asset] != 0xFF) {
        displayListRefCounts[asset]++;
    }
    return *object;
}
void func_100043B4(void *, s32);

void displayListRelease(s32 asset) {
    if (asset != 0x1E4) {
        if (displayListRefCounts[asset] != 0) {
            displayListRefCounts[asset] -= 1;
            if (displayListRefCounts[asset] == 0) {
                func_1510D630(displayListDependencies[asset]);
                func_100043B4(displayListObjects[asset], 4);
            }
        }
    }
}
