#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_182140.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_emission_descriptor_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_15154D80
 * - func_151555AC
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef s32 (*Game182140Callback)(u8 *, s8);

extern Game182140Callback D_8008ACC8[];
extern s32 frameTicks;

void func_15154C90(u8 *arg0) {
    s32 index;
    s8 should_free;

    should_free = 0;
    if (*(u16 *)(arg0 + 0x24) & 1) {
        *(s16 *)(arg0 + 0x22) = *(s16 *)(arg0 + 0x22) - frameTicks;
        if (*(s16 *)(arg0 + 0x22) < 0) {
            should_free = 1;
        }
    }

    index = arg0[0x68] & 0xF;
    if ((index != 0) && (should_free == 0)) {
        if (D_8008ACC8[index](arg0, should_free) == 0) {
            should_free = 1;
        }
    }

    if (*(u16 *)(arg0 + 0x24) & 8) {
        s32 a;

        a = *(s16 *)(arg0 + 0x22);
        if (a < *(s16 *)(arg0 + 0x26)) {
            if ((s16)(*(s16 *)(arg0 + 0x22) * *(s16 *)(arg0 + 0x28)) < arg0[0x2E]) {
                arg0[0x2E] = (s16)(*(s16 *)(arg0 + 0x22) * *(s16 *)(arg0 + 0x28));
            }
        }
    }

    if (should_free != 0) {
        effectNodeDestroy(arg0);
    }
}
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_render_view.h"

typedef struct D9VEffectRect {
    u8 pad0[0x10];
    f32 x;
    f32 y;
    f32 halfWidth;
    f32 halfHeight;
    u8 texture;
    u8 pad21[3];
    u16 flags;
    u8 pad26[5];
    u8 color0[4];
    u8 color1[4];
    u8 intensity;
    s32 state;
    s32 geometrySet;
    s32 geometryClear;
    s32 preset;
    u8 pad44[3];
    u8 combine;
    s32 otherMode48;
    s32 otherMode4C;
    s8 primMode;
    s8 envMode;
    u8 pad52[2];
    u8 player;
    u8 pad55[3];
    f32 stretchS;
    f32 stretchT;
    f32 offsetS;
    f32 offsetT;
} D9VEffectRect;

typedef struct D9VTextureInfo {
    u8 pad0[6];
    u16 width;
    u16 height;
    u8 padA[2];
} D9VTextureInfo;

extern s32 renderPlayerIndex;
extern u8 cutsceneState;
extern D9VTextureInfo effectTextureDescriptors[];
extern s32 renderModePresets[][2];
extern s32 textureLutMode;
s32 func_15181CC8(s32);
s32 screenFadeAlpha(s32);
Gfx *effectGfxSetGeometryMode(Gfx *, s32, s32);
Gfx *effectGfxSetEnvColor(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *effectGfxSetPrimColor(Gfx *, s32, s32, s32, s32, s32, s32, u8 *);
s32 effectGfxSetTexture(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
Gfx *effectGfxSetCombine(Gfx *, u8, u8 *);
Gfx *effectGfxSetOtherMode(Gfx *, s32, s32, u8 *);
void effectResolvePrimColor(s16 *, s16 *, s16 *, s16 *, u8, u8, u8, s32, u8, u8, u8, u8, u8, u8);
void effectResolveEnvColor(s16 *, s16 *, s16 *, s16 *, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8);

Gfx *func_15154D80(Gfx *gfx, D9VEffectRect *node, s16 player) {
    s32 pad;
    u8 sync;
    f32 centerX, centerY, halfWidth;
    f32 xl, yl, xh, yh;
    f32 scaleS, scaleT;
    s32 s, t;
    f32 halfHeight, textureWidth, textureHeight;
    s32 dsdx, dtdy;
    s16 primR, primG, primB, primA;
    s16 envR, envG, envB, envA;
    GameRenderView *view;

    sync = 1;
    view = &renderViews[renderPlayerIndex];
    if ((node->flags & 0x10) && (player != node->player)) {
        return gfx;
    }
    if ((node->flags & 0x40) && (cutsceneState == 1)) {
        return gfx;
    }
    if (node->flags & (1 << (player + 11))) {
        if ((func_15181CC8(player) == 0) || (screenFadeAlpha(player) > 200)) {
            return gfx;
        }
    }
    if (node->texture != 0xFF) {
        gfx = (Gfx *)effectGfxSetTexture((s32)gfx, (s32)&effectTextureDescriptors[node->texture], 0,
            (node->flags & 0x200) ? 0 : 2, 0, 0, node->texture, 0, 0, &sync, (node->flags & 0x400) ? 0x3E : 3);
    }
    gfx = effectGfxSetGeometryMode(gfx, node->geometrySet, node->geometryClear);
    effectResolvePrimColor(&primR, &primG, &primB, &primA, node->color1[0], node->color1[1], node->color1[2],
        node->color1[3], node->color0[0], node->color0[1], node->color0[2], node->color0[3], node->intensity,
        node->primMode);
    effectResolveEnvColor(&envR, &envG, &envB, &envA, node->color1[0], node->color1[1], node->color1[2],
        node->color1[3], node->color0[0], node->color0[1], node->color0[2], node->color0[3], node->intensity,
        node->envMode);
    gfx = effectGfxSetEnvColor(gfx, envR, envG, envB, envA, &sync);
    gfx = effectGfxSetPrimColor(gfx, 0, 0, primR, primG, primB, primA, &sync);
    gfx = effectGfxSetCombine(gfx, node->combine, &sync);
    gfx = effectGfxSetOtherMode(gfx, node->state | textureLutMode | 0x2000 | 0xC00 | node->otherMode48 | node->otherMode4C,
        renderModePresets[node->preset][0] | renderModePresets[node->preset][1], &sync);
    centerX = view->center_x + node->x * view->relativeWidth;
    centerY = view->center_y + node->y * view->relativeHeight;
    halfWidth = node->halfWidth * view->relativeWidth;
    halfHeight = node->halfHeight * view->relativeHeight;
    xl = (centerX - halfWidth) * 4.0f;
    yl = (centerY - halfHeight) * 4.0f;
    xh = (centerX + halfWidth) * 4.0f;
    yh = (centerY + halfHeight) * 4.0f;
    textureWidth = (u32)effectTextureDescriptors[node->texture].width;
    textureHeight = (u32)effectTextureDescriptors[node->texture].height;
    scaleS = xh - xl + 1.0f;
    scaleT = yh - yl + 1.0f;
    if (node->flags & 0x80) {
        scaleS *= node->stretchS;
        scaleT *= node->stretchT;
    }
    if (scaleS != 0.0f) {
        dsdx = 4096.0f * textureWidth / scaleS;
    } else {
        dsdx = 0;
    }
    if (scaleT != 0.0f) {
        dtdy = 4096.0f * textureHeight / scaleT;
    } else {
        dtdy = 0;
    }
    s = 0;
    t = 0;
    if (node->flags & 2) {
        s = (effectTextureDescriptors[node->texture].width - 1) << 5;
        dsdx = -dsdx & 0xFFFF;
    }
    if (node->flags & 4) {
        t = (effectTextureDescriptors[node->texture].height - 1) << 5;
        if (effectTextureDescriptors[node->texture].height) {} // FAKE: height load colours before width
        dtdy = -dtdy & 0xFFFF;
    }
    if (node->flags & 0x100) {
        s += node->offsetS;
        t += node->offsetT;
    }
    gSPScisTextureRectangle(gfx++, (s32)xl, (s32)yl, (s32)xh, (s32)yh, 0, s, t, dsdx, dtdy);
    return gfx;
}
void *func_10022EC0(void *, const void *, u32);
s32 func_151555AC(f32 *, f32 *, s32 *, s32);

void *func_1515548C(void *arg0, u8 arg1, s32 arg2, s32 arg3, s32 arg4,
                    u8 arg5, s32 arg6) {
    struct { f32 position[2]; void *result; } locals;
    s32 kind;

    if ((arg2 != 0) && (arg3 > 0)) {
        locals.position[0] = *(f32 *)((u8 *)arg0 + 8);
        locals.position[1] = *(f32 *)((u8 *)arg0 + 0xC);
        if (func_151555AC(arg0, locals.position, (s32 *)arg2, arg3) != 0) {
            return 0;
        }
    }
    if (*(u16 *)((u8 *)arg0 + 0x14) & 0x20) {
        kind = 0x57;
    } else {
        kind = 0x5D;
    }
    locals.result = func_15167A68(kind, arg6, arg4 + 0x70, 1, arg5, 1);
    if (locals.result == 0) {
        return 0;
    }
    func_10022EC0((u8 *)locals.result + 0x10, arg0, 0x58);
    arg0 = locals.result;
    if (1) {
    }
    *(u8 *)((u8 *)arg0 + 0x68) = 0;
    *(u8 *)((u8 *)arg0 + 0x68) |= arg1;
    return arg0;
}
extern void (*D_8008AD04[])(void *, s32, u8);

void func_15155564(void *arg0, s32 arg1, u8 arg2) {
    void (*temp_v0)(void *, s32, u8);

    temp_v0 = D_8008AD04[*(u8 *)((u8 *)arg0 + 0x2A)];
    if (temp_v0 != 0) {
        temp_v0(arg0, arg1, arg2);
    }
}
typedef struct Game1555Pair {
    s32 entries[2];
} Game1555Pair;

extern Game1555Pair D_800A6030;
extern u8 effectListHeads[];
extern u8 effectTraversalDepth[];

typedef struct Game182140Region {
    u8 pad0[0x8];
    struct Game182140Region *next;
    u8 padC[0x10 - 0xC];
    f32 x;
    f32 y;
    f32 halfWidth;
    f32 halfHeight;
    u8 pad20[0x2A - 0x20];
    u8 id;
} Game182140Region;

s32 func_151555AC(f32 *pos, f32 *size, s32 *ids, s32 count) {
    s32 i;
    Game1555Pair pair;
    u8 j;
    Game182140Region *region;
    Game182140Region *next;
    s32 found;
    s32 n;

    for (i = 0; i < 2; i++) {
        pair = D_800A6030;
        for (j = 0; j < 2; j++) {
            region = ((Game182140Region **)(effectListHeads + i * 0x1A0))[pair.entries[j]];
            while (region != NULL) {
                next = region->next;
                n = count;
                found = FALSE;
                while (n > 0 && !found) {
                    if (region->id == ids[n - 1]) {
                        found = TRUE;
                    } else {
                        n--;
                    }
                }
                if (found) {
                    f32 xr;
                    f32 yr;

                    xr = region->halfWidth + ((Vec3f *)size)->x;
                    yr = region->halfHeight + ((Vec3f *)size)->y;
                    if (pos[0] - xr <= region->x && region->x <= pos[0] + xr && pos[1] - yr <= region->y &&
                        region->y <= pos[1] + yr) {
                        return TRUE;
                    }
                }
                region = next;
            }
        }
    }
    return FALSE;
}
typedef struct {
    s32 field_0;
    s32 field_4;
} Game182140Pair;

void effectBroadcastMessage(Game182140Pair *, s32, s32, u8);
extern Game182140Pair D_800A6038;

void func_1515572C(s32 arg0, u8 arg1) {
    Game182140Pair sp18;

    sp18 = D_800A6038;
    effectBroadcastMessage(&sp18, 2, arg0, arg1);
}
