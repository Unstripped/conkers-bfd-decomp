#include "types.h"

/*
 * Reviewed source unit: src/game/game_131A90.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 *
 * TODO: Implement these source-unit functions:
 * - func_15104634
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

void func_151045E0(s32 arg0, s32 arg1, s32 arg2) {
}
s32 func_151045F4(s32 arg0, s32 arg1) {
    return 1;
}
void func_15104608(f32 arg0, f32 arg1, s32 arg2, s32 arg3) {
}
s32 func_15104620(s32 arg0, s32 arg1) {
    return 1;
}
typedef struct Game131A90Surface {
    s32 height;
    s32 *vertexOffsets;
    u8 *vertices;
    s32 owner;
} Game131A90Surface;

s32 func_150A3A70(s32, s32);
void collisionSelectSet(s32);
extern f32 D_800A2370;
extern Game131A90Surface groundHits[];

s32 func_15104634(f32 arg0, f32 arg1, f32 arg2, f32 *arg3) {
    s32 count;
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    s32 selected[21];
    f32 x[3];
    f32 z[3];
    s16 *vertex;
    f32 dz;
    f32 c;
    f32 side;
    f32 distance;
    f32 nearest;
    s32 selectedCount;
    s32 best;

    collisionSelectSet(0);
    count = func_150A3A70((s32)arg0, (s32)arg1);
    if (count == 0) {
        return 0;
    }
    selectedCount = 0;
    for (i = 0; i < count; i++) {
        for (j = 0, n = 0; j < 3; n++, j++) {
            vertex = (s16 *)(groundHits[i].vertices + groundHits[i].vertexOffsets[n]);
            x[j] = vertex[0];
            z[j] = vertex[2];
        }
        dz = z[1] - z[0];
        c = -(dz * x[0] + (x[0] - x[1]) * z[0]);
        side = dz * x[2] + (x[0] - x[1]) * z[2] + c;
        if (side > 0.0f) {
            selected[selectedCount++] = i;
        }
    }
    best = -1;
    if (selectedCount == 0) {
        return 0;
    }
    nearest = D_800A2370;
    for (k = 0; k < selectedCount; k++) {
        i = selected[k];
        distance = groundHits[i].height * 0.00390625f - arg2;
        if (distance < 0.0f) {
            distance = -(groundHits[i].height * 0.00390625f - arg2);
        }
        if (distance < nearest || best == -1) {
            nearest = distance;
            best = i;
        }
    }
    *arg3 = groundHits[best].height * 0.00390625f;
    return 1;
}
