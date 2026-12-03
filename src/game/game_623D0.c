#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>

/*
 * Reviewed source unit: src/game/game_623D0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_record_glyph_emitter_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_15035808
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

extern s8 deferredModelDrawCount;

void func_15034F20(void) {
    deferredModelDrawCount = 0;
}
void func_10023A10(void *, void *, s32);
void func_150A7A48(void *, void *, void *);
void func_151EFD00(void *, void *);
void func_151EFEB8(void *, void *);
void func_15034728(void *);
void func_150A7BC0(void *);
void func_150A8050(void *, f32, f32, f32);
s32 func_150AD960(s32, s32, s32, s32);

void func_15034F30(u8 *arg0, u8 *arg1, s32 arg2, f32 (*arg3)[4][4], f32 (*arg4)[4][4], s32 arg5,
                   f32 arg6, f32 arg7, f32 arg8, f32 arg9, f32 arg10, f32 arg11, f32 arg12,
                   f32 arg13, f32 arg14, f32 arg15, f32 arg16, s32 arg17, s32 arg18) {
    f32 flip[4][4];
    f32 rotA[4][4];
    f32 rotB[4][4];
    s32 i;
    f32 (*src)[4];
    f32 dist;
    f32 temp[4][4];
    void *saved;

    func_150A7BC0(flip);
    if (arg2 == 1 || arg2 == 0) {
        flip[1][1] = -1.0f;
        for (i = 0; i < arg5; i++) {
            if (arg17 != 0) {
                func_151EFEB8(temp, (i << 6) + (u8 *)arg3);
                src = temp;
            } else {
                arg3[i][0][3] = 0.0f;
                arg3[i][1][3] = 0.0f;
                arg3[i][2][3] = 0.0f;
                arg3[i][3][3] = 1.0f;
                src = (void *)((i << 6) + (u8 *)arg3);
            }
            func_150A7A48(src, flip, arg4[i]);
            arg4[i][3][1] = src[3][1] - 2.0f * (src[3][1] - arg7);
            if (arg18 != 0) {
                func_10023A10((i << 6) + (u8 *)arg4, temp, 0x40);
                func_151EFD00(temp, (i << 6) + (u8 *)arg4);
            }
        }
        dist = arg12 - arg7;
        if (arg15 < dist) {
            arg1[4] = 0;
        } else if (dist < arg14) {
            if (arg2 == 0) {
                if (dist < 10.0f) {
                    arg1[4] = arg16 / 10.0f * dist;
                } else {
                    arg1[4] = arg16;
                }
            } else {
                arg1[4] = arg16;
            }
        } else {
            dist -= arg14;
            dist = arg16 * dist / (arg15 - arg14);
            dist = arg16 - dist;
            arg1[4] = dist;
        }
    } else if (arg2 == 2) {
        flip[0][0] = -1.0f;
        func_150A8050(rotA, 0.0f, -arg10, 0.0f);
        func_150A8050(rotB, 0.0f, arg10, 0.0f);
        for (i = 0; i < arg5; i++) {
            if (arg17 != 0) {
                func_151EFEB8(temp, (i << 6) + (u8 *)arg3);
                src = temp;
            } else {
                arg3[i][0][3] = 0.0f;
                arg3[i][1][3] = 0.0f;
                arg3[i][2][3] = 0.0f;
                arg3[i][3][3] = 1.0f;
                src = (void *)((i << 6) + (u8 *)arg3);
            }
            func_10023A10(src, arg4[i], 0x40);
            arg4[i][3][0] -= arg6;
            arg4[i][3][1] -= arg7;
            arg4[i][3][2] -= arg8;
            func_150A7A48(arg4[i], rotA, arg4[i]);
            func_150A7A48(arg4[i], flip, arg4[i]);
            func_150A7A48(arg4[i], rotB, arg4[i]);
            arg4[i][3][0] += arg6;
            arg4[i][3][1] += arg7;
            arg4[i][3][2] += arg8;
            if (arg18 != 0) {
                func_10023A10((i << 6) + (u8 *)arg4, temp, 0x40);
                func_151EFD00(temp, (i << 6) + (u8 *)arg4);
            }
        }
        dist = func_150AD960(arg6, arg8, arg11, arg13);
        if (arg15 < dist) {
            arg1[4] = 0;
        } else if (dist < arg14) {
            arg1[4] = arg16;
        } else {
            dist -= arg14;
            dist = arg16 * dist / (arg15 - arg14);
            dist = arg16 - dist;
            arg1[4] = dist;
        }
    } else {
        return;
    }
    if (arg0 != NULL && *(s32 *)(arg0 + 0x9C) != 0) {
        saved = *(void **)(arg0 + 0x1D4);
        *(void **)(arg0 + 0x1D4) = arg4;
        func_15034728(arg0);
        *(void **)(arg0 + 0x1D4) = saved;
    }
}
extern u8 deferredModelDraws[];

void *func_150356C8(void) {
    u8 count;

    count = deferredModelDrawCount;
    if (count == 0xF) return 0;
    deferredModelDrawCount = count + 1;
    return ((u8)deferredModelDrawCount * 0xC) - 0xC + deferredModelDraws;
}
s32 func_150A6360(void *, void *, f32, f32, f32, f32, f32, f32);
extern s32 renderViews;
extern void *modelInfoTable[];
extern u8 viewFloatMatrices;

s32 func_15035714(s32 arg0, u8 *arg1, u8 *arg2, f32 arg3) {
    f32 temp_fa0;
    f32 temp_ft4;
    f32 temp_ft5;
    f32 var_fv0;
    f32 var_fv1;
    s32 sp28;
    u8 *temp_v0;
    s32 index;
    f32 delta;

    sp28 = renderViews;
    index = arg1[4];
    temp_v0 = modelInfoTable[index];
    var_fv0 = (f32)(u32)*(u16 *)(temp_v0 + 0xE);
    temp_ft4 = var_fv0;
    temp_ft5 = var_fv0;
    temp_ft4 *= *(f32 *)(arg1 + 0x14C);
    temp_ft5 *= *(f32 *)(arg1 + 0x150);
    temp_fa0 = *(f32 *)(arg1 + 0x150) * (f32)*(s16 *)(temp_v0 + 0x10);
    if ((arg0 == 1) || (arg0 == 0)) {
        delta = (*(f32 *)(arg1 + 0x18) + temp_fa0) - arg3;
        var_fv1 = arg3 - delta;
    } else {
        var_fv1 = *(f32 *)(arg1 + 0x18) + temp_fa0;
    }
    if (func_150A6360((void *)sp28, &viewFloatMatrices,
                      *(f32 *)(arg2 + 0x30), var_fv1,
                      *(f32 *)(arg2 + 0x38), temp_ft4, temp_ft5,
                      20000.0f) == 0) {
        return 1;
    }
    return 0;
}
extern u8 actors[];
extern u8 *cameras;
extern u8 drawBufferIndex;
extern u8 D_800C35EA;
extern u16 actorMatrixCount;
extern u16 actorMatrixCapacity;
extern s32 actorMatrixCursor;
extern s32 D_800C3E8C;
extern struct GameCoreNode *coreNodeHead;
s32 func_1502DB20(s32);
s32 func_150AD9A0(s32, s32, s32);
void func_1502D54C(s32, void *);
s32 func_15031070(void *, void *, s32 *, s32 *);
void *func_10003C40(s32, s32, s32, s32);

void func_15035808(s32 arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8, f32 arg9) {
    s32 scaled;
    u8 *entry;
    s32 color[3];
    void *matrix;
    s32 hit[4];
    u8 *node;
    u8 *next;
    s32 size;
    s32 limit;
    f32 dist;
    s32 fade;
    s32 alpha;
    void *buf;
    s16 flag;
    s16 count;

    limit = 1400;
    if ((u8)deferredModelDrawCount == 15) {
        return;
    }
    switch (arg0) {
    case 0:
        if (*(s32 *)(actors + arg1 * 0x32C) != 1) {
            return;
        }
    }
    if (*(void **)((actors + arg1 * 0x32C) + 0x1D4) == NULL) {
        return;
    }
    if (((actors + arg1 * 0x32C)[0x74] & 0xF) == 0xF) {
        return;
    }
    alpha = (actors + arg1 * 0x32C)[7];
    if (alpha == 0) {
        return;
    }
    size = func_1502DB20((actors + arg1 * 0x32C)[4]);
    if ((u32)(actorMatrixCapacity * 64) < (u32)(actorMatrixCursor + size * 64 - D_800C3E8C)) {
        return;
    }
    if (D_800C35EA == 1) {
        limit = 10000;
    }
    dist = func_150AD9A0(*(f32 *)(cameras + 0x2F8) - *(f32 *)((actors + arg1 * 0x32C) + 0x14),
                         *(f32 *)(cameras + 0x2FC) - *(f32 *)((actors + arg1 * 0x32C) + 0x18),
                         *(f32 *)(cameras + 0x300) - *(f32 *)((actors + arg1 * 0x32C) + 0x1C));
    if (dist > limit) {
        return;
    }
    if (dist > limit - 200) {
        fade = (limit - dist) * 256.0f / (limit - 200);
    } else {
        fade = 256;
    }
    if (alpha != 255) {
        fade = fade * alpha >> 8;
    }
    entry = func_150356C8();
    if (entry == NULL) {
        return;
    }
    *(s32 *)entry = actorMatrixCursor;
    func_1502D54C(arg1, color);
    entry[5] = color[0];
    entry[6] = color[1];
    entry[7] = color[2];
    entry[8] = arg1;
    entry[11] = 0;
    entry[9] = (actors + arg1 * 0x32C)[0x3B];
    matrix = *(void **)((actors + arg1 * 0x32C) + 0x1D4);
    buf = *(void **)entry;
    func_15034F30((actors + arg1 * 0x32C), entry, arg0, matrix, buf, size, arg2, arg3, arg4, arg5, arg6,
                  *(f32 *)((actors + arg1 * 0x32C) + 0x14), *(f32 *)((actors + arg1 * 0x32C) + 0x18), *(f32 *)((actors + arg1 * 0x32C) + 0x1C), arg7, arg8, arg9, 0, 0);
    entry[4] = entry[4] * fade >> 8;
    if (func_15035714(arg0, (actors + arg1 * 0x32C), matrix, arg3) != 0) {
        deferredModelDrawCount = (u8)deferredModelDrawCount - 1;
        return;
    }
    actorMatrixCursor = (s32)((f32 *)actorMatrixCursor + size * 16);
    actorMatrixCount += size;
    node = (u8 *)coreNodeHead;
    while (node != NULL) {
        next = *(u8 **)(node + 0x54);
        if (node[0] != (actors + arg1 * 0x32C)[0x3B] || node[3] == 0) {
            node = next;
            continue;
        }
        entry = func_150356C8();
        if (entry == NULL) {
            return;
        }
        entry[5] = color[0];
        entry[6] = color[1];
        entry[7] = color[2];
        entry[8] = arg1;
        entry[11] = 1;
        entry[9] = (actors + arg1 * 0x32C)[0x3B];
        entry[10] = node[6];
        if (func_15031070(node, (actors + arg1 * 0x32C), (s32 *)&matrix, hit) == 0) {
            node = next;
            continue;
        }
        count = 1;
        if (*(u8 **)(node + 0x48) != NULL) {
            count = (*(u8 **)(node + 0x48))[0x3F4];
        }
        if (*(void **)(node + 0x4C + drawBufferIndex * 4) == NULL) {
            *(void **)(node + 0x4C + drawBufferIndex * 4) = func_10003C40(count * 64, 1, 2, 0);
        }
        buf = *(void **)(node + 0x4C + drawBufferIndex * 4);
        *(void **)entry = *(void **)(node + 0x4C + drawBufferIndex * 4);
        scaled = node[3] * (alpha = arg9) >> 8; // FAKE: the embedded assignment puts the (s32)arg9 operand left (multu t2,t5); alpha is dead here
        if (*(s32 *)(node + 0x34) == 0 && *(s32 *)(node + 0x48) == 0) {
            flag = 0;
        } else {
            flag = 1;
        }
        func_15034F30(NULL, entry, arg0, matrix, buf, count, arg2, arg3, arg4, arg5, arg6,
                      *(f32 *)((actors + arg1 * 0x32C) + 0x14), *(f32 *)((actors + arg1 * 0x32C) + 0x18), *(f32 *)((actors + arg1 * 0x32C) + 0x1C), arg7, arg8,
                      scaled, flag, 1);
        entry[4] = entry[4] * fade >> 8;
        node = next;
    }
}
typedef struct Game35D6CCommand { u32 word0, word1; } Game35D6CCommand;
extern u8 D_80082FC0[], D_80083140[];

Gfx *func_15035D6C(Gfx *gdl, u8 *arg1, s32 r, s32 g, s32 b) {
    u8 *entry;
    s32 alpha;
    s32 i;
    s32 j;

    if ((u8)deferredModelDrawCount == 0) {
        return gdl;
    }
    gSPSetGeometryMode(gdl++, 0x200);
    for (i = 0; i < (u8)deferredModelDrawCount; i++) {
        entry = &deferredModelDraws[i * 12];
        if (entry[11] != 1) {
            continue;
        }
        if (arg1[0] != entry[9]) {
            continue;
        }
        if (arg1[6] != entry[10]) {
            continue;
        }
        alpha = (arg1[3] * entry[4]) >> 8;
        gDPPipeSync(gdl++);
        gSPSegment(gdl++, 3, *(u32 *)entry);
        gDPSetEnvColor(gdl++, r, g, b, alpha);
        if (alpha < 255) {
            gSPSegment(gdl++, 8, D_80082FC0);
        } else {
            gSPSegment(gdl++, 8, D_80083140);
        }
        for (j = 0; j < arg1[0x14]; j++) {
            if (!(arg1[0x13] & (1 << j))) {
                gSPDisplayList(gdl++, (*(Gfx ***)(arg1 + 0x24))[j]);
            }
        }
    }
    gSPClearGeometryMode(gdl++, 0x200);
    return gdl;
}

typedef struct Game623D0Entry {
    s32 word;
    u8 field4;
    u8 field5;
    u8 field6;
    u8 field7;
    u8 field8;
    u8 pad9[2];
    u8 fieldB;
} Game623D0Entry;

void *actorEmitModelDisplayLists(void *, s32, void *, s32, s32, s32 *, s32, s32);

void *func_15035FE8(Game35D6CCommand *gfx, void *arg1) {
    Game623D0Entry *entry;
    s32 colors[4];
    s32 i;

    if ((u8)deferredModelDrawCount == 0) {
        return gfx;
    }
    { Game35D6CCommand *g = gfx++; g->word0 = 0xD9FFFFFF; g->word1 = 0x200004; }
    { Game35D6CCommand *g = gfx++; g->word0 = 0xD9EEFFFF; g->word1 = 0; }
    { Game35D6CCommand *g = gfx++; g->word0 = 0xE2001E01; g->word1 = 0; }
    for (i = 0; i < (u8)deferredModelDrawCount; i++) {
        entry = &((Game623D0Entry *)deferredModelDraws)[i];
        if (entry->fieldB != 0) {
            continue;
        }
        colors[0] = entry->field5;
        colors[1] = entry->field6;
        colors[2] = entry->field7;
        colors[3] = 0xFF;
        gfx = actorEmitModelDisplayLists(gfx, entry->field8, arg1, entry->word, entry->field4, colors, 0, 1);
    }
    return gfx;
}
typedef struct Game623D0Actor {
    s32 active;
    u8 pad4;
    u8 kind;
    u8 pad6[0xE];
    f32 x;
    f32 y;
    f32 z;
    u8 pad20[8];
    f32 speed;
    u8 pad2C[0xEC];
    f32 surface;
    u8 pad11C[0x64];
    f32 floor;
} Game623D0Actor;

void func_15035808(s32, s32, f32, f32, f32, f32, f32, f32, f32, f32);
void func_1507C3E0(void *, s16 *, s16 *, s16 *);

void func_15036148(void) {
    Game623D0Actor *actor;
    s16 height;
    s16 output1;
    s16 output2;
    s32 index;

    if (!(*(s32 *)(cameras + 0x5F0) & 1)) {
        for (index = 0; index != 25; index++) {
            actor = (Game623D0Actor *)(actors + index * 0x32C);
            if (actor->active != 0 && (actor->kind == 0 || actor->kind == 1)) {
                if (actor->surface != -10000.0f && actor->surface < actor->y &&
                    actor->floor < actor->surface && actor->speed > 5.0f) {
                    func_1507C3E0(actor, &height, &output1, &output2);
                    if ((f32)height < actor->surface - actor->floor) {
                        func_15035808(1, index, actor->x, actor->surface,
                                       actor->z, 0.0f, 0.0f, 100.0f,
                                       150.0f, 127.0f);
                    }
                }
            }
        }
    }
}
