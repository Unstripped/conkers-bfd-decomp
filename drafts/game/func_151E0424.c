// func_151E0424 (src/game/game_20BDA0.c): stage 4: full=145 text=144 reloc=12 shape=60; structure matches except regalloc/frame. locals shade(also y),fade(also i),count,sel(4th),sum,item(early var a1),step(f32),alpha(8th); sel=item copy leaves sel uncoloured like target. Remaining: frame 88 vs 80 (extra word), shade s2/fade s1/const -1 s0 vs target s0/s2/s1, missing hoisted lui s3 (count lda) in first beqz delay slot, D_800AB84C lda hoisted+spilled in label loop (target per-call lui/addiu), tail (-1-item)*4 folds to -4 offset (target subu with -1 reg; byte-pointer spelling nearer). Tried decl-order perms, narrow sel types, arg casts.
void func_151E22BC(void);
extern s8 D_8008FDA0;
extern s8 D_8008FDC4;
extern s8 D_8008FDDC;
extern s8 D_8008FDE0;
extern s8 D_8008FE40;
extern s8 D_8008FE9B[];
extern s8 D_8008FE9C[];
extern s8 D_8008FEC4[];
extern s16 D_800AB68C[];
extern s8 D_800AB691[];
extern u8 D_800AB844[];
extern u8 D_800AB848[];
extern u8 D_800AB84C[];
extern f32 D_800AB990;
extern volatile s8 D_800E0BE0[];
extern s8 D_800E0B8C;
extern s8 D_800E0B90;

void func_151E0424(void) {
    s32 shade;
    s32 fade;
    s32 count;
    s32 sel;
    s32 sum;
    s32 item;
    f32 step;
    s32 alpha;

    shade = D_800E0A94;
    if (*(s8 *)(D_8008FDD4 + 0x2C) != 0) {
        if (D_800E0A96 != -1) {
            *(u16 *)(D_8008FDD4 + 0x20) &= 0xFFDF;
            fade = D_800E0A95 - (frameTicks << 5);
            if (fade <= 0) {
                D_800E0A95 = 0;
                D_8008FDD4[0x3F] = D_800E0A96;
                if (D_800E0A96 == 2) {
                    D_8008FDE0 = 0;
                    D_8008FDDC = 1;
                    D_8008FE34 = 0;
                }
                func_151E22BC();
                D_800E0A96 = -1;
                return;
            }
            D_800E0A95 = fade;
            alpha = fade & 0xFF;
            if (D_800E0A96 != 2) {
                shade = alpha;
            }
        } else {
            fade = D_800E0A95 + (frameTicks << 5);
            if (fade >= 0x100) {
                fade = 0xFF;
            }
            D_800E0A95 = fade;
            alpha = (D_800E0A94 * fade) >> 8;
            if (alpha >= 0xFE) {
                alpha = 0xFF;
            }
        }
        D_8008FDA0 = 0;
        D_8008FDC4 = 0;
        D_800E0B8C = 0;
        count = D_8008FE9B[*(s8 *)(D_8008FDD4 + 0x2C)];
        if (*(u16 *)(D_8008FDD4 + 0x20) & 0xC) {
            D_8008FE2C = 1 - D_8008FE2C;
            func_10010F30(0x62D, 0x4650, 0x40, 0, 0);
        }
        func_1504332C(0xFF, 0xFF, 0xFF, shade);
        func_15042D94(0x94, 0x7E, 1, (s32)D_800AB844, 0x1A);
        func_1504332C(0xFF, 0xFF, 0xFF, alpha);
        func_15042D94(0xD5, 0x7E, 1, (s32)D_800AB848, (D_8008FE2C == 1) + 0x1B);
        if (alpha == 0xFF && D_8008FE2C == 0) {
            if (count != 5 || (count == 5 && D_8008FDE8 == 0.0f)) {
                if (*(u16 *)(D_8008FDD4 + 0x20) & 1) {
                    D_8008FDE8 = 1.0f;
                    *(s8 *)(D_8008FDD4 + 0x41) = *(s8 *)(D_8008FDD4 + 0x41) - 1;
                    func_10010F30(0x62D, 0x4650, 0x40, 0, 0);
                } else if (*(u16 *)(D_8008FDD4 + 0x20) & 2) {
                    D_8008FDE8 = -1.0f;
                    *(s8 *)(D_8008FDD4 + 0x41) = *(s8 *)(D_8008FDD4 + 0x41) + 1;
                    func_10010F30(0x62D, 0x4650, 0x40, 0, 0);
                }
            }
        }
        item = *(s8 *)(D_8008FDD4 + 0x41);
        if (item < 0) {
            D_8008FDD4[0x41] = item + count;
            item = *(s8 *)(D_8008FDD4 + 0x41);
        }
        if (item >= count) {
            D_8008FDD4[0x41] = item - count;
            item = *(s8 *)(D_8008FDD4 + 0x41);
        }
        sel = item;
        sum = 0;
        for (fade = 0; fade < *(s8 *)(D_8008FDD4 + 0x2C) - 1; fade++) {
            sum += D_8008FE9C[fade];
        }
        D_8008FDD4[0x42] = item + sum;
        if (count != 5) {
            shade = 0x8C - ((count * 0x1C) >> 1);
            for (fade = 0; fade < count; fade++) {
                func_150432FC(0x53, shade);
                item = D_800AB68C[(sum + fade) * 5];
                if (fade == sel && D_8008FE2C == 0) {
                    item += 1;
                }
                func_15042E3C((s32)D_800AB84C, item);
                shade += 0x1C;
            }
        } else {
            step = (f32)frameTicks * D_800AB990;
            if (D_8008FDE8 < 0.0f) {
                D_8008FDE8 += step;
                if (D_8008FDE8 > 0.0f) {
                    D_8008FDE8 = 0.0f;
                }
            } else if (D_8008FDE8 > 0.0f) {
                D_8008FDE8 -= step;
                if (D_8008FDE8 < 0.0f) {
                    D_8008FDE8 = 0.0f;
                }
            }
            if (D_8008FE2C == 0 && D_8008FDE8 != 0.0f) {
                *(u16 *)(D_8008FDD4 + 0x20) &= 0xFFEF;
            }
        }
        if (alpha == 0xFF && (*(u16 *)(D_8008FDD4 + 0x20) & 0x10)) {
            *(u16 *)(D_8008FDD4 + 0x20) &= 0xFFDF;
            if (D_8008FE2C == 0) {
                D_800E0A96 = 4;
                D_800E0BE0[0] = *(s8 *)(D_8008FDD4 + 0x41);
                item = D_800AB691[*(s8 *)(D_8008FDD4 + 0x42) * 10];
                if (item < 0) {
                    D_800E0B90 = *(s8 *)((u8 *)D_8008FEC4 + (-1 - item) * 4);
                } else {
                    D_800E0B90 = 0;
                }
                D_8008FE40 = 1;
            } else {
                D_800E0A96 = 2;
                *(u16 *)(D_8008FDD4 + 0x20) &= 0xFFDF;
            }
        }
    }
}
