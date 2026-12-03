// func_151E43DC (src/game/game_20AE20.c): stage 4 with the prototype LEVER (stage 3 without): full=304 text=277 reloc=23 shape=60 (D8BQ, base f74181a2, scored with the lever prototype renamed into the copy; 511/511 insns, frame 0x60, s0-s3). LEVER: include/game_functions.h 'void hudLayoutQueueAt(s32, s32, u8, u8 *, ...);' (the game_70200.c definition and every (s32)D_800AB8xx caller cast follow; tested as a shadow header beside the copy). Draft adapted to the TU now defining its .bss (D_800E0AC0/D_800E0C00/menuButtons/fadeCompleteCallback/bestLapTimes/raceTotalTimes are this file's definitions; fadeSpeed, menuChoice, cutsceneEndHoldState, menuFadeInUpdate names). Diagnosis (uopt -l6): colouring order is i (s0, 24.1) > &D_8008FE44[i] uixa item (22.3) > ... > y (17.75): the IV item is ONE candidate across the count loop, the y-loop and the later loops, so it outranks y and takes s1 where the target gives y s1 and the IV s2 (and &D_800E0C00 then s2 instead of s1); count vs &D_800E0AC0 (v1/a0) swap in the first loop follows from the same order. Tried: a separate index j for the y-loop gives y=s1/IV=s2 exactly (full=270 text=224) but splits i so the first loop's i drops to a caller-saved register and one extra insn appears (stage 3); j only in the first loop is worse (493 ndiff). Also open: in the target D_800E0AC0[i] of the y-loop format argument is computed in the loop-test block into v1 (lui v1; addu v1,v1,s0 before bltz) where ours evaluates it after a0-a2 in ring temps; the ring is shifted by one from the first block (lui t8 vs t7 in the bne delay slot).
extern Game20F9A0Selection D_800AB7BC[];
void func_150916B4(s32, s32, s32, s32);
void func_151E4E00(void);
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
extern s8 D_8008FF3C;
extern s8 D_800BE91A;
extern u8 cutsceneEndHoldState;
extern void *cameras;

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
        menuFadeInUpdate();
    }
    if (D_8008FD80 == 2 || D_8008FD80 == 3 || D_8008FD80 == 4) {
        D_8008FDCC += frameTicks * 4;
        if (D_8008FDCC >= 0x100) {
            D_8008FDCC = 0xFF;
        }
        D_800E0BDC = 0xFF - D_8008FDCC;
        func_1504332C(0xFF, 0xFF, 0, D_8008FDCC);
        hudLayoutQueueAt(0x94, 0x14, 0x81, D_800AB8CC, 0x4B);
        hudLayoutQueue(D_800AB8D0);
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
                        hudLayoutQueueAt(0x58, y, 0x81, D_800AB8D4, textStringTable[D_800E0AC0[i] + 0x5D]);
                        func_150916B4(0x8A, y, raceTotalTimes[i], 0x80);
                        func_150916B4(0xBC, y, bestLapTimes[i], 0x80);
                        hudLayoutQueueAt(0xA8, y, 0x80, D_800AB8E0);
                        hudLayoutQueueAt(0xD6, y, 0x80, D_800AB8E4);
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
                hudLayoutQueueAt(0x94, 0x32, 0x81, D_800AB8E8, 0x58);
            } else if (count == 1) {
                hudLayoutQueueAt(0x76, 0x32, 0x81, D_800AB8EC, 0x52);
                hudLayoutQueueAt(0xB2, 0x32, 0x81, D_800AB8F0, (D_800E0AC0[D_800E0C00[0]] == 1) ? 0x56 : 0x57);
            } else {
                for (i = 0; i < 4; i++) {
                    if (D_800E0AC0[i] == 1) {
                        hudLayoutQueueAt(0x71 - ((D_800E0BC8[i] == 4) ? -0xC : 0), 0x32, 0x81, D_800AB8F4, D_800E0BC8[i] + 0x4C);
                        hudLayoutQueueAt(((D_800E0BC8[i] == 4) ? 0x15 : 0) + 0xB7, 0x32, 0x81, D_800AB8F8, 0x56);
                        i = 4;
                    }
                }
            }
        }
        stick = D_800BE91A;
        if ((D_8008FF3C >= -30 && stick < -30) || (D_8008FF3C < 31 && stick >= 31)) {
            menuChoice = 1 - menuChoice;
            func_10010F30(0x62D, 0x4650, 0x40, 0, 0);
        }
        D_8008FF3C = stick;
        hudLayoutQueueAt(0x53, 0xB4, 1, D_800AB8FC, (menuChoice == 0) + 0x21);
        hudLayoutQueueAt(0xD5, 0xB4, 1, (s32)D_800AB900, (menuChoice == 1) + 0xE);
        hudLayoutQueueAt(0x94, 0xB4, 1, (s32)D_800AB904, 0x1A);
        if ((menuButtons & 0x8000) || menuStateTimer >= 0x961) {
            if (D_800C35EA == 1 && func_151F2CDC() == 1) {
                func_151F2D6C(0, 0x2DE0);
            }
            if (menuStateTimer >= 0x961) {
                menuChoice = 1;
            }
            menuState = 7;
            if (menuChoice == 0) {
                if (D_8008FD70 != 0) {
                    for (i = D_8008FD70; i < 0x10 - D_8008FD70; i++) {
                        j = i + D_8008FD70;
                        D_8008FE44[i] = D_8008FE44[j];
                        D_800E0C00[i] = D_800E0C00[j];
                    }
                    D_8008FD70 = 0;
                }
                fadeCompleteCallback = func_151E2834;
            } else {
                *(s8 *)((u8 *)D_8008FDD4 + 0x3F) = 4;
                if (D_8008FD80 == 3) {
                    menuState = 3;
                } else {
                    fadeCompleteCallback = func_151E4E00;
                }
            }
            fadeSpeed = 8;
            D_8008FD80 = 0;
            func_151E557C();
            playerActorCount = 1;
            humanPlayerCount = 1;
        }
    } else if (menuButtons != 0 || cutsceneEndHoldState == 2) {
        D_8008FDCC = 0;
        D_8008FD80 = 2;
    }
    *(u16 *)((u8 *)D_8008FDD4 + 0x20) &= 0xFFDF;
}
