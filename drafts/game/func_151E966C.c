// func_151E966C (src/game/game_215960.c): stage 5: full=67 text=59 reloc=0 shape=21 (459/459 lines); frame 0x100 and s0-s8 match. Fixes vs Conker candidate: bare 'if (arg4)' tests (target re-reads the u8 stack arg from its home each time; '!= 0' CSEs it into a spill and shrinks the frame), coordinates as '<< 2' (keeps left as the IV: '* 4' is strength-reduced), '(s32)D_D16 + 1', and a block-scoped 'u8 *color = D_800ABA90[i]' around each gDPSetEnvColor (the two block words restore frame 0x100). Residual: first loop computes the colour row address above the 'i == arg2' branch (target after the pipesync; j=0 then sits in the bne slot, j/left swap s0/s1); second loop hoists &D_800ABA90 into s0 (target rebuilds it per iteration, offset-first addu) which shifts the t-ring.
Game215960Command *func_151E966C(Game215960Command *arg0, s32 arg1, s32 arg2, s8 arg3, u8 arg4) {
    s8 hidden;
    s32 texture;
    s32 i;
    s32 j;
    s32 score;
    s32 left;
    s32 x;
    s32 spacing;

    hidden = 0;
    if (arg3 != 0) {
        texture = textureResourceLoad((s32)D_D14, NULL, 3, 0);
        if (texture == (s32)0x80000000) {
            return arg0;
        }
        gDPPipeSync(arg0++);
        { Gfx *command = (Gfx *)arg0++; command->words.w0 = 0xFC12FE25; command->words.w1 = 0xFFFFF3F9; }
        gDPLoadTextureBlockS(arg0++, texture, G_IM_FMT_RGBA, G_IM_SIZ_32b, 32, 32, 0, G_TX_CLAMP, G_TX_CLAMP, 5, 5, G_TX_NOLOD, G_TX_NOLOD);
        gDPSetOtherMode(arg0++, 0x2C3F, 0x504244);
    }
    spacing = 0x124;
    if (D_800E0BB0 > 0) {
        spacing = 0x124 / D_800E0BB0;
    }
    if (arg4) {
        hidden = 0xF;
        for (i = 0; i < playerActorCount; i++) {
            if (func_150859AC(i, 3) != 0) {
                hidden &= ~(1 << D_800E0C00[i]);
            }
        }
    }
    x = spacing >> 1;
    for (i = 0; i < D_800E0BB0; i++) {
        if (arg4) {
            score = func_150859AC(i, 6);
            cachedScores[i] = score;
        } else {
            score = cachedScores[i];
        }
        if (!(hidden & (1 << i))) {
            j = 0;
            if (i == arg2) {
                score++;
            }
            gDPPipeSync(arg0++);
            {
                u8 *color = D_800ABA90[i];

                gDPSetEnvColor(arg0++, color[0], color[1], color[2], 0xFF);
            }
            for (left = x - D_80087268 * 4; j < D_80087268; j++) {
                if (j == score) {
                    gDPPipeSync(arg0++);
                    gDPSetEnvColor(arg0++, 0x40, 0x40, 0x40, 0x40);
                }
                arg0 = func_151E86E4(arg0, left << 2, arg1, (left + 7) << 2, arg1 + 0x1C, 0, 0x1C0, 0x200, 0x400, 0x400);
                left += 8;
            }
        }
        x += spacing;
    }
    if (hidden != 0) {
        texture = textureResourceLoad((s32)D_D16 + 1, NULL, 3, 0);
        if (texture == (s32)0x80000000) {
            return arg0;
        }
        gDPPipeSync(arg0++);
        gDPLoadTextureBlock_4bS(arg0++, texture, G_IM_FMT_CI, 64, 64, 0, G_TX_CLAMP, G_TX_CLAMP, 6, 6, G_TX_NOLOD, G_TX_NOLOD);
        gDPSetTextureImage(arg0++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, texture + 0x800);
        gDPLoadSync(arg0++);
        gDPLoadTLUTCmd(arg0++, 6, 15);
        gDPSetOtherMode(arg0++, 0xAC3F, 0x504244);
        x = spacing >> 1;
        for (i = 0; i < D_800E0BB0; i++) {
            if (hidden & (1 << i)) {
                gDPPipeSync(arg0++);
                {
                    u8 *color = D_800ABA90[i];

                    gDPSetEnvColor(arg0++, color[0], color[1], color[2], 0xFF);
                }
                arg0 = func_151E86E4(arg0, (x - 8) << 2, arg1 - 0x18, (x + 8) << 2, arg1 + 0x28, 0, 0x600, 0x280, 0x400, 0x400);
            }
            x += spacing;
        }
    }
    gDPPipeSync(arg0++);
    return arg0;
}
