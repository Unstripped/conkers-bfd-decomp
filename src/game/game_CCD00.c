#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_CCD00.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_descriptor_callback_families.md
 *
 * TODO: Implement these source-unit functions:
 * - func_1509F850
 * - func_1509FE0C
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

#pragma GLOBAL_ASM("asm/nonmatchings/game_CCD00/func_1509F850.s")
typedef struct GameCCD00Node {
    u16 flags;
    u16 value;
} GameCCD00Node;

GameCCD00Node *flagNodeFind(s16);
s32 func_151E5F64(s32);
f32 randomUnitFloat(void);
extern u8 *gameFlags;
extern s32 currentLevel;
extern s32 previousLevel;
extern s8 playerActorCount;
extern s8 D_80087270[];
extern u16 D_800D18A0;
extern s8 savedGameLevel;
extern u8 savedWarpEntry;
extern s8 humanPlayerCount;
extern s8 D_800E0BB1;
extern u16 D_8008FDBC;
extern u16 D_800BE930[];
extern u8 D_800BE918[];
extern u8 menuState;
extern s32 unlockFlags;
extern s32 commandWordCount;
extern u8 D_800D2E40;

s32 func_1509FE0C(s32 arg0, s32 arg1, s32 *arg2) {
    s32 playerMask;
    s32 playerIndex;
    GameCCD00Node *node;
    s32 i;
    s32 total;
    s32 threshold;
    s32 weight;

    switch (arg1) {
    case 26:
        return gameFlags[arg0 >> 3] & (1 << (arg0 & 7));
    case 27:
        return flagNodeFind(arg0)->value;
    case 28:
        return currentLevel;
    case 29:
        playerMask = 0;
        for (playerIndex = 0; playerIndex < playerActorCount; playerIndex++) {
            if (D_80087270[playerIndex] != 10) {
                playerMask |= 1 << playerIndex;
            }
        }
        playerMask &= ~D_800D18A0;
        return playerMask;
    case 30:
        return func_151E5F64(arg2[2]);
    case 31:
        return previousLevel;
    case 32:
        return savedGameLevel;
    case 33:
        return savedWarpEntry;
    case 34:
        total = 0;
        for (i = 0; i < arg2[2]; i++) {
            total += arg2[i + 3];
        }
        threshold = randomUnitFloat() * total;
        total = 0;
        for (i = 0; i < arg2[2]; i++) {
            weight = arg2[i + 3];
            total += weight;
            if (total >= threshold && weight != 0) {
                return i;
            }
        }
        return arg2[2] - 1;
    case 35:
        return humanPlayerCount;
    case 36:
        return D_800E0BB1;
    case 37:
        return D_8008FDBC & 0x10;
    case 38:
        return playerActorCount;
    case 39:
        return D_800BE930[arg2[2]];
    case 40:
        return *(u16 *)(D_800BE918 + arg2[2] * 6);
    case 41:
        return menuState == 2;
    case 42:
        return arg2[2] & unlockFlags;
    case 43:
        node = flagNodeFind(arg0);
        if (node != NULL) {
            return (node->flags & 0x2000) == 0;
        }
        return 0;
    case 44:
        return screenFadeIsOpaque((commandWordCount == 3) ? arg2[2] : 0);
    case 45:
        return D_800D2E40;
    }
    return 0;
}
