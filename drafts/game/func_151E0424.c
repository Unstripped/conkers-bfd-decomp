// func_151E0424 (src/game/game_20AE20.c): stage 6 (lever-blocked): full=1 text=0 reloc=1 shape=1 with a (void *, ...) stand-in for func_15042E3C; whole-TU fdiff --reloc-ok --shadow (include/game_functions.h void func_15042E3C(u8 *, ...)) = RELOC-EQUIV OK, game_70200.c (u8 *format definition) OK, game_204310.c ((u8 *)&D_800AB254) OK (D4L 2026-11-29b); with the current s32 prototype full=69 text=65 reloc=4 shape=23 (frame 0x58). Fix vs D3Z: alpha = D_800E0A94 at the top (no base local), shade = alpha, then-arm alpha = D_800E0A95 read back after the store, else-arm alpha = (alpha * fade) >> 8; this also brings the lui s3 XBB hoist
/* Text-identical (RELOC-EQUIV OK for the whole TU, D4L 2026-11-29b) once func_15042E3C takes a pointer:
 * include/game_functions.h `void func_15042E3C(u8 *, ...);` + game_70200.c `void func_15042E3C(u8 *format, ...)`
 * + the other callers without their (s32) casts. With the s32 prototype the (s32)&D_800AB84C loop argument is
 * PRE-hoisted and spilled (frame 0x58, full=69). alpha starts as D_800E0A94 and the then-arm reads the stored
 * u8 back (`alpha = D_800E0A95;`): the read keeps alpha a real variable (v1 pieces, sw at the arm end). */
void func_151E22BC(void);
extern s8 D_8008FDA0;
extern s8 D_8008FDC4;
extern s8 D_8008FDDC;
extern s8 D_8008FDE0;
extern s8 D_8008FE40;
extern s8 D_8008FE9B[];
extern s8 D_8008FE9C[];
extern s8 D_8008FEC4[];
extern s8 D_800AB68C[];
extern s8 D_800AB691[];
extern u8 D_800AB844[];
extern u8 D_800AB848[];
extern u8 D_800AB84C[];
extern f32 D_800AB990;

void func_151E0424(void) {
    s32 shade;
    s32 fade;
    s32 count;
    s32 sel;
    s32 sum;
    s32 item;
    f32 step;
    s32 alpha;
    s32 x;
    s32 v;

    alpha = D_800E0A94;
    if (*(s8 *)(D_8008FDD4 + 0x2C) != 0) {
        shade = alpha;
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
            alpha = D_800E0A95;
            if (D_800E0A96 != 2) {
                shade = alpha;
            }
        } else {
            fade = D_800E0A95 + (frameTicks << 5);
            if (fade >= 0x100) {
                fade = 0xFF;
            }
            D_800E0A95 = fade;
            alpha = (alpha * fade) >> 8;
            if (alpha >= 0xFE) {
                alpha = 0xFF;
            }
        }
        count = D_8008FE9B[*(s8 *)(D_8008FDD4 + 0x2C)];
        D_8008FDA0 = 0;
        D_8008FDC4 = 0;
        D_800E0B8C = 0;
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
            x = 0x8C - ((count * 0x1C) >> 1);
            for (fade = 0; fade < count; fade++) {
                func_150432FC(0x53, x);
                item = *(s16 *)((u8 *)D_800AB68C + (sum + fade) * 10);
                if (fade == sel && D_8008FE2C == 0) {
                    item += 1;
                }
                func_15042E3C(D_800AB84C, item);
                x += 0x1C;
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
                modeOptions[0] = *(s8 *)(D_8008FDD4 + 0x41);
                v = D_800AB691[*(s8 *)(D_8008FDD4 + 0x42) * 10];
                if (v < 0) {
                    D_800E0B90[0] = D_8008FEC4[(-v - 1) << 2];
                } else {
                    D_800E0B90[0] = 0;
                }
                D_8008FE40 = 1;
            } else {
                D_800E0A96 = 2;
                *(u16 *)(D_8008FDD4 + 0x20) &= 0xFFDF;
            }
        }
    }
}
