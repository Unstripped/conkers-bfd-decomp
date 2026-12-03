#include "types.h"

/*
 * Reviewed source unit: src/game/game_B3020.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_call_connected_beta_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_15086098
 * - func_15086364
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct {
    s16 width;
    s16 height;
    u8 data[1];
} GameB3020Image;

GameB3020Image *func_1502B5C8(u32 *, s32, s32, void *);
s32 pathBuildGroupTable(void);
extern s16 pathNodeCount;
extern s16 D_80087294;
extern u8 *pathNodes;

void pathNodesLoad(void *arg0) {
    GameB3020Image *image;

    image = func_1502B5C8(0, 2, 0x19, arg0);
    if (image == 0) {
        pathNodeCount = 0;
        D_80087294 = 0;
        pathNodes = 0;
    } else {
        pathNodeCount = image->width;
        D_80087294 = image->height;
        pathNodes = image->data;
    }
    pathBuildGroupTable();
}
extern u8 pathGroupCount;
extern f32 pathGroupBoundaries;
extern u8 pathGroupIds[];

s32 pathBuildGroupTable(void) {
    s32 overlap;
    s32 i;
    s32 slot;
    f32 value;
    s32 lo;
    s32 hi;
    f32 minimum[6];
    f32 maximum[6];

    overlap = 0;
    for (i = 0; i < 6; i++) {
        minimum[i] = 10000.0f;
        maximum[i] = -10000.0f;
    }
    for (i = 0; i < pathNodeCount; i++) {
        value = *(s16 *)(pathNodes + i * 16 + 2);
        slot = pathNodes[i * 16 + 6];
        if (value < minimum[slot]) {
            minimum[slot] = value;
        }
        if (maximum[slot] < value) {
            maximum[slot] = value;
        }
    }
    pathGroupCount = 0;
    for (i = 0; i < 6; i++) {
        if (minimum[i] <= maximum[i]) {
            pathGroupIds[pathGroupCount] = i;
            pathGroupCount++;
        }
    }
    for (i = 0; i < pathGroupCount - 1; i++) {
        lo = pathGroupIds[i];
        hi = pathGroupIds[i + 1];
        (&pathGroupBoundaries)[i] = (maximum[lo] + minimum[hi]) * 0.5f;
        if (minimum[hi] < maximum[lo]) {
            overlap = 1;
        }
    }
    (&pathGroupBoundaries)[i] = 100000.0f;
    return overlap;
}
u8 pathGroupAtHeight(f32 arg0) {
    s32 i;

    i = 0;
    while ((&pathGroupBoundaries)[i] <= arg0) {
        i++;
    }
    return pathGroupIds[i];
}
f32 func_15086D94(f32, f32, f32, f32, f32);         /* extern */
extern u8 D_8008729C;
extern f32 D_8009D9CC;
extern s32 D_800D2354;

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
typedef struct GameB3020Point {
    s16 x;
    s16 y;
    s16 z;
    u8 group;
    u8 pad7[7];
    u8 room;
    u8 padF;
} GameB3020Point;

s32 func_15085DF8(f32 x, f32 y, f32 z, s8 room, s8 group) {
    GameB3020Point *point;
    f32 best;
    f32 dist;
    f32 dx;
    f32 dy;
    f32 dz;
    s32 checkSight;
    s32 i;
    s32 found;

    checkSight = 0;
    best = D_8009D9CC;
    if (room == 0) {
        checkSight = 1;
    }
    if (D_8008729C != 0xFF) {
        point = (GameB3020Point *)(pathNodes + (D_8008729C << 4));
        dx = point->x - x;
        dy = point->y - y;
        dz = point->z - z;
        if (checkSight == 0 || (checkSight != 0 && func_15086D94(x, y, z, dx, dz) < 0.0f)) {
            best = dx * dx + dy * dy + dz * dz + 10.0f;
        }
        D_8008729C = 0xFF;
    }
    found = 0xFF;
    for (i = 0; i < pathNodeCount; i++) {
        point = (GameB3020Point *)(pathNodes + (i << 4));
        if ((group == point->group || group == -1) && (room == point->room || room == -1)) {
            dx = point->x - x;
            dy = point->y - y;
            dz = point->z - z;
            dist = dx * dx + dy * dy + dz * dz;
            if (dist < best && (checkSight == 0 || (checkSight != 0 && func_15086D94(x, y, z, dx, dz) < 0.0f))) {
                best = dist;
                found = i;
            }
        }
    }
    D_800D2354 = sqrtf(best);
    return found;
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_B3020/func_15086098.s")
#pragma GLOBAL_ASM("asm/nonmatchings/game_B3020/func_15086364.s")
