// func_15181EE0 (src/game/game_1AC2F0.c): stage 3 (D8AY; D8AI C unchanged): full=285 text=283 reloc=0 shape=78 (frame 0x100 equal, s0; 505 vs 506 insns). LEVER: #define F3DEX_GBI_2 before the includes (F3DEX2 words). D8AY derived: the target keeps y1 in its home (sw v0,236(sp) in the screenFillRectCommand delay slot, lw a0,236(sp) for y1+30); this draft's y1 = (topf - 30.0f) + h1 is copy-propagated (all operands locals) and spills as a temp (sw v0,64), consuming the target's -192 temp. Writing the definition with the ilod 'y1 = (((D8AYRectView *)renderViews)->top - 30.0f) + h1;' keeps the home (Q1771 rule) but drops one temp slot: frame 0xF8 and the call-crossing temps land -192..-208 where the target uses -192..-204 and -212 with -208 EMPTY, i.e. the target has one more register-coloured spilltemps item numbered between the -204 and -212 items (spilltemps: unused 4-byte holes are register-coloured temps). The pad2[2]/pad3[2] pads probably stand for real copy-propagated locals whose items supply that slot (try naming the scis-rect operands: left<<2, right<<2, (s16)y1<<2 / (s16)(y1+30)<<2, dsdx in ra). Do the y1 ilod form first, then find the -208 item with uopt_trace -l 4 regions + .scratch/D8AY/spill.py.
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include "game_render_view.h"
typedef struct D8AYRectView {
    u8 unknown00[4];
    f32 width;
    f32 field08;
    u8 unknown0C[0x18];
    f32 top;
    f32 bottom;
    f32 left;
    f32 right;
} D8AYRectView;

s32 textureResourceLoad(s32, s32 *, s32, s32);
extern s32 D_800902C8;
extern s32 D_800902CC;
extern f32 D_800A72B8;
extern f32 D_800A72BC;
extern f32 D_800A72C0;
extern f32 *D_800DDE18;

Gfx *func_15181EE0(Gfx *gdl) {
    f32 topf;
    s32 pad0[1];
    s16 top;
    s16 left;
    s16 bottom;
    s16 right;
    s32 y1;
    s32 y2;
    f32 h1;
    f32 h2;
    s32 dsdx;
    s32 pad2[2];
    f32 alpha;

    if (D_800DDE18 == NULL) {
        return gdl;
    }
    alpha = *D_800DDE18;
    alpha *= D_800A72B8;
    alpha = (alpha < 0.0f) ? 0.0f : ((alpha > 1.0f) ? 1.0f : alpha);
    if (alpha == 0.0f) {
        return gdl;
    }
    gDPPipeSync(gdl++);
    gDPSetFillColor(gdl++, 0x10001);
    gSPClearGeometryMode(gdl++, G_ZBUFFER | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD);
    gSPSetGeometryMode(gdl++, G_SHADE | G_SHADING_SMOOTH);
    gDPSetOtherMode(gdl++, 0x302C0F, 4);
    bottom = ((D8AYRectView *)renderViews)->bottom;
    left = ((D8AYRectView *)renderViews)->left;
    topf = ((D8AYRectView *)renderViews)->top;
    right = ((D8AYRectView *)renderViews)->right;
    top = topf;
    h1 = ((D8AYRectView *)renderViews)->field08 * D_800A72BC + 30.0f;
    h1 *= alpha;
    y1 = (topf - 30.0f) + h1;
    gdl = screenFillRectCommand((Game1AC2F0FillCommand *)gdl, left, top, right, (s16)y1, 0);
    h2 = ((D8AYRectView *)renderViews)->field08 * (1.0f - D_800A72C0) + 30.0f;
    h2 *= alpha;
    y2 = (((D8AYRectView *)renderViews)->bottom + 30.0f) - h2;
    gdl = screenFillRectCommand((Game1AC2F0FillCommand *)gdl, left, (s16)y2, right, bottom, 0);
    gDPPipeSync(gdl++);
    gSPTexture(gdl++, 0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, 1);
    gDPSetOtherMode(gdl++, 0x2CFF, 0x5011C4);
    gDPSetCombine(gdl++, 0xFFFFFF, 0xFFFFF3F9);
    gDPSetTextureImage(gdl++, G_IM_FMT_I, G_IM_SIZ_16b, 1, textureResourceLoad(D_800902C8, NULL, 3, 0));
    gDPSetTile(gdl++, G_IM_FMT_I, G_IM_SIZ_16b, 0, 0, G_TX_LOADTILE, 0, 0, 0, 0, 0, 0, 0);
    gDPLoadBlock(gdl++, G_TX_LOADTILE, 0, 0, 0x7FF, 0);
    gDPSetTile(gdl++, G_IM_FMT_I, G_IM_SIZ_4b, 8, 0, G_TX_RENDERTILE, 0, G_TX_CLAMP, 7, G_TX_NOLOD, G_TX_CLAMP, 7, G_TX_NOLOD);
    gDPSetTileSize(gdl++, G_TX_RENDERTILE, 2, 2, 0x1FE, 0xFE);
    dsdx = (128.0f / ((D8AYRectView *)renderViews)->width) * 1024.0f;
    gSPScisTextureRectangle(gdl++, left << 2, (s16)y1 << 2, right << 2, (s16)(y1 + 30) << 2, G_TX_RENDERTILE, 0, 0, dsdx, 0x222);
    gDPSetTextureImage(gdl++, G_IM_FMT_I, G_IM_SIZ_16b, 1, textureResourceLoad(D_800902CC, NULL, 3, 0));
    gDPSetTile(gdl++, G_IM_FMT_I, G_IM_SIZ_16b, 0, 0, G_TX_LOADTILE, 0, 0, 0, 0, 0, 0, 0);
    gDPLoadBlock(gdl++, G_TX_LOADTILE, 0, 0, 0x7FF, 0);
    gDPSetTile(gdl++, G_IM_FMT_I, G_IM_SIZ_4b, 8, 0, G_TX_RENDERTILE, 0, G_TX_CLAMP, 7, G_TX_NOLOD, G_TX_CLAMP, 7, G_TX_NOLOD);
    gDPSetTileSize(gdl++, G_TX_RENDERTILE, 2, 2, 0x1FE, 0xFE);
    gSPScisTextureRectangle(gdl++, left << 2, (s16)(y2 - 30) << 2, right << 2, (s16)y2 << 2, G_TX_RENDERTILE, 0, 0, dsdx, 0x222);
    {
        s32 pad3[2];
    }
    gSPSetGeometryMode(gdl++, G_ZBUFFER);
    return gdl;
}
