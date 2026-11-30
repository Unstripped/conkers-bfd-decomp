// func_151E43DC (src/game/game_20F9A0.c): stage 4 with prototype lever (stage 3 without): full=292 text=277 reloc=11 shape=48 with func_15042D94/func_15042E3C format param as u8 * (fdiff --shadow CURRENT 3735, 512/512 insns, frame 0x60, s0-s3); current s32 prototype: full=438 text=409 reloc=26 shape=104 (517 insns, hoisted (s32)D_800AB8E0/E4 spill temps). Tried: mode local (address-compare LFTR, worse), s8 index local (fixed table-index v1), j = i + n index local in the copy loop (Q1819), s8 choice (a1), flag merged into count, y declared first / s16 y, continue form, index reuse for D_800E0AC0[i], named score/time pointers (all no better). Next: uopt_trace -l 5 priorities: y must outrank the D_8008FE44 IV (22.3 vs y 17.75) so y takes s1
/* func_151E43DC first pass (D4C). Needs the LEVER: func_15042D94/func_15042E3C take the format
 * string as a pointer (`void func_15042D94(s32, s32, u8, u8 *, ...); void func_15042E3C(u8 *, ...);`
 * in include/game_functions.h, include/proto/game/game_70200.h, game_70200.c definition and the
 * other callers' `(s32)D_800AB8xx` casts). With the current s32 prototype the `(s32)D_800AB8E0` /
 * `(s32)D_800AB8E4` arguments inside the 0xB/0xC loop are hoisted as loop-invariant CSEs into spill
 * temps (517 insns, frame 0x68); with pointer parameters the code has the target's 512 insns, frame
 * 0x60 and s0-s3 + ra. Remaining: s1/s2 colouring swap (target colours y before the D_8008FE44
 * pointer IV, then &D_800E0C00 shares s1), v1/a0 swap (count/flag vs &D_800E0AC0 and the ready
 * counter), D_800E0AC0[i] in the y-loop coloured v1 in the target, t1 (&D_8008FD70) vs a3 shifting
 * the ugen ring by one register throughout. */
typedef struct {
    s16 value;
    s8 alternate;
    s8 selected;
} Game20F9A0Selection;

void func_1501D348(s32, s32, s32, u8, s32);
extern void func_151E2834(void);
extern s32 func_151F2CDC(void);
extern void func_151F2D6C(s32 arg0, s32 arg1);
extern void func_151E530C(void);
extern void *D_8008FDD4;
extern u8 D_8008FD80;
extern s8 D_8008FE44[];
extern s8 D_800E0C00[];
extern s8 D_8008FD70;
extern u8 menuState;
extern s16 D_800E0B9A;
extern u8 D_800C35EA;
extern void (*D_800E0A88)(void);
extern u8 D_8008FD74;
extern s8 playerActorCount;
extern s8 humanPlayerCount;
void func_10010F30(s32, s32, s32, s32, s32);
void func_150432FC(s16, s16);
void func_150916B4(s32, s32, s32, s32);
void func_151E4E00(void);
void func_151E557C(void);
extern Game20F9A0Selection D_800AB7BC[];
extern s8 D_800AB691[];
extern s8 D_800AB693[];
extern u8 D_800AB8CC[];
extern u8 D_800AB8D0[];
extern u8 D_800AB8D4[];
extern u8 D_800AB8E0[];
extern u8 D_800AB8E4[];
extern u8 D_800AB8E8[];
extern u8 D_800AB8EC[];
extern u8 D_800AB8F0[];
extern u8 D_800AB8F4[];
extern u8 D_800AB8F8[];
extern u8 D_800AB8FC[];
extern u8 D_800AB900[];
extern u8 D_800AB904[];
extern s8 D_8008FD88;
extern s16 D_8008FDCC;
extern s8 D_8008FE2C;
extern s8 D_8008FF3C;
extern s8 D_800BE91A;
extern u8 D_800C3C8C;
extern void *cameras;
extern s32 frameTicks;
extern s8 D_800E0AC0[4];
extern s8 D_800E0BC8[];
extern u8 D_800E0BDC;
extern s16 D_800E0C10[];
extern s32 D_800E0C18[];
extern u8 **textStringTable;
extern s32 menuStateTimer;

void func_151E43DC(void) {
    Game20F9A0Selection *entry;
    s8 index;
    s32 i;
    s32 j;
    s32 y;
    s8 choice;
    s32 count;
    s8 ready;
    s8 many;
    s8 stick;

    if (D_8008FD80 == 1) {
        index = D_800AB693[*(s8 *)((u8 *)D_8008FDD4 + 0x42) * 10];
        entry = &D_800AB7BC[index];
        choice = entry->alternate;
        if (*(s8 *)((u8 *)D_8008FDD4 + 0x42) == 0) {
            count = 1;
            for (i = 0; i < D_8008FD88; i++) {
                if (D_8008FE44[i] >= 0 && D_800E0AC0[D_800E0C00[i]] == 1) {
                    count = 0;
                }
            }
            if (count != 0) {
                choice = entry->selected;
            }
        } else if (D_800E0AC0[0] != 1) {
            choice = entry->selected;
        }
        func_1501D348(entry->value, choice, 0, 0, 0);
        D_8008FD80 = 0;
        return;
    }
    if (*(s8 *)((u8 *)D_8008FDD4 + 0x42) != 0xB && *(s8 *)((u8 *)D_8008FDD4 + 0x42) != 0xC) {
        func_151E530C();
    }
    if (D_8008FD80 == 2 || D_8008FD80 == 3 || D_8008FD80 == 4) {
        D_8008FDCC += frameTicks * 4;
        if (D_8008FDCC >= 0x100) {
            D_8008FDCC = 0xFF;
        }
        D_800E0BDC = 0xFF - D_8008FDCC;
        func_1504332C(0xFF, 0xFF, 0, D_8008FDCC);
        func_15042D94(0x94, 0x14, 0x81, D_800AB8CC, 0x4B);
        func_15042E3C(D_800AB8D0);
        func_1504332C(0xFF, 0xFF, 0xFF, D_8008FDCC);
        func_150432FC(0x94, 0x32);
        if (D_8008FD80 == 4) {
            *(s32 *)((u8 *)cameras + 0x2C) = 0x80000;
        }
        if (D_800AB691[*(s8 *)((u8 *)D_8008FDD4 + 0x42) * 10] < 0) {
            if (*(s8 *)((u8 *)D_8008FDD4 + 0x42) == 0xB || *(s8 *)((u8 *)D_8008FDD4 + 0x42) == 0xC) {
                y = 0x48;
                for (i = 0; i < D_8008FD88; i++) {
                    if (D_8008FE44[i] >= 0) {
                        func_15042D94(0x58, y, 0x81, D_800AB8D4, textStringTable[D_800E0AC0[i] + 0x5D]);
                        func_150916B4(0x8A, y, D_800E0C18[i], 0x80);
                        func_150916B4(0xBC, y, D_800E0C10[i], 0x80);
                        func_15042D94(0xA8, y, 0x80, D_800AB8E0);
                        func_15042D94(0xD6, y, 0x80, D_800AB8E4);
                        y += 0x12;
                    }
                }
            }
        } else {
            count = 0;
            for (i = 0; i < D_8008FD88; i++) {
                if (D_8008FE44[i] >= 0) {
                    count++;
                }
            }
            ready = 0;
            for (i = 0; i < 4; i++) {
                if (D_800E0AC0[i] == 1) {
                    ready++;
                }
            }
            many = ready >= 2;
            if (many) {
                func_15042D94(0x94, 0x32, 0x81, D_800AB8E8, 0x58);
            } else if (count == 1) {
                func_15042D94(0x76, 0x32, 0x81, D_800AB8EC, 0x52);
                func_15042D94(0xB2, 0x32, 0x81, D_800AB8F0, (D_800E0AC0[D_800E0C00[0]] == 1) ? 0x56 : 0x57);
            } else {
                for (i = 0; i < 4; i++) {
                    if (D_800E0AC0[i] == 1) {
                        func_15042D94(0x71 - ((D_800E0BC8[i] == 4) ? -0xC : 0), 0x32, 0x81, D_800AB8F4, D_800E0BC8[i] + 0x4C);
                        func_15042D94(((D_800E0BC8[i] == 4) ? 0x15 : 0) + 0xB7, 0x32, 0x81, D_800AB8F8, 0x56);
                        i = 4;
                    }
                }
            }
        }
        stick = D_800BE91A;
        if ((D_8008FF3C >= -30 && stick < -30) || (D_8008FF3C < 31 && stick >= 31)) {
            D_8008FE2C = 1 - D_8008FE2C;
            func_10010F30(0x62D, 0x4650, 0x40, 0, 0);
        }
        D_8008FF3C = stick;
        func_15042D94(0x53, 0xB4, 1, D_800AB8FC, (D_8008FE2C == 0) + 0x21);
        func_15042D94(0xD5, 0xB4, 1, (s32)D_800AB900, (D_8008FE2C == 1) + 0xE);
        func_15042D94(0x94, 0xB4, 1, (s32)D_800AB904, 0x1A);
        if ((D_800E0B9A & 0x8000) || menuStateTimer >= 0x961) {
            if (D_800C35EA == 1 && func_151F2CDC() == 1) {
                func_151F2D6C(0, 0x2DE0);
            }
            if (menuStateTimer >= 0x961) {
                D_8008FE2C = 1;
            }
            menuState = 7;
            if (D_8008FE2C == 0) {
                if (D_8008FD70 != 0) {
                    for (i = D_8008FD70; i < 0x10 - D_8008FD70; i++) {
                        j = i + D_8008FD70;
                        D_8008FE44[i] = D_8008FE44[j];
                        D_800E0C00[i] = D_800E0C00[j];
                    }
                    D_8008FD70 = 0;
                }
                D_800E0A88 = func_151E2834;
            } else {
                *(s8 *)((u8 *)D_8008FDD4 + 0x3F) = 4;
                if (D_8008FD80 == 3) {
                    menuState = 3;
                } else {
                    D_800E0A88 = func_151E4E00;
                }
            }
            D_8008FD74 = 8;
            D_8008FD80 = 0;
            func_151E557C();
            playerActorCount = 1;
            humanPlayerCount = 1;
        }
    } else if (D_800E0B9A != 0 || D_800C3C8C == 2) {
        D_8008FDCC = 0;
        D_8008FD80 = 2;
    }
    *(u16 *)((u8 *)D_8008FDD4 + 0x20) &= 0xFFDF;
}
