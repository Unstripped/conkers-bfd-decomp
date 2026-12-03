#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_13BB20.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dispatch_position_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_1510E950
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

void func_150AD8B0(f32 *, f32 *, f32 *);
typedef struct Game13BB20Surface {
    s32 height;
    u8 **vertices;
    s32 offset;
    s32 owner;
} Game13BB20Surface;

extern Game13BB20Surface groundHits[];

s32 collisionHitFacesUp(s32 hitIndex) {
    u8 **vertices;
    s32 offset;
    s16 *v0;
    s16 *v1;
    s16 *v2;
    f32 edge1[3];
    f32 edge2[3];
    f32 normal[3];
    f32 normalY;

    vertices = groundHits[hitIndex].vertices;
    offset = groundHits[hitIndex].offset;
    if (vertices != 0) {
        v0 = (s16 *)(vertices[0] + offset);
        v1 = (s16 *)(vertices[1] + offset);
        v2 = (s16 *)(vertices[2] + offset);
        edge1[0] = v1[0] - v0[0];
        edge1[1] = v1[1] - v0[1];
        edge1[2] = v1[2] - v0[2];
        edge2[0] = v2[0] - v0[0];
        edge2[1] = v2[1] - v0[1];
        edge2[2] = v2[2] - v0[2];
        func_150AD8B0(edge1, edge2, normal);
        normalY = normal[1];
        if (normalY < 0.0f) {
            return 0;
        }
        return 1;
    }
    return 0;
}
void func_1510E950(s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, f32, f32, s32);
extern f32 D_800A2D50;
extern f32 D_800A2D54;
extern f32 D_800A2D58;
extern f32 D_800A2D5C;

void func_1510E7A4(
    s32 arg0,
    s32 arg1,
    s32 arg2,
    s32 arg3,
    s32 arg4,
    s32 arg5,
    f32 arg6,
    f32 arg7,
    f32 arg8,
    f32 arg9,
    u16 arg10,
    s32 arg11,
    f32 arg12,
    f32 arg13
) {
    func_1510E950(arg0, arg1, 0, arg2, arg3, arg4, arg5, arg6, arg7,
                  arg8, arg9, (s32)arg10, arg11, arg12, arg13, 0);
}
void func_1510E82C(
    s32 arg0,
    s32 arg1,
    s32 arg2,
    s32 arg3,
    s32 arg4,
    s32 arg5,
    f32 arg6,
    f32 arg7,
    f32 arg8,
    f32 arg9,
    u16 arg10,
    s32 arg11
) {
    func_1510E950(arg0, arg1, 0, arg2, arg3, arg4, arg5, arg6, arg7,
                  arg8, arg9, (s32)arg10, arg11, D_800A2D50, D_800A2D54, 0);
}
void func_1510E8BC(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, f32 arg6, f32 arg7, f32 arg8, f32 arg9, u16 arg10, s32 arg11, s32 arg12, s32 arg13, s32 arg14) {
    func_1510E950(arg0, arg1, 0, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9,
                  (s32)arg10, arg11, D_800A2D58, D_800A2D5C, arg14);
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_13BB20/func_1510E950.s")
s32 func_150A43E0(s32, s32, s32, void *);
void func_150A44F0(s32, void *, s32);
void func_150A64C8(s16, s16, void *, s32);
void collisionSelectSet(s32);
extern f32 D_800A2D98;
extern u8 D_800D3830;

f32 collisionGroundHeightAt(f32 x, f32 y, f32 z) {
    f32 result;
    s32 output;
    s32 found;

    collisionSelectSet(2);
    func_150A64C8((s32)x, (s32)z, &output, (s32)y);
    func_150A44F0(output, &D_800D3830, 0);
    found = func_150A43E0((s32)x, (s32)z, output, &D_800D3830);
    if (found != 0) {
        result = (f32)groundHits[0].height * 0.00390625f;
    } else {
        result = D_800A2D98;
    }
    return result;
}
typedef struct Game13BB20Node {
    u8 pad0[4];
    s16 siblingOffset;
    u16 halfExtent;
    s16 centerX;
    s16 centerZ;
    s16 childOffset;
} Game13BB20Node;

extern Game13BB20Node *activeCollisionTree;

#define GAME13BB20_ABS(x) ((x) < 0 ? -(x) : (x))
s32 collisionLeavesInRadius(s32 arg0, s32 arg1, s32 radius, void **nodesOut) {
    s32 dx;
    s32 r;
    s32 next;
    s32 count;
    Game13BB20Node *node;

    node = activeCollisionTree;
    count = 0;
    while (node != NULL) {
        dx = GAME13BB20_ABS(node->centerX - arg0);
        r = radius;
        r += node->halfExtent;
        if (dx < r && GAME13BB20_ABS(node->centerZ - arg1) < r) {
            if (node->childOffset != 0) {
                next = node->childOffset;
            } else {
                *nodesOut++ = node;
                count++;
                next = node->siblingOffset;
            }
        } else {
            next = node->siblingOffset;
        }
        if (next != 0) {
            node = (Game13BB20Node *)((u8 *)node + next);
        } else {
            node = NULL;
        }
    }
    return count;
}
void func_150A49F4(s32);

void collisionSelectSet(s32 set) {
    func_150A49F4(set);
}
s32 func_1510E388(s16 **, s16 (*arg1)[3], f32 *, f32 *);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
extern f32 D_800A2D9C;

void func_1510F820(void *arg0, void *arg1, f32 *arg2, f32 *arg3, s32 arg4,
                   f32 *arg5, f32 *arg6) {
    f32 sp24;
    f32 sp20;
    f32 length;
    f32 zero;

    zero = 0.0f;
    func_1510E388(arg0, arg1, &sp24, &sp20);
    length = sqrtf((sp24 * sp24) + (sp20 * sp20));
    *arg5 = sp24;
    *arg6 = sp20;
    length = length * D_800A2D9C;
    if (zero == length) {
        *arg2 = 1.0f;
        *arg3 = zero;
        return;
    }
    *arg2 = sp24 / length;
    *arg3 = sp20 / length;
}
s32 func_1510F8CC(s32 arg0) {
    return arg0 & 0x1F;
}
s32 func_150A3A70(s32, s32);                        /* extern */

s32 collisionNearestGroundBelow(s32 x, s32 y, s32 z, s32 *verticesOut) {
    s32 count;
    s32 best;
    s32 i;
    f32 target;
    f32 bestDiff;
    f32 diff;

    collisionSelectSet(0);
    count = func_150A3A70(x, z);
    if (count == 0) {
        return -10000;
    }
    best = 0;
    target = y;
    bestDiff = target - groundHits[0].height * 0.00390625f;
    for (i = 1; i < count; i++) {
        diff = target - groundHits[i].height * 0.00390625f;
        if ((bestDiff >= 0.0f && diff < bestDiff && diff >= 0.0f) || (bestDiff < 0.0f && bestDiff < diff)) {
            bestDiff = diff;
            best = i;
        }
    }
    if (verticesOut != NULL) {
        *verticesOut = (s32)groundHits[best].vertices;
    }
    return groundHits[best].height * 0.00390625f;
}

Game13BB20Node *collisionLeafAt(s32, s32);
s32 collisionLeafIndex(Game13BB20Node *);
void func_150A6760(s32);
void func_150F33F8(s32);
extern s32 currentLevel;
extern s32 D_800DBDC0;
extern s32 D_800DBDC4;
extern Game13BB20Node *D_800DBDC8;
extern f32 D_800DBDCC;
extern f32 D_800DBDD0;
extern s16 D_800DBE30[];
extern u8 *cameras;

void collisionTrackViewLeaf(s32 view) {
    Game13BB20Node *node;
    u8 *camera;
    s32 x;
    s32 z;
    s32 index;

    D_800DBDC0 = view;
    x = view * 0x9A0;
    camera = cameras + x;
    x = (s32)*(f32 *)(camera + 0x2F8);
    z = (s32)*(f32 *)(camera + 0x300);
    D_800DBDCC = (f32)x;
    D_800DBDD0 = (f32)z;
    node = collisionLeafAt(x, z);
    D_800DBDC8 = node;
    index = collisionLeafIndex(node);
    D_800DBDC4 = index;
    if (index != D_800DBE30[view]) {
        D_800DBE30[view] = index;
        func_150A6760(view);
    }
    if (currentLevel == 0x3C) {
        func_150F33F8(view);
    }
}
Game13BB20Node *collisionLeafAt(s32 arg0, s32 arg1) {
    Game13BB20Node *node;
    s32 offset;

    node = activeCollisionTree;
    while (node != NULL) {
        offset = node->childOffset;
        if (offset != 0) {
            if (GAME13BB20_ABS(arg0 - node->centerX) <= node->halfExtent &&
                GAME13BB20_ABS(arg1 - node->centerZ) <= node->halfExtent) {
                node = (Game13BB20Node *)((u8 *)node + offset);
                continue;
            }
            offset = node->siblingOffset;
            if (offset != 0) {
                node = (Game13BB20Node *)((u8 *)node + offset);
            } else {
                node = NULL;
            }
        } else {
            if (GAME13BB20_ABS(arg0 - node->centerX) <= node->halfExtent &&
                GAME13BB20_ABS(arg1 - node->centerZ) <= node->halfExtent) {
                return node;
            }
            offset = node->siblingOffset;
            if (offset != 0) {
                node = (Game13BB20Node *)((u8 *)node + offset);
            } else {
                node = NULL;
            }
        }
    }
    return NULL;
}
s32 collisionLeafIndex(Game13BB20Node *target) {
    s16 offset;
    s32 index;
    Game13BB20Node *node;

    node = activeCollisionTree;
    index = 0;
    while (node != 0) {
        if (node == target) {
            return index;
        }
        offset = node->childOffset;
        if (offset != 0) {
            node = (Game13BB20Node *)((u8 *)node + offset);
        } else {
            offset = node->siblingOffset;
            node = (Game13BB20Node *)((u8 *)node + offset);
            if (offset != 0) {
                index++;
            } else {
                node = 0;
            }
        }
    }
    return 0;
}
