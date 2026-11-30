// func_151DF574 (src/game/game_20AE20.c): stage 4: full=176 text=128 reloc=48 shape=48 (deadsweep, D3O whole-file copy; 625 insns and frame 0xC0 match, s0-s8 saved). D3O: the colour products are colored locals (target mflo v1/t0/t1, b=t2; that also fixes the ring phase at the top since t0-t2 leave the ring): 'ret = FF08[base]*b; green = FF08[base+1]*b; alpha8 = FF08[base+2]*b; func_1504332C((ret>>8)&0xFF, (green>>8)&0xFF, (alpha8>>8)&0xFF, fade)' - plain 'fade' (u8 prototype masks it; '& 0xFF' adds 2 moves), explicit &0xFF on the shifts (plain gives sra a0;andi t;move a0). -g3 frame = one home per declared local in declaration order from the top: target has exactly one s32 above again(184), so two products reuse dead locals (ret, alpha8) and 'green' replaces the old FAKE d. Remaining: s4/s5 swap (&D_800AB804 vs sum), a1/a2 swap (two global addresses, 189-264), v0/v1 (FF00 value 298-334), s3/s7/s5 permutation in the scan loop (row/FF08 ptr/order), move a1,zero position at 54-58, ring phase in the products and the tail; statics FF24/28/2C/30 + E9D00 still function-local (reloc .bss).
void func_10010F30(s32, s32, s32, s32, s32);
s32 func_1509CF28(s32, s32 *);
void func_1509D054(void);
void func_151E30C4(void);
extern s8 D_8008FD74;
extern void (*D_800E0A88)(void);
extern s8 D_800E0B94;
extern s8 D_8008FDB0;
extern s8 D_8008FF00;
extern u8 D_8008FF04;
extern u8 D_8008FF08[];
extern s8 D_800AB804[];
extern u8 D_800AB810[];
extern u8 D_800BE3DE;
extern s8 D_800BE91B;
extern u8 **D_800E0B88;

void func_151DF574(void) {
    s32 green;
    s32 again;
    s32 idx;
    s32 scan;
    s32 ret;
    s32 mask;
    s32 count;
    s32 sum;
    s32 alpha;
    s32 alpha8;
    s32 base;
    s8 row;
    s32 y;
    s32 h;
    s32 sound;
    s8 prevSel;
    s32 b;
    s32 fade;
    s32 baseAlpha;
    s8 order[24];
    static s32 D_800E9D00;
    static s8 D_8008FF24;
    static s8 D_8008FF28;
    static s8 D_8008FF2C;
    static u8 D_8008FF30;

    sound = 0;
    baseAlpha = D_800E0A94;
    do {
        again = 0;
        prevSel = D_8008FF00;
        if (D_800E0A96 == 1) {
            D_8008FF00 = D_8008FF00 - 1;
            if (D_8008FF00 < 0) {
                D_8008FF00 = 8;
            }
            D_8008FF2C = -1;
        } else if (D_800E0A96 == 2) {
            D_8008FF00 = D_8008FF00 + 1;
            if (D_8008FF00 >= 9) {
                D_8008FF00 = 0;
            }
            D_8008FF2C = 1;
        }
        do {
            sum = 1;
            idx = 0;
            mask = 0;
            count = 0;
            for (idx = 0; idx < D_8008FF00; idx++) {
                sum += D_800AB804[idx];
            }
            if (D_800E9D00 & 0x8000) {
                mask = -1;
            }
            if (D_8008FF00 == 8 && (D_800E9D00 & 2)) {
                mask |= 1;
            }
            if (D_8008FF00 == 7 && (D_800E9D00 & 4)) {
                mask |= 1;
            }
            if (D_8008FF00 == 6 && (D_800E9D00 & 0x1000)) {
                mask |= 1;
            }
            if (D_8008FF00 == 5 && (D_800E9D00 & 0x4000)) {
                mask |= 1;
            }
            if (D_8008FF00 == 4 && (D_800E9D00 & 0x1000000)) {
                mask |= 1;
            }
            if (D_8008FF00 == 3 && (D_800E9D00 & 0x2000000)) {
                mask |= 1;
            }
            if (D_8008FF00 == 2 && (D_800E9D00 & 0x4000000)) {
                mask |= 1;
            }
            ret = func_1509CF28(D_8008FF00, &idx);
            if (D_8008FF00 == 0) {
                mask |= 1;
            }
            if (ret != 0) {
                for (idx = 0; idx < D_800AB804[D_8008FF00] - 1; idx++) {
                    if (func_1509D08C(D_8008FF00, idx, &scan, 0) != 0) {
                        mask |= 1 << idx;
                    }
                    if ((1 << idx) & mask) {
                        count++;
                    }
                }
                func_1509D054();
                if (D_8008FF00 == 8 && D_800BE3DE != 0 && !(mask & 8)) {
                    mask |= 8;
                    count++;
                }
            } else {
                mask |= 1 << idx;
                count = 1;
            }
            if (count == 0) {
                D_8008FF00 += D_8008FF2C;
                if (D_8008FF00 >= 9) {
                    D_8008FF00 = 0;
                }
                if (D_8008FF00 < 0) {
                    D_8008FF00 = 8;
                }
            }
        } while (count == 0);
        if (D_800E0A96 == 1 || D_800E0A96 == 2) {
            if (prevSel == D_8008FF00) {
                D_800E0A96 = -1;
            } else {
                D_800E0A96 += 2;
                D_8008FF00 = prevSel;
            }
            again = 1;
        }
    } while (again != 0);
    alpha8 = D_800E0A96;
    if (alpha8 > 0) {
        alpha = D_800E0A95 - (frameTicks << 5);
        if (alpha <= 0) {
            alpha = 0;
            y = D_8008FF00;
            D_800E0A96 = -1;
            if (alpha8 == 3) {
                D_8008FF00 = y - 1;
                if (D_8008FF00 < 0) {
                    D_8008FF00 = 8;
                }
                D_8008FF2C = -1;
            } else {
                D_8008FF00 = y + 1;
                if (D_8008FF00 >= 9) {
                    D_8008FF00 = 0;
                }
                D_8008FF2C = 1;
            }
        }
    } else {
        alpha = D_800E0A95 + (frameTicks << 5);
        if (alpha >= 0x100) {
            alpha = 0xFF;
        }
    }
    D_800E0A95 = alpha;
    alpha = (alpha * baseAlpha) >> 8;
    if (alpha >= 0xFE) {
        alpha = 0xFF;
    }
    if (D_8008FF24 > 0) {
        D_8008FF24 -= 2;
    } else if (D_8008FF24 < 0) {
        D_8008FF24 += 2;
    }
    if (D_8008FF24 == 0 && D_800E0A95 == 0xFF) {
        if (D_800BE91B < -0x31) {
            D_8008FF28 = D_8008FDB0;
            D_8008FDB0 = D_8008FDB0 + 1;
            D_8008FF24 = -10;
            sound = 0x4FF;
        } else if (D_800BE91B >= 0x32) {
            D_8008FF28 = D_8008FDB0;
            D_8008FDB0 = D_8008FDB0 - 1;
            D_8008FF24 = 10;
            sound = 0x4FF;
        }
    }
    if (D_8008FDB0 < 0) {
        D_8008FDB0 = 0;
        D_8008FF24 = 0;
        sound = 0;
    }
    alpha8 = (u8)alpha;
    if (D_8008FDB0 >= count) {
        D_8008FDB0 = count - 1;
        D_8008FF24 = 0;
        sound = 0;
    }
    func_1504332C(0xFF, 0xFF, 0xFF, alpha8);
    func_15042D94(0x94, 0x4D, 0x81, (s32)D_800AB810, D_8008FF00 + 0x42);
    scan = 0;
    idx = 0;
    for (idx = 0; idx < count; idx++) {
        while (!((1 << scan) & mask)) {
            scan++;
        }
        order[idx] = scan;
        scan++;
    }
    base = D_8008FF00 + D_8008FF00 + D_8008FF00;
    func_1504332C(0xFF, 0, 0, alpha8);
    row = -1;
    if (count < 6) {
        y = 0x2F;
        h = count * 0xB;
    } else {
        y = 0x45 - D_8008FDB0 * 0xB - D_8008FF24;
        h = 0x37;
        if (y >= 0x30) {
            y = 0x2F;
        }
    }
    idx = count - 3;
    {
        for (scan = -3; scan < count + 3; scan++) {
            b = D_8008FF24 * 0xC;
            if (b < 0) {
                b = -b;
            }
            if (idx == D_8008FDB0) {
                b = 0xFF - b;
                if (b == 0xFF) {
                    fade = (D_8008FF30 * 2) & 0x7F;
                    if (fade >= 0x40) {
                        fade = 0x7F - fade;
                    }
                    b = fade + 0xC0;
                    D_8008FF30 += frameTicks;
                } else {
                    D_8008FF30 = 0x1F;
                }
            } else if (D_8008FF28 == idx) {
                b = b + 0x80;
            } else {
                b = 0x80;
            }
            if (idx == D_8008FDB0) {
                D_8008FF04 = order[idx];
            }
            if (y < 0x50) {
                fade = y * 0x19 - 0x6D6;
            } else if (h + 0x46 < y && y < h + 0x50) {
                fade = (u32)(h - y) + 10; // FAKE: stops uopt distributing (h-y+10)*25
                fade = fade * 0x19 + 0x6D6;
            } else {
                fade = 0xFF;
            }
            if (fade < 0) {
                fade = 0;
            }
            if (fade >= 0xFA) {
                fade = 0xFF;
            }
            if (alpha < fade) {
                fade = alpha;
            }
            ret = D_8008FF08[base] * b;
            green = D_8008FF08[base + 1] * b;
            alpha8 = D_8008FF08[base + 2] * b;
            func_1504332C((ret >> 8) & 0xFF, (green >> 8) & 0xFF, (alpha8 >> 8) & 0xFF, fade);
            if (y >= 0x46 && y < h + 0x50 && row == 0) {
                func_15042D94(0x94, y + 0xF, 0x81, *(s32 *)(D_800E0B88 + order[idx] + sum));
            }
            y += 0xB;
            idx++;
            if (idx >= count) {
                row++;
                idx = 0;
            }
        }
    }
    if (D_800E0A95 == 0xFF) {
        if (*(u16 *)(D_8008FDD4 + 0x20) & 4) {
            D_800E0A96 = 1;
            sound = 0x4FF;
        } else if (*(u16 *)(D_8008FDD4 + 0x20) & 8) {
            D_800E0A96 = 2;
            sound = 0x4FF;
        }
        if ((*(u16 *)(D_8008FDD4 + 0x20) & 0x10) && D_8008FF04 != 0xFF) {
            D_800E0B94 = 7;
            D_800E0A88 = func_151E30C4;
            *(u8 *)&D_8008FD74 = 3; // FAKE: keeps this constant 3 out of the hoisted const-3 web (fp)
            sound = 0x500;
        }
    }
    if (sound != 0) {
        func_10010F30(sound, 0x4650, 0x40, 0, 0);
    }
}
