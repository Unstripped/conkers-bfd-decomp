// func_15095D34 (src/game/game_C2350.c): stage 5 (parked NON_MATCHING; D8AU C unchanged): full=7 text=7 reloc=0 shape=7. Needs file-top #define F3DEX_GBI_2, GameC2350Sprite alpha/scrollSpeed/scroll/flip at 0xA-0xD, extern u8 D_800D2DAB. Only uopt spill-temp slots differ (target flags 0(sp), yl 8, (s16)xl 0xC; here 4/4/8). D8AY derived rule (spilltemps first-fit in candidate-bit order; def Mmt len = lowest REFERENCED slot, so unreferenced register-coloured slots below it are invisible; emulator .scratch/D8AY/spill.py reproduces this draft, v3 and w2/w3): target = 28 named words (drop 'scroll': read sprite->scroll directly, natural, text identical, D8AU SRscroll) AND the dsdx/dtdy division items udiv(num-expr, scale) numbered before the flags item ucvt(ilod sprite+13) (or flags after them): then 96/100 (px/py cvt) s0/s1, 126 s2, divisions s3/s4, flags s5=-136, xl s2=-124, yl s3=-128. Here num is copy-propagated into -dsdx/-dtdy in the flip arms, so the division chains get late bits 378/382 (bottom-up copy propagation) and flags (input bit 131) lands in s3 shared with yl. Checked: divisions written after px/py (w2/w3) give xl -124/yl -128/flags -136 but uopt does not hoist div across the PrimColor diamond (text 365); num inlined in place (v3) gives early bits (flags -136, xl -120, yl -132); u8/hoisted flip, FAKE label splits break the text. No natural C found that numbers the division chains between bits 100 and 131 while keeping the divs before PrimColor.
extern u8 D_800BE9A0;
extern u8 D_800D2DA8;
extern u8 D_800D2DA9;
extern u8 D_800D2DAA;
extern u8 D_800D2DAB;

Gfx *func_15095D34(Gfx *list, GameC2350Sprite *sprite, s32 offsetS, s32 offsetT, s32 extraW) {
    f32 x;
    f32 y;
    f32 w;
    f32 h;
    f32 depth;
    s32 scaleX;
    s32 scaleY;
    s32 num;
    s32 dsdx;
    s32 dtdy;
    s32 px;
    s32 py;
    s32 s;
    s32 t;
    s32 step;
    s32 scroll;
    s32 flip;

    scaleX = D_800D2C70;
    scaleY = D_800D2C74;
    x = D_800D2C78;
    y = D_800D2C7C;
    depth = D_800D2C80;
    if (offsetT != 0) {
        D_800D2C84 -= (2.0f * D_800D2C70) / D_800D2C80;
        D_800D2C88 -= (2.0f * D_800D2C74) / D_800D2C80;
        x += D_800D2C70 / D_800D2C80;
        y += D_800D2C74 / D_800D2C80;
    }
    w = D_800D2C84;
    num = (s32)depth << 10;
    h = D_800D2C88;
    if (w < 2.0f) {
        w = 2.0f;
    }
    dsdx = num / scaleX;
    dtdy = num / scaleY;
    if (D_800D2DAB == 0) {
        gDPSetPrimColor(list++, 1, 0, D_800D2DA8, D_800D2DA9, D_800D2DAA, sprite->alpha);
    }
    px = x;
    py = y;
    s = (s32)(((32.0f - (x - px) * 32) * depth) / scaleX) + offsetS + 0x2000;
    t = (s32)(((32.0f - (y - py) * 32) * depth) / scaleY) + offsetT + 0x2000;
    if (sprite->flip != 0) {
        flip = sprite->flip;
        if (flip & 1) {
            s = (sprite->texture->width + 0xFF) << 5;
            dsdx = -dsdx & 0xFFFF;
        }
        if (flip & 2) {
            t = ((sprite->texture->height + 0xFF) << 5) - (s32)(((32.0f - (y - py) * 32) * depth) / scaleY);
            dtdy = -dtdy & 0xFFFF;
        }
    }
    gSPScisTextureRectangle(list++, px << 2, py << 2, ((s32)(extraW + w - 1.0f) + px) << 2, ((s32)(h - 1.0f) + py) << 2, 0, s, t, dsdx, dtdy);
    if (sprite->texture->animated != 0) {
        step = sprite->scrollSpeed * D_800BE9A0;
        if (sprite->texture->animated & 0x80) {
            scroll = sprite->scroll;
            if (scroll & 0x80) {
                sprite->scroll = scroll - step;
                scroll = sprite->scroll;
                if (!(scroll & 0x80)) {
                    sprite->scroll = (scroll + step) & 0x7F;
                }
            } else {
                sprite->scroll = scroll + step;
                scroll = sprite->scroll;
                if (scroll >= (sprite->texture->animated & 0x7F) * 8) {
                    sprite->scroll = (scroll - step) | 0x80;
                }
            }
        } else {
            sprite->scroll += step;
            scroll = sprite->scroll;
            if (scroll >= sprite->texture->animated * 8) {
                sprite->scroll = scroll - sprite->texture->animated * 8;
            }
        }
    }
    return list;
}
