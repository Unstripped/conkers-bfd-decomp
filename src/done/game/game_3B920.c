#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_3B920.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_medium_single_function_units.md
 */

void func_100226F0(void *, s32);
s32 proximitySpheresLoad(s32);
void recordResourcesLoad(void);
void recordTableBuild(void);
void func_1500E5C0(void);
void func_15012370(void);
void func_150127B0(void);
void func_151645C4(s32);
void fogPresetsInit(s32);
void func_151872B0(s32);
void textureScrollControlsReset(void);
void func_151EF640(s32);
void func_15008B90(void);
void func_15008BE0(void);
void recordSlotResourcesLoad(s32);
void func_15012FE0(void);
void ambientParticlesInit(void);
extern s8 D_80088B60;
extern s8 D_8008CD00;
extern void (*D_80082D90[])(void);
extern void *levelSettings;
extern s32 D_800BE4E0;
extern u8 *gameFlags;
extern s8 effectTraversalDepth;
extern s32 effectTraversalNext;
extern u8 D_800DD404;
extern s8 levelTextureFrame;
extern s8 levelTextureFrameTimer;
extern s32 D_800E0930;
extern s32 D_800E0934;
extern s32 D_800E0940;
extern s8 D_800E0A10;

void func_1500E470(s32 arg0) {
    u8 temp_v0;

    effectTraversalDepth = -1;
    func_100226F0(&effectTraversalNext, 0x18);
    D_800DD404 = 0xFF;
    levelTextureFrame = 0;
    levelTextureFrameTimer = 0;
    D_800E0930 = 0;
    D_800E0934 = 0;
    D_800E0940 = 0;
    D_8008CD00 = 0;
    D_80088B60 = 0;
    D_800BE4E0 = 0;
    {
        s8 result = func_15012720();

        D_800E0A10 = result;
    }
    func_15012370();
    func_151EF640(0x40);
    fogPresetsInit(arg0);
    proximitySpheresLoad(arg0);
    func_150127B0();
    textureScrollControlsReset();
    func_15008BE0();
    func_15008B90();
    func_1500E5C0();
    temp_v0 = *((u8 *)levelSettings + 0xA);
    if (temp_v0 != 0) {
        D_80082D90[temp_v0]();
    }
    recordSlotResourcesLoad(arg0);
    recordTableBuild();
    recordResourcesLoad();
    func_151872B0(arg0);
    ambientParticlesInit();
    func_15012FE0();
    temp_v0 = (gameFlags[4] & 0x80) == 0;
    func_151645C4(temp_v0);
}
