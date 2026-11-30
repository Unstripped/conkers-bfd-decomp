// func_151E0424 (src/game/game_20AE20.c): stage 4: full=35 text=32 reloc=3 shape=16 (D3Z, was 145; insn 463 vs 464, frame 0x50 matches) -- measured with D3Zfunc_15042E3C(void *, ...) standing in for func_15042E3C (LEVER: pointer first param; with (s32) cast the &D_800AB84C cvt is PRE-hoisted+spilled -> frame 0x58). Fixes: separate loop x local (shade s0/fade s2/ptr+(-1) s1 now match), shade=base copy inside the outer if (move s0 in bb1), count load before the 3 sb zero stores, tail temp v with D_8008FEC4[(-v - 1) << 2] (separate -1 web, li t2,-1), modeOptions symbol (was D_800E0BE0), D_800AB68C via forward struct (file's typedef is below). Remaining: v0/v1 swap (target: D_800E0A94 ucvt CSE v1, lda D_800E0A95 v0, alpha&0xFF v1 -> lda must colour before the ucvt (adj 1.0 vs 1.5)); lui s3 %hi(D_8008FE9B) as1-XBB-hoisted into the first beqz slot (mine beqzl/lw ra); alpha piece in v1 across the D_8008FE2C toggle call block (target lw v1,0x30(sp) + sw v1 in jal slot)
/* LEVER (D3Z): func_15042E3C's first parameter must be a pointer (void * / char *), not s32: the (s32) cast makes
   a 'cvt s32 Adt' expression that uopt PRE-hoists out of the loop and spills (frame 0x58 vs 0x50); D3Zfunc_15042E3C stands
   in for it here (text-only test, reloc differs). With the s32 header prototype this draft scores ~full 100+. */
void func_151E22BC(void);
void D3Zfunc_15042E3C(void *, ...);
extern s8 D_8008FDA0;
extern s8 D_8008FDC4;
extern s8 D_8008FDDC;
extern s8 D_8008FDE0;
extern s8 D_8008FE40;
extern s8 D_8008FE9B[];
extern s8 D_8008FE9C[];
extern s8 D_8008FEC4[];
struct Game20BDA0G20BRec;
extern struct Game20BDA0G20BRec D_800AB68C[];
extern s8 D_800AB691[];
extern u8 D_800AB844[];
extern u8 D_800AB848[];
extern u8 D_800AB84C[];
extern f32 D_800AB990;
extern volatile s8 modeOptions[];
extern u8 D_800E0B8C;
extern s8 D_800E0B90[];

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
    s32 base;
    s32 v;

    base = D_800E0A94;
    if (*(s8 *)(D_8008FDD4 + 0x2C) != 0) {
        shade = base;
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
                D3Zfunc_15042E3C(D_800AB84C, item);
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
                ((s8 *)modeOptions)[0] = *(s8 *)(D_8008FDD4 + 0x41);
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
