#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_CCD00.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_descriptor_callback_families.md
 *
 * TODO: Implement these source-unit functions:
 * - func_1509FE0C
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

struct GameCCD00Node;
typedef struct D8ACFlagNode {
    u16 flags;
    u8 pad2[4];
    u16 f6;
    u8 pad8[2];
    u16 fA;
} D8ACFlagNode;

struct GameCCD00Node *flagNodeFind(s16);
struct GameCCD00Node *flagNodeLoad(s32, s32);
void func_100226F0(void *, s32);
void func_1501C730(s32, s32, s32, s32, s32);
void func_151E53E8(s32);
void func_150AE280(void);
s32 func_10024770(void);
void func_151E8214(void);
void func_151E4DC4(void);
extern u8 D_80087410[];
extern u8 *gameFlags;
extern s32 D_800D2F58;
extern u8 autosavePending;
extern s32 D_800D2E48;
extern s32 commandWordCount;
extern u8 D_800D2E69;
extern u8 dialogueSeenFlags[];
extern s32 D_800D3000;
extern s32 D_800D3004;
extern u8 D_800DDE38;
extern s32 unlockFlags;
extern s32 D_800D2120;
extern s32 D_800D2124;
extern s32 maxPlayerIndex;
extern s8 savedGameLevel;
extern u8 savedWarpEntry;
extern s32 nextLevel;
extern u8 D_8009F4A0[];
extern u8 D_800D2E44;
extern u8 actors[];

s32 func_1509F850(s32 arg0, s32 arg1, s32 *arg2) {
    D8ACFlagNode *node3;
    D8ACFlagNode *node5;
    D8ACFlagNode *node4;
    s32 bit;
    s32 value;
    D8ACFlagNode *node11;
    s32 i;

    switch (arg1) {
    case 2: {
        D8ACFlagNode *node2;

        node2 = (D8ACFlagNode *)flagNodeFind((s16)arg0);
        gameFlags[arg0 >> 3] = gameFlags[arg0 >> 3] & 7 & (1 << (arg0 & 7));
        D_800D2F58 = 1;
        autosavePending = 1;
        if (node2 == NULL) {
            return 0;
        }
        node2->flags |= 0x8000;
        return 1;
    }
    case 1:
        if (D_80087410[1] != 0) {
            D_80087410[1] = 0;
            return 0;
        }
        gameFlags[arg0 >> 3] |= 1 << (arg0 & 7);
        D_800D2F58 = 1;
        autosavePending = 1;
        // fallthrough
    case 3:
        node3 = (D8ACFlagNode *)flagNodeFind((s16)arg0);
        if (node3 == NULL) {
            return 0;
        }
        node3->flags |= 0x8000;
        if (arg0 == D_800D2E48) {
            func_150AE280();
            return 0;
        }
        return 1;
    case 5:
        node5 = (D8ACFlagNode *)flagNodeFind((s16)arg0);
        if (node5 == NULL) {
            return 0;
        }
        func_100226F0((u8 *)node5 + node5->fA, node5->f6);
        return 0;
    case 4:
        node4 = (D8ACFlagNode *)flagNodeFind((s16)arg0);
        if (node4 != NULL) {
            node4->flags |= 0x4000;
            return 1;
        }
        break;
    case 6:
        flagNodeLoad(arg0, 0);
        return 0;
    case 7:
        if (commandWordCount == 4) {
            func_1501C730(2, arg2[2], arg2[3], 0, 0);
        }
        break;
    case 8:
        if (commandWordCount == 4) {
            warpStart((struct Game1A0100Actor *)actors, arg2[2] & 0xFFF, arg2[3] & 0xFFF);
        }
        break;
    case 9:
        D_800D2E69 = 1;
        if (arg2[2] != 0) {
            bit = arg2[3];
            dialogueSeenFlags[bit >> 3] |= 1 << (bit & 7);
        } else {
            bit = arg2[3];
            dialogueSeenFlags[bit >> 3] = dialogueSeenFlags[bit >> 3] & 7 & (1 << (bit & 7));
        }
        autosavePending = 1;
        break;
    case 10:
        func_151E53E8(arg2[2]);
        return 0;
    case 11:
        node11 = (D8ACFlagNode *)flagNodeFind((s16)arg0);
        gameFlags[arg0 >> 3] |= 1 << (arg0 & 7);
        D_800D2F58 = 1;
        autosavePending = 1;
        if (node11 == NULL) {
            return 0;
        }
        node11->flags |= 0x8000;
        func_151E53E8(0);
        func_150AE280();
        return 0;
    case 12:
        if (arg2[2] < 0) {
            value = func_10024770();
            D_800D3000 = value;
            D_800D3004 = value;
        } else {
            func_10024770();
            D_800D3000 = func_10024770();
            return 0;
        }
        break;
    case 13:
        D_800DDE38 = 1;
        break;
    case 14:
        unlockFlags |= arg2[2];
        break;
    case 15:
        if (arg2[3] == 0) {
            D_800D2120 &= ~(1 << arg2[2]);
        } else {
            D_800D2124 &= ~(1 << arg2[2]);
        }
        break;
    case 16:
        if (arg2[3] == 0) {
            D_800D2120 |= 1 << arg2[2];
        } else {
            D_800D2124 |= 1 << arg2[2];
        }
        break;
    case 17:
        screenFadeStart(0, 0, 0, 0, 1, 0);
        return 0;
    case 18:
        for (i = 0; i <= maxPlayerIndex; i++) {
            screenFadeStart(arg2[2], arg2[3], arg2[4], arg2[5], arg2[6], i);
        }
        break;
    case 19:
        savedGameLevel = arg2[2];
        savedWarpEntry = arg2[3] & 0xFF;
        nextLevel = savedGameLevel;
        break;
    case 20:
        func_151E8214();
        return 0;
    case 21:
        func_151E4DC4();
        return 0;
    case 22:
        hudLayoutQueue(D_8009F4A0, arg2[2]);
        return 0;
    case 23:
        if (arg2[2] != 0) {
            D_800D2E44 = 1;
        } else {
            D_800D2E44 = 0;
        }
        break;
    }
    return 0;
}
typedef struct GameCCD00Node {
    u16 flags;
    u16 value;
} GameCCD00Node;

s32 func_151E5F64(s32);
f32 randomUnitFloat(void);
extern s32 currentLevel;
extern s32 previousLevel;
extern s8 playerActorCount;
extern s8 D_80087270[];
extern u16 D_800D18A0;
extern s8 humanPlayerCount;
extern s8 D_800E0BB1;
extern u16 D_8008FDBC;
extern u16 D_800BE930[];
extern u8 D_800BE918[];
extern u8 menuState;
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
