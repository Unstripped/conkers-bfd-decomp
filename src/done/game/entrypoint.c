#include "types.h"

/*
 * Reviewed source unit: src/game/entrypoint.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_medium_single_function_units.md
 */

void func_10023790(void *, void *, s32);
void func_100050A0(void *);
void func_100051E8(void);
void func_10008180(void);
void func_15000000(void);
void textureResourceSizesLoad(void);
void func_150061B0(void);
void func_15006234(void);
void func_15007A20(void);
void func_15007A70(s16, s16, s16);
void levelLoad(void);
void func_15008A60(void);
void fontLoadBank(s16);
void dialogueLoadExistsFlags(void);
void func_15017498(void);
void func_150186D0(void);
void hudLayoutReset(void);
void func_1509C120(void);
void func_150ADACC(s32);
void modeOptionsResetDefaults(void);
void func_151E50C8(void);
void unlockFlagsClear(void);

extern u8 levelChangeState;
extern s8 gfxTaskViewCountPending;
extern s32 D_800BE9E8;
extern s32 nextLevel;
extern s32 D_800BEA00;
extern s32 D_800BEA04;
extern u8 renderMesgQueue[];
extern u8 D_800BEA28[];
extern s16 gfxDoneMessages[];
extern s16 gfxTasksPending;
extern u8 D_800BEAAA;
extern s8 textResourceIndex;
extern s32 D_800D2C28;
extern u8 menuState;

void func_15007830(void) {
    func_15007A20();
    D_800D2C28 = 0;
    func_10023790(renderMesgQueue, D_800BEA28, 0x10);
    gfxDoneMessages[0] = 2;
    gfxDoneMessages[16] = 2;
    gfxTaskViewCountPending = 0;
    func_100050A0(renderMesgQueue);
    textureResourceSizesLoad();
    textResourceIndex = 0;
    func_10008180();
    func_15000000();
    dialogueLoadExistsFlags();
    unlockFlagsClear();
    gfxTasksPending = 0;
    func_150061B0();
    func_15006234();
    modeOptionsResetDefaults();
    fontLoadBank(0);
    func_15008A60();
    hudLayoutReset();
    levelChangeState = 5;
    D_800BEA04 = 0;
    D_800BEA00 = 1;
    D_800BEAAA = 1;
    func_1509C120();
    while (1) {
        switch (levelChangeState) {
        case 1:
        case 5:
            func_151E50C8();
            /* fallthrough */
        case 2:
            func_15017498();
            if (menuState == 2) {
                func_150ADACC(0x81280783);
            }
            func_15007A70(D_800BEA04, D_800BEA00, nextLevel);
            /* fallthrough */
        case 3:
            levelLoad();
            levelChangeState = 0;
            break;
        case 4:
            break;
        }
        func_100051E8();
        D_800BE9E8 = 0;
        func_150186D0();
    }
}
