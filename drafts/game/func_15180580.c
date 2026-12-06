// func_15180580 (src/game/game_1AC2F0.c): stage 3: full=932 text=987 reloc=2 shape=318 (n=1042 vs 1060, frame 0x118 vs 0x130, same callee-saved s0-s8/fs0); first pass (D11B, base 0a35aebb): control flow + all gbi words right (F3D build: RSP DE/D7/D9 written raw, RDP via gbi macros). Frame model: 5 function-level words, 8 initial _g homes, then-arm s16 locals (left 0xFA? top 0xF8, ? 0xF6, bottom 0xF4, right 0xF2), DDE1C-arm 4 _g, bracket block s32 center[2] at 0xD8/0xDC (memory-resident: target reloads center[] after each call, no CSE across the 8 bracket calls), then 4+9+5+5+1+1 _g. Open: renderViews address hoisted (lui/addiu t2) in draft but not target (needs B1 + two F6 accesses; try a view pointer local), 1.0f const coloured f20 vs target f14/fs0 pieces, loop IV temps 0x54/0x58/0x5C (left-i/top-i/right+i/bottom+i), s16 slot order. func_1517FB9C prototype (Gfx*, s32, s32, f32 a3-bits, f32 stack, s32) declared locally.
extern u8 D_800DDE40;
extern u8 D_800C35EA;
extern f32 *D_800DDE44;
extern f32 *D_800DDE48;
extern f32 *D_800DDE4C;
extern f32 D_800A728C;
extern f32 D_800A7290;
extern Gfx D_8008D018[];
extern s32 D_80090298[];
extern u8 D_800DDD78[];
extern s8 D_800DDE1C[];
s32 textureResourceLoad(s32, s32 *, s32, s32);
Gfx *func_1517FB9C(Gfx *gdl, s32 radius, s32 arg2, f32 arg3, f32 arg4, s32 viewIndex);

#define D11B_OFFSET(i) ((f32 *)(projectedScreenOffset + (i) * 8))
#define D11B_GFX(pkt, hi, lo) { Gfx *_g = (Gfx *)(pkt); _g->words.w0 = (hi); _g->words.w1 = (lo); }

Gfx *func_15180580(Gfx *gdl, s32 viewIndex) {
    f32 alpha;
    f32 scale;
    f32 *offset;
    s32 i;
    s32 pad;

    if (D_800DDE40 != 0) {
        if (D_800C35EA == 1) {
            scale = D_800A728C;
            alpha = *D_800DDE44 * scale;
            if (alpha > 1.0f) {
                alpha = 1.0f;
            } else if (alpha < 0.0f) {
                alpha = 0.0f;
            }
            offset = D11B_OFFSET(viewIndex);
            offset[0] = renderViews->width * (*D_800DDE48 * scale);
            offset[1] = *(f32 *)renderViews->unknown08 * -(*D_800DDE4C * scale);
        } else {
            alpha = 1.0f;
        }
    } else {
        alpha = D_800DDDC8[viewIndex];
    }
    if (alpha == 0.0f) {
        return gdl;
    }
    D11B_GFX(gdl++, 0xDE000000, (u32)D_8008D018);
    gDPPipeSync(gdl++);
    gDPSetFillColor(gdl++, 0x10001);
    gDPSetPrimColor(gdl++, 0, 0, 0, 0, 0, 0xFF);
    gDPSetCombine(gdl++, 0xFFFFFF, 0xFFFDF6FB);
    gDPSetOtherMode(gdl++, 0xCFF, 0xF0A4004);
    D11B_GFX(gdl++, 0xD9E0FFFE, 0);
    D11B_GFX(gdl++, 0xD9FFFFFF, 0x200004);
    if (alpha < 1.0f) {
        s16 left;
        s16 top;
        s16 radius;
        s16 bottom;
        s16 right;

        left = renderViews[viewIndex].left;
        bottom = renderViews[viewIndex].bottom;
        top = renderViews[viewIndex].top;
        right = renderViews[viewIndex].right;
        radius = D_800A7290 * alpha + 400.0f;
        gdl = screenFillRectCommand((Game1AC2F0FillCommand *)gdl, left, top, right,
                                    (s16)(renderViews[viewIndex].field10 + D11B_OFFSET(viewIndex)[1] - radius), viewIndex);
        gdl = screenFillRectCommand((Game1AC2F0FillCommand *)gdl, left,
                                    (s16)(renderViews[viewIndex].field10 + D11B_OFFSET(viewIndex)[1] + radius), right, bottom, viewIndex);
        gdl = screenFillRectCommand((Game1AC2F0FillCommand *)gdl, left,
                                    (s16)(renderViews[viewIndex].field10 + D11B_OFFSET(viewIndex)[1] - radius),
                                    (s16)(renderViews[viewIndex].field0C + D11B_OFFSET(viewIndex)[0] - radius),
                                    (s16)(renderViews[viewIndex].field10 + D11B_OFFSET(viewIndex)[1] + radius), viewIndex);
        gdl = screenFillRectCommand((Game1AC2F0FillCommand *)gdl,
                                    (s16)(renderViews[viewIndex].field0C + D11B_OFFSET(viewIndex)[0] + radius),
                                    (s16)(renderViews[viewIndex].field10 + D11B_OFFSET(viewIndex)[1] - radius), right,
                                    (s16)(renderViews[viewIndex].field10 + D11B_OFFSET(viewIndex)[1] + radius), viewIndex);
        if (D_800DDE1C[viewIndex] != 0) {
            gDPPipeSync(gdl++);
            gDPSetOtherMode(gdl++, 0x2C0F, 0xF0A4004);
            gDPSetCombine(gdl++, 0xFFFFFF, 0xFFFDF6FB);
            gDPSetPrimColor(gdl++, 0, 0, 0, 0, 0, 0xFF);
            for (i = 0; i < 2; i++) {
                gdl = screenFillRectCommand((Game1AC2F0FillCommand *)gdl, left - i,
                                            (s16)(renderViews[viewIndex].field10 - 1.0f) - i, right + i,
                                            (s16)(renderViews[viewIndex].field10 + 1.0f) + i, viewIndex);
                gdl = screenFillRectCommand((Game1AC2F0FillCommand *)gdl,
                                            (s16)(renderViews[viewIndex].field0C - 1.0f) - i, top - i,
                                            (s16)(renderViews[viewIndex].field0C + 1.0f) + i, bottom + i, viewIndex);
                if (D_800DDE1C[viewIndex] == 1) {
                    s32 center[2];

                    center[0] = renderViews[viewIndex].field0C + D11B_OFFSET(viewIndex)[0];
                    center[1] = renderViews[viewIndex].field10 + D11B_OFFSET(viewIndex)[1];
                    gdl = screenFillRectCommand((Game1AC2F0FillCommand *)gdl, (s16)(center[0] - 60) - i, (s16)(center[1] - 60) - i,
                                                (s16)(center[0] - 30) + i, (s16)(center[1] - 58) + i, viewIndex);
                    gdl = screenFillRectCommand((Game1AC2F0FillCommand *)gdl, (s16)(center[0] - 60) - i, (s16)(center[1] - 60) - i,
                                                (s16)(center[0] - 58) + i, (s16)(center[1] - 30) + i, viewIndex);
                    gdl = screenFillRectCommand((Game1AC2F0FillCommand *)gdl, (s16)(center[0] + 58) - i, (s16)(center[1] - 30) - i,
                                                (s16)(center[0] + 60) + i, (s16)(center[1] - 60) + i, viewIndex);
                    gdl = screenFillRectCommand((Game1AC2F0FillCommand *)gdl, (s16)(center[0] + 30) - i, (s16)(center[1] - 58) - i,
                                                (s16)(center[0] + 60) + i, (s16)(center[1] - 60) + i, viewIndex);
                    gdl = screenFillRectCommand((Game1AC2F0FillCommand *)gdl, (s16)(center[0] + 60) - i, (s16)(center[1] + 60) - i,
                                                (s16)(center[0] + 58) + i, (s16)(center[1] + 30) + i, viewIndex);
                    gdl = screenFillRectCommand((Game1AC2F0FillCommand *)gdl, (s16)(center[0] + 60) - i, (s16)(center[1] + 60) - i,
                                                (s16)(center[0] + 30) + i, (s16)(center[1] + 58) + i, viewIndex);
                    gdl = screenFillRectCommand((Game1AC2F0FillCommand *)gdl, (s16)(center[0] - 60) - i, (s16)(center[1] + 60) - i,
                                                (s16)(center[0] - 58) + i, (s16)(center[1] + 30) + i, viewIndex);
                    gdl = screenFillRectCommand((Game1AC2F0FillCommand *)gdl, (s16)(center[0] - 60) - i, (s16)(center[1] + 60) - i,
                                                (s16)(center[0] - 30) + i, (s16)(center[1] + 58) + i, viewIndex);
                }
                if (i == 0) {
                    gDPPipeSync(gdl++);
                    gDPSetOtherMode(gdl++, 0x2C0F, 0x504244);
                    gDPSetFillColor(gdl++, 0);
                    gDPSetPrimColor(gdl++, 0, 0, 0xFF, 0xFF, 0xFF, 0);
                }
            }
        }
        gDPPipeSync(gdl++);
        gDPSetCombine(gdl++, 0xFFFFFF, 0xFFFFF3F9);
        D11B_GFX(gdl++, 0xD7000002, 0xFFFFFFFF);
        gDPSetTextureImage(gdl++, G_IM_FMT_I, G_IM_SIZ_16b, 1, textureResourceLoad(D_80090298[1], NULL, 3, 0));
        gDPSetTile(gdl++, G_IM_FMT_I, G_IM_SIZ_16b, 0, 0, G_TX_LOADTILE, 0, 0, 0, 0, 0, 0, 0);
        gDPLoadBlock(gdl++, G_TX_LOADTILE, 0, 0, 0x7FF, 0);
        gDPSetTile(gdl++, G_IM_FMT_I, G_IM_SIZ_8b, 8, 0, G_TX_RENDERTILE, 0, G_TX_CLAMP, 6, G_TX_NOLOD, G_TX_CLAMP, 6,
                   G_TX_NOLOD);
        gDPSetTileSize(gdl++, G_TX_RENDERTILE, 2, 2, 0xFE, 0xFE);
        gDPSetOtherMode(gdl++, 0x2CFF, 0x5011C4);
        gdl = func_1517FB9C(gdl, radius, 0x40, 0.0f, 0.0f, viewIndex);
        if (D_800DDE1C[viewIndex] != 0) {
            gDPPipeSync(gdl++);
            gDPSetTextureImage(gdl++, G_IM_FMT_IA, G_IM_SIZ_16b, 1, textureResourceLoad(D_80090298[2], NULL, 3, 0));
            gDPSetTile(gdl++, G_IM_FMT_IA, G_IM_SIZ_16b, 0, 0, G_TX_LOADTILE, 0, 0, 0, 0, 0, 0, 0);
            gDPLoadBlock(gdl++, G_TX_LOADTILE, 0, 0, 0x7FF, 0);
            gDPSetTile(gdl++, G_IM_FMT_IA, G_IM_SIZ_8b, 8, 0, G_TX_RENDERTILE, 0, G_TX_CLAMP, 6, G_TX_NOLOD, G_TX_CLAMP,
                       6, G_TX_NOLOD);
            gdl = func_1517FB9C(gdl, radius / 2, 0x40, 0.0f, 0.0f, viewIndex);
            if (D_800DDE1C[viewIndex] == 2) {
                gDPSetCombine(gdl++, 0xFFFFFF, 0xFFFCF279);
                gDPSetTextureImage(gdl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1,
                                   textureResourceLoad(D_80090298[3 + D_800DDD78[viewIndex]], NULL, 3, 0));
                gDPSetTile(gdl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 0, 0, G_TX_LOADTILE, 0, 0, 0, 0, 0, 0, 0);
                gDPLoadBlock(gdl++, G_TX_LOADTILE, 0, 0, 0x3FF, 0);
                gDPSetTile(gdl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 8, 0, G_TX_RENDERTILE, 0, G_TX_CLAMP, 5, G_TX_NOLOD,
                           G_TX_CLAMP, 5, G_TX_NOLOD);
                gdl = func_1517FB9C(gdl, radius / 4, 0x20, 32.0f, 28.0f, viewIndex);
                gdl = func_1517FB9C(gdl, radius / 4, 0x20, 28.0f, 32.0f, viewIndex);
                if (D_800DDD78[viewIndex] < 2) {
                    D_800DDD78[viewIndex]++;
                } else {
                    D_800DDD78[viewIndex] = 0;
                }
            }
        }
    } else {
        { Game1AC2F0FillCommand *command = (Game1AC2F0FillCommand *)gdl++; command->word0 = _SHIFTL(0xF6, 24, 8) | _SHIFTL(renderViews[viewIndex].bottom, 2, 10) | _SHIFTL(renderViews[viewIndex].right, 14, 10); command->word1 = _SHIFTL(renderViews[viewIndex].top, 2, 10) | _SHIFTL(renderViews[viewIndex].left, 14, 10); }
    }
    D11B_GFX(gdl++, 0xD9FFFFFF, 1);
    return gdl;
}
