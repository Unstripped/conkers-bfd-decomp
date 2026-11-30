#include "types.h"

/*
 * Reviewed source unit: src/game/game_43820.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_single_function_units_up_to_256_bytes.md
 */

extern s8 playerActorCount;
extern u8 actors[];

void func_15016370(void) {
    s32 i;

    for (i = 0; i < playerActorCount; i++) {
        ((struct127 *)actors)[i].playerData->unk114 = 0xB4;
        ((struct127 *)actors)[i].playerData->unk116 = 0x3C;
        ((struct127 *)actors)[i].playerData->unk118 = 0x3C;
    }
}
