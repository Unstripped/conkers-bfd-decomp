// func_151E1744 (src/game/game_20BDA0.c): stage 3: full=442 text=433 reloc=12 shape=202 (deadsweep); 704 vs 720 insns, frame 224 vs 200. Structure matches target (non-unrolled sltu loops via 'i=0; if (n>0) do{..i++;}while(&a[i]<&a[n])', mem-resident n/p/a8(u8), struct RGB idx). Remaining: regalloc: p gets s6 (target memory), D_800E0C00 address web takes s4 (target t3, columns in s4), columns s5, ra var in t5 (target $ra), extra s5/s6 saves; main-loop bnel vs slt+bnezl; const-3 multu hoist missing. Tried permuter (no progress), decl-order perms (no effect), p removal (worse), index/ptr final loop (worse).
extern s8 D_8008FDC4;
extern s8 D_800AB710[][12];
typedef struct G20_1744Rgb {
    u8 r;
    u8 g;
    u8 b;
} G20_1744Rgb;
extern G20_1744Rgb D_800AB62C[];
extern u8 D_800AB864[];
extern u8 D_800AB868[];
extern u8 D_800AB86C[];
extern u8 D_800AB870[];
extern u8 D_800AB874[];
extern u8 D_800AB878[];
extern u8 D_800AB87C[];
extern u8 D_800AB880[];
extern u8 D_800AB884[];
extern u8 D_800AB88C[];
extern u8 D_800AB890[];
extern u8 D_800AB894[];
extern u8 D_800AB898[];
extern s8 D_800E0BB0;
extern s8 D_800E0BB1;
extern s8 D_800E0BC8[];
extern s32 D_8008FF34;
s32 func_151E24F0(s32 *);

void func_151E1744(void) {
    s32 alpha;
    s32 columns;
    s32 lo;
    s32 hi;
    s32 sel[4];
    s8 counts[8];
    s8 ra;
    s16 x;
    s32 found;
    s16 y;
    s16 xs[4];
    s16 ys[4];
    s32 flags;
    s8 maxCount[4];
    s8 limit[4];
    s32 sound;
    s32 i;
    s16 k;
    s16 spacing;
    s32 v;
    u8 *p;
    s8 *cp;
    u8 a8;
    s32 n;

    sound = 0;
    flags = D_8008FF34;
    if (D_800E0A96 != -1) {
        *(u16 *)(D_8008FDD4 + 0x20) &= 0xFFDF;
        alpha = D_800E0A95 - (frameTicks << 5);
        if (alpha <= 0) {
            D_800E0A95 = 0;
            D_8008FDD4[0x3F] = D_800E0A96;
            D_800E0A96 = -1;
            return;
        }
        D_800E0A95 = alpha;
    } else {
        alpha = D_800E0A95 + (frameTicks << 5);
        if (alpha >= 0x100) {
            alpha = 0xFF;
        }
        D_800E0A95 = alpha;
    }
    a8 = alpha;
    func_1504332C(0xFF, 0xFF, 0xFF, a8);
    p = D_8008FDD4;
    {
        s8 *rec = D_800AB710[D_800AB690[*(s8 *)(p + 0x42) * 10 + 1]];
        s32 def;

        ra = rec[7];
        D_800E0BB0 = rec[0];
        D_800E0BC8[0] = rec[8];
        D_800E0BC8[1] = rec[9];
        D_800E0BC8[2] = rec[10];
        D_800E0BC8[3] = rec[11];
        n = D_8008FE40;
        if (n < 3) {
            lo = rec[1];
            hi = rec[2];
            def = rec[3];
        } else {
            lo = rec[4];
            hi = rec[5];
            def = rec[6];
        }
        for (cp = maxCount; cp < &maxCount[4]; cp++) {
            *cp = def;
            if (ra != 0 && cp >= &maxCount[1]) {
                *cp = ra;
            }
        }
    }
    columns = D_800E0BB0;
    i = 0;
    if (columns > 0) {
        do {
            counts[i] = 0;
            ys[i] = 0x6E;
            i++;
        } while (&ys[i] < &ys[columns]);
    }
    i = 0;
    if (n > 0) {
        do {
            counts[D_800E0C00[i]]++;
            i++;
        } while (&D_800E0C00[i] < &D_800E0C00[n]);
    }
    i = n;
    if (n < 16) {
        do {
            D_8008FE44[i] = -1;
            i++;
        } while (&D_8008FE44[i] < &D_8008FE44[16]);
    }
    for (i = 0; i < n; i++) {
        if (D_8008FE44[i] >= 0) {
            v = D_800E0C00[i];
            if (*(u16 *)(p + 0x22 + D_8008FE44[i] * 2) & 0xF) {
                sound = 0x4FF;
            }
            if (*(u16 *)(p + 0x22 + D_8008FE44[i] * 2) & 8) {
                D_800E0C00[i] = v + 1;
            }
            if (*(u16 *)(p + 0x22 + D_8008FE44[i] * 2) & 4) {
                D_800E0C00[i] -= 1;
            }
            if (*(u16 *)(p + 0x22 + D_8008FE44[i] * 2) & 2) {
                D_8008FDA0 += 1;
            }
            if (*(u16 *)(p + 0x22 + D_8008FE44[i] * 2) & 1) {
                D_8008FDA0 -= 1;
            }
            if (D_8008FDA0 < 0) {
                D_8008FDA0 = 0;
                sound = 0;
            }
            D_800E0C00[i] &= columns - 1;
            if (counts[D_800E0C00[i]] >= maxCount[D_800E0C00[i]]) {
                D_800E0C00[i] = v;
            }
            counts[D_800E0C00[i]]++;
            counts[v]--;
        }
    }
    i = 0;
    D_800E0BB1 = 1;
    if (columns > 0) {
        do {
            if (D_800E0BB1 < counts[i]) {
                D_800E0BB1 = counts[i];
            }
            i++;
        } while (&counts[i] < &counts[columns]);
    }
    i = 0;
    D_800E0BB1 += D_8008FDA0;
    v = D_800E0BB1 * columns;
    while (v < lo) {
        D_800E0BB1 += 1;
        D_8008FDA0 += 1;
        v = D_800E0BB1 * columns;
    }
    while (hi < v) {
        D_800E0BB1 -= 1;
        D_8008FDA0 -= 1;
        if (D_8008FDA0 < 0) {
            D_8008FDA0 = 0;
        }
        v = D_800E0BB1 * columns;
    }
    if (ra != 0 && D_800E0BB1 == 1) {
        ra = 1;
    }
    for (cp = limit; cp < &limit[4]; cp++) {
        v = D_800E0BB1;
        if (cp == &limit[1] && ra != 0) {
            v = ra;
        }
        *cp = v;
    }
    if (columns == 2) {
        if (*(u16 *)(p + 0x20) & 0x40) {
            D_8008FDC4 += 1;
        } else if (*(u16 *)(p + 0x20) & 0x80) {
            D_8008FDC4 -= 1;
        }
        if (n >= 3) {
            D_8008FDC4 = 0;
        }
        v = (s8)D_800E0BB1;
        if (D_8008FDC4 < -v) {
            D_8008FDC4 = -v;
        } else if (v < D_8008FDC4) {
            D_8008FDC4 = v;
        } else if (*(u16 *)(p + 0x20) & 0xC0) {
            sound = 0x4FF;
        }
        limit[0] += D_8008FDC4;
        limit[1] -= D_8008FDC4;
        for (cp = limit; cp != &limit[2]; cp++) {
            v = 8;
            if (cp == &limit[1] && ra != 0) {
                v = ra;
            }
            if (*cp <= 0) {
                *cp = 1;
            }
            if (v < *cp) {
                *cp = v;
            }
        }
    }
    spacing = 0x128 / columns;
    x = spacing >> 1;
    k = n;
    for (i = 0; i < columns; i++) {
        xs[i] = x;
        x += spacing;
        if (counts[i] < limit[i]) {
            do {
                D_8008FE44[k] = -2;
                D_800E0C00[k] = i;
                counts[i] += 1;
                k += 1;
            } while (counts[i] < limit[i]);
        }
    }
    i = 0;
    if (alpha == 0xFF) {
        if (*(u16 *)(p + 0x20) & 0x10) {
            D_800E0B94 = 7;
            D_800E0A88 = func_151E4314;
            D_8008FD74 = 8;
            sound = 0x500;
        } else if (*(u16 *)(p + 0x20) & 0x20) {
            D_800E0A96 = 4;
        }
    }
    *(u16 *)(p + 0x20) &= 0xFFDF;
    func_1504332C(0xFF, 0xFF, 0, a8);
    func_150432FC(0x94, ((D_800E0BB0 == 4) << 5) + 0x78);
    func_15042E3C((s32)D_800AB864, 0x1A);
    if (D_800E0BB0 > 0) {
        p = (u8 *)D_800E0BC8;
        do {
            x = xs[i];
            func_1504332C(D_800AB62C[*(s8 *)p].r, D_800AB62C[*(s8 *)p].g, D_800AB62C[*(s8 *)p].b, a8);
            func_150432FC(x, 0x50);
            v = *(s8 *)p;
            if (v == 4) {
                func_15042E3C((s32)D_800AB868, 9);
            } else if (v == 5) {
                func_15042E3C((s32)D_800AB86C, 8);
            } else if (v == 7) {
                func_15042E3C((s32)D_800AB870, 0xA);
            } else if (v == 8) {
                func_15042E3C((s32)D_800AB874, 0xB);
            } else if (v == 9) {
                func_15042E3C((s32)D_800AB878, 0x34);
            } else {
                func_15042E3C((s32)D_800AB87C, v + (v < 4 ? 0x59 : 0x4C));
            }
            i += 1;
            p += 1;
        } while (i < D_800E0BB0);
        i = 0;
    }
    found = func_151E24F0(sel);
    func_1504332C(0xFF, 0xFF, 0xFF, a8);
    if (k > 0) {
        cp = D_800E0C00;
        do {
            lo = *cp;
            if (k == D_800E0BB0) {
                ((s8 *)&flags)[lo] = 0;
            }
            v = ((s8 *)&flags)[lo];
            x = v + xs[lo];
            y = ys[lo];
            ((s8 *)&flags)[lo] = -v;
            if (((s8 *)&flags)[lo] < 0) {
                ys[lo] = y + 0x18;
            }
            func_150432FC(x, y);
            if (D_8008FE44[i] >= 0) {
                func_15042E3C((s32)D_800AB880, D_8008FE44[i] + 1);
                if (found != 0) {
                    func_15042E3C((s32)D_800AB884, sel[i] + 1);
                }
            } else {
                func_15042E3C((s32)D_800AB88C, 5);
            }
            i += 1;
            cp += 1;
        } while (i != k);
    }
    if (sound != 0) {
        func_10010F30(sound, (u16)(sound == 0x4FF ? 0x4650 : 0x7D00), 0x40, 0, 0);
    }
    if (D_800E0BB0 == 2) {
        func_15042D94(0x94, 0xB4, 0x81, (s32)D_800AB890, 0x3A);
        func_15042D94(0x7B, 0xB4, 0x81, (s32)D_800AB894, 0x3B);
        func_15042D94(0xAD, 0xB4, 0x81, (s32)D_800AB898, 0x3C);
    }
}
