#include "types.h"

/*
 * Reviewed source unit: src/game/game_44C40.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_early_callback_state_groups.md
 *
 * TODO: Implement these source-unit functions:
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

void func_100226F0(void *, s32);
void flagNodesUnload(s32);
void func_1509C120(void);
void frameAnimationsClear(void);
extern f32 D_800968C0;
extern f32 D_800D2DB0;
extern s8 D_800D2E41;
extern s8 D_800D2E42;
extern s8 D_800D2E44;
extern void *gameFlags;
extern u8 D_800D2E50[];
extern u8 dialogueSeenFlags[];
extern u8 D_800D2E70[];
extern u8 flagNodeList[];
extern s32 D_800D3858;

void func_15017790(void) {
    func_1509C120();
    func_100226F0(gameFlags, 0x1B);
    func_100226F0(D_800D2E50, 0x10);
    func_100226F0(dialogueSeenFlags, 9);
    func_100226F0(D_800D2E70, 0xCC);
    D_800D2E44 = 0;
}
void func_150177F8(void) {
    flagNodesUnload(1);
    func_100226F0(flagNodeList, 0xC);
    frameAnimationsClear();
    D_800D2DB0 = D_800968C0;
    D_800D2E41 = 0xA;
    D_800D2E42 = 6;
    D_800D3858 = 0;
    D_800D2E44 = 0;
}
typedef struct Game44C40Node {
    u16 flags;
    s16 value;
} Game44C40Node;

void func_1509B4A0(s16, s32);
Game44C40Node *flagNodeFind(s16);
extern s32 currentLevel;
extern u8 levelFlagCount;
extern s16 *levelFlagIds;

void func_15017868(void) {
    s32 index;
    s32 offset;
    Game44C40Node *node;

    index = 0;
    offset = 0;
    if ((s32) levelFlagCount > 0) {
        do {
            node = flagNodeFind(*(s16 *) ((u8 *) levelFlagIds + offset));
            if ((node != 0) && (node->flags & 0x1000)) {
                node->value = (s16) currentLevel;
            }
            index += 1;
            offset += 2;
        } while (index < (s32) levelFlagCount);
    }
    flagNodesUnload(0);
    func_1509B4A0(*(s16 *) ((u8 *) &currentLevel + 2), 1);
}
typedef struct Game44C40Entry {
    u8 pad0[0x15];
    u8 type;
    u8 pad16;
    u8 mode;
    u8 pad18[8];
    s32 state;
    u8 pad24[0x10];
} Game44C40Entry;

void *func_10003C40(s32, s32, s32, s32);
void boundsBuildOverlapMasks();
s32 func_1502B7F0(s32 *, s32, ...);
extern u32 scenePointCount;
extern s32 scenePointTable;
extern u8 D_800D30D0[];
extern u8 scenePointActorInsideMasks[];
extern s32 *D_800D3270;
extern s32 D_800D3274;

void func_15017930(s32 arg0) {
    s32 offset;
    u32 index;
    s32 type;
    Game44C40Entry *entry;
    u32 size;

    size = scenePointCount = func_1502B7F0(&scenePointTable, 3, 12, arg0, 5);
    scenePointCount = size / sizeof(Game44C40Entry);
    boundsBuildOverlapMasks(scenePointTable, scenePointCount);
    D_800D3274 = 0;
    D_800D3270 = 0;
    index = 0;
    if (scenePointCount != 0) {
        offset = 0;
        do {
            index++;
            entry = (Game44C40Entry *)((u8 *)scenePointTable + offset);
            if ((entry->type >> 2) == 1 && (entry->mode == 2 || entry->mode == 0 || entry->mode == 6)) {
                D_800D3274++;
            }
            type = entry->type >> 2;
            if (type == 2 || type == 7) {
                entry->state = 0;
            }
            offset += sizeof(Game44C40Entry);
        } while (index < scenePointCount);
    }
    if (D_800D3274 != 0) {
        D_800D3270 = func_10003C40(D_800D3274 * 4, 1, 0, 0);
        if (D_800D3270 != NULL) {
            s32 *out = D_800D3270;

            index = 0;
            if (scenePointCount != 0) {
                offset = 0;
                do {
                    index++;
                    entry = (Game44C40Entry *)((u8 *)scenePointTable + offset);
                    if ((entry->type >> 2) == 1 && (entry->mode == 2 || entry->mode == 0 || entry->mode == 6)) {
                        *out = offset + scenePointTable;
                        out++;
                    }
                    offset += sizeof(Game44C40Entry);
                } while (index < scenePointCount);
            }
        }
    }
    func_100226F0(scenePointActorInsideMasks, 0x180);
    func_100226F0(D_800D30D0, 0x20);
}

typedef struct M6A3D0Cell {
    u64 mask[3];
    u8 count;
    s16 minX, maxX, minY, maxY, minZ, maxZ;
} M6A3D0Cell;

void func_150A0D14(void *);
void func_15017FA4();
extern M6A3D0Cell *scenePointBounds;
extern u64 D_800D30A0[];
extern u64 D_800D30B8[];

void boundsBuildOverlapMasks(Game44C40Entry *arg0, s32 arg1) {
    s32 i;
    s32 j;
    u64 *bitsI;
    u64 *bitsJ;
    u64 *dst;
    u64 maskI;
    u64 maskJ;

    scenePointBounds = func_10003C40(arg1 * sizeof(M6A3D0Cell), 1, 1, 0);
    for (i = 0; i < arg1; i++) {
        func_150A0D14(&arg0[i]);
        func_15017FA4(&arg0[i], &scenePointBounds[i]);
    }
    func_100226F0(D_800D30A0, sizeof(u64) * 3);
    for (i = 0; i < arg1; i++) {
        if ((arg0[i].type & 3) == 3 || (arg0[i].pad16 & 8)) {
            if (!(arg0[i].pad16 & 4)) {
                D_800D30A0[i >> 6] |= ((u64)1 << (i & 0x3F));
            }
        }
    }
    func_100226F0(D_800D30B8, sizeof(u64) * 3);
    for (i = 0; i < arg1; i++) {
        if ((arg0[i].type & 3) != 3 && !(arg0[i].pad16 & 8) && !(arg0[i].pad16 & 4)) {
            D_800D30B8[i >> 6] |= ((u64)1 << (i & 0x3F));
        }
    }
    bitsI = D_800D30B8;
    maskI = 1;
    for (i = 0; i < arg1; i++) {
        bitsJ = D_800D30B8;
        scenePointBounds[i].count = 0;
        if (*bitsI & maskI) {
            dst = (u64 *)&scenePointBounds[i];
            maskJ = 1;
            func_100226F0(scenePointBounds[i].mask, sizeof(u64) * 3);
            for (j = 0; j < arg1; j++) {
                if (*bitsJ & maskJ) {
                    if (((scenePointBounds[i].minX <= scenePointBounds[j].minX && scenePointBounds[j].minX < scenePointBounds[i].maxX) ||
                         (scenePointBounds[j].minX < scenePointBounds[i].minX && scenePointBounds[i].minX < scenePointBounds[j].maxX) ||
                         (scenePointBounds[i].minX < scenePointBounds[j].maxX && scenePointBounds[j].maxX < scenePointBounds[i].maxX)) &&
                        ((scenePointBounds[i].minY <= scenePointBounds[j].minY && scenePointBounds[j].minY < scenePointBounds[i].maxY) ||
                         (scenePointBounds[j].minY < scenePointBounds[i].minY && scenePointBounds[i].minY < scenePointBounds[j].maxY) ||
                         (scenePointBounds[i].minY < scenePointBounds[j].maxY && scenePointBounds[j].maxY < scenePointBounds[i].maxY)) &&
                        ((scenePointBounds[i].minZ <= scenePointBounds[j].minZ && scenePointBounds[j].minZ < scenePointBounds[i].maxZ) ||
                         (scenePointBounds[j].minZ < scenePointBounds[i].minZ && scenePointBounds[i].minZ < scenePointBounds[j].maxZ) ||
                         (scenePointBounds[i].minZ < scenePointBounds[j].maxZ && scenePointBounds[j].maxZ < scenePointBounds[i].maxZ))) {
                        *dst |= maskJ;
                        scenePointBounds[i].count++;
                    }
                }
                maskJ <<= 1;
                if (maskJ == 0) {
                    bitsJ++;
                    dst++;
                    maskJ = 1;
                }
            }
        }
        maskI <<= 1;
        if (maskI == 0) {
            bitsI++;
            maskI = 1;
        }
    }
}
typedef struct {
    s16 x, y, z;
    s16 sizeX, sizeY, sizeZ;
    f32 angleX, angleY;
    u8 pad14;
    u8 flags;
} Game15017FA4Shape;

typedef struct {
    u8 pad00[0x1A];
    s16 minX, maxX, minY, maxY, minZ, maxZ;
} Game15017FA4Bounds;

void matrixTransformPoint(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void func_150A7A48(void *, void *, void *);
void func_150A7CB0(void *, f32, f32, f32);
void func_150A7DA0(void *, f32, f32, f32);
void func_150A8050(void *, f32, f32, f32);

void func_15017FA4(Game15017FA4Shape *arg0, Game15017FA4Bounds *arg1) {
    s32 i;
    s32 shape;
    s32 invalid;
    s32 minX, maxX, minY, maxY, minZ, maxZ;
    f32 transform[4][4];
    f32 rotation[4][4];
    f32 signX, signY, signZ;
    f32 x, y, z;

    invalid = 0;
    shape = arg0->flags & 3;
    switch (shape) {
    default:
        invalid = 1;
        break;
    case 0:
        func_150A7DA0(rotation, 0.0f, 1.0f, 0.0f);
        func_150A7CB0(transform, arg0->sizeX, arg0->sizeY * 0.5f, arg0->sizeX);
        func_150A7A48(rotation, transform, transform);
        func_150A8050(rotation, arg0->angleX, arg0->angleY, 0.0f);
        func_150A7A48(transform, rotation, transform);
        break;
    case 1:
        func_150A7CB0(transform, arg0->sizeX, arg0->sizeX, arg0->sizeX);
        break;
    case 2:
        func_150A7DA0(rotation, 0.0f, 1.0f, 0.0f);
        func_150A7CB0(transform, arg0->sizeX, arg0->sizeY * 0.5f, arg0->sizeZ);
        func_150A7A48(rotation, transform, transform);
        func_150A8050(rotation, arg0->angleX, arg0->angleY, 0.0f);
        func_150A7A48(transform, rotation, transform);
        break;
    }
    minZ = 0;
    minY = 0;
    minX = 0;
    maxZ = 0;
    maxY = 0;
    maxX = 0;
    if (!invalid) {
        for (i = 0; i < 8; i++) {
            if (i & 1) {
                signX = 1.0f;
            } else {
                signX = -1.0f;
            }
            if (i & 2) {
                signY = 1.0f;
            } else {
                signY = -1.0f;
            }
            if (i & 4) {
                signZ = 1.0f;
            } else {
                signZ = -1.0f;
            }
            matrixTransformPoint(transform, signX, signY, signZ, &x, &y, &z);
            if (x < minX) {
                minX = x;
            } else if (maxX < x) {
                maxX = x;
            }
            if (y < minY) {
                minY = y;
            } else if (maxY < y) {
                maxY = y;
            }
            if (z < minZ) {
                minZ = z;
            } else if (maxZ < z) {
                maxZ = z;
            }
        }
    }
    arg1->minX = arg0->x + minX;
    arg1->maxX = arg0->x + maxX;
    arg1->minY = arg0->y + minY;
    arg1->maxY = arg0->y + maxY;
    arg1->minZ = arg0->z + minZ;
    arg1->maxZ = arg0->z + maxZ;
}
