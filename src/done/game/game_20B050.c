#include "types.h"

/*
 * Reviewed source unit: src/game/game_20B050.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_code_selected_callback_groups.md
 */

void func_1501C730(s32, s32, s32, s32, s32);
void func_151E557C(void);
void func_1000E934(void);
void func_1000F1A8(void);
extern s8 playerActorCount;
extern s8 humanPlayerCount;
extern s8 D_8008FDA4;
extern s8 pauseRequested;
extern s8 D_800D2E40;
extern s8 menuState;

void func_151DDBA0(void) {
    D_800D2E40 = 0;
    func_1501C730(6, 0x1D, 0, 0, 1);
    menuState = 3;
    D_8008FDA4 = 0;
    pauseRequested = 0;
    func_151E557C();
    func_1000F1A8();
    func_1000E934();
    playerActorCount = 1;
    humanPlayerCount = 1;
}
