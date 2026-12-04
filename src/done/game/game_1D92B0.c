#include "types.h"

/*
 * Reviewed source unit: src/game/game_1D92B0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_directly_called_families.md
 */

void effectBroadcastColumn(s32, void *, u8);

void func_151ABE00(void *object) {
    struct {
        void *object;
        u8 kind;
    } message;

    message.object = object;
    message.kind = ((u8 *)object)[0x3B];
    effectBroadcastColumn(0x20, &message, 0xC);
}
