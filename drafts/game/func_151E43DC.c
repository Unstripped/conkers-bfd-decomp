// func_151E43DC (src/game/game_20AE20.c): stage 6: full=4 text=0 reloc=4 shape=4; TEXT-IDENTICAL (D10J, base b7a09f0e; kept as C in .scratch/D10J/game_20AE20.c). Needs two levers: (1) include/game_functions.h 'void hudLayoutQueueAt(s32, s32, u8, u8 *, ...);' (with s32 the D_800AB8xx string args are hoisted into spill temps, Q1844); (2) D_8008FF3C is this function's function-local 'static s8 D_8008FF3C = 0;' (ROM byte 0x00 at 0x8008FF3C, no other reference; Q1691/Q0564): as an extern its store stays ahead of the next call's argument setup and the ugen ring shifts one register from 0x151E497C on; game_20AE20.o(.data) (0x10 bytes, 1-byte payload) must be placed at 0x8008FF3C as for game_45B80. The 4 reloc lines are that .data plus D_800E0AC0+4 for splat's D_800E0AC4 (own .bss, same address). C levers: shift loop indexed by j with i as the Q2285 holder; one s32 temp for the first-loop flag, the human count, the y-loop character (temp = D_800E0AC0[i]) and the count==1 ternary (Q1417: 54/bucket(23) beats ready 22/3, v1/a0 as the target).
typedef struct {
    s16 value;
    s8 alternate;
    s8 selected;
} Game20F9A0Selection;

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
extern s8 D_800BE91A;
extern u8 cutsceneEndHoldState;
extern struct108 *cameras;

void func_151E43DC(void) {
    Game20F9A0Selection *entry;
    s8 index;
    s32 i;
    s32 j;
    s32 y;
    s8 choice;
    s32 temp;
    s8 ready;
    s8 many;
    s8 stick;
    static s8 D_8008FF3C = 0;

    if (D_8008FD80 == 1) {
        index = D_800AB693[*(s8 *)((u8 *)D_8008FDD4 + 0x42) * 10];
        entry = &D_800AB7BC[index];
        choice = entry->alternate;
        if (*(s8 *)((u8 *)D_8008FDD4 + 0x42) == 0) {
            temp = 1;
            for (i = 0; i < D_8008FD88; i++) {
                if (D_8008FE44[i] >= 0 && D_800E0AC0[D_800E0C00[i]] == 1) {
                    temp = 0;
                }
            }
            if (temp != 0) {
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
        hudLayoutSetPrimaryColor(0xFF, 0xFF, 0, D_8008FDCC);
        hudLayoutQueueAt(0x94, 0x14, 0x81, D_800AB8CC, 0x4B);
        hudLayoutQueue(D_800AB8D0);
        hudLayoutSetPrimaryColor(0xFF, 0xFF, 0xFF, D_8008FDCC);
        hudLayoutSetPosition(0x94, 0x32);
        if (D_8008FD80 == 4) {
            cameras->unk2C = 0x80000;
        }
        if (D_800AB691[*(s8 *)((u8 *)D_8008FDD4 + 0x42) * 10] < 0) {
            if (*(s8 *)((u8 *)D_8008FDD4 + 0x42) == 0xB || *(s8 *)((u8 *)D_8008FDD4 + 0x42) == 0xC) {
                y = 0x48;
                for (i = 0; i < D_8008FD88; i++) {
                    if (D_8008FE44[i] >= 0) {
                        temp = D_800E0AC0[i];
                        hudLayoutQueueAt(0x58, y, 0x81, D_800AB8D4, textStringTable[temp + 0x5D]);
                        func_150916B4(0x8A, y, raceTotalTimes[i], 0x80);
                        func_150916B4(0xBC, y, bestLapTimes[i], 0x80);
                        hudLayoutQueueAt(0xA8, y, 0x80, D_800AB8E0);
                        hudLayoutQueueAt(0xD6, y, 0x80, D_800AB8E4);
                        y += 0x12;
                    }
                }
            }
        } else {
            temp = 0;
            for (i = 0; i < D_8008FD88; i++) {
                if (D_8008FE44[i] >= 0) {
                    temp++;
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
            } else if (temp == 1) {
                hudLayoutQueueAt(0x76, 0x32, 0x81, D_800AB8EC, 0x52);
                temp = (D_800E0AC0[D_800E0C00[0]] == 1) ? 0x56 : 0x57;
                hudLayoutQueueAt(0xB2, 0x32, 0x81, D_800AB8F0, temp);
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
        hudLayoutQueueAt(0xD5, 0xB4, 1, D_800AB900, (menuChoice == 1) + 0xE);
        hudLayoutQueueAt(0x94, 0xB4, 1, D_800AB904, 0x1A);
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
                    for (j = D_8008FD70; j < 0x10 - D_8008FD70; j++) {
                        i = j + D_8008FD70;
                        D_8008FE44[j] = D_8008FE44[i];
                        D_800E0C00[j] = D_800E0C00[i];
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
            playerControllerChannelsReset();
            playerActorCount = 1;
            humanPlayerCount = 1;
        }
    } else if (menuButtons != 0 || cutsceneEndHoldState == 2) {
        D_8008FDCC = 0;
        D_8008FD80 = 2;
    }
    *(u16 *)((u8 *)D_8008FDD4 + 0x20) &= 0xFFDF;
}
