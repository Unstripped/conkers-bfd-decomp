// func_1517FB9C (src/game/game_1AC2F0.c): stage 3: full=639 text=639 reloc=0 shape=241; frame 0xD8 and no saved regs match, 616 vs 634 insns. Body = 4x gSPScisTextureRectangle (4 mirrored quadrants of a size-texel quarter-circle around the projected point +/-dx/dy, radius r, dsdx/dtdy = +/-(u16)(size/r*1024)). LEVER: the file must #define F3DEX_GBI_2 before its includes (target G_RDPHALF_1=0xE1; without it gbi.h emits 0xB4). Frame facts: named words 9/10 (sp+0xB4/0xB0) are memory-resident s/t frac locals of rects 2-3 (rect 2: s=frac(left-r), t=frac(top-r); rect 3: s=frac(right) copied from rect 1's CSE temp); rects 1/4 use inline fracs (CSE temps sp50/sp1C/sp18). Open: target spills right (sp54) and keeps bottom in f18 with (s32)bottom computed in the first block; this draft spills bottom; s/t get copy-propagated here (target keeps them in their homes, uses -s-adj+31). Tried: view/offset inlined (744), decl/stmt order swaps of right/bottom (no gain / 700), s&=0x1F split (no effect).
Gfx *func_1517FB9C(Gfx *gdl, s32 radius, s32 size, f32 dx, f32 dy, s32 viewportIndex) {
    GameRenderView *view;
    f32 *offset;
    f32 centerX;
    f32 centerY;
    f32 r;
    f32 right;
    f32 bottom;
    s32 scale;
    s32 s;
    s32 t;

    view = (GameRenderView *)((u8 *)renderViews + viewportIndex * 0x180);
    offset = (f32 *)(projectedScreenOffset + viewportIndex * 8);
    centerX = offset[0] + view->field0C;
    centerY = offset[1] + view->field10;
    r = radius;
    right = centerX + dx;
    bottom = centerY + dy;
    scale = (u16)(size / r * 1024.0f);
    gSPScisTextureRectangle(gdl++, (s32)right << 2, (s32)bottom << 2, (s32)(right + r) << 2, (s32)(bottom + r) << 2,
                            G_TX_RENDERTILE, (size << 5) + ((s32)(right * 32.0f) & 0x1F),
                            (size << 5) + ((s32)(bottom * 32.0f) & 0x1F), -scale, -scale);
    s = (s32)(((centerX - dx) - r) * 32.0f) & 0x1F;
    t = (s32)(((centerY - dy) - r) * 32.0f) & 0x1F;
    gSPScisTextureRectangle(gdl++, (s32)((centerX - dx) - r) << 2, (s32)((centerY - dy) - r) << 2, (s32)(centerX - dx) << 2, (s32)(centerY - dy) << 2,
                            G_TX_RENDERTILE, 0x1F - s, 0x1F - t, scale, scale);
    s = (s32)(right * 32.0f) & 0x1F;
    gSPScisTextureRectangle(gdl++, (s32)right << 2, (s32)((centerY - dy) - r) << 2, (s32)(right + r) << 2, (s32)(centerY - dy) << 2,
                            G_TX_RENDERTILE, (size << 5) + s, 0x1F - t, -scale, scale);
    gSPScisTextureRectangle(gdl++, (s32)((centerX - dx) - r) << 2, (s32)bottom << 2, (s32)(centerX - dx) << 2, (s32)(bottom + r) << 2,
                            G_TX_RENDERTILE, 0x1F - ((s32)(((centerX - dx) - r) * 32.0f) & 0x1F),
                            (size << 5) + ((s32)(bottom * 32.0f) & 0x1F), scale, -scale);
    return gdl;
}
