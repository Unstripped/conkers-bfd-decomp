// func_15043384 (src/game/game_70200.c): stage 3: full=207 text=205 reloc=2 shape=33 (486 vs 480 lines); frame 0xE8 and saved set s0-s7/fp/fs0 match. Conker candidate + 'u32 visible' (its 1 is a separate constant from extra_pass's/flagsRaw==1 compares in s6: gives target 'li s1,1'). Residual: (1) end-of-kind!=0 DE/EF pair: target writes both off the func_151ED430 result (sw 0/4/8/0xC(v0); addiu s2,v0,0x10), ours addiu s2,v0,8 + move v0,s2; (2) effect computed into t0 then move s1 (target addu s1 directly); (3) D_80090060.flatAssetIndex stores via lui/%lo instead of the hoisted s3 base; (4) extra_pass: target keeps 'b' in the 0x80 then-arm (if/else with extra_pass = 0 in the else reproduces it but moves &D_80085CD0 into a1); (5) loop tail bnez s1; move s0,s1 vs ours bnezl; t-ring shifted by one (D_800859A0 address a0 vs v1).
s32 func_15043384(Game70200Command *dl) {
    s32 width;
    s32 unused1;
    s32 unused2;
    Game70200TextNode *text;
    Game70200Effect *effect;
    u32 visible;
    s32 extra_pass;
    f32 scale;
    s32 pulse;
    s32 alpha;
    f32 projected_x;
    f32 projected_y;
    f32 projected_z;
    f32 projected_w;
    s32 base;

    text = (Game70200TextNode *)D_800CBD64;
    D_80085CD0++;
    if (text != 0) {
        GAME70200_COMMAND(dl, 0xDE000000, (s32)D_800859A0);
        GAME70200_COMMAND(dl, 0xEF002C3F, 0x00504240);
        while (text != 0) {
                if (text->kindSelector == 0) {
                    visible = 1;
                    extra_pass = 0;
                    if (text->flagsRaw & 0x40) {
                        text->flagsRaw &= ~0x40;
                    } else {
                        text->x = (s32)((f32)text->x * uiScaleX);
                        text->yOrVerticalOffset = (s32)((f32)text->yOrVerticalOffset * uiScaleY);
                    }
                    if (text->flagsRaw & 0x80) {
                        extra_pass = 1;
                        text->flagsRaw &= ~0x80;
                    }
                    base = (s32)text->attachedObject;
                    if (base != 0) {
                        renderPlayerIndex = 0;
                        visible = spriteProjectPoint(
                            ((Game70200Anchor *)base)->x,
                            ((Game70200Anchor *)base)->y + (f32)text->yOrVerticalOffset,
                            ((Game70200Anchor *)base)->z,
                            &projected_x, &projected_y,
                            &projected_z, &projected_w,
                            D_80098C64);
                        if (visible != 0) {
                            text->x = (s32)projected_x;
                            text->yOrVerticalOffset = (s32)projected_y;
                        }
                    }
                    if ((text->flagsRaw == 1) || (text->field_15 != 0)) {
                        func_150428D4(text->text, &width,
                                      &unused1, &unused2);
                        width = (s32)((f32)width * text->scale);
                    }
                    if (text->flagsRaw == 1) {
                        text->x -= width >> 1;
                    }
                    if (visible != 0) {
                        scale = text->scale * 4096.0f;
                        if (extra_pass != 0) {
                            dl = func_150417AC(dl,
                                (f32)(text->x + 1), (f32)(text->yOrVerticalOffset + 1), text->text,
                                0, 0, 0, text->primaryAlpha, scale, scale,
                                func_10022EEC(text->text));
                        }
                        dl = func_150417AC(dl,
                            (f32)text->x, (f32)text->yOrVerticalOffset, text->text,
                            text->primaryRed, text->primaryGreen, text->primaryBlue, text->primaryAlpha,
                            scale, scale, func_10022EEC(text->text));
                    }
                    GAME70200_COMMAND(dl, 0xE7000000, 0);
                } else {
                    pulse = text->kindSelector - 1;
                    effect = &D_800859E0[pulse];
                    scale = (f32)effect->scaleByte * 0.0078125f;
                    GAME70200_COMMAND(dl, 0xFC12D225, 0xFFA7FFFF);
                    base = effect->flagsRaw;
                    if (base & 2) {
                        D_80090060.tileWidth = 0x10;
                        D_80090060.tileHeight = 0x10;
                    }
                    if (base & 1) {
                        GAME70200_COMMAND(dl, 0xE7000000, 0);
                        GAME70200_COMMAND(dl, 0xFB000000, (text->primaryRed << 24) | (text->primaryGreen << 16) |
                                (text->primaryBlue << 8) | text->primaryAlpha);
                        D_80090060.flatAssetIndex = effect[-1].flatAssetIndex;
                        dl = func_151ED430(dl, &D_80090060, text->x, text->yOrVerticalOffset,
                                          effect[-1].tileColumns, effect[-1].tileRows, scale, 0);
                        pulse = (elapsedFrameTicks * 2) & 0x7F;
                        if (pulse >= 0x40) {
                            pulse = 0x7F - pulse;
                        }
                        alpha = (s32)(text->primaryAlpha * ((pulse + pulse + pulse) + 0x3F)) >> 8;
                        if (alpha >= 0x100) {
                            alpha = 0xFF;
                        }
                        text->primaryAlpha = alpha;
                    }
                    GAME70200_COMMAND(dl, 0xE7000000, 0);
                    GAME70200_COMMAND(dl, 0xFB000000, (text->primaryRed << 24) | (text->primaryGreen << 16) |
                            (text->primaryBlue << 8) | text->primaryAlpha);
                    base = effect->flatAssetIndex;
                    D_80090060.flatAssetIndex = base;
                    if (effect == &D_80085AA8) {
                        pulse = (D_80085CD0 >> 1) % 10;
                        if (pulse >= 6) {
                            pulse = 10 - pulse;
                        }
                        D_80090060.flatAssetIndex = base + pulse;
                    }
                    dl = func_151ED430(dl, &D_80090060, text->x, text->yOrVerticalOffset,
                                      effect->tileColumns, effect->tileRows, scale, 0);
                    GAME70200_COMMAND(dl, 0xDE000000, (s32)D_800859A0);
        GAME70200_COMMAND(dl, 0xEF002C3F, 0x00504240);
                    if (effect->flagsRaw & 2) {
                        D_80090060.tileWidth = 0x20;
                        D_80090060.tileHeight = 0x20;
                    }
                }
            {
                Game70200TextNode *next = text->next;
                func_10004074((s32)text);
                text = next;
            }
        }
        GAME70200_COMMAND(dl, 0xE7000000, 0);
    }
    D_800CBD60 = 0xFF;
    D_800CBD61 = 0xFF;
    D_800CBD62 = 0xFF;
    D_800CBD63 = 0xFF;
    D_800CBD6C = 0;
    D_800CBD6D = 0;
    D_800CBD6E = 0;
    D_800CBD6F = 0x80;
    D_800CBD70 = 10;
    D_800CBD72 = 10;
    D_800CBD80 = 1.0f;
    D_800CBD74 = 0;
    D_800CBD64 = 0;
    D_800CBD68 = 0;
    D_800CBD78 = 0;
    return (s32)dl;
}
