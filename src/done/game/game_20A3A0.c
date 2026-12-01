#include "types.h"

/*
 * Reviewed source unit: src/game/game_20A3A0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_loader_transfer_emission_groups.md
 */

u64 func_10026968(u64, u64);
u64 func_10026868(u64, u64);
s32 func_10024A40(void *, u64, u64, void *, void *);
s32 eepromWriteStep(s32);
extern u64 D_8002BD10;
extern u8 D_80042A58;
extern u8 D_80042A78;
extern u8 D_80042A90;
extern s32 eepromWriteQueue;
extern u8 eepromWriteNextBlock;
extern s32 eepromWriteSource;
extern s32 eepromWriteRemaining;

s32 eepromWriteStart(s32 arg0, u8 arg1, s32 arg2, s32 arg3) {
    u64 value;

    if (eepromWriteStep(1) != 0) {
        do {
        } while (eepromWriteStep(1) != 0);
    }
    eepromWriteQueue = arg0;
    eepromWriteNextBlock = arg1;
    eepromWriteSource = arg2;
    eepromWriteRemaining = arg3;
    value = func_10026968(12000ULL, D_8002BD10);
    value = func_10026868(value, 1000000ULL);
    return func_10024A40(&D_80042A58, value, 0ULL, &D_80042A78, &D_80042A90);
}
s32 func_10023440(u8 *, s32, s32);
s32 eepromWriteBlock(u8 *, u8, u8 *);

s32 eepromWriteStep(s32 arg0) {
    u64 value;

    if (eepromWriteQueue == 0) {
        return 0;
    }
    if (func_10023440(&D_80042A78, 0, arg0) != -1) {
        if (eepromWriteRemaining <= 0) {
            eepromWriteQueue = 0;
            eepromWriteRemaining = 0;
            return 0;
        }
        if (eepromWriteBlock((u8 *)eepromWriteQueue, eepromWriteNextBlock, (u8 *)eepromWriteSource) != 0) {
            eepromWriteQueue = 0;
            eepromWriteRemaining = 0;
            return 0;
        }
        eepromWriteRemaining -= 8;
        eepromWriteNextBlock++;
        eepromWriteSource += 8;
        value = func_10026968(12000ULL, D_8002BD10);
        value = func_10026868(value, 1000000ULL);
        func_10024A40(&D_80042A58, value, 0ULL, &D_80042A78, &D_80042A90);
        return 1;
    }
    return 0;
}
