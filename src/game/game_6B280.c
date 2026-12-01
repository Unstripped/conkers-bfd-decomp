#include "types.h"

/*
 * Reviewed source unit: src/game/game_6B280.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 *
 * TODO: Implement these source-unit functions:
 * - func_1503DDD0
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

extern struct D6JGame6B280Entry *D_800C6650;
extern u32 D_800C6654;

typedef struct D6JGame6B280Entry {
    s16 x;
    s16 y;
    s16 z;
    u16 flags;
    u32 rsq;
    s16 unkC;
    s16 xmax;
    s16 xmin;
    s16 unk12;
} D6JGame6B280Entry;

void func_1503DDD0(s32 arg0) {
    if (arg0 >= 0 && (u32)arg0 < D_800C6654) {
        D_800C6650[arg0].flags = 2;
        arg0 = D_800C6654 - 1;
        while (D_800C6654 != 0 && (D_800C6650[arg0].flags & 2)) {
            D_800C6654--;
            arg0--;
        }
    }
}
