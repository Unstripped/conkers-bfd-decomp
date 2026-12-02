#include "types.h"

/*
 * Reviewed source unit: src/game/game_6CEA0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_parser_actor_state_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_1503F9F0
 * - func_1503FB40
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

extern s8 **playerPadTable;

void func_1503F9F0(s16 arg0, s16 *arg1, s16 *arg2) {
    static s16 D_80084484 = 5;
    s8 *entry;
    s16 value;
    s32 clamped;
    s8 first;
    s8 second;

    entry = playerPadTable[arg0];
    if (--D_80084484 != 0) {
        *arg1 = 0;
        *arg2 = 0;
        return;
    }
    D_80084484 = 5;
    first = entry[2];
    if ((first < -0x14) || (first >= 0x15)) {
        *arg1 = first;
    } else {
        *arg1 = 0;
    }
    second = entry[3];
    if ((second < -0x14) || (second >= 0x15)) {
        *arg2 = second;
    } else {
        *arg2 = 0;
    }
    entry[2] = 0;
    entry[3] = 0;

    value = *arg1;
    if (value < -1) {
        *arg1 = -1;
    } else {
        if (value >= 2) {
            clamped = 1;
        } else {
            clamped = value;
        }
        *arg1 = clamped;
    }
    value = *arg2;
    if (value < -1) {
        *arg2 = -1;
    } else {
        if (value >= 2) {
            clamped = 1;
        } else {
            clamped = value;
        }
        *arg2 = clamped;
    }
}
extern s32 D_80084488;
extern s32 D_8008448C;
extern s8 D_80084490;
extern s8 D_80084494;
extern f32 D_800C6850;

void func_1503FB08(void) {
    D_80084488 = 0;
    D_800C6850 = 0.0f;
    D_8008448C = 0;
    D_80084490 = 0x1E;
    D_80084494 = 0;
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_6CEA0/func_1503FB40.s")
