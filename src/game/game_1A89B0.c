#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_record.h"

/*
 * Reviewed source unit: src/game/game_1A89B0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_sorted_record_object_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - recordBillboardsBuild
 * - func_1517D7B0
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

extern s16 D_800DD470[];
extern void *cameras;
extern u8 billboardQueueCount;
extern u8 D_80095CE1[];
extern u8 billboardAnimationTimer;
extern s32 scratchBuffer;
extern s32 D_800DD478[];
extern s32 D_800DDA90;
extern s32 billboardQuadsDrawn;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u8 frame;
    u8 pad7;
    s16 halfWidth;
    s16 halfHeight;
    f32 yawDegrees;
} Game1A89B0Record;


extern Game1A89B0Record billboardQueue[];

void func_10004074(s32);
void func_10006240(s32, s32, s32);
s32 func_151EF610();
s32 billboardQuadDraw(Gfx *, s16, s16, s16, f32, s32, s32, u8, u8, s32);
void billboardQueuePush(s16, s16, s16, f32, s32, s32, u8);

s32 func_1517B500(Game36680Record *arg0, Game36680Record *arg1, s32 *arg2, s16 arg3) {
    s32 diff;
    s32 limit;
    s32 rand1;

    *arg2 = (*arg2 * 3) / 2;
    limit = D_80095CE1[arg0->resource * 10] << 8;
    if (*arg2 >= limit) {
        *arg2 -= limit;
    }
    arg1->x = arg0->x;
    arg1->y = arg0->y;
    arg1->z = arg0->z;
    diff = 0x29 - arg0->scaleY;
    if (diff == 0) {
        arg0->scaleY = (arg0->scaleY - (func_151EF610() % 8)) + 4;
    } else if (diff < 0) {
        rand1 = func_151EF610();
        arg0->scaleY = ((arg0->scaleY - ((func_151EF610() % -diff) >> 1)) - (rand1 % 8)) + 4;
    } else {
        rand1 = func_151EF610();
        arg0->scaleY += ((func_151EF610() % diff) >> 1) + (rand1 % 8) - 4;
    }
    arg1->x = arg0->x;
    arg1->y = arg0->y;
    arg1->z = arg0->z;
    return 0;
}
s32 func_1517B6E8(Game36680Record *arg0, Game36680Record *arg1, s32 *arg2, u8 *arg3) {
    s32 value;

    if (*arg2 >= 0x600) {
        arg1->y = (arg0->y + (*arg2 >> 6)) - 0x18;
        arg1->x = (arg0->x + (*arg2 >> 8)) - 6;
        value = ((*arg3 << 7) / ((*arg2 >> 6) - 0x17)) >> 4;
        if (value < *arg3) {
            *arg3 = value;
        }
        *arg2 = 0x600;
    } else {
        arg1->x = arg0->x;
        arg1->y = arg0->y;
    }
    arg1->z = arg0->z;
    return 0;
}
s32 func_1517B7A8(Game36680Record *record, Game36680Record *out, s32 *timer, s32 unused) {
    s32 time;

    time = *timer;
    if (time >= 0x300) {
        if (time >= 0x501) {
            *timer = time - 0x200;
        } else {
            *timer = 0x300;
        }
    }
    out->x = record->x;
    out->y = record->y;
    out->z = record->z;
    return 0;
}
s32 func_1517B7F8(Game36680Record *record, Game36680Record *out, s32 *timer, s32 unused) {
    s32 offset;
    s32 time;

    time = *timer;
    if (time >= 0xD00) {
        return 1;
    }
    offset = time - 0x600;
    if (time >= 0x100) {
        offset = 0x190000 - (offset * offset);
        out->y = record->y + (offset / 7680);
        time = *timer;
        if (time >= 0x200) {
            if (time >= 0xA01) {
                *timer = time - 0x800;
            } else {
                *timer = 0x200;
            }
        }
    } else {
        out->y = record->y;
    }
    out->x = record->x;
    out->z = record->z;
    return 0;
}
extern s32 recordSortAxis;

void recordTableSort(s32 first, s32 last) {
    s32 left;
    s32 right;
    s32 pivot;

    left = first;
    if (first < last) {
        right = last;
        while (1) {
            if (recordSortAxis == 0) {
                pivot = recordTable[last].x;
                while (recordTable[left].x < pivot && left < last) left++;
                while (pivot < recordTable[right].x && first < right) right--;
            } else {
                pivot = recordTable[last].z;
                while (recordTable[left].z < pivot && left < last) left++;
                while (pivot < recordTable[right].z && first < right) right--;
            }
            if (left < right) {
                {
                    Game36680Record swap = recordTable[left];
                    recordTable[left] = recordTable[right];
                    recordTable[right] = swap;
                }
                left++;
                right--;
            } else {
                break;
            }
        }
        {
            Game36680Record pivotSwap = recordTable[left];
            recordTable[left] = recordTable[last];
            recordTable[last] = pivotSwap;
            recordTableSort(first, left - 1);
            recordTableSort(left + 1, last);
        }
    }
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_1A89B0/recordBillboardsBuild.s")
void func_1517CFC4(void) {
    s32 i;

    for (i = 0; i < 15; i++) {
        if ((&D_800DDA90)[i * 4 + 2] != 0) {
            if (D_800DD478[i * 0x1A] != 0) {
                func_10006240((&D_800DDA90)[i * 4 + 2], D_800DD478[i * 0x1A], scratchBuffer);
                func_10004074((&D_800DDA90)[i * 4 + 2]);
            }
            (&D_800DDA90)[i * 4 + 2] = 0;
        }
    }
}
extern Vtx *billboardVertexBuffers[];
extern u8 drawBufferIndex;
extern u32 billboardQuadLimit;
extern Gfx billboardSetupList[];
extern f32 D_800A7248;
f32 func_15047C00(f32);
f32 func_15047D60(f32);
s32 billboardQuadDraw(Gfx *gdl, s16 x, s16 y, s16 z, f32 angle, s32 radius, s32 height, u8 width, u8 texHeight, s32 texture) {
    s32 count = billboardQuadsDrawn;
    s16 dx;
    s16 dz;
    Vtx *v = &billboardVertexBuffers[drawBufferIndex][count * 4];

    if (billboardQuadsDrawn >= billboardQuadLimit) {
        return (s32)gdl;
    }
    gSPDisplayList(gdl++, billboardSetupList);
    gDPSetCombineLERP(gdl++, 0, 0, 0, TEXEL0, 0, 0, 0, TEXEL1, 0, 0, 0, COMBINED, 0, 0, 0, COMBINED);
    gSPClearGeometryMode(gdl++, G_CULL_BACK);
    gDPSetOtherMode(gdl++, 0x182C3F, 0x0C184B50);
    angle *= D_800A7248;
    dx = func_15047C00(angle) * radius;
    dz = func_15047D60(angle) * radius;
    v[0].v.ob[0] = v[3].v.ob[0] = x + dx;
    v[1].v.ob[1] = y;
    v[0].v.ob[1] = v[1].v.ob[1];
    v[0].v.ob[2] = v[3].v.ob[2] = z - dz;
    v[1].v.ob[0] = v[2].v.ob[0] = x - dx;
    v[2].v.ob[1] = v[3].v.ob[1] = y + height + height;
    v[1].v.ob[2] = v[2].v.ob[2] = z + dz;
    v[1].v.tc[0] = v[2].v.tc[0] = (width << 5) - 1;
    v[2].v.tc[1] = v[3].v.tc[1] = (texHeight << 5) - 1;
    gSPVertex(gdl++, &billboardVertexBuffers[drawBufferIndex][count * 4], 4, 0);
    gDPLoadTextureBlock(gdl++, texture, G_IM_FMT_RGBA, G_IM_SIZ_16b, width, (texHeight * 5 + 3) >> 2, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
    gDPSetTile(gdl++, G_IM_FMT_I, G_IM_SIZ_4b, ((width >> 1) + 7) >> 3, (width * texHeight) >> 2, 1, 0, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);
    gDPSetTileSize(gdl++, 1, 0, 0, (width - 1) << G_TEXTURE_IMAGE_FRAC, (texHeight - 1) << G_TEXTURE_IMAGE_FRAC);
    billboardVertexBuffers[drawBufferIndex][count * 4 + 3].v.flag = 0;
    billboardVertexBuffers[drawBufferIndex][count * 4].v.flag = billboardVertexBuffers[drawBufferIndex][count * 4 + 1].v.flag = billboardVertexBuffers[drawBufferIndex][count * 4 + 2].v.flag = billboardVertexBuffers[drawBufferIndex][count * 4 + 3].v.flag;
    gSP1Triangle(gdl++, 0, 2, 1, 0);
    gSP1Triangle(gdl++, 0, 3, 2, 0);
    gSPSetGeometryMode(gdl++, G_SHADING_SMOOTH);
    billboardQuadsDrawn++;
    return (s32)gdl;
}
void billboardQueuePush(s16 x, s16 y, s16 z, f32 yawDegrees, s32 halfWidth, s32 halfHeight, u8 frame) {
    s32 index;

    index = billboardQueueCount;
    if (index < 3) {
        billboardQueue[index].x = x;
        billboardQueue[index].y = y;
        billboardQueue[index].z = z;
        billboardQueue[index].yawDegrees = yawDegrees;
        billboardQueue[index].halfWidth = halfWidth;
        billboardQueue[index].halfHeight = halfHeight;
        billboardQueue[index].frame = frame;
        billboardQueueCount = index + 1;
    }
}
void billboardQueuePushForCamera(s16 x, s16 y, s16 z, s32 camera, s32 halfWidth, s32 halfHeight) {
    billboardQueuePush(
        x,
        y,
        z,
        *(f32 *)((u8 *)cameras + (camera * 0x9A0) + 0x380),
        halfWidth,
        halfHeight,
        billboardAnimationTimer >> 3);
}
s32 billboardQueueFlush(s32 gdl, s32 textures) {
    s32 saved;
    s32 timer;

    saved = billboardQuadsDrawn;
    billboardAnimationTimer += 5;
    timer = billboardAnimationTimer;
    if (timer >= 200) {
        billboardAnimationTimer = timer - 200;
    }
    while (billboardQueueCount != 0) {
        billboardQueueCount--;
        if (textures != 0) {
            gdl = billboardQuadDraw((Gfx *)gdl, billboardQueue[billboardQueueCount].x, billboardQueue[billboardQueueCount].y,
                                    billboardQueue[billboardQueueCount].z, billboardQueue[billboardQueueCount].yawDegrees,
                                    (u16)billboardQueue[billboardQueueCount].halfWidth, (u16)billboardQueue[billboardQueueCount].halfHeight, 0x10,
                                    0x20, ((billboardQueue[billboardQueueCount].frame * 0x280) << 1) + textures);
        }
    }
    billboardQuadsDrawn = saved;
    return gdl;
}
extern s32 D_800DDD24;
extern s32 recordCount;
Gfx *viewPrimEnvColorEmit(Gfx *, s32, s32, s32);
#define D9T_VERTS ((Vtx *)((s32 *)billboardVertexBuffers)[drawBufferIndex])

void func_1517D7B0(Gfx **gdlp, s32 pass) {
    s32 pad;
    u32 base;
    u32 j;
    u32 i;
    u32 count;
    u32 remaining;
    s32 mask;
    s32 currentTexture;
    s16 width;
    s16 height;

    currentTexture = 0xFFFF;
    if (D9T_VERTS == NULL) {
        return;
    }
    *gdlp = (Gfx *)billboardQueueFlush((s32)*gdlp, D_800DDD24);
    if (recordCount == 0) {
        return;
    }
    j = 0;
    if (billboardQuadsDrawn == 0) {
        return;
    }
    gSPDisplayList((*gdlp)++, billboardSetupList);
    *gdlp = viewPrimEnvColorEmit(*gdlp, 0xFF, 0xFF, 0);
    base = 0;
    while (base < billboardQuadsDrawn) {
        mask = 0;
        remaining = billboardQuadsDrawn - base;
        if (remaining >= 5) {
            count = 16;
        } else {
            count = remaining * 4;
        }
        for (i = 0; i < count; i += 4) {
            if (pass != D9T_VERTS[base * 4 + i + 1].v.flag) {
                mask |= 1 << i;
            }
        }
        if (mask != 0x1111) {
            gSPVertex((*gdlp)++, &D9T_VERTS[base * 4], count, 0);
            for (i = 0; i < count; i += 4) {
                while (j < count && (currentTexture != D9T_VERTS[base * 4 + j].v.flag || ((1 << j) & mask))) {
                    j += 4;
                }
                if (j >= count && mask != 0x1111) {
                    j = 0;
                    while ((1 << j) & mask) {
                        j += 4;
                    }
                    if (currentTexture != D9T_VERTS[base * 4 + j].v.flag && j < count) {
                        currentTexture = D9T_VERTS[base * 4 + j].v.flag;
                        width = (D9T_VERTS[base * 4 + j + 2].v.tc[0] + 1) >> 5;
                        height = (D9T_VERTS[base * 4 + j + 2].v.tc[1] + 1) >> 5;
                        gDPLoadTextureBlock((*gdlp)++, D_800DD478[currentTexture], G_IM_FMT_RGBA, G_IM_SIZ_16b, width,
                                            (height * 5 + 3) >> 2, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK,
                                            G_TX_NOLOD, G_TX_NOLOD);
                        gDPSetTile((*gdlp)++, G_IM_FMT_I, G_IM_SIZ_4b, ((width >> 1) + 7) >> 3, (width * height) >> 2, 1, 0,
                                   G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);
                        gDPSetTileSize((*gdlp)++, 1, 0, 0, (width - 1) << G_TEXTURE_IMAGE_FRAC,
                                       (height - 1) << G_TEXTURE_IMAGE_FRAC);
                    }
                }
                if (j < count && !((1 << j) & mask)) {
                    D9T_VERTS[base * 4 + j + 3].v.flag = 0;
                    D9T_VERTS[base * 4 + j].v.flag = D9T_VERTS[base * 4 + j + 1].v.flag =
                        D9T_VERTS[base * 4 + j + 2].v.flag = D9T_VERTS[base * 4 + j + 3].v.flag;
                    gSP1Triangle((*gdlp)++, j, j + 2, j + 1, 0);
                    gSP1Triangle((*gdlp)++, j, j + 3, j + 2, 0);
                    mask |= 1 << j;
                }
            }
        }
        base += 4;
    }
    gSPSetGeometryMode((*gdlp)++, G_SHADING_SMOOTH);
    gDPPipeSync((*gdlp)++);
}
typedef struct Game1A89B0ActiveRecord {
    s32 data0, data4, data8;
    u8 active;
    u8 padD[3];
} Game1A89B0ActiveRecord;
typedef struct Game1A89B0StateSlot {
    s32 active;
    u8 pad4[0x64];
} Game1A89B0StateSlot;
void recordBillboardsBuild(s32, s32, s32, s32, f32, s32, s32, s32);
extern u8 actors[];

void func_1517DE5C(void) {
    s32 i;

    if (recordCount != 0) {
        for (i = 0; i < 15; i++) {
            ((Game1A89B0ActiveRecord *)&D_800DDA90)[i].active = 0;
        }
        recordBillboardsBuild((s32)*(f32 *)(actors + 0x14),
            (s32)*(f32 *)(actors + 0x18),
            (s32)*(f32 *)(actors + 0x1C), 1500,
            *(f32 *)((u8 *)cameras + 0x380),
            (s32)*(f32 *)((u8 *)cameras + 0x2F8),
            (s32)*(f32 *)((u8 *)cameras + 0x2FC),
            (s32)*(f32 *)((u8 *)cameras + 0x300));
        for (i = 0; i < 15; i++) {
            if (((Game1A89B0StateSlot *)D_800DD478)[i].active != 0 && ((Game1A89B0ActiveRecord *)&D_800DDA90)[i].active == 0) {
                ((Game1A89B0StateSlot *)D_800DD478)[i].active = 0;
                ((Game1A89B0ActiveRecord *)&D_800DDA90)[i].data8 = 0;
            }
        }
    }
}
void func_1517E05C(s32 x, s32 y, s32 z) {
    D_800DD470[0] = x;
    D_800DD470[1] = y;
    D_800DD470[2] = z;
}
