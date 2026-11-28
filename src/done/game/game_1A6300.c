#include "types.h"

/*
 * Reviewed source unit: src/game/game_1A6300.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_single_function_units_up_to_256_bytes.md
 */

typedef struct Game1A6300InputState {
    u8 pad0[0x14];
    u8 mode;
    u8 pad15;
    s16 threshold;
} Game1A6300InputState;

typedef struct Game1A6300WorldState {
    u8 pad0[0x2FC];
    f32 value2FC;
} Game1A6300WorldState;

extern Game1A6300InputState *levelSettings;
extern Game1A6300WorldState *cameras;

s32 func_15178E50(s32 arg0) {
    if (levelSettings->mode == 1) {
        s32 value = (s32) cameras->value2FC;
        if (levelSettings->threshold < value) {
            return 1;
        }
    }
    return 0;
}
