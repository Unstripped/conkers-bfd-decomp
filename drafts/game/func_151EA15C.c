// func_151EA15C (src/game/game_215960.c): stage 6 (parked NON_MATCHING in D10Y copy): full=17 text=14 reloc=3 shape=10; frame 0x158, callee-saved set, control flow and every variable register match; remaining: three uopt PRE temps hoisted to the loop's drawing block (xBase+0x3C, textBase*4, &D_800E0AD0[i]) are emitted/slotted in bit order (100/96/88) vs target (textBase*4, D_800E0AD0, xBase+0x3C -> 100/92/88): target's xBase+0x3C carries a late (cross-block copy-prop, Q2287) bit, but every 'x = xBase; ... x + 0x3C' placement tried (4 positions) and a textX local (5 positions) either raises xBase's priority (it takes s8 from the D_8008FE44 IV) or keeps the early bit; reloc-only D_8008FE44+4 (=D_8008FE48) and actors+0x31C (=D_800CC5EC); needs callers' prototype (Game215960Command *, s32, s32 alpha, s32)
typedef struct D10YMenuStats {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
} D10YMenuStats;
typedef struct D10YMenuView {
    u8 pad0[0x66];
    D10YMenuStats stats[4];
} D10YMenuView;
#define D10Y_MENU ((D10YMenuView *)D_8008FDD4)
extern u8 D_843[], D_887[], D_888[];
extern u8 D_80090028[];
extern s8 D_8008FE44[];
extern s8 D_80087270[];
extern s8 D_8008FDC8;
extern s8 D_8008FD7C;
extern s8 D_800E0AC0[];
extern s16 D_800E0AD0[];
extern u8 D_800ABAA8[], D_800ABAAC[], D_800ABAB0[], D_800ABAB8[], D_800ABABC[], D_800ABAC0[], D_800ABAC4[];
Game215960Command *func_151E966C(Game215960Command *, s32, s32, s8, u8);

Game215960Command *func_151EA15C(Game215960Command *dl, s32 y, s32 alpha, s32 full) {
    s32 row;
    s32 texture;
    s32 i;
    s32 x;
    s32 y2;
    s32 xBase;
    s32 pct;
    s32 team;
    s32 textBase;
    s32 frame;
    s32 shots;
    s32 pad[2];
    s8 showAll;
    s8 loaded;
    s8 textFlag;
    s8 idx;

    if (D_8008FDD4->rules == 11 || D_8008FDD4->rules == 12) {
        if (full != 0) {
            return dl;
        }
        gDPPipeSync(dl++);
        gDPSetEnvColor(dl++, 0xFF, 0xFF, 0xFF, alpha);
        { Game215960Command *command = dl++; command->w0 = 0xFC12D225; command->w1 = 0xFFA7FFFF; }
        texture = textureResourceLoad((s32)D_843, NULL, 3, 0);
        if (texture == (s32)0x80000000) {
            return dl;
        }
        gDPLoadTextureBlockS(dl++, texture, G_IM_FMT_RGBA, G_IM_SIZ_32b, 32, 32, 0, G_TX_CLAMP, G_TX_CLAMP, 5, 5, G_TX_NOLOD, G_TX_NOLOD);
        gDPSetOtherMode(dl++, 0x2C3F, 0x504244);
        row = 0x48;
        for (i = 0; i < 4; i++) {
            if (D_8008FE44[i] >= 0) {
                frame = D_8008FE44[i] & 3;
                dl = func_151E86E4(dl, 0x120, (row - 2) << 2, 0x160, (row + 0xE) << 2, 0, (frame & 1) << 9, (frame >> 1) << 9, 0x400, 0x400);
                row += 0x12;
            }
        }
        return dl;
    }
    row = y;
    if (D_8008FDC0 & 1) {
        xBase = 0x1A;
    } else {
        xBase = 0x34;
    }
    if (menuState != 0 && D_8008FDC8 != 0) {
        row = y - 0x28;
    }
    hudLayoutSetPrimaryColor(0xFF, 0xFF, 0xFF, alpha);
    if (loadedTextKind == 2) {
        textBase = 9;
        textFlag = 1;
    } else {
        textBase = 0x5E;
        textFlag = 0;
    }
    if (D_8008FDD4->rules == 8) {
        showAll = 0;
    } else {
        showAll = 1;
    }
    gDPPipeSync(dl++);
    gDPSetEnvColor(dl++, 0xFF, 0xFF, 0xFF, alpha);
    { Game215960Command *command = dl++; command->w0 = 0xFC12D225; command->w1 = 0xFFA7FFFF; }
    loaded = 0;
    for (i = 0; i < 4; i++) {
        if (D_8008FE44[i] < 0 || D_80087270[i] == 10) {
            continue;
        }
        team = D_800E0C00[i];
        if (team == 0 && (team != 0 || !showAll)) {
            continue;
        }
        if (!loaded) {
            texture = textureResourceLoad((s32)D_887, NULL, 3, 0);
            if (texture == (s32)0x80000000) {
                return dl;
            }
            gDPLoadTextureBlockS(dl++, texture, G_IM_FMT_RGBA, G_IM_SIZ_32b, 32, 32, 0, G_TX_CLAMP, G_TX_CLAMP, 5, 5, G_TX_NOLOD, G_TX_NOLOD);
            gDPSetOtherMode(dl++, 0xC3F, 0x504244);
            x = (xBase - 0x28) << 2;
            if (D_8008FDC0 & 1) {
                y2 = (row - 0x11) << 2;
                dl = func_151E86E4(dl, x + 0x1D4, y2, x + 0x214, y2 + 0x40, 0, 0x200, 0, 0x400, 0x400);
                x += 0x78;
            }
            y2 = (row - 0x11) << 2;
            x += 0x1D4;
            if (D_8008FDD4->rules == 1) {
                x -= 0x78;
            }
            dl = func_151E86E4(dl, x + 0x164, y2, x + 0x1A4, y2 + 0x3C, 0, 0, 0x200, 0x400, 0x400);
            if (D_8008FDD4->rules == 1) {
                x += 0x78;
            }
            gDPPipeSync(dl++);
            texture = textureResourceLoad((s32)D_888, NULL, 3, 0);
            if (texture == (s32)0x80000000) {
                return dl;
            }
            gDPLoadTextureBlockS(dl++, texture, G_IM_FMT_RGBA, G_IM_SIZ_32b, 32, 32, 0, G_TX_CLAMP, G_TX_CLAMP, 5, 5, G_TX_NOLOD, G_TX_NOLOD);
            dl = func_151E86E4(dl, x, y2, x + 0x40, y2 + 0x40, 0, 0x200, 0, 0x400, 0x400);
            x += 0x74;
            dl = func_151E86E4(dl, x, y2, x + 0x40, y2 + 0x40, 0, 0, 0, 0x400, 0x400);
            if (D_8008FDD4->rules != 1) {
                x += 0x4C;
                dl = func_151E86E4(dl, x, y2, x + 0x80, y2 + 0x40, 0, 0, 0x200, 0x400, 0x400);
            }
            gDPPipeSync(dl++);
            texture = textureResourceLoad((s32)D_843, NULL, 3, 0);
            if (texture == (s32)0x80000000) {
                return dl;
            }
            gDPLoadTextureBlockS(dl++, texture, G_IM_FMT_RGBA, G_IM_SIZ_32b, 32, 32, 0, G_TX_CLAMP, G_TX_CLAMP, 5, 5, G_TX_NOLOD, G_TX_NOLOD);
            gDPSetOtherMode(dl++, 0x2C3F, 0x504244);
            loaded = 1;
        }
        hudLayoutSetPrimaryColor(D_800ABA90[team][0], D_800ABA90[team][1], D_800ABA90[team][2], alpha);
        pct = 0;
        frame = D_8008FE44[i] & 3;
        dl = func_151E86E4(dl, (xBase + 8) << 2, (row - 2) << 2, (xBase + 0x18) << 2, (row + 0xE) << 2, 0, (frame & 1) << 9, (frame >> 1) << 9, 0x400, 0x400);
        if (full != 0) {
            shots = *(s16 *)(*(u8 **)(actors + i * 0x32C + 0x31C) + 0x1AA);
        } else {
            shots = D10Y_MENU->stats[i].unk6;
        }
        if (shots > 0) {
            pct = D10Y_MENU->stats[i].unk0 * 100 / shots;
        }
        if (pct >= 10000) {
            pct = 9999;
        }
        if (D_8008FDC8 != 0) {
            team = i;
        }
        x = xBase;
        idx = D_800E0AC0[team] - 1;
        if (idx < 0) {
            idx = 0;
        }
        hudLayoutQueueAt(xBase + 0x3C, row, 0x81, D_800ABAA8, textStringTable[textBase + idx]);
        if (D_8008FDC0 & 1) {
            hudLayoutQueueAt(x + 0x54, row, 0x81, D_800ABAAC, cachedScores[team]);
            x += 0x1E;
        }
        x += 0x58;
        hudLayoutQueueAt(x, row, 0x81, D_800ABAB0, pct);
        x += 0x1A;
        hudLayoutQueueAt(x, row, 0x81, D_800ABAB8, D_8008FDD4->scores[i]);
        x += 0x1E;
        if (D_8008FDD4->rules != 1) {
            if (D_80087270[i] == 9 || (i == 0 && D_8008FD7C == 9)) {
                hudLayoutQueueAt(x, row, 0x81, D_800ABABC);
            } else {
                hudLayoutQueueAt(x, row, 0x81, D_800ABAC0, D10Y_MENU->stats[i].unk4);
            }
            x += 0x1E;
        }
        hudLayoutQueueAt(x, row, 0x81, D_800ABAC4, D_800E0AD0[i]);
        row += 0xF;
    }
    if (D_8008FDC0 & 0x6340) {
        { Game215960Command *command = dl++; command->w0 = 0xDE000000; command->w1 = (u32)D_80090028; }
        { Game215960Command *command = dl++; command->w0 = 0xFC12FE25; command->w1 = 0xFFFFF3F9; }
        dl = func_151E9D18(dl, 0x320, textFlag);
    }
    if (full != 0 && (D_8008FDC0 & 1)) {
        dl = func_151E966C(dl, 0x320, -1, 1, textFlag);
    }
    return dl;
}
