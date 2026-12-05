// func_151DE8F0 (src/game/game_20AE20.c): stage 5: full=90 text=76 reloc=13 shape=46 n=704 (D10G; was 99 after renaming the D4L draft's stale callees to menuClearPreviewActors/saveRequestLoadGame/saveRequestLoadRecords/saveRequestLoadOptions/menuFadeInUpdate/hudLayoutSetPrimaryColor/hudLayoutQueueAt/menuSaveSlotScreen with the file's/header prototypes). Derived rule applied: the FD80 arm's hoists need an as1 record after its 'b exit' (return jump) and before $37; a block-scope 'extern s32 currentLevel;' inside that arm emits .bgnb/.endb with the .endb after the return jump and costs NO frame word (a block-scoped s32/pointer local gives the same record but frame 0x48; dropping pad/flagsP/timerP/j to compensate changes code). Remaining: (1) entry stall hoist of lui optionsLoaded: needs a record between the D4LMODE<5 arm's 'b $36' and $35 (as1probe try --insert 194:alias: 90->~77 with both); a then-arm block's .endb lands before the jump and an else block's .bgnb after the label, so no scope form reaches it; only uopt's .alias reset (an address register whose region ends in that arm) or a real second predecessor of $35 would; (2) input-loop top bnezl t7/lw t8 (as1 cross-block move of i*6); (3) timer web (target a0 = timer value, a1/a2 = 50 early, li a0,255 late); (4) stick block li a1,-1/li t6,255 order; reloc-only loop end names bestLapTimes/modeOptionDefaults/D_8008FE45; C switches own jtbl_800AB960_game/jtbl_800AB978_game (6 words each).
/* D10G8F0_ 2026-11-29b, merged TU: shift loop with j as the loop counter and i = j + D_8008FD70 as the source
 * index (the end loops keep i: their &D_8008FE44[i] IV is then not shared with the shift loop) fixed every
 * shift-loop register and the end-loop v0/v1 swap (123 -> 92). Remaining: as1 hoists into the entry, FD80-test
 * and C35EA-test stalls (each else/after-return label needs a record before it: as1probe try --insert alias
 * before $35/$37/$58), loop-top bnezl (as1 XBB of the i*6 mul), timer web a0 / alpha v1 (mine v1/v0, li a0,255
 * hoisted instead of li a2,50), stick-block li a1,-1 / li t6,255 placement. */
typedef struct D10G8F0_Pad {
    u8 pad0[2];
    s8 x;
    s8 y;
    u8 pad4[2];
} D10G8F0_Pad;
typedef struct D10G8F0_Ctl {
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
} D10G8F0_Ctl;
#define D10G8F0_CTL ((D10G8F0_Ctl *)D_8008FDD4)
#define D10G8F0_MODE (*(u8 *)&saveLoadStep)
extern struct108 *cameras;
extern s8 D_8008FD70;
extern s8 D_8008FE44[];
extern s32 frameTicks;
extern s8 D_8008FDDC;
extern D10G8F0_Pad D_800BE918[4];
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
void menuClearPreviewActors(void);
void saveRequestLoadGame(s32);
void saveRequestLoadRecords(void);
void func_1501D348(s32, s32, s32, u8, s32);
void func_1000E7A0(s32, s32);
void func_151DF1BC(void);
void func_151DF574(void);
void menuSaveSlotScreen(void);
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
    D10G8F0_Pad *pad;

    if (D10G8F0_MODE < 5) {
        if (D10G8F0_MODE == 0) {
            func_151EDF4C();
            func_15007778();
            func_151E7DC0();
            menuClearPreviewActors();
        }
        if (D10G8F0_MODE < 4) {
            saveRequestLoadGame(D10G8F0_MODE);
        } else {
            saveRequestLoadRecords();
        }
        D10G8F0_MODE = D10G8F0_MODE + 1;
    } else if (optionsLoaded == 0) {
        saveRequestLoadOptions();
    }
    if (D_8008FD80 != 0) {
        extern s32 currentLevel;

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
    if (D10G8F0_MODE >= 5) {
        menuFadeInUpdate();
    }
    flagsP = &D_8008FDDC;
    for (i = 0; i != 4; i++) {
        D10G8F0_CTL->edges[i] = 0;
        if (fadeOverlayAlpha == 0) {
            pad = &D_800BE918[i];
            if (D10G8F0_CTL->y[i] >= -0x31 && pad->y < -0x31) {
                D10G8F0_CTL->edges[i] |= 2;
            }
            if (D10G8F0_CTL->y[i] < 0x32 && pad->y >= 0x32) {
                D10G8F0_CTL->edges[i] |= 1;
            }
            if (D10G8F0_CTL->x[i] >= -0x31 && pad->x < -0x31) {
                D10G8F0_CTL->edges[i] |= 4;
            }
            if (D10G8F0_CTL->x[i] < 0x32 && pad->x >= 0x32) {
                D10G8F0_CTL->edges[i] |= 8;
            }
            if (D_800BE930[i] & 0x1000) {
                D10G8F0_CTL->edges[i] |= 0x10;
            }
            if (D_800BE930[i] & 0x8000) {
                D10G8F0_CTL->edges[i] |= 0x10;
            }
            if (D_800BE930[i] & 0x4000) {
                D10G8F0_CTL->edges[i] |= 0x20;
            }
            if (D_800BE930[i] & 2) {
                D10G8F0_CTL->edges[i] |= 0x40;
            }
            if (D_800BE930[i] & 1) {
                D10G8F0_CTL->edges[i] |= 0x80;
            }
            D10G8F0_CTL->y[i] = pad->y;
            D10G8F0_CTL->x[i] = pad->x;
        } else {
            D10G8F0_CTL->x[i] = 0;
            D10G8F0_CTL->y[i] = 0;
        }
        if (D10G8F0_CTL->x[i] >= -0x31 && D10G8F0_CTL->x[i] < 0x32) {
            D10G8F0_CTL->holdX[i] = 0;
            *flagsP = D_8008FDDC & ~(1 << i);
        } else if (!(D_8008FDDC & (1 << i))) {
            D10G8F0_CTL->holdX[i] += frameTicks;
            if (D10G8F0_CTL->holdX[i] >= 0x33) {
                D10G8F0_CTL->holdX[i] = 0x28;
                D10G8F0_CTL->x[i] = 0;
            }
        }
        if (D10G8F0_CTL->y[i] >= -0x31 && D10G8F0_CTL->y[i] < 0x32) {
            D10G8F0_CTL->holdY[i] = 0;
        } else {
            D10G8F0_CTL->holdY[i] += frameTicks;
            if (D10G8F0_CTL->holdY[i] >= 0x33) {
                D10G8F0_CTL->holdY[i] = 0x28;
                D10G8F0_CTL->y[i] = 0;
            }
        }
    }
    D10G8F0_CTL->buttons = D10G8F0_CTL->edges[0];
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
                if (D10G8F0_CTL->buttons & 0x10) {
                    *timerP = 0x78;
                }
            }
            hudLayoutSetPrimaryColor(0xFF, 0x32, 0x32, alpha - (alpha >> 2));
            hudLayoutQueueAt(0x94, 0xC0, 0x81, *(s32 *)((u8 *)textStringTable + 0x23C));
        }
    }
    *(s32 *)((u8 *)cameras + 0x2C) = 0x80000;
    func_1000E7A0(4, D10G8F0_CTL->state);
    if (D10G8F0_CTL == NULL) {
        return;
    }
    if (D10G8F0_MODE < 5) {
        return;
    }
    D10G8F0_CTL->prevPage = D10G8F0_CTL->page;
    alpha = (s32)((D10G8F0_CTL->stick - .5f) * 512.0f); // FAKE: literal spelling keeps two 0.5f webs (target reloads lui 0x3f00)
    if (alpha < 0) {
        alpha = 0;
    } else if (alpha >= 0x100) {
        alpha = 0xFF;
    }
    menuOpacity = alpha;
    if (0.5f <= D10G8F0_CTL->stick) {
        if (D10G8F0_CTL->stick < 1.0f) {
            D10G8F0_CTL->buttons &= 0xFFEF;
        }
        switch (D10G8F0_CTL->state) {
        case 0:
            if (D10G8F0_CTL->mode != 1) {
                D_8008FEF8 = 0;
            }
            switch (D10G8F0_CTL->mode) {
            case 1:
                func_151DF1BC();
                break;
            case 2:
                func_151DF574();
                break;
            case 3:
            case 4:
            case 5:
                menuSaveSlotScreen();
                break;
            case 6:
                break;
            }
            break;
        case 1:
            activeSaveSlot = -1;
            switch (*(u8 *)&D10G8F0_CTL->page) {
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
        D10G8F0_CTL->page = 0;
        D10G8F0_CTL->unk41 = 0;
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
