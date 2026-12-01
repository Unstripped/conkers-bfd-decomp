#include "types.h"

/*
 * Reviewed source unit: src/game/game_49BE0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_directly_called_families.md
 */

void func_1501C53C(void);
void func_15016680(void);
extern s16 D_800D2132;
extern s32 D_800BEA00;
extern s32 D_800BEA04;
extern s32 nextLevel;
extern u16 D_800CC382;
extern u8 warpDestinationEntries;
extern u8 levelChangeState;
extern u8 multiplayerActive;

void func_1501C730(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    func_1501C53C();
    D_800D2132 = 0;

    switch (arg0) {
        case 4:
        case 6:
            D_800BEA00 = arg4;
            D_800BEA04 = arg3;
            nextLevel = arg1;
            warpDestinationEntries = arg2;
            levelChangeState = 2;
            break;
        case 1:
            levelChangeState = 3;
            nextLevel = arg1;
            D_800D2132 = D_800CC382;
            break;
        case 2:
            levelChangeState = 3;
            nextLevel = arg1;
            warpDestinationEntries = arg2;
            D_800D2132 = D_800CC382;
            break;
        case 3:
            if (multiplayerActive == 0) {
                levelChangeState = 4;
                func_15016680();
            }
            break;
        case 5:
            nextLevel = 5;
            levelChangeState = 1;
            break;
        case 0:
            break;
    }
}
