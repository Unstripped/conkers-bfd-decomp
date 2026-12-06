// func_150417AC (src/game/game_6EA90.c): stage 3: full=915 text=882 reloc=56 shape=356; D11M diagnosis (C unchanged from D11I): 1090 vs 1099 insns, frame 0x1C8 vs 0x1B8; named homes match relative to the frame top (target 248..439 = draft 264..455); below them the target has 22 unreferenced block-home words (160..247) + temps 156/152/148/144/140 and 108 (0x6C packed dsdx/dtdy), the draft 27 block words + temps 152..136: 5 block-scoped locals too many (gSPScisTextureRectangle = 3 _g + MAX/MIN ternaries, s32 overflow, 3 PrimColor/3 PipeSync/3 DisplayList blocks). Target also keeps r/g/b narrowed in s3/s4/s5 (andi) with origR/G/B stored as words at 0x14C/0x148/0x144, text in s1 until the preheader (text+i IV spilled to 0x90, i memory-resident at 0x168), DL addresses D_800859A0/D_800873D0/D_80087408 PRE-hoisted before func_150415E0 and spilled to 0x8C/0x98/0x94. Lever: D_800CBD59/5A/5B are referenced as D_800CBD58+1..+3 in the target (not in undefined_syms). Next: remove block-scoped words one macro at a time (whole-file fdiff), then the r/g/b register set.
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_render_view.h"
f32 func_15047C00(f32);
s32 func_15042C40(u8);
Gfx *spriteLoadTexture(Gfx *, void *, s32, void *, s32, s32, s32, s32, s32);
Gfx *spriteDrawScreen(Gfx *, void *, f32, f32);
extern f32 D_800380A0;
extern f32 D_800380A4;
extern s32 glyphMetricTables;
extern u8 *glyphBitmaps[];
extern s32 renderPlayerIndex;
extern s32 frameTicks;
extern u16 D_800CBD4E;
extern u8 D_800CBD50;
extern u8 D_800CBD57;
extern u8 D_800CBD58;
extern u8 D_800CBD59;
extern u8 D_800CBD5A;
extern u8 D_800CBD5B;
extern u8 D_800CBD5C;
extern u8 D_800CBD5D;
extern u8 D_800CBD5E;
extern s8 D_800D2DAB;
extern s32 renderModePresets[][2];
extern s32 spriteTextureAddress;
extern u8 drawBufferIndex;
extern Gfx *gfxListBuffers[];
extern s32 gfxListCommandLimit;
extern u8 D_800859A0[];
extern u8 D_800873D0[];
extern u8 D_80087408[];
extern u8 D_800915DC[];
extern u8 D_800915EC[];
extern u8 D_800915FC[];
extern u8 D_8009160C[];
extern u8 D_8009161C[];
extern u8 D_8009162C[];
extern u8 D_8009163C[];
extern u8 D_8009164C[];
extern u8 D_8009165C[];
extern u8 D_80091690[];
extern u8 D_800916AC[];
extern u8 D_800916C8[];
extern u8 D_800916E4[];
extern u8 D_80091700[];
extern u8 D_80091710[];
extern u8 D_80091720[];
extern u8 D_80091730[];
extern u8 D_80091740[];
extern u8 D_80091750[];
extern u8 D_80091764[];
extern f32 D_80098B10;
extern f32 D_80098B80;

typedef struct D11ISprite {
    s16 position[3];
    s16 scaleX;
    s16 scaleY;
    u8 alpha;
    u8 scrollSpeed;
    u8 scroll;
    u8 flip;
    u8 pad0E[2];
    void *texture;
} D11ISprite;

typedef struct D11IGlyphMetrics {
    u8 width;
    u8 height;
    u8 offsetX;
    u8 offsetY;
} D11IGlyphMetrics;

#define D11I_GLYPH(font, glyph) (((D11IGlyphMetrics **)&glyphMetricTables)[font][glyph])

Gfx *func_150417AC(Gfx *gfx, f32 x, f32 y, u8 *text, u8 r, u8 g, u8 b, u8 a, f32 scaleX, f32 scaleY, s32 len) {
    u8 glyph;
    void *texture;
    D11ISprite sprite;
    s32 frame;
    f32 sx;
    f32 sy;
    f32 bob;
    s32 width;
    s32 height;
    s32 prevWidth;
    s32 prevHeight;
    f32 lift;
    GameRenderView *view;
    s32 iy;
    f32 left;
    s32 i;
    s32 sxi;
    s32 syi;
    s32 dsdx;
    s32 dtdy;
    s32 pad1;
    s32 pad2;
    s32 origR;
    s32 origG;
    s32 origB;
    u8 pad3;
    u8 pad4;
    u8 pad5;
    u8 origA;
    u8 phase;
    f32 wave;
    f32 flash;
    s32 font;
    s32 draw;
    s32 pad6;
    s32 pad7;
    Gfx *gfxStart;
    s32 pad8[5];
    f32 yOffset;
    s32 textured;
    f32 scale;
    f32 dx;
    f32 dy;

    if (text == NULL) {
        return gfx;
    }
    view = &renderViews[renderPlayerIndex];
    scaleX = scaleX * view->relativeWidth * D_800380A0;
    scaleY = scaleY * view->relativeHeight * D_800380A4;
    prevWidth = -1;
    prevHeight = -1;
    width = 0;
    i = 0;
    gDPPipeSync(gfx++);
    gDPSetPrimColor(gfx++, 1, 0, r, g, b, a);
    D_800CBD57 = r;
    D_800CBD58 = g;
    D_800CBD59 = b;
    D_800CBD5A = a;
    D_800CBD5B = 0;
    D_800CBD5D = 0;
    origA = a;
    origR = r;
    origG = g;
    origB = b;
    phase = 0;
    D_800CBD5E += frameTicks * 6;
    glyph = 0;
    flash = 0.0f;
    for (; i < len; i++) {
        gfxStart = gfx;
        if (D_800CBD57 != r || D_800CBD58 != g || D_800CBD59 != b || D_800CBD5A != origA) {
            D_800CBD57 = r;
            D_800CBD58 = g;
            D_800CBD59 = b;
            D_800CBD5A = origA;
            a = origA;
            gDPSetPrimColor(gfx++, 1, 0, D_800CBD57, D_800CBD58, D_800CBD59, D_800CBD5A);
        }
        if (D_800CBD5B != 0) {
            a = (f32)(D_800CBD5A - 0x7F) * flash + 127.0f;
            if (D_800CBD5A < a) {
                a = D_800CBD5A;
            }
            gDPSetPrimColor(gfx++, 1, 0, D_800CBD57, D_800CBD58, D_800CBD59, a);
        }
        if (D_800CBD5D != 0) {
            wave = (func_15047C00((f32)((D_800CBD5E + phase) & 0xFF) * D_80098B10) + 1.0f) * 1.5f;
            phase += 0x4E;
        }
        if (text[i] == 0xBC) {
            D_800CBD50 = 0xFF;
        } else {
            font = 0;
            glyph = func_15042C40(text[i]);
            if (glyph >= 0xA1) {
                D_800CBD50 = glyph;
            } else {
                D_800CBD50 = 0xFF;
            }
        }
        switch (D_800CBD50) {
            case 0xA1:
                D_800CBD5B = 0;
                r = origR;
                g = origG;
                b = origB;
                D_800CBD5D = 0;
                break;
            case 0xA2:
                r = 0xFF;
                g = 0;
                b = 0;
                break;
            case 0xA3:
                r = 0;
                g = 0xFF;
                b = 0;
                break;
            case 0xA4:
                r = 0;
                g = 0;
                b = 0xFF;
                break;
            case 0xA5:
                r = 0xFF;
                g = 0xFF;
                b = 0;
                break;
            case 0xA6:
                D_800CBD5B = 1;
                D_800CBD5C += frameTicks * 8;
                flash = (func_15047C00(D_800CBD5C * D_80098B80) + 1.0f) * 0.5f;
                break;
            case 0xA7:
                D_800CBD5D = 1;
                break;
            case 0xA8:
                texture = D_800915DC;
                frame = 0;
                break;
            case 0xA9:
                texture = D_800915EC;
                frame = 0;
                break;
            case 0xAE:
                texture = D_800915FC;
                frame = 0;
                break;
            case 0xAF:
                texture = D_8009160C;
                frame = 0;
                break;
            case 0xB0:
                texture = D_8009161C;
                frame = 0;
                break;
            case 0xAA:
                texture = D_8009162C;
                frame = 0;
                break;
            case 0xAB:
                texture = D_8009163C;
                frame = 0;
                break;
            case 0xAC:
                texture = D_8009164C;
                frame = 0;
                break;
            case 0xAD:
                texture = D_8009165C;
                frame = 0;
                break;
            case 0xB2:
                texture = D_800916AC;
                frame = (D_800CBD4E >> 8) & 3;
                break;
            case 0xB4:
                texture = D_800916C8;
                frame = (D_800CBD4E >> 8) & 3;
                break;
            case 0xB3:
                texture = D_800916E4;
                frame = (D_800CBD4E >> 8) & 3;
                break;
            case 0xB5:
                texture = D_80091700;
                frame = (D_800CBD4E >> 8) & 3;
                break;
            case 0xB6:
                texture = D_80091710;
                frame = 0;
                break;
            case 0xB7:
                texture = D_80091720;
                frame = 0;
                break;
            case 0xB8:
                texture = D_80091730;
                frame = 0;
                break;
            case 0xB9:
                texture = D_80091740;
                frame = 0;
                break;
            case 0xBA:
                texture = D_80091750;
                frame = 0;
                break;
            case 0xBB:
                texture = D_80091764;
                frame = (D_800CBD4E >> 10) & 1;
                break;
            case 0xB1:
                frame = (D_800CBD4E >> 8) % 10;
                texture = D_80091690;
                break;
        }
        gDPPipeSync(gfx++);
        draw = 1;
        if (font != 1) {
            draw = 0;
            if (glyph == 0x60) {
                x += 4.0f * D_800380A0;
            } else if (glyph < 0xA1 || glyph >= 0xA8) {
                if (glyph >= 0xA8 && glyph < 0x100) {
                    func_150415E0(glyph, &width, &height, &yOffset, &textured, &scale);
                    if (D_800CBD5D != 0) {
                        yOffset += wave;
                    }
                    view = &renderViews[renderPlayerIndex];
                    frame <<= 8;
                    dx = view->relativeWidth * ((f32)(width >> 1) * scale) * D_800380A0;
                    sprite.flip = 0;
                    sprite.alpha = a;
                    x += dx;
                    dy = view->relativeHeight * ((f32)(height >> 1) * scale) * D_800380A4;
                    y += dy;
                    sprite.scaleX = scaleX * scale;
                    sprite.scaleY = scaleY * scale;
                    gSPDisplayList(gfx++, D_800873D0);
                    D_800D2DAB = 1;
                    gDPSetOtherMode(gfx++, 0x2C3F, renderModePresets[25][0] | renderModePresets[25][1] | 4);
                    if (textured == 0) {
                        gDPSetCombine(gfx++, 0xFFB3FF, 0xFF65FEFF);
                    }
                    gfx = spriteLoadTexture(gfx, texture, frame, &sprite, 0, 0, 0, 2, 3);
                    if (spriteTextureAddress != 0x80000000) {
                        gfx = spriteDrawScreen(gfx, &sprite, x, y - yOffset);
                    }
                    gSPDisplayList(gfx++, D_80087408);
                    gSPDisplayList(gfx++, D_800859A0);
                    D_800D2DAB = 0;
                    y -= dy;
                    x += dx * 0.5f;
                } else {
                    draw = 1;
                }
            }
        }
        if (draw != 0) {
            sx = scaleX * 0.00024414062f;
            sy = scaleY * 0.00024414062f;
            width = D11I_GLYPH(font, glyph).width;
            height = D11I_GLYPH(font, glyph).height;
            bob = 0.0f;
            if (D_800CBD5D != 0) {
                bob += wave;
            }
            x += D11I_GLYPH(font, glyph).offsetX * D_800380A0 * sx;
            lift = (D11I_GLYPH(font, glyph).offsetY - bob) * D_800380A4;
            y += lift * sy;
            view = &renderViews[renderPlayerIndex];
            if (view->left <= x + width * D_800380A0 && x < view->right && view->top <= y + height * D_800380A4 &&
                y < view->bottom) {
                sxi = scaleX;
                syi = scaleY;
                dsdx = 0x400000 / sxi;
                dtdy = 0x400000 / syi;
                if (width != prevWidth || height != prevHeight) {
                    gDPSetTile(gfx++, G_IM_FMT_I, G_IM_SIZ_8b, (width + 7) >> 3, 0, 3, 0, G_TX_CLAMP, 0, 0, G_TX_CLAMP, 0, 0);
                    gDPSetTileSize(gfx++, 3, 0, 0, (((width + 7) & 0xFFF8) - 1) << 2, height << 2);
                }
                gDPSetTextureImage(gfx++, G_IM_FMT_I, G_IM_SIZ_16b, 1, glyphBitmaps[font] + glyph * 0xE0);
                gDPLoadBlock(gfx++, 1, 0, 0, ((((width + 7) & 0xFFF8) * (height + 1) + 1) >> 1) - 1, 0);
                left = x * 4.0f;
                iy = y;
                gSPScisTextureRectangle(gfx++, (s32)left, iy << 2, (s32)(left + (f32)(width * sxi / 4096) * 4.0f),
                                        ((s32)(f32)(height * syi / 4096) + iy) << 2, 3, 0,
                                        ((s32)((y - iy) * 32.0f) * -0x1000 + 0x20000) / syi, dsdx, dtdy);
                lift = (D11I_GLYPH(font, glyph).offsetY - bob) * D_800380A4;
            }
            y -= lift * sx;
            x += (f32)(D11I_GLYPH(font, glyph).width - 1) * D_800380A0 * sy;
        }
        prevWidth = width;
        prevHeight = height;
        if (gfx != NULL) {
            s32 overflow;

            overflow = (gfxListCommandLimit < (gfx - gfxListBuffers[drawBufferIndex])) ? 1 : 0;
            if (overflow != 0) {
                gDPPipeSync(gfx++);
                return gfxStart;
            }
        }
    }
    return gfx;
}
