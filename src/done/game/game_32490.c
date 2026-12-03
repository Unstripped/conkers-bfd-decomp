#include "types.h"

/*
 * Reviewed source unit: src/game/game_32490.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_medium_single_function_units.md
 */

void func_10004074(s32);
void *func_10003C40(s32, s32, s32, s32);
s32 func_1502B7F0(s32 *, s32, ...);

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 r;
    f32 unk10;
    f32 unk14;
} Game32490In;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u16 flags;
    u32 rsq;
    s16 unkC;
    s16 xmax;
    s16 xmin;
    s16 unk12;
} Game32490Out;

extern Game32490Out *proximitySpheres;
extern u32 proximitySphereCount;

s32 proximitySpheresLoad(s32 arg0) {
    Game32490In *source;
    s32 count;
    s32 i;

    source = NULL;
    i = 0;
    count = func_1502B7F0((s32 *)&source, 3, 0xC, arg0, 3) / sizeof(Game32490In);
    proximitySpheres = func_10003C40(count * sizeof(Game32490Out), 1, 1, 0);
    proximitySphereCount = count;
    while (count > 0) {
        proximitySpheres[i].x = source[i].x;
        proximitySpheres[i].y = source[i].y;
        proximitySpheres[i].z = source[i].z;
        proximitySpheres[i].flags = 0;
        proximitySpheres[i].rsq = source[i].r * source[i].r;
        proximitySpheres[i].unkC = source[i].unk10;
        proximitySpheres[i].xmax = source[i].x + source[i].r;
        proximitySpheres[i].xmin = source[i].x - source[i].r;
        proximitySpheres[i].unk12 = source[i].unk14;
        count--;
        i++;
    }
    if (source != NULL) {
        func_10004074((s32)source);
    }
    return i;
}
