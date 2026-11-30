// func_151DE8F0 (src/game/game_20AE20.c): stage 5: full=126 text=99 reloc=23 shape=72 (deadsweep, D3O whole-file copy; frame 0x40 matches, 564 vs 563 insns: one extra = nop in the C35EA bne delay slot). D3O fixes: shift loop 'j = i + D_8008FD70; FE44[i] = FE44[j]; E0C00[i] = E0C00[j]' (target source index IV v1=2n, sources not strength-reduced); btn local dropped (direct D_800BE930[i]) to keep 6 locals / frame 0x40 under -g3; 'timerP = &D_8008FEFC' before the C35EA test (FEFC global web includes the first lh, store-backs like target); '.5f' spelling in the stick product (Q0473 FAKE: target reloads lui 0x3f00). Remaining: timer web v1 / alpha v0 where target has timer a0 / alpha v1 (mine hoists li a0,255, target hoists li a1/a2,50); as1 else-label hoists at top (D_8008FE30 lui into lbu stall; FD70 lda computed in FD80 block); shift loop regs (target n=a1, idx v1, dest a0, E0C00 base a1); loop-top bnezl/lw vs bnez+sll; C35EA lui hoist + nop; reloc-only: jtbl +24 addend, FE54 end pointer. Permuter (600s, .scratch/D3O/perm_de) best hints: 0.50f spelling, ~(1<<i) temp.
typedef struct G20E8Pad {
    u8 pad0[2];
    s8 x;
    s8 y;
    u8 pad4[2];
} G20E8Pad;
typedef struct G20E8Ctl {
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
} G20E8Ctl;
#define G20E8CTL ((G20E8Ctl *)D_8008FDD4)
extern u8 *D_8008FDD4;
extern s8 D_8008FDA4;
#define G20E8MODE (*(u8 *)&D_8008FDA4)
extern s8 D_8008FE30;
extern s8 D_8008FD80;
#define G20E8FLAG (*(u8 *)&D_8008FD80)
extern void *cameras;
extern s32 D_800BE9F0;
extern s8 D_8008FD70;
extern s8 D_8008FE44[];
extern s8 D_800E0C00[];
extern u8 D_800E0B96;
extern s32 frameTicks;
extern s8 D_8008FDDC;
extern G20E8Pad D_800BE918[4];
extern u16 D_800BE930[4];
extern u8 D_800C35EA;
extern s32 D_800E0A90;
extern s32 D_8008FE24;
extern s8 D_8008FD84;
extern s16 D_8008FEFC;
extern u8 **D_800E0BD8;
extern u8 D_800E0A94;
extern s8 D_800E0A96;
extern u8 D_800E0A95;
extern s8 D_8008FEF8;
extern s8 D_8008FDA8;
extern s8 D_8008FE40;
extern s8 D_8008FE2C;
extern u8 D_8008FE34;
extern f32 D_8008FE38;
extern f32 D_8008FE3C;
extern f32 D_8008FDE8;
extern s8 D_8008FDE4;
void func_151EDF4C(void);
void func_15007778(void);
void func_151E7DC0(void);
void func_151E81EC(void);
void func_150076BC(s32);
void func_15007684(void);
void func_151E530C(void);
void func_1500764C(void);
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
    G20E8Pad *pad;

    if (G20E8MODE < 5) {
        if (G20E8MODE == 0) {
            func_151EDF4C();
            func_15007778();
            func_151E7DC0();
            func_151E81EC();
        }
        if (G20E8MODE < 4) {
            func_150076BC(G20E8MODE);
        } else {
            func_15007684();
        }
        G20E8MODE = G20E8MODE + 1;
    } else if (D_8008FE30 == 0) {
        func_1500764C();
    }
    if (G20E8FLAG != 0) {
        *(s32 *)((u8 *)cameras + 0x2C) = 0x80000;
        func_1501D348(D_800BE9F0, 1, 0, 0, 0);
        D_8008FD80 = 0;
        return;
    }
    if (D_8008FD70 != 0) {
        for (i = D_8008FD70; i < 16 - D_8008FD70; i++) {
            j = i + D_8008FD70;
            D_8008FE44[i] = D_8008FE44[j];
            D_800E0C00[i] = D_800E0C00[j];
        }
        D_8008FD70 = 0;
    }
    if (G20E8MODE >= 5) {
        func_151E530C();
    }
    flagsP = &D_8008FDDC;
    for (i = 0; i != 4; i++) {
        G20E8CTL->edges[i] = 0;
        if (D_800E0B96 == 0) {
            pad = &D_800BE918[i];
            if (G20E8CTL->y[i] >= -0x31 && pad->y < -0x31) {
                G20E8CTL->edges[i] |= 2;
            }
            if (G20E8CTL->y[i] < 0x32 && pad->y >= 0x32) {
                G20E8CTL->edges[i] |= 1;
            }
            if (G20E8CTL->x[i] >= -0x31 && pad->x < -0x31) {
                G20E8CTL->edges[i] |= 4;
            }
            if (G20E8CTL->x[i] < 0x32 && pad->x >= 0x32) {
                G20E8CTL->edges[i] |= 8;
            }
            if (D_800BE930[i] & 0x1000) {
                G20E8CTL->edges[i] |= 0x10;
            }
            if (D_800BE930[i] & 0x8000) {
                G20E8CTL->edges[i] |= 0x10;
            }
            if (D_800BE930[i] & 0x4000) {
                G20E8CTL->edges[i] |= 0x20;
            }
            if (D_800BE930[i] & 2) {
                G20E8CTL->edges[i] |= 0x40;
            }
            if (D_800BE930[i] & 1) {
                G20E8CTL->edges[i] |= 0x80;
            }
            G20E8CTL->y[i] = pad->y;
            G20E8CTL->x[i] = pad->x;
        } else {
            G20E8CTL->x[i] = 0;
            G20E8CTL->y[i] = 0;
        }
        if (G20E8CTL->x[i] >= -0x31 && G20E8CTL->x[i] < 0x32) {
            G20E8CTL->holdX[i] = 0;
            *flagsP = D_8008FDDC & ~(1 << i);
        } else if (!(D_8008FDDC & (1 << i))) {
            G20E8CTL->holdX[i] += frameTicks;
            if (G20E8CTL->holdX[i] >= 0x33) {
                G20E8CTL->holdX[i] = 0x28;
                G20E8CTL->x[i] = 0;
            }
        }
        if (G20E8CTL->y[i] >= -0x31 && G20E8CTL->y[i] < 0x32) {
            G20E8CTL->holdY[i] = 0;
        } else {
            G20E8CTL->holdY[i] += frameTicks;
            if (G20E8CTL->holdY[i] >= 0x33) {
                G20E8CTL->holdY[i] = 0x28;
                G20E8CTL->y[i] = 0;
            }
        }
    }
    G20E8CTL->buttons = G20E8CTL->edges[0];
    timerP = &D_8008FEFC;
    if (D_800C35EA == 1) {
        D_8008FE24 = 0;
        if (D_800E0A90 < 0x546 && D_800BE930[0] != 0) {
            D_8008FD84 = 1;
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
                if (G20E8CTL->buttons & 0x10) {
                    *timerP = 0x78;
                }
            }
            func_1504332C(0xFF, 0x32, 0x32, alpha - (alpha >> 2));
            func_15042D94(0x94, 0xC0, 0x81, *(s32 *)((u8 *)D_800E0BD8 + 0x23C));
        }
    }
    *(s32 *)((u8 *)cameras + 0x2C) = 0x80000;
    func_1000E7A0(4, G20E8CTL->state);
    if (G20E8CTL == NULL) {
        return;
    }
    if (G20E8MODE < 5) {
        return;
    }
    G20E8CTL->prevPage = G20E8CTL->page;
    alpha = (s32)((G20E8CTL->stick - .5f) * 512.0f); // FAKE: literal spelling keeps two 0.5f webs (target reloads lui 0x3f00)
    if (alpha < 0) {
        alpha = 0;
    } else if (alpha >= 0x100) {
        alpha = 0xFF;
    }
    D_800E0A94 = alpha;
    if (0.5f <= G20E8CTL->stick) {
        if (G20E8CTL->stick < 1.0f) {
            G20E8CTL->buttons &= 0xFFEF;
        }
        switch (G20E8CTL->state) {
        case 0:
            if (G20E8CTL->mode != 1) {
                D_8008FEF8 = 0;
            }
            switch (G20E8CTL->mode) {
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
            D_8008FDA8 = -1;
            switch (*(u8 *)&G20E8CTL->page) {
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
        D_800E0A96 = -1;
        D_800E0A95 = 0xFF;
        G20E8CTL->page = 0;
        G20E8CTL->unk41 = 0;
        D_8008FE40 = 1;
        D_8008FE44[0] = 0;
        D_8008FE2C = 0;
        for (i = 1; i < 16; i++) {
            D_8008FE44[i] = -1;
        }
        for (i = 0; i < 16; i++) {
            D_800E0C00[i] = 0;
        }
        D_8008FE34 = 0;
        D_8008FE38 = 0.0f;
        D_8008FE3C = 0.0f;
        D_8008FDE8 = 0.0f;
        D_8008FDE4 = 0;
    }
}
