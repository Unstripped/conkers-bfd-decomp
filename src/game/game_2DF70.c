#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_2DF70.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_2DF70.md
 *
 * TODO: Implement these source-unit functions:
 * - func_15000AD0
 * - func_15001460
 * - func_15001A08
 * - func_15002248
 * - func_150028BC
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct {
    s32 w0;
    s32 w1;
} ConkerGfx;

extern signed char D_800D9E64;
extern s8 *D_800B0DE0;
s32 func_150027F8();

void func_15000AC0(void) {
    D_800D9E64 = 0;
}

#pragma GLOBAL_ASM("asm/nonmatchings/game_2DF70/func_15000AD0.s")
#ifdef NON_MATCHING
typedef struct {
    u32 w0;
    u32 w1;
} R5BCmd;

typedef struct {
    s16 v[3];
} R5BTri;

typedef struct {
    s16 minX;
    s16 minZ;
    s16 maxX;
    s16 maxZ;
} R5BBoundsXZ;

typedef struct {
    s16 *p[3];
} R5BVtxTri;

extern s32 D_800D2C28[];
extern u8 D_800D2C68;
extern s32 D_800DBE38;
extern s16 **D_800DBE3C;
extern R5BBoundsXZ *D_800DBE40;
extern s16 *D_800DBE44;
extern s8 D_800DBE63;

void func_15001460(R5BCmd *arg0) {
    s32 i;
    s32 n;
    s32 m;
    s32 op;
    s32 j;
    s32 count;
    u32 w;
    s16 first;
    s32 last;
    s16 *vtx[32];
    s32 k;
    R5BTri tri[4];
    s16 min[3];
    s16 max[3];

    if (arg0 == 0) {
        return;
    }
    i = 0;
    n = D_800DBE38;
    if (*(s8 *)(arg0 + i) != -0x21) {
        do {
            count = 0;
            op = *(s8 *)(arg0 + i);
            if ((op >> 4) == 1) {
                tri[0].v[0] = ((arg0 + i)->w1 >> 25) & 0x1F;
                tri[0].v[1] = ((arg0 + i)->w1 >> 20) & 0x1F;
                tri[0].v[2] = ((arg0 + i)->w1 >> 15) & 0x1F;
                tri[1].v[0] = ((arg0 + i)->w1 >> 10) & 0x1F;
                tri[1].v[1] = ((arg0 + i)->w1 >> 5) & 0x1F;
                tri[1].v[2] = (arg0 + i)->w1 & 0x1F;
                tri[2].v[0] = ((arg0 + i)->w0 >> 10) & 0x1F;
                tri[2].v[1] = ((arg0 + i)->w0 >> 5) & 0x1F;
                tri[2].v[2] = (arg0 + i)->w0 & 0x1F;
                tri[3].v[0] = ((arg0 + i)->w0 >> 23) & 0x1F;
                tri[3].v[1] = ((arg0 + i)->w0 >> 18) & 0x1F;
                tri[3].v[2] = (((arg0 + i)->w1 >> 30) & 3) | (((arg0 + i)->w0 >> 13) & 0x1C);
                count = 4;
            } else if (op == 6) {
                tri[0].v[0] = ((arg0 + i)->w0 >> 17) & 0x1F;
                tri[0].v[1] = ((arg0 + i)->w0 >> 9) & 0x1F;
                tri[0].v[2] = ((arg0 + i)->w0 >> 1) & 0x1F;
                tri[1].v[0] = ((arg0 + i)->w1 >> 17) & 0x1F;
                tri[1].v[1] = ((arg0 + i)->w1 >> 9) & 0x1F;
                tri[1].v[2] = ((arg0 + i)->w1 >> 1) & 0x1F;
                count = 2;
            } else if (op == 1) {
                w = (arg0 + i)->w1;
                if (((w >> 24) & 0xF) != 0) {
                    w = D_800D2C28[(w >> 24) & 0xF] + w - (D_800D2C68 << 24);
                }
                first = ((s32)(arg0 + i)->w0 >> 12) & 0xFF;
                last = ((s32)(arg0 + i)->w0 >> 1) & 0x7F;
                for (last = (s16)(last - first); last < first; last++) {
                    vtx[last] = (s16 *)w;
                    w += 0x10;
                }
            } else {
                if (op == 5) {
                    for (k = 0; k < 3; k++) {
                        tri[0].v[k] = ((u8 *)(arg0 + i))[1 + k] >> 1;
                    }
                    count = 1;
                }
            }
            for (j = 0; j < count; j++) {
                if (((u32)vtx[0] >= 0x100001) != 0) { // FAKE: != 0 shifts uopt candidate numbering (j-loop IV colours)
                    s32 c;
                    for (c = 0; c < 3; c++) {
                        if (*(u8 *)&D_800DBE63 == 0) {
                            min[c] = max[c] = vtx[tri[j].v[0]][c];
                            for (k = 1; k < 3; k++) {
                                if (vtx[tri[j].v[k]][c] < min[c]) {
                                    min[c] = vtx[tri[j].v[k]][c];
                                } else if (max[c] < vtx[tri[j].v[k]][c]) {
                                    max[c] = vtx[tri[j].v[k]][c];
                                }
                                if (vtx[tri[j].v[k]][c] < min[c]) {
                                    min[c] = vtx[tri[j].v[k]][c];
                                } else if (max[c] < vtx[tri[j].v[k]][c]) {
                                    max[c] = vtx[tri[j].v[k]][c];
                                }
                            }
                        } else {
                            min[c] = -0x8000;
                            max[c] = 0x7FFF;
                        }
                    }
                }
                for (m = 0; m < 3; m++) {
                    ((R5BVtxTri *)D_800DBE3C)[n].p[m] = vtx[tri[j].v[m]];
                }
                D_800DBE40[n].minX = min[0];
                D_800DBE40[n].maxX = max[0];
                D_800DBE40[n].minZ = min[2];
                D_800DBE40[n].maxZ = max[2];
                D_800DBE44[n * 2] = min[1];
                D_800DBE44[n * 2 + 1] = max[1];
                n++;
            }
            i++;
        } while (*(s8 *)(arg0 + i) != -0x21);
    }
    D_800DBE38 = n;
}
#else

#pragma GLOBAL_ASM("asm/nonmatchings/game_2DF70/func_15001460.s")
#endif
extern s32 D_800B0DE4;
extern s8 D_800DBE63;
extern s32 D_800BE9F0;
extern s32 D_800DBE18[];
extern s32 D_800DBE1C[3];
extern s32 D_800DBE20;
extern s32 D_800DBE24;
extern s32 D_800B0DC0[];
extern s32 D_800B0DC4;
extern s32 D_800B0DC8;
extern s32 D_80091C04[];
s32 func_10003C40(s32, s32, s32, s32);

void func_15001970(void) {
    s32 temp_v0;
    s32 sp18;
    s32 base;

    D_800B0DE4 = 0;
    D_800DBE63 = 0;
    D_800DBE18[0] = 0;
    D_800DBE1C[0] = 0;
    D_800DBE20 = 0;
    sp18 = D_80091C04[D_800BE9F0];
    D_800DBE24 = 0;
    temp_v0 = func_10003C40(sp18, 1, 0, 0);
    D_800B0DC0[0] = temp_v0;
    base = D_800B0DC0[0];
    D_800B0DC8 = sp18 + base;
    D_800B0DC4 = temp_v0;
}
extern s32 D_80000308;
extern s32 D_800B0DCC;
extern s32 D_800B0DD0;
extern s32 D_800B0DDC;
extern s16 D_800DBE30;
extern s16 D_800DBE32;
extern s16 D_800DBE34;
extern s16 D_800DBE36;
extern s32 D_80091AF0[];
extern u8 D_A0000000;
void func_10023720(s32);
void func_10023764(s32);
s32 func_10003C40(s32, s32, s32, s32);

#if 0 /* CONKER_DEFERRED_CANDIDATE func_15001A08 CURRENT (1064) */
void func_15001A08(void) {
    s32 sp24;
    s32 sp1C;
    s32 temp_a0;
    s32 temp_v0;
    s32 var_a0;

    temp_a0 = D_80091AF0[D_800BE9F0];
    sp24 = temp_a0;
    func_10023720(temp_a0);
    if ((*(volatile s32 *)0xA4600010 & 3) != 0) {
        do {
        } while ((*(volatile s32 *)0xA4600010 & 3) != 0);
    }
    sp24 = temp_a0;
    sp1C = *(s32 *)(D_80000308 | 0xB0000D24 | 0xA0000000);
    func_10023764(temp_a0);
    var_a0 = temp_a0;
    if (sp1C != 0x98CCE31A) {
        var_a0 *= 2;
    }
    temp_v0 = func_10003C40(var_a0, 1, 0, 0);
    D_800B0DDC = temp_v0;
    D_800B0DE0 = (s8 *)temp_v0;
    D_800B0DCC = 0;
    D_800B0DD0 = 0;
    D_800DBE30 = 0;
    D_800DBE32 = 0;
    D_800DBE34 = 0;
    D_800DBE36 = 0;
}
#endif /* CONKER_DEFERRED_CANDIDATE func_15001A08 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_2DF70/func_15001A08.s")
extern s32 D_800B0DCC;

s16 *func_15001B10(void) {
    s16 *temp_v0;

    D_800B0DE0 = (s8 *)(((s32)D_800B0DE0 + 3) & ~3);
    temp_v0 = (s16 *)D_800B0DE0;
    D_800B0DCC += 1;
    *(s16 *)((u8 *)temp_v0 + 0xC) = 0;
    *(s16 *)((u8 *)temp_v0 + 4) = 0;
    D_800B0DE0 += 0xE;
    return temp_v0;
}
void func_15001B5C(u8 arg0) {
    *D_800B0DE0 = arg0;
    D_800B0DE0 += 1;
}
void func_15001B8C(u16 arg0) {
    s32 value;
    u16 low;

    value = arg0 & 0xFFFF;
    *D_800B0DE0 = value >> 8;
    low = value;
    *(D_800B0DE0 + 1) = low;
    D_800B0DE0 += 2;
}
void func_1510F800();
void *func_15001DE0(s32, s32, s32, s32, s32, s16 *);
void func_15002560(void *, void *);
void func_10004074(s32);
extern s32 D_800DBE4C;
extern void *D_800DBE08[];
extern s32 D_800B0DD4;
extern s16 D_800B0DD8;

void func_15001BC8(s32 arg0, s16 *arg1, s16 *arg2) {
    s16 *sp20;
    s16 *temp_v0;
    s16 *var_a0;
    s32 var_v1;
    void *temp_v0_2;

    func_1510F800(arg0);
    D_800B0DD8 = 0xA;
    D_800B0DD4 = 0x200;
    temp_v0 = (s16 *)func_10003C40((D_800DBE4C + 1) << 1, 1, 0, 0);
    var_v1 = 0;
    temp_v0[0] = (s16)D_800DBE4C;
    if (D_800DBE4C > 0) {
        var_a0 = temp_v0;
        do {
            var_a0[1] = (s16)var_v1;
            var_v1 += 1;
            var_a0 += 1;
        } while (var_v1 < D_800DBE4C);
    }
    sp20 = temp_v0;
    temp_v0_2 = func_15001DE0(0, 0, 0x8000, 0x8000, 0, temp_v0);
    D_800DBE08[arg0] = temp_v0_2;
    func_15002560(temp_v0_2, 0);
    func_10004074((s32)sp20);
    if (arg1 != 0) {
        *arg1 = (s16)D_800B0DCC;
    }
    if (arg2 != 0) {
        *arg2 = (s16)D_800B0DD0;
    }
}
s16 *func_15001B10(void);
void func_15002008(s32, s32, s32, s32, s16 *);

void func_15001CEC(s32 arg0) {
    s16 *sp20;
    s16 *temp_v0;
    s16 *var_a0;
    s32 var_v1;

    func_1510F800(arg0);
    temp_v0 = func_15001B10();
    D_800DBE08[arg0] = temp_v0;
    temp_v0[0] = -0x8000;
    temp_v0[1] = 0x7FFF;
    temp_v0[2] = 0;
    ((u16 *)temp_v0)[3] = 0x8000;
    temp_v0[4] = 0;
    temp_v0[5] = 0;
    temp_v0[6] = 0;
    temp_v0 = (s16 *)func_10003C40((D_800DBE4C + 1) << 1, 1, 0, 0);
    var_v1 = 0;
    temp_v0[0] = (s16)D_800DBE4C;
    if (D_800DBE4C > 0) {
        var_a0 = temp_v0;
        do {
            var_a0[1] = (s16)var_v1;
            var_v1 += 1;
            var_a0 += 1;
        } while (var_v1 < D_800DBE4C);
    }
    sp20 = temp_v0;
    func_15002008(-0x8000, 0x8000, -0x8000, 0x8000, temp_v0);
    func_10004074((s32)sp20);
}
s32 func_15002248(s32, s32, s32, s32, s32 *, s32 *, s16 *, s16 **); /* extern */

void *func_15001DE0(s32 x, s32 y, s32 w, s32 h, s32 arg4, s16 *list) {
    s32 left;
    s32 right;
    s32 top;
    s32 bottom;
    s32 count;
    s32 flags;
    s32 minCount;
    s32 minSize;
    s16 *node;
    s16 *child0;
    s16 *child1;
    s16 *child2;
    s16 *child3;
    s16 *sub;

    minCount = (u16)D_800B0DD8;
    minSize = D_800B0DD4;
    left = x - w;
    right = x + w;
    top = y - h;
    bottom = y + h;
    if (func_15002248(left, right, top, bottom, &count, &flags, list, &sub) < minCount || w < minSize) {
        node = func_15001B10();
        D_800B0DD0++;
        node[0] = count;
        node[1] = flags;
        node[3] = w;
        node[4] = x;
        node[5] = y;
        node[2] = 0;
        node[6] = 0;
        func_15002008(left, right, top, bottom, sub);
    } else {
        node = func_15001B10();
        node[0] = count;
        node[1] = flags;
        node[3] = w;
        node[4] = x;
        node[5] = y;
        node[2] = 0;
        child0 = func_15001DE0(x - (w >> 1), y - (h >> 1), (w >> 1), (h >> 1), 0, sub);
        node[6] = (u8 *)child0 - (u8 *)node;
        child1 = func_15001DE0(x - (w >> 1), y + (h >> 1), (w >> 1), (h >> 1), 0, sub);
        child0[2] = (u8 *)child1 - (u8 *)child0;
        child2 = func_15001DE0(x + (w >> 1), y - (h >> 1), (w >> 1), (h >> 1), 0, sub);
        child1[2] = (u8 *)child2 - (u8 *)child1;
        child3 = func_15001DE0(x + (w >> 1), y + (h >> 1), (w >> 1), (h >> 1), 0, sub);
        child2[2] = (u8 *)child3 - (u8 *)child2;
    }
    func_10004074((s32)sub);
    return node;
}

typedef struct Game76710CallArgs {
    s32 words[9];
} Game76710CallArgs;

s32 func_15049260(Game76710CallArgs);
void func_150492CC(f32, f32, f32);
extern s16 **D_800DBE3C;

void func_15002008(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s16 *arg4) {
    s32 i;
    s32 count;
    s32 index;
    s32 previous;
    s32 delta;
    s32 j;
    s16 **src;
    Vec3f tri[3];

    previous = -1;
    count = (u16)arg4[0];
    func_150492CC((f32)(arg1 - arg0), 32000.0f, (f32)(arg3 - arg2));
    for (i = 1; i <= count; i++) {
        index = (u16)arg4[i];
        src = (s16 **)((u8 *)D_800DBE3C + index * 12);
        for (j = 0; j < 3; j++) {
            if ((u32)src[j] > 0x80000000U) {
                tri[j].x = src[j][0] - (arg0 + arg1) / 2;
                tri[j].y = src[j][1];
                tri[j].z = src[j][2] - (arg2 + arg3) / 2;
            } else {
                tri[j].x = 0.0f;
                tri[j].y = 0.0f;
                tri[j].z = 0.0f;
            }
        }
        if (func_15049260(*(Game76710CallArgs *)tri) == 0) {
            delta = index - previous;
            if (previous == -1) {
                func_15001B8C(index | 0x8000);
            } else if (delta < 0x80) {
                func_15001B5C(delta);
            } else {
                func_15001B8C(index | 0x8000);
            }
            previous = index;
        }
    }
    func_15001B5C(0);
}

extern s32 maxPlayerIndex;
extern s16 *D_800DBE44;

#if 0 /* CONKER_DEFERRED_CANDIDATE func_15002248 CURRENT (3769) */
s32 func_15002248(s32 arg0, s32 arg1, s32 arg2, s32 arg3,
                 s32 *arg4, s32 *arg5, s16 *arg6, s16 **arg7) {
    s32 i;
    f32 *end;
    s32 count;
    s32 total;
    u16 index;
    s16 *output;
    s32 lowMask;
    s32 highMask;
    s32 initialized;
    s32 minimum;
    s32 maximum;
    s16 *bounds;
    Game76710CallArgs triangle;
    s16 *cursor;
    f32 *position;
    s16 **source;
    s16 *point;

    highMask = 1 << (maxPlayerIndex + 1);
    lowMask = highMask - 1;
    highMask = -highMask;
    func_150492CC((f32)(arg1 - arg0), 32000.0f, (f32)(arg3 - arg2));
    count = 0;
    total = (u16)*arg6 + 1;
    output = (s16 *)func_10003C40(total * 2, 1, 0, 0);
    *arg7 = output;
    *arg4 = 0;
    *arg5 = 0;
    initialized = 0;
    i = 1;
    cursor = arg6 + 1;
    end = (f32 *)(&triangle + 1);
    if (total >= 2) {
        do {
            index = (u16)*cursor;
            position = (f32 *)triangle.words;
            source = (s16 **)((u8 *)D_800DBE3C + index * 12);
            do {
                point = *source;
                if ((u32)point >= 0x80000001U) {
                    position[0] = (f32)(point[0] - ((arg0 + arg1) >> 1));
                    position[1] = (f32)(*source)[1];
                    position[2] = (f32)((*source)[2] - ((arg2 + arg3) >> 1));
                } else {
                    position[0] = 0.0f;
                    position[1] = 0.0f;
                    position[2] = 0.0f;
                }
                position += 3;
                source++;
            } while (position != end);
            if (func_15049260(triangle) == 0) {
                count++;
                output[count] = index;
                if (initialized != 0) {
                    bounds = D_800DBE44 + index * 2;
                    minimum = (bounds[0] - lowMask) & highMask;
                    if (minimum < *arg4) {
                        *arg4 = minimum;
                        bounds = D_800DBE44 + index * 2;
                    }
                    maximum = ((bounds[1] + lowMask) & highMask) + lowMask;
                    if (*arg5 < maximum) {
                        *arg5 = maximum;
                    }
                } else {
                    initialized = 1;
                    *arg4 = (D_800DBE44[index * 2] - lowMask) & highMask;
                    *arg5 = ((D_800DBE44[index * 2 + 1] + lowMask) & highMask) + lowMask;
                }
            }
            i++;
            cursor++;
        } while (i != total);
    }
    output[0] = count;
    return count;
}
#endif /* CONKER_DEFERRED_CANDIDATE func_15002248 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_2DF70/func_15002248.s")
void func_15002560(void *arg0, void *arg1) {
    s32 var_v0;
    u8 *temp_s0;
    u8 *var_s1;

    for (;;) {
        if (arg0 == 0) {
            break;
        }
        if (*(s16 *)((u8 *)arg0 + 4) == 0) {
            var_v0 = arg1 != 0 ? (u8 *)arg1 - (u8 *)arg0 : 0;
            *(s16 *)((u8 *)arg0 + 4) = var_v0;
        }
        var_v0 = *(s16 *)((u8 *)arg0 + 0xC);
        if (var_v0 == 0) {
            break;
        }
        var_s1 = (u8 *)arg0 + var_v0;
        if (*(s16 *)((u8 *)var_s1 + 4) != 0) {
            do {
                temp_s0 = var_s1;
                temp_s0 += *(s16 *)((u8 *)var_s1 + 4);
                func_15002560(var_s1, temp_s0);
                var_s1 = temp_s0;
            } while (*(s16 *)((u8 *)temp_s0 + 4) != 0);
        }
        arg0 = var_s1;
    }
}
extern s32 D_800BE5D0;
extern s16 D_800DBE2A;
extern s16 D_800DBE2C;
extern s16 D_800DBE28;
s32 func_1502B5C8(u32 *, s32, s32, s32);
void func_150183D0(s16, s32, s32, s32);

void func_150025FC(void) {
    s32 temp_v0;
    s32 sp20;
    s32 sp1C;
    s32 temp_a3;

    sp20 = (s32)D_800DBE2C;
    temp_v0 = D_800DBE2A;
    D_800DBE28 = (s16)((((temp_v0 + 7) / 8) + 0xF) & 0xFFF0);
    sp1C = func_1502B5C8(0, 2, 5, D_800BE9F0 * 2);
    temp_a3 = func_1502B5C8(0, 2, 5, (D_800BE9F0 * 2) + 1);
    if (sp1C == 0) {
        D_800BE5D0 = 0;
        return;
    }
    func_150183D0(D_800DBE28, sp20, sp1C, temp_a3);
    func_10004074(temp_a3);
}
extern s32 D_800DBE38;
extern s32 D_800B0DE4;
extern s32 D_800DBE18[];
extern s32 D_800DBE1C[3];
extern s32 D_800DBE4C;

void func_150026C4(s32 arg0) {
    D_800DBE38 = 0;
    func_1510F800(arg0);
}
void func_150026E8(s32 arg0) {
    D_800DBE18[arg0] = D_800DBE38;
    D_800DBE4C = D_800DBE38;
    D_800B0DE4 += D_800DBE38;
}
void func_15002724(s32 arg0) {
    D_800DBE38 += func_150027F8(arg0);
}
extern s32 D_800DBDD8[];
extern s32 D_800DBDE8[];
extern s32 D_800DBDF8[];
extern s32 D_800DBE50;

void func_15002754(void) {
    D_800B0DC0[0] = (D_800B0DC0[0] + 3) & ~3;
    D_800DBDD8[D_800DBE50] = D_800B0DC0[0];
    D_800B0DC0[0] += D_800DBE38 * 12;
    D_800DBDE8[D_800DBE50] = D_800B0DC0[0];
    D_800B0DC0[0] += D_800DBE38 * 8;
    D_800DBDF8[D_800DBE50] = D_800B0DC0[0];
    D_800B0DC0[0] += D_800DBE38 * 4;
    func_1510F800(D_800DBE50);
    D_800DBE38 = 0;
}
s32 func_150027F8(ConkerGfx *arg0) {
    s32 var_v0;
    s32 ret;
    s32 i;

    if (arg0 == 0) {
        return 0;
    }

    var_v0 = 0;
    ret = 0;
    for (i = *(s8 *)arg0; i != -0x21; i = *(s8 *)&arg0[var_v0]) {
        if ((i >> 4) == 1) {
            ret += 4;
        } else if (i == 6) {
            ret += 2;
        } else if (i == 5) {
            ret += 1;
        }
        var_v0 += 1;
    }
    return ret;
}

s32 func_15002878(void) {
    s32 value;
    s32 maximum;
    s32 i;

    maximum = D_800DBE18[0];
    i = 0;
    do {
        value = D_800DBE1C[i];
        if (maximum < value) {
            maximum = value;
        }
        i++;
    } while ((void *)&D_800DBE28 != (void *)&D_800DBE1C[i]);
    return maximum;
}

#pragma GLOBAL_ASM("asm/nonmatchings/game_2DF70/func_150028BC.s")
extern u8 D_800BE616;
extern f32 D_800DBE64;

void func_15002F40(s32 arg0) {
    if ((arg0 == 0x32) || (arg0 == 0x33)) {
        D_800DBE64 = 150.0f;
        return;
    }
    if (D_800BE616 != 0) {
        D_800DBE64 = 85.0f;
        return;
    }
    D_800DBE64 = 50.0f;
}

s32 func_15002FA0(s32 arg0) {
    return arg0 ^ 0xF0F0F0F0;
}

extern s32 D_8003C8E0;
extern s8 D_8008FD90;
extern void *D_800B0DF0;
extern u8 D_800D2F3C;
extern s32 D_800D2F40;
s32 func_1502B6BC(u32 *, s32, s32 *, s32, s32, s32);
void func_150AD770(void);
void func_151EF040(s32, s32 *);

void func_15002FB4(s32 arg0) {
    s32 sp3C;
    s32 sp38;
    u32 sp34;
    struct {
        s32 value;
        s32 pad;
    } sp2CState;
    u8 temp_v1;

    sp3C = func_1502B6BC(&sp34, 0, &sp38, 2, 0x15, arg0);
    if ((sp38 != 0) && ((*(s32 *)((u8 *)sp3C + 4) << 8) != 0)) {
        D_800B0DF0 = *(void **)sp3C;
        if (sp34 == 0) {
            D_8003C8E0 = 0x0C000037;
            func_150AD770();
        }
        if (D_800B0DF0 == 0) {
            D_8003C8E0 = 0x0C000037;
            func_150AD770();
        }
    }
    func_151EF040(func_15002FA0(0x40F0FAAC), &sp2CState.value);
    sp2CState.value = func_15002FA0(sp2CState.value);
    if (sp2CState.value != -0x184FF0F7) {
        *((u8 *)D_800B0DF0 + 0x12) = (u8)((u32)*((u8 *)D_800B0DF0 + 0x12) >> 1);
    }
    temp_v1 = *((u8 *)D_800B0DF0 + 0x12);
    if (temp_v1 != 0) {
        D_800D2F3C = temp_v1;
        D_800D2F40 = *(s32 *)((u8 *)sp3C + 8);
    } else {
        D_800D2F3C = 0;
        D_800D2F40 = 0;
    }
    if ((D_8008FD90 >= 2) && (*((u8 *)D_800B0DF0 + 8) == 4)) {
        *((u8 *)D_800B0DF0 + 8) = 2;
    }
}

void D_1500310C(void) {
}
