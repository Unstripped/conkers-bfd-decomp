// func_1517FB9C (src/game/game_1AC2F0.c): stage 3: full=733 text=733 reloc=0 shape=122 (643 vs 637 lines; frame 0xD8 matches, no saved regs, 640 vs 634 insns); D10K's plain-local form scored full=639 shape=241 with 616 insns. LEVER (verified, whole file fdiffs OK): #define F3DEX_GBI_2 after #include types.h (RDPHALF_1 0xE1). D10P derived: (1) target s/t (homes 0xB4/0xB0) are memory-resident variables: every access is a home sw/lw at the target's points (rect 2 defs, rect 2 uses, rect 3 s redef, rect 3 uses); plain locals are copy-propagated (uopt find_replacements refuses only ilod / 10+ vars / int param+const / unavailable value; x/y variable reuse, s &= 0x1F split, decl/stmt order change nothing); volatile or one-element arrays reproduce the pattern exactly (arrays used here as a steer, natural form open). (2) rect 2 reassociates inline 0x1F - s into (-s - adj) + 31, rects 3/4 keep 31 - x with 31 coloured in t3: a propagated local holding 0x1F - t (u) gives the non-reassociated subu in rect 3 (one li, not yet coloured; rect 4 v still reassociated). (3) rect 1/3/4 sums are frac + (size << 5) (addu frac, size<<5). Open: FP colouring: target r f0, cx f2, cy f12, dx f14, dy f16, bottom f18 and right uncoloured (spill 0x54, (s32)bottom/(s32)(bottom+r) in block 1); with the memory s/t dx goes uncoloured (home 0xE4) and cx/cy move to f14/f16.
Gfx *func_1517FB9C(Gfx *gdl, s32 radius, s32 size, f32 dx, f32 dy, s32 viewportIndex) {
    GameRenderView *view;
    f32 *offset;
    f32 centerX;
    f32 centerY;
    f32 r;
    f32 right;
    f32 bottom;
    s32 scale;
    s32 sa[1];
    s32 ta[1];
    s32 u;
    s32 v;

    view = (GameRenderView *)((u8 *)renderViews + viewportIndex * 0x180);
    offset = (f32 *)(projectedScreenOffset + viewportIndex * 8);
    centerX = offset[0] + view->field0C;
    centerY = offset[1] + view->field10;
    r = radius;
    right = centerX + dx;
    bottom = centerY + dy;
    scale = (u16)(size / r * 1024.0f);
    gSPScisTextureRectangle(gdl++, (s32)right << 2, (s32)bottom << 2, (s32)(right + r) << 2, (s32)(bottom + r) << 2,
                            G_TX_RENDERTILE, ((s32)(right * 32.0f) & 0x1F) + (size << 5),
                            ((s32)(bottom * 32.0f) & 0x1F) + (size << 5), -scale, -scale);
    sa[0] = (s32)(((centerX - dx) - r) * 32.0f) & 0x1F;
    ta[0] = (s32)(((centerY - dy) - r) * 32.0f) & 0x1F;
    gSPScisTextureRectangle(gdl++, (s32)((centerX - dx) - r) << 2, (s32)((centerY - dy) - r) << 2, (s32)(centerX - dx) << 2, (s32)(centerY - dy) << 2,
                            G_TX_RENDERTILE, 0x1F - sa[0], 0x1F - ta[0], scale, scale);
    sa[0] = (s32)(right * 32.0f) & 0x1F;
    u = 0x1F - ta[0];
    gSPScisTextureRectangle(gdl++, (s32)right << 2, (s32)((centerY - dy) - r) << 2, (s32)(right + r) << 2, (s32)(centerY - dy) << 2,
                            G_TX_RENDERTILE, sa[0] + (size << 5), u, -scale, scale);
    v = 0x1F - ((s32)(((centerX - dx) - r) * 32.0f) & 0x1F);
    gSPScisTextureRectangle(gdl++, (s32)((centerX - dx) - r) << 2, (s32)bottom << 2, (s32)(centerX - dx) << 2, (s32)(bottom + r) << 2,
                            G_TX_RENDERTILE, v,
                            ((s32)(bottom * 32.0f) & 0x1F) + (size << 5), scale, -scale);
    return gdl;
}
