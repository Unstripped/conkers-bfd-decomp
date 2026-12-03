#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1227F0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 */

typedef struct Game1227F0Indices {
    s32 values[17];
} Game1227F0Indices;

void sightBeamSendCommand(s32, void *);
extern Game1227F0Indices D_800A1AB0;
extern s32 scenePointTable;

void func_150F5340(void) {
    u8 var_s0;
    Game1227F0Indices indices;

    var_s0 = 0;
    indices = D_800A1AB0;
    for (var_s0 = 0; var_s0 < 0x11; var_s0++) {
        sightBeamSendCommand(1, (void *)((indices.values[var_s0] * 0x34) + scenePointTable));
    }
    lightSetDisabledById(9, 1);
}
