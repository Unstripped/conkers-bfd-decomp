// func_15154D80 (src/game/game_182140.c): stage 6: full=0 text=0 reloc=0 shape=0; MATCHED in D9V copy (fdiff TEXT OK, --reloc-ok RELOC-EQUIV OK) with 1 FAKE (dead height-load if in the t-flip block breaks a 0.75 adjsave tie between the width/height u16 load CSEs, a2/a1); xl/yl/xh/yh statements before the texture sizes put uopt's 20-load cut after textureWidth (Q0556); Base 059c0945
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
extern u8 D_800C35EA;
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
    if ((node->flags & 0x40) && (D_800C35EA == 1)) {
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
