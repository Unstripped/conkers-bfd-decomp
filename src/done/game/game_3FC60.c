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
void vertexColorBufferAppend(u8 *, s32);
void levelCollectEnvColorCommands(u32 *);
extern Game3FC60Scene *levelSettings;
extern u32 *levelAssetCommands;
extern u8 *levelAssetVertices[4];
extern Game3FC60Group **vertexBlendGroups;
extern u8 *vertexBlendGroupCounts;
extern u8 levelAssetEntryCount;
extern s32 levelAssetVertexCounts[4];
extern u8 *vertexColorBuffers[4];
extern u8 ***groupColorTable;
extern u16 *vertexColorOffset;
extern u16 vertexColorCount;
extern u8 levelEnvColorCount;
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
                total += levelAssetVertexCounts[i];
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
        levelEnvColorCount = 0;
        if (levelSettings->flags & 1) {
            for (i = 0; i < 4; i++) {
                if (levelAssetVertices[i] != NULL) {
                    vertexColorBuffers[i] = vertexColorBuffers[0] + vertexColorCount * 3U;
                    vertexColorBufferAppend(levelAssetVertices[i], levelAssetVertexCounts[i]);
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
                    vertexColorBufferAppend(placedObjects[i].colors, placedObjects[i].count);
                } else {
                    vertexColorOffset[i] = 0xFFFF;
                }
            }
        }
        if (levelSettings->flags & 4) {
            groupColorTable = func_10003C40(levelAssetEntryCount * 4, 1, 0, 0);
            func_100226F0(groupColorTable, levelAssetEntryCount * 4);
            for (i = 0; i < levelAssetEntryCount; i++) {
                if (vertexBlendGroupCounts[i] == 0) {
                    continue;
                }
                groupColorTable[i] = func_10003C40(vertexBlendGroupCounts[i] * 4, 1, 0, 0);
                groups = vertexBlendGroups[i];
                for (j = 0; j < vertexBlendGroupCounts[i]; j++) {
                    groupColorTable[i][j] = func_10003C40(groups[j].count * 3, 1, 0, 0);
                    if (i < 4) {
                        colors = levelAssetVertices[i];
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
        levelCollectEnvColorCommands(levelAssetCommands);
    }
}

void vertexColorBufferAppend(u8 *vertices, s32 count) {
    u32 i;

    for (i = 0; i < count; i++) {
        vertexColorBuffers[0][vertexColorCount * 3U] = ((Game3FC60Color *)vertices)[i].r;
        vertexColorBuffers[0][vertexColorCount * 3U + 1] = ((Game3FC60Color *)vertices)[i].g;
        vertexColorBuffers[0][vertexColorCount * 3U + 2] = ((Game3FC60Color *)vertices)[i].b;
        vertexColorCount++;
    }
}
extern u8 levelEnvColors[];
extern s16 levelEnvColorCommandIndices[];

void levelCollectEnvColorCommands(u32 *arg0) {
    s32 i;
    s32 op;

    for (i = 0; (op = (s8)(arg0[i * 2] >> 24)) != -0x21; i++) {
        if (op == -5) {
            levelEnvColorCommandIndices[levelEnvColorCount] = i;
            levelEnvColors[levelEnvColorCount * 3] = (arg0[i * 2 + 1] >> 24) & 0xFF;
            levelEnvColors[levelEnvColorCount * 3 + 1] = (arg0[i * 2 + 1] >> 16) & 0xFF;
            levelEnvColors[levelEnvColorCount * 3 + 2] = (arg0[i * 2 + 1] >> 8) & 0xFF;
            levelEnvColorCount++;
        }
    }
}
