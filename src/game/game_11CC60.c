#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_11CC60.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_table_runs.md
 *
 * TODO: Implement these source-unit functions:
 * - func_150EFA4C
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

void func_150EF7B0(void *arg0) {
    void **var_s1;
    void **base;
    s32 var_s0;

    var_s0 = 0;
    base = (void **)((u8 *)arg0 + 0x110);
    var_s1 = base;
    do {
        if (var_s1[7] != 0) {
            effectNodeDestroy(var_s1[7]);
        }
        var_s0 += 4;
        var_s1 = (void **)((u8 *)var_s1 + 4);
    } while (var_s0 != 8);
    if (base[9] != 0) {
        effectNodeDestroy(base[9]);
    }
    if (base[10] != 0) {
        effectNodeDestroy(base[10]);
    }
    if (base[11] != 0) {
        effectNodeDestroy(base[11]);
    }
    effectGeneratedQuadDestroyDefault(arg0);
}
void func_150EF860(void *arg0) {
    void **var_s1;
    void **base;
    s32 var_s0;

    var_s0 = 0;
    base = (void **)((u8 *)arg0 + 0x110);
    var_s1 = base;
    do {
        if (var_s1[7] != 0) {
            effectNodeDestroyFree(var_s1[7]);
        }
        var_s0 += 4;
        var_s1 = (void **)((u8 *)var_s1 + 4);
    } while (var_s0 != 8);
    if (base[9] != 0) {
        effectNodeDestroyFree(base[9]);
    }
    if (base[10] != 0) {
        effectNodeDestroyFree(base[10]);
    }
    if (base[11] != 0) {
        effectNodeDestroyFree(base[11]);
    }
    effectGeneratedQuadDestroyFreeDefault(arg0);
}
void func_150EF910(u8 *arg0, u8 *arg1, u8 arg2) {
    u8 *p = arg0 + 0x110;

    if (arg2 == 0) {
        s32 a;
        s32 b;
        s32 c;
        s32 d;

        a = *(s32 *)p;
        b = *(s32 *)arg1;
        c = p[4];
        d = arg1[4];
        if ((a == b) || (d == c)) {
            effectNodeDestroy(arg0);
        }
    } else if (arg2 == 0x2D) {
        if (*(s32 *)arg1 == *(s32 *)p) {
            *(s32 *)p = *(s32 *)(arg1 + 4);
            p[4] = arg1[9];
        } else if (*(s32 *)(arg1 + 4) == *(s32 *)p) {
            *(s32 *)p = *(s32 *)arg1;
            p[4] = arg1[8];
        }
        if (*(s32 *)arg1 == *(s32 *)(p + 8)) {
            *(s32 *)(p + 8) = *(s32 *)(arg1 + 4);
            p[0xC] = arg1[9];
        } else if (*(s32 *)(arg1 + 4) == *(s32 *)(p + 8)) {
            s32 id = *(s32 *)arg1;

            *(s32 *)(p + 8) = id;
            p[0xC] = arg1[8];
        }
    } else if (arg2 == 0x43) {
        if (((*(s32 *)arg1 == *(s32 *)p) || (arg1[4] == p[4])) && (arg1[5] == p[0xD])) {
            effectNodeDestroy(arg0);
        }
    }
}
void matrixTransformOffset(f32 *, f32 *, s32);
extern f32 D_800A1620[][3];
extern u8 D_800A1638[];

s32 func_150EFA4C(u8 *arg0) {
    typedef struct { s32 words[3]; } Copy12;
    u8 *parent;
    u8 *owner;
    u8 *attach;

    parent = *(u8 **)(arg0 + 0x60);
    owner = *(u8 **)(parent + 8);
    attach = owner + 0x110;
    if (owner[0x128] & 1) {
        u8 *model = *(u8 **)attach;

        if (*(s32 *)(model + 0x1D4)) {
            u8 slot = attach[0xD];

            *(Copy12 *)(arg0 + 0x30) = *(Copy12 *)(owner + 0x34);
            *(Copy12 *)(arg0 + 0x3C) = *(Copy12 *)(owner + 0x40);
            *(f32 *)(arg0 + 0x54) = *(f32 *)(attach + 0x3C);
            *(f32 *)(arg0 + 0x58) = *(f32 *)(attach + 0x40);
            matrixTransformOffset(D_800A1620[slot], (f32 *)(arg0 + 0x48), *(s32 *)(model + 0x1D4) + (D_800A1638[slot] << 6));
            *(f32 *)(arg0 + 0x48) -= *(f32 *)(arg0 + 0x30);
            *(f32 *)(arg0 + 0x4C) -= *(f32 *)(arg0 + 0x34);
            arg0[0x1C] |= 2;
            *(f32 *)(arg0 + 0x50) -= *(f32 *)(arg0 + 0x38);
        } else {
            arg0[0x1C] &= ~2;
        }
    } else {
        arg0[0x1C] &= ~2;
    }
    return 1;
}
