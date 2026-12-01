#include "types.h"

/*
 * Reviewed source unit: src/game/game_3FC60.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_parser_actor_state_groups.md
 */

typedef struct Game3FC60Scene {
    u8 pad0[0x21];
    u8 flags;
} Game3FC60Scene;

typedef struct Game3FC60Record {
    u8 pad0[0x16];
    u16 count;
    u8 pad18[0x10];
    u8 *colors;
    u8 pad2C[0x74];
} Game3FC60Record;

typedef struct Game3FC60Color {
    u8 pad0[0xC];
    u8 r;
    u8 g;
    u8 b;
    u8 padF;
} Game3FC60Color;

typedef struct Game3FC60Group {
    s32 pad0;
    u16 *indices;
    s32 count;
} Game3FC60Group;

void *func_10003C40(s32, s32, s32, s32);
void func_100226F0(void *, s32);
void func_15012C84(u8 *, s32);
void func_15012ED8(u32 *);
extern Game3FC60Scene *levelSettings;
extern u32 *levelAssetCommands;
extern u8 *D_800B0E10[4];
extern Game3FC60Group **D_800B0E30;
extern u8 *D_800B0E34;
extern u8 D_800B0E38;
extern s32 D_800B0E40[4];
extern u8 *vertexColorBuffers[4];
extern u8 ***groupColorTable;
extern u16 *vertexColorOffset;
extern u16 vertexColorCount;
extern u8 D_800BE564;
extern s32 placedObjectCount;
extern Game3FC60Record *placedObjects;

void func_150127B0(void) {
    s32 total;
    s32 i;
    s32 j;
    s32 k;
    u8 *colors;
    Game3FC60Group *groups;

    groupColorTable = NULL;
    if (levelSettings->flags != 0) {
        total = 0;
        if (levelSettings->flags & 1) {
            for (i = 0; i < 4; i++) {
                total += D_800B0E40[i];
            }
        }
        if (levelSettings->flags & 2) {
            for (i = 0; i < placedObjectCount; i++) {
                total += placedObjects[i].count;
            }
        }
        vertexColorBuffers[0] = func_10003C40(total * 3, 1, 0, 0);
        if (vertexColorBuffers[0] == NULL) {
            vertexColorBuffers[1] = NULL;
            return;
        }
        vertexColorCount = 0;
        D_800BE564 = 0;
        if (levelSettings->flags & 1) {
            for (i = 0; i < 4; i++) {
                if (D_800B0E10[i] != NULL) {
                    vertexColorBuffers[i] = vertexColorBuffers[0] + vertexColorCount * 3U;
                    func_15012C84(D_800B0E10[i], D_800B0E40[i]);
                } else {
                    vertexColorBuffers[i] = NULL;
                }
            }
        }
        if (levelSettings->flags & 2) {
            vertexColorOffset = func_10003C40(placedObjectCount * 2, 1, 0, 0);
            for (i = 0; i < placedObjectCount; i++) {
                if (placedObjects[i].count != 0) {
                    vertexColorOffset[i] = vertexColorCount;
                    func_15012C84(placedObjects[i].colors, placedObjects[i].count);
                } else {
                    vertexColorOffset[i] = 0xFFFF;
                }
            }
        }
        if (levelSettings->flags & 4) {
            groupColorTable = func_10003C40(D_800B0E38 * 4, 1, 0, 0);
            func_100226F0(groupColorTable, D_800B0E38 * 4);
            for (i = 0; i < D_800B0E38; i++) {
                if (D_800B0E34[i] == 0) {
                    continue;
                }
                groupColorTable[i] = func_10003C40(D_800B0E34[i] * 4, 1, 0, 0);
                groups = D_800B0E30[i];
                for (j = 0; j < D_800B0E34[i]; j++) {
                    groupColorTable[i][j] = func_10003C40(groups[j].count * 3, 1, 0, 0);
                    if (i < 4) {
                        colors = D_800B0E10[i];
                    } else {
                        colors = placedObjects[i - 4].colors;
                    }
                    for (k = 0; k < groups[j].count; k++) {
                        groupColorTable[i][j][k * 3] = ((Game3FC60Color *)colors)[groups[j].indices[k]].r;
                        groupColorTable[i][j][k * 3 + 1] = ((Game3FC60Color *)colors)[groups[j].indices[k]].g;
                        groupColorTable[i][j][k * 3 + 2] = ((Game3FC60Color *)colors)[groups[j].indices[k]].b;
                    }
                }
            }
        }
        func_15012ED8(levelAssetCommands);
    }
}

void func_15012C84(u8 *vertices, s32 count) {
    u32 i;

    for (i = 0; i < count; i++) {
        vertexColorBuffers[0][vertexColorCount * 3U] = ((Game3FC60Color *)vertices)[i].r;
        vertexColorBuffers[0][vertexColorCount * 3U + 1] = ((Game3FC60Color *)vertices)[i].g;
        vertexColorBuffers[0][vertexColorCount * 3U + 2] = ((Game3FC60Color *)vertices)[i].b;
        vertexColorCount++;
    }
}
extern u8 D_800BE530[];
extern s16 D_800BE550[];
extern u8 D_800BE564;

void func_15012ED8(u32 *arg0) {
    s32 i;
    s32 op;

    for (i = 0; (op = (s8)(arg0[i * 2] >> 24)) != -0x21; i++) {
        if (op == -5) {
            D_800BE550[D_800BE564] = i;
            D_800BE530[D_800BE564 * 3] = (arg0[i * 2 + 1] >> 24) & 0xFF;
            D_800BE530[D_800BE564 * 3 + 1] = (arg0[i * 2 + 1] >> 16) & 0xFF;
            D_800BE530[D_800BE564 * 3 + 2] = (arg0[i * 2 + 1] >> 8) & 0xFF;
            D_800BE564++;
        }
    }
}
