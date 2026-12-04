#include "types.h"

/*
 * Reviewed source unit: src/game/game_B3020.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_call_connected_beta_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_15086098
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
    u8 pad7[2];
    u8 links[5];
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

extern u8 D_80087298;
s32 func_15086C70(s32);
f32 pathNodeDistance(s32, s32);

s32 func_15086364(s32 start, s8 numTargets, s8 numAvoid, u8 *targets, u8 *avoid) {
    s32 i;
    s32 j;
    s32 k;
    s32 notTarget;
    s32 openCount;
    s32 pathLen;
    s32 penalty;
    s32 best;
    s32 cur;
    s32 n;
    s32 slot;
    f32 total;
    s32 newDist;
    s32 curDist;
    s32 result;
    s32 smoothed;
    f32 dx;
    f32 dy;
    f32 dz;
    GameB3020Point *node;
    GameB3020Point *other;
    s32 dist[200];
    u8 open[200];
    u8 prev[200];
    u8 path[64];
    u8 flags[64];

    D_80087298 = 0xFF;
    D_800D2354 = 0;
    if (numTargets <= 0) {
        return 0xFF;
    }
    if (start < 0 || start >= pathNodeCount) {
        return 0xFF;
    }
    notTarget = 1;
    for (j = 0; j < numTargets; j++) {
        if (start == targets[j]) {
            notTarget = 0;
        }
    }
    openCount = 0;
    if (notTarget == 0) {
        D_80087298 = start;
        return start;
    }
    for (i = 0; i < pathNodeCount; i++) {
        dist[i] = 1000000;
    }
    node = (GameB3020Point *)(pathNodes + (start << 4));
    for (i = 0; i < 5; i++) {
        if (node->links[i] != 0xFF) {
            penalty = 0;
            for (j = 0; j < numAvoid; j++) {
                if (node->links[i] == avoid[j]) {
                    penalty = 5000;
                }
            }
            other = (GameB3020Point *)pathNodes + node->links[i];
            open[openCount] = node->links[i];
            prev[node->links[i]] = start;
            dx = node->x - other->x;
            dy = node->y - other->y;
            dz = node->z - other->z;
            dist[node->links[i]] = (s16)sqrtf(dx * dx + dy * dy + dz * dz) + penalty;
            openCount++;
        }
    }
    pathLen = 0;
    do {
        best = 1000000;
        k = 0xFF;
        for (n = 0; n < openCount; n++) {
            if (open[n] != 0xFF && dist[open[n]] < best) {
                best = dist[open[n]];
                k = n;
            }
        }
        if (k != 0xFF) {
            if (openCount - 1 == k) {
                openCount--;
            }
            notTarget = 0;
            i = open[k];
            open[k] = 0xFF;
            for (j = 0; j < numTargets; j++) {
                if (i == targets[j]) {
                    notTarget = 1;
                }
            }
            if (notTarget) {
                D_80087298 = i;
                n = i;
                while (n != start) {
                    path[pathLen++] = n;
                    n = prev[n];
                }
                path[pathLen++] = n;
                k = 0xFF;
            } else {
                curDist = dist[i];
                node = (GameB3020Point *)(pathNodes + (i << 4));
                cur = i;
                for (i = 0, k = 0; i < 5; i++) {
                    n = node->links[i];
                    if (n != 0xFF && n != start) {
                        penalty = 0;
                        for (j = 0; j < numAvoid; j++) {
                            if (node->links[i] == avoid[j]) {
                                penalty = 5000;
                            }
                        }
                        other = (GameB3020Point *)(pathNodes + (n << 4));
                        dx = node->x - other->x;
                        dy = node->y - other->y;
                        dz = node->z - other->z;
                        newDist = (s32)sqrtf(dx * dx + dy * dy + dz * dz) + curDist + penalty;
                        if (newDist < dist[n]) {
                            slot = 0xFF;
                            for (; k < openCount; k++) {
                                if (slot == 0xFF && open[k] == 0xFF) {
                                    slot = k;
                                }
                                if (n == open[k]) {
                                    dist[n] = newDist;
                                    prev[n] = cur;
                                    k = openCount + 10;
                                }
                            }
                            if (k == openCount) {
                                prev[n] = cur;
                                dist[n] = newDist;
                                if (slot == 0xFF) {
                                    slot = openCount++;
                                }
                                open[slot] = n;
                            }
                            k = 0;
                        }
                    }
                }
            }
        }
    } while (k != 0xFF);
    if (pathLen < 2) {
        return 0xFF;
    }
    pathLen -= 2;
    result = path[pathLen];
    for (i = 0; i <= pathLen + 1; i++) flags[i] = func_15086C70(path[i]) != 0;
    total = 0.0f;
    smoothed = 0;
    if (flags[pathLen] && (!flags[pathLen + 1] || (pathLen > 0 && !flags[pathLen - 1]))) {
        smoothed = 1;
    }
    while (pathLen > 0) {
        i = pathLen - 1;
        if (flags[pathLen - 1]) {
            while (i >= 0 && flags[i]) {
                i--;
            }
            i++;
        }
        total += pathNodeDistance(path[pathLen], path[i]);
        if (!smoothed) {
            smoothed = 1;
            if (flags[pathLen]) {
                result = path[i];
            }
        }
        pathLen = i;
    }
    D_800D2354 = total;
    return result;
}
