#include "types.h"

/*
 * Reviewed source unit: src/game/game_433F0.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_next_compact_units.md
 */

extern u8 multiplayerActive;
extern s32 D_800BE9E8;
s8 effectivePlayerCount(void);

void func_15015F40(s16 arg0, s32 arg1) {
    switch (arg1) {
        case 0x1A:
        case 0x24:
        case 0x2B:
        case 0x2D:
        case 0x30:
        case 0x33:
        case 0x34:
        case 0x3F:
            multiplayerActive = 1;
            D_800BE9E8 = effectivePlayerCount() - 1;
            break;
        default:
            multiplayerActive = 0;
            D_800BE9E8 = arg0 - 1;
            break;
    }
}

extern s32 viewportLayoutWidths[5];
extern s32 viewportLayoutHeights[5];
extern s16 viewportCenters[10][4];

void func_15015FBC(s32 arg0, s32 arg1) {
    s32 i;
    s32 halfA;
    s32 halfB;
    s32 quarterA;
    s32 quarterB;
    s32 tripleA;
    s32 tripleB;

    for (i = 0; i < 5; i++) {
        viewportLayoutWidths[i] = arg0;
        viewportLayoutHeights[i] = arg1;
        if (i < 4) {
            if (i >= 2) {
                viewportLayoutWidths[i] >>= 1;
            }
            if (i >= 1) {
                viewportLayoutHeights[i] >>= 1;
            }
        }
    }
    halfA = arg0 >> 1;
    quarterA = arg0 >> 2;
    halfB = arg1 >> 1;
    quarterB = arg1 >> 2;
    tripleB = quarterB * 3;
    tripleA = quarterA * 3;
    viewportCenters[0][0] = halfA;
    viewportCenters[0][1] = halfB;
    viewportCenters[0][2] = halfA;
    viewportCenters[0][3] = halfB;
    viewportCenters[1][0] = halfA;
    viewportCenters[1][1] = halfB;
    viewportCenters[1][2] = halfA;
    viewportCenters[1][3] = halfB;
    viewportCenters[2][0] = halfA;
    viewportCenters[2][1] = halfB;
    viewportCenters[2][2] = halfA;
    viewportCenters[2][3] = quarterB;
    viewportCenters[3][0] = halfA;
    viewportCenters[3][1] = tripleB;
    viewportCenters[3][2] = halfA;
    viewportCenters[3][3] = halfB;
    viewportCenters[4][0] = 0;
    viewportCenters[4][1] = 0;
    viewportCenters[4][2] = 0;
    viewportCenters[4][3] = 0;
    viewportCenters[5][0] = quarterA;
    viewportCenters[5][1] = quarterB;
    viewportCenters[5][2] = tripleA;
    viewportCenters[5][3] = quarterB;
    viewportCenters[6][0] = halfA;
    viewportCenters[6][1] = tripleB;
    viewportCenters[6][2] = halfA;
    viewportCenters[6][3] = halfB;
    viewportCenters[7][0] = 0;
    viewportCenters[7][1] = 0;
    viewportCenters[7][2] = quarterA;
    viewportCenters[7][3] = quarterB;
    viewportCenters[8][0] = tripleA;
    viewportCenters[8][1] = quarterB;
    viewportCenters[8][2] = quarterA;
    viewportCenters[8][3] = tripleB;
    viewportCenters[9][0] = tripleA;
    viewportCenters[9][1] = tripleB;
    viewportCenters[9][2] = halfA;
    viewportCenters[9][3] = halfB;
}
