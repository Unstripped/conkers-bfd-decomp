#include "types.h"

/*
 * Reviewed source unit: src/game/game_10C140.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_units_up_to_64_bytes.md
 */

void ambientParticlesUpdate(s32 arg0);
extern s16 D_800DD444;

void func_150DEC90(s32 arg0) {
    ambientParticlesUpdate(0);
    D_800DD444 = 0;
}
