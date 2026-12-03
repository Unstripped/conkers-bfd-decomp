#include "types.h"

/*
 * Reviewed source unit: src/game/game_137D20.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_callback_table_runs.md
 */

void func_1510A870(u8 *node, u8 *message, u8 type) {
    u8 *link;

    link = node + 0x28;
    if (type == 0x2D) {
        if (*(s32 *)message == *(s32 *)link) {
            *(s32 *)link = *(s32 *)(message + 4);
            link[4] = message[9];
        } else if (*(s32 *)(message + 4) == *(s32 *)link) {
            *(s32 *)link = *(s32 *)message;
            link[4] = message[8];
        }
    }
}
void func_1510A8CC(u8 *arg0, u8 *arg1, u8 arg2) {
    u8 *temp_v0;

    temp_v0 = arg0 + 0x28;
    if (arg2 == 0x2D) {
        if (*(s32 *)arg1 == *(s32 *)temp_v0) {
            *(s32 *)temp_v0 = *(s32 *)(arg1 + 4);
            *(u8 *)(temp_v0 + 4) = *(u8 *)(arg1 + 9);
        } else if (*(s32 *)(arg1 + 4) == *(s32 *)temp_v0) {
            *(s32 *)temp_v0 = *(s32 *)arg1;
            *(u8 *)(temp_v0 + 4) = *(u8 *)(arg1 + 8);
        }
    }
}
