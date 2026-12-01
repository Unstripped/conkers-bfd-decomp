#include "types.h"

/*
 * Reviewed source unit: src/game/game_43330.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 */

void *func_10003C40(s32, s32, s32, s32);
extern void *levelSettings;
extern u8 *gfxListBuffers[2];
extern s32 gfxListCommandLimit;

void func_15015E80(void) {
    if (*(u16 *)((u8 *)levelSettings + 0x1C) == 0) {
        *(u16 *)((u8 *)levelSettings + 0x1C) = 0x1F40;
    }
    *(u16 *)((u8 *)levelSettings + 0x1C) += 0x190;
    gfxListBuffers[0] = func_10003C40(*(u16 *)((u8 *)levelSettings + 0x1C) * 8, 0xFF, 2, 0);
    gfxListBuffers[1] = func_10003C40(*(u16 *)((u8 *)levelSettings + 0x1C) * 8, 0xFF, 2, 0);
    gfxListCommandLimit = ((gfxListBuffers[1] - gfxListBuffers[0]) >> 3) - 0x190;
}
