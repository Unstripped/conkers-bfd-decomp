// func_151E0B70 (src/game/game_20BDA0.c): stage 6: full=38 text=36 reloc=2 shape=13; 517 insns = target, frame 0x58, s-regs match (only s0=D_8008FDD4). Remaining: (1) map block: target hoists li t9,-1/lui v0(D_800E9D00)/li t6,1 above bgez and colours const10=a1,base D_800AB68C=a0,field5=v1,flags=v0; ours hoists li t6,-1/li t9,5, 10=a0,base=v1,field=v0; (2) fill loop: target hoists li a0,-1 out of loop, ours li t7,-1 inside (ring t6-t9 shift after); (3) loop-1 end is D_800E0BA0+16 vs D_800E0BB0 (reloc only). Key facts: callee func_151E7F60 takes 2 args (K&R a2/a3 are vars); idx==id and j==old share locals; map=(s8*)((u8*)D_8008FEC4+(i<<2)) (i<<2 avoids shared sll CSE); i=-1-field5 computed before the if; u32 mask gives separate li t5,-1; step function-scope local after j sets frame.
typedef struct Game20BDA0G20BRec {
    s8 pad0[5];
    s8 field5;
    s8 pad6[2];
    s8 field8;
    s8 pad9;
} Game20BDA0G20BRec;
extern s8 D_8008FE40;
extern s8 D_8008FE44[];
extern s32 D_8008FEA4[];
extern s8 D_8008FEC4[];
extern Game20BDA0G20BRec D_800AB68C[];
extern u8 D_800AB854[];
extern u16 D_800BE930[];
extern u8 D_800E0B8C;
extern s8 D_800E0B90[];
extern u8 *D_800E0BA0[];
extern s8 D_800E0C00[];
void func_151E7F60(s32, s32);
void func_15060F28(u8 *, s32);

void func_151E0B70(void) {
    s32 alpha;
    s32 idx;
    s32 i;
    s32 found;
    s32 j;
    s32 step;
    s32 mode;
    s8 *map;
    u32 mask;
    s8 limit;
    s8 changed;

    map = 0;
    mask = -1;
    changed = 0;
    if (D_800E0A96 != -1) {
        *(u16 *)(D_8008FDD4 + 0x20) &= 0xFFDF;
        alpha = D_800E0A95 - (frameTicks << 5);
        if (alpha <= 0) {
            D_800E0A95 = 0;
            D_8008FDD4[0x3F] = D_800E0A96;
            D_800E0A96 = -1;
            for (i = 0; i < 4; i++) {
                if (D_800E0BA0[i] != 0) {
                    func_15060F28(D_800E0BA0[i], 1);
                    D_800E0BA0[i] = 0;
                }
            }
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
    func_1504332C(0xFF, 0xFF, 0xFF, alpha);
    i = -1 - D_800AB68C[*(s8 *)(D_8008FDD4 + 0x42)].field5;
    if (D_800AB68C[*(s8 *)(D_8008FDD4 + 0x42)].field5 < 0) {
        mode = 5;
        map = (s8 *)((u8 *)D_8008FEC4 + (i << 2));
        mask = D_8008FEA4[i];
        if (D_800E9D00 & 0x20) {
            mask |= 0x8000;
        }
        if (D_800E9D00 & 0x10) {
            mask |= 0x10000;
        }
        if (D_800E9D00 & 0x40) {
            mask |= 0x30;
        }
        if (D_800E9D00 & 0x80) {
            mask |= 0x43C0;
        }
        if (D_800E9D00 & 0x100) {
            mask |= 0xE0800;
        }
        if (D_800E9D00 & 0x10000) {
            mask |= 0xA;
        }
        if (D_800E9D00 & 0x20000) {
            mask |= 0x300000;
        }
    } else {
        mode = 1;
    }
    if (*(s8 *)(D_8008FDD4 + 0x2C) == 7) {
        limit = 2;
    } else {
        limit = 4;
    }
    D_800E0B8C = 0;
    if (mode == 5 && D_800AB68C[*(s8 *)(D_8008FDD4 + 0x42)].field8 != 8) {
        if (D_800E0BA0[0] == 0) {
            func_151E7F60(0, D_800E0B90[0]);
        }
        func_15042D94(0x94, 0x9B, 1, (s32)D_800AB854, 0x1A);
        D_800E0B8C = 1;
    }
    for (i = 1; i < 4; i++) {
        if (i < limit && alpha == 0xFF && (D_800BE930[i] & 0x1000)) {
            found = 0;
            for (idx = 0; idx < D_8008FE40; idx++) {
                if (D_8008FE44[idx] == i) {
                    D_8008FE40--;
                    found = 1;
                    for (j = idx; j < D_8008FE40; j++) {
                        D_8008FE44[j] = D_8008FE44[j + 1];
                        D_800E0B90[j] = D_800E0B90[j + 1];
                    }
                }
            }
            if (found == 0) {
                for (idx = 0; idx < D_8008FE40 && D_8008FE44[idx] < i; idx++) {
                }
                for (j = D_8008FE40; j > idx; j--) {
                    D_8008FE44[j] = D_8008FE44[j - 1];
                    D_800E0B90[j] = D_800E0B90[j - 1];
                }
                D_8008FE44[idx] = i;
                if (map != 0) {
                    D_800E0B90[idx] = map[i];
                } else {
                    D_800E0B90[idx] = i;
                }
                D_8008FE40++;
                if (D_800E0BA0[i] != 0) {
                    changed = 1;
                }
            }
        }
    }
    for (i = 0; i < D_8008FE40; i++) {
        D_800E0C00[i] = i;
        if (D_800E0B8C != 0) {
            step = 1;
            idx = D_8008FE44[i];
            j = D_800E0B90[i];
            if (((u16 *)(D_8008FDD4 + 0x22))[idx] & 8) {
                D_800E0B90[i]++;
                if (D_800E0B90[i] >= 0x16) {
                    D_800E0B90[i] = 0;
                }
            }
            if (((u16 *)(D_8008FDD4 + 0x22))[idx] & 4) {
                D_800E0B90[i]--;
                step = -1;
                if (D_800E0B90[i] < 0) {
                    D_800E0B90[i] = 0x15;
                }
            }
            if (!((1 << D_800E0B90[i]) & mask)) {
                do {
                    D_800E0B90[i] += step;
                    if (D_800E0B90[i] < 0) {
                        D_800E0B90[i] = 0x15;
                    }
                    if (D_800E0B90[i] >= 0x16) {
                        D_800E0B90[i] = 0;
                    }
                } while (!((1 << D_800E0B90[i]) & mask));
            }
            if (j != D_800E0B90[i] || changed != 0) {
                func_151E7F60(idx, D_800E0B90[i]);
            }
        }
    }
    for (i = D_8008FE40; i < 16; i++) {
        D_8008FE44[i] = -1;
    }
    if (alpha == 0xFF) {
        if (*(u16 *)(D_8008FDD4 + 0x20) & 0x10) {
            D_8008FD74 = 8;
            func_10010F30(0x500, 0x7D00, 0x40, 0, 0);
            D_800E0A96 = mode;
        }
        if (*(u16 *)(D_8008FDD4 + 0x20) & 0x20) {
            D_800E0A96 = 0;
            D_8008FE2C = 0;
        }
    }
    *(u16 *)(D_8008FDD4 + 0x20) &= 0xFFDF;
}
