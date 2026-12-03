// func_151DE8F0 (src/game/game_20AE20.c): stage 5: full=106 text=80 reloc=24 shape=63 (D8BI 2026-12-03: D4L draft with symbols renamed to the current names saveLoadStep/optionsLoaded/optionsCursor/menuSlideOffset/menuPendingScreen/menuOpacity/menuFadeAlpha/menuCutsceneSkipRequest/menuChoice/fadeOverlayAlpha/activeSaveSlot; reloc 24 includes loop end bounds the target names bestLapTimes/modeOptionDefaults/D_8008FE45, same addresses). Derived rule (as1probe keep+scan): ONE as1-visible record between the D4LMODE<5 arm's final 'b $36' and the else-if label $35 (try --insert 194:alias) fixes both the entry stall hoist (lui optionsLoaded) and the FD80-arm hoists (lui t6,8 / la D_8008FD70): 106->90. C reaches that spot only with a scope record after a jump (.endb of a block whose last statement jumps) or uopt's .alias reset (register-held variable address whose region ends in that block); a block local in the FD80 return arm costs a frame word: frame 0x40 with the uopt spill at 0x20 needs exactly 6 named words (spill = lowest named word - 8); 7 -> frame 0x48 (full 290), dropping pad to compensate wrecks the input loop (295). Remaining after that: loop-top bnezl t7/lw t8 (as1 cross-block move of i*6), C35EA-test hoists (lui t8/lui v1 before bne), timer web (target a0 = *timerP, a1/a2 = 50 early, li a0,255 late; ours v1, li a0,255 early; scan hit = swap li $4,255), stick block li a1,-1/li t6,255 order. Tried this pass: FD80-arm camera local (frame +8), pad block-scoped (108), both (291), pad removed (295).
/* D4L 2026-11-29b, merged TU: shift loop with j as the loop counter and i = j + D_8008FD70 as the source
 * index (the end loops keep i: their &D_8008FE44[i] IV is then not shared with the shift loop) fixed every
 * shift-loop register and the end-loop v0/v1 swap (123 -> 92). Remaining: as1 hoists into the entry, FD80-test
 * and C35EA-test stalls (each else/after-return label needs a record before it: as1probe try --insert alias
 * before $35/$37/$58), loop-top bnezl (as1 XBB of the i*6 mul), timer web a0 / alpha v1 (mine v1/v0, li a0,255
 * hoisted instead of li a2,50), stick-block li a1,-1 / li t6,255 placement. */
typedef struct D4LPad {
    u8 pad0[2];
    s8 x;
    s8 y;
    u8 pad4[2];
} D4LPad;
typedef struct D4LCtl {
    u8 pad0[8];
    f32 stick;
    u8 pad0C[0x14];
    u16 buttons;
    u16 edges[4];
    u8 pad2A[2];
    s8 mode;
    u8 pad2D;
    s8 x[4];
    s8 y[4];
    s8 holdX[4];
    s8 holdY[4];
    s8 state;
    s8 page;
    s8 prevPage;
    s8 unk41;
} D4LCtl;
#define D4LCTL ((D4LCtl *)D_8008FDD4)
#define D4LMODE (*(u8 *)&saveLoadStep)
extern struct108 *cameras;
extern s32 currentLevel;
extern s8 D_8008FD70;
extern s8 D_8008FE44[];
extern s32 frameTicks;
extern s8 D_8008FDDC;
extern D4LPad D_800BE918[4];
extern u16 D_800BE930[];
extern u8 D_800C35EA;
extern s32 D_8008FE24;
extern s8 menuCutsceneSkipRequest;
extern s16 D_8008FEFC;
extern s8 D_8008FEF8;
extern s8 activeSaveSlot;
extern s8 D_8008FE40;
extern s8 menuChoice;
extern u8 optionsCursor;
extern f32 D_8008FE38;
extern f32 D_8008FE3C;
extern f32 menuSlideOffset;
extern s8 D_8008FDE4;
void func_151EDF4C(void);
void func_15007778(void);
void func_151E7DC0(void);
void func_151E81EC(void);
void func_150076BC(s32);
void func_15007684(void);
void func_1501D348(s32, s32, s32, u8, s32);
void func_1000E7A0(s32, s32);
void func_151DF1BC(void);
void func_151DF574(void);
void func_151DFF38(void);
void func_151E0424(void);
void func_151E09DC(void);
void func_151E2284(void);
void func_151E0B70(void);
void func_151E1744(void);
void func_151E1214(void);

void func_151DE8F0(void) {
    s32 i;
    s32 j;
    s32 alpha;
    s16 *timerP;
    s8 *flagsP;
    D4LPad *pad;

    if (D4LMODE < 5) {
        if (D4LMODE == 0) {
            func_151EDF4C();
            func_15007778();
            func_151E7DC0();
            func_151E81EC();
        }
        if (D4LMODE < 4) {
            func_150076BC(D4LMODE);
        } else {
            func_15007684();
        }
        D4LMODE = D4LMODE + 1;
    } else if (optionsLoaded == 0) {
        func_1500764C();
    }
    if (D_8008FD80 != 0) {
        *(s32 *)((u8 *)cameras + 0x2C) = 0x80000;
        func_1501D348(currentLevel, 1, 0, 0, 0);
        D_8008FD80 = 0;
        return;
    }
    if (D_8008FD70 != 0) {
        for (j = D_8008FD70; j < 16 - D_8008FD70; j++) {
            i = j + D_8008FD70;
            D_8008FE44[j] = D_8008FE44[i];
            D_800E0C00[j] = D_800E0C00[i];
        }
        D_8008FD70 = 0;
    }
    if (D4LMODE >= 5) {
        func_151E530C();
    }
    flagsP = &D_8008FDDC;
    for (i = 0; i != 4; i++) {
        D4LCTL->edges[i] = 0;
        if (fadeOverlayAlpha == 0) {
            pad = &D_800BE918[i];
            if (D4LCTL->y[i] >= -0x31 && pad->y < -0x31) {
                D4LCTL->edges[i] |= 2;
            }
            if (D4LCTL->y[i] < 0x32 && pad->y >= 0x32) {
                D4LCTL->edges[i] |= 1;
            }
            if (D4LCTL->x[i] >= -0x31 && pad->x < -0x31) {
                D4LCTL->edges[i] |= 4;
            }
            if (D4LCTL->x[i] < 0x32 && pad->x >= 0x32) {
                D4LCTL->edges[i] |= 8;
            }
            if (D_800BE930[i] & 0x1000) {
                D4LCTL->edges[i] |= 0x10;
            }
            if (D_800BE930[i] & 0x8000) {
                D4LCTL->edges[i] |= 0x10;
            }
            if (D_800BE930[i] & 0x4000) {
                D4LCTL->edges[i] |= 0x20;
            }
            if (D_800BE930[i] & 2) {
                D4LCTL->edges[i] |= 0x40;
            }
            if (D_800BE930[i] & 1) {
                D4LCTL->edges[i] |= 0x80;
            }
            D4LCTL->y[i] = pad->y;
            D4LCTL->x[i] = pad->x;
        } else {
            D4LCTL->x[i] = 0;
            D4LCTL->y[i] = 0;
        }
        if (D4LCTL->x[i] >= -0x31 && D4LCTL->x[i] < 0x32) {
            D4LCTL->holdX[i] = 0;
            *flagsP = D_8008FDDC & ~(1 << i);
        } else if (!(D_8008FDDC & (1 << i))) {
            D4LCTL->holdX[i] += frameTicks;
            if (D4LCTL->holdX[i] >= 0x33) {
                D4LCTL->holdX[i] = 0x28;
                D4LCTL->x[i] = 0;
            }
        }
        if (D4LCTL->y[i] >= -0x31 && D4LCTL->y[i] < 0x32) {
            D4LCTL->holdY[i] = 0;
        } else {
            D4LCTL->holdY[i] += frameTicks;
            if (D4LCTL->holdY[i] >= 0x33) {
                D4LCTL->holdY[i] = 0x28;
                D4LCTL->y[i] = 0;
            }
        }
    }
    D4LCTL->buttons = D4LCTL->edges[0];
    timerP = &D_8008FEFC;
    if (D_800C35EA == 1) {
        D_8008FE24 = 0;
        if (menuStateTimer < 0x546 && D_800BE930[0] != 0) {
            menuCutsceneSkipRequest = 1;
        }
        return;
    }
    if (*timerP > 0) {
        *timerP = *timerP - frameTicks;
        if (*timerP > 0x3C) {
            if (*timerP > 0xB4) {
                alpha = 0xFF - ((*timerP - 0xB4) << 3);
                if (alpha < 0) {
                    alpha = 0;
                }
            } else {
                alpha = (*timerP - 0x3C) << 3;
                if (alpha >= 0x100) {
                    alpha = 0xFF;
                }
                if (alpha == 0xFF) {
                    if (*timerP > 0x78) {
                        *timerP = 0x8C;
                    }
                }
                if (D4LCTL->buttons & 0x10) {
                    *timerP = 0x78;
                }
            }
            func_1504332C(0xFF, 0x32, 0x32, alpha - (alpha >> 2));
            func_15042D94(0x94, 0xC0, 0x81, *(s32 *)((u8 *)textStringTable + 0x23C));
        }
    }
    *(s32 *)((u8 *)cameras + 0x2C) = 0x80000;
    func_1000E7A0(4, D4LCTL->state);
    if (D4LCTL == NULL) {
        return;
    }
    if (D4LMODE < 5) {
        return;
    }
    D4LCTL->prevPage = D4LCTL->page;
    alpha = (s32)((D4LCTL->stick - .5f) * 512.0f); // FAKE: literal spelling keeps two 0.5f webs (target reloads lui 0x3f00)
    if (alpha < 0) {
        alpha = 0;
    } else if (alpha >= 0x100) {
        alpha = 0xFF;
    }
    menuOpacity = alpha;
    if (0.5f <= D4LCTL->stick) {
        if (D4LCTL->stick < 1.0f) {
            D4LCTL->buttons &= 0xFFEF;
        }
        switch (D4LCTL->state) {
        case 0:
            if (D4LCTL->mode != 1) {
                D_8008FEF8 = 0;
            }
            switch (D4LCTL->mode) {
            case 1:
                func_151DF1BC();
                break;
            case 2:
                func_151DF574();
                break;
            case 3:
            case 4:
            case 5:
                func_151DFF38();
                break;
            case 6:
                break;
            }
            break;
        case 1:
            activeSaveSlot = -1;
            switch (*(u8 *)&D4LCTL->page) {
            case 0:
                func_151E0424();
                break;
            case 2:
                func_151E09DC();
                break;
            case 3:
                func_151E2284();
                break;
            case 4:
                func_151E0B70();
                break;
            case 1:
                func_151E1744();
                break;
            case 5:
                func_151E1214();
                break;
            }
            break;
        }
    } else {
        menuPendingScreen = -1;
        menuFadeAlpha = 0xFF;
        D4LCTL->page = 0;
        D4LCTL->unk41 = 0;
        D_8008FE40 = 1;
        D_8008FE44[0] = 0;
        menuChoice = 0;
        for (i = 1; i < 16; i++) {
            D_8008FE44[i] = -1;
        }
        for (i = 0; i < 16; i++) {
            D_800E0C00[i] = 0;
        }
        optionsCursor = 0;
        D_8008FE38 = 0.0f;
        D_8008FE3C = 0.0f;
        menuSlideOffset = 0.0f;
        D_8008FDE4 = 0;
    }
}
