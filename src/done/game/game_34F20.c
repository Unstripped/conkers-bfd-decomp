#include "types.h"
#include "game_functions.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/game/game_34F20.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_early_callback_state_groups.md
 */

void func_15000090(void);
void func_15005270(void);
void cutsceneRequestClear(void);
void func_15015F40(s16, s32);
void func_15017300(s16, s16);
void func_150175E0(void);
void func_150177F8(void);
void func_1503FB08(void);
void func_15089BB0(void);
extern u8 D_80087280[];
extern s8 D_800BE938;
extern u8 levelJustLoaded;
extern u8 D_800BE9ED;
extern s32 currentLevel;
extern s32 nextLevel;
extern u8 D_800D18A8;
extern s32 D_800D2138;
extern u8 warpDestinationEntries;

void func_15007A70(s16 arg0, s16 arg1, s16 level) {
    levelJustLoaded = 2;
    func_1503FB08();
    currentLevel = nextLevel = level;
    warpsReset(warpDestinationEntries);
    cutsceneRequestClear();
    func_15005270();
    func_15017300(arg0, arg1);
    func_15015F40(D_80087280[D_800D2138], level);
    func_150175E0();
    func_150177F8();
    func_15089BB0();
    func_15000090();
    D_800BE938 = 1;
    D_800D18A8 = 0;
    D_800BE9ED = 0;
}
void func_150006E0(s32);
void func_15000AC0(void);
void func_15002F40(s32);
void func_15002FB4(s32);
void collisionSetsBuild(s32);
void collisionTreesBuild(void);
void func_150039B0(s32);
void func_15004574(void);
void func_15004D50(void);
void func_15004E00(void);
void actorMatricesAllocate(void);
void func_15004F00(void);
void func_15004F10(void);
void levelNodeListsReset(void);
void cutsceneStateReset(s32);
void pendingCutsceneStart(void);
void func_15008840(void);
void func_15008870(s32);
void func_15008930(s32);
void func_15008A60(void);
void func_15008DD0(void);
void func_15009150(s32);
void lightStateReset(void);
void scenePointsInit(void);
void recordStateReset(void);
void modelCacheReset(void);
void func_1500E470(s32);
void func_1500E70C(s32);
void func_1500E738(void);
void func_15012780(void);
void func_15012F90(void);
void func_15013000(void);
void func_15015910(void);
void func_15015E80(void);
void func_150162B0(void);
void func_15016370(void);
void func_150163D0(s32);
void dialogueReset(void);
void func_15016670(void);
void func_15016690(s32);
void func_1501748C(s16);
void func_15017578(s32);
void healthHudInit(void);
void func_15017868(void);
void func_1501A220(s32, s32);
void viewTintLightUpdate(s32);
void func_1501BB20(void);
void rumbleStopAll(void);
void levelRomRangesLoad(void);
void func_1502AAF0(void);
void func_1502AAF8(s32);
void func_15044370(void);
void func_1507DFE4(s32, s32);
s32 func_1507E114(s32);
void func_15080200(void);
void pathNodesLoad(void *);
void func_1509BBA0(s32);
s32 func_1509C2A4(void);
void saveGameOnLevelChange(void);
void func_1510B070(s32);
void func_1511F980(void);
void func_15125690(void *, s32);
void fogPresetsInit(s32);
void func_15181E18(s32);
void lightWavesReset(void);
void func_151BF340(s32, s32);
void func_151D8DE8(void);
void func_151E562C(void);
s8 effectivePlayerCount(void);
void func_100014C4(s32);
void func_10003ACC(s32, s32, s32);
void func_10004308(void);
void func_1000F248(s32);
void func_10011FEC(void);
void func_100125CC(s32);
void func_150000B0(void);
void func_15000AD0(s32);
void levelAssetsLoad(s32);
void func_150039E0(s32, s32);
void func_150045C4(s32);
void func_15005290(s32, s32);
void func_1500C1E0(void);
void func_150169A0(s32);
void func_15017930(s32);
void func_15085710(s32, s32, s32);
void scenePointActorUpdate(void *);
void menuClearPreviewActors(void);
extern s32 audioBufferReleasePending;
extern s32 maxPlayerIndex;
extern void *levelSettings;
extern s8 savedWarpEntry;
extern s32 D_800BE3E4;
extern u8 multiplayerActive;
extern s8 frameDeltaHistoryIndex;
extern s8 frameDeltaHistoryCount;
extern s32 frameTicks;
extern s32 D_800BE9E8;
extern s32 previousLevel;
extern s8 slowMotionDivisor;
typedef struct Game34F20Actor {
    s32 field_0;
    u8 pad4[0x123];
    u8 field_127;
    u8 pad128[0x204];
} Game34F20Actor;

extern Game34F20Actor actors[];
extern u8 D_800D121C[];
extern s16 activePlayerMask;
extern u8 healthSliceCount;
extern u8 displayedHealthSlices;
extern s8 autosavePending;
extern void *gameFlags;
extern s32 generatedQuadEffectCount;
extern u8 D_800DDE38;
extern s32 D_800E0920;
extern s8 D_800E0A00;
extern u8 menuState;
extern u8 D_800E0B99;
extern u8 D_800E0BD1;
extern u8 cutsceneState;

void levelLoad(void) {
    s32 i;
    s32 resource;
    s32 slot;
    s32 value;
    s32 j;
    s32 count;

    if (levelJustLoaded == 0) {
        levelJustLoaded = 1;
    }
    func_10004308();
    func_15002FB4(nextLevel);
    switch (nextLevel) {
    case 0x1A:
    case 0x24:
    case 0x2B:
    case 0x2D:
    case 0x30:
    case 0x33:
    case 0x34:
    case 0x3F:
        value = 0x103;
        if (nextLevel == 0x24) {
            value = 0xF3;
        }
        if (nextLevel == 0x33) {
            value -= 8;
        }
        if (nextLevel == 0x3F) {
            value -= 8;
        }
        if (nextLevel == 0x34) {
            value += 8;
        }
        break;
    case 0x13:
        value = 0xEB;
        if (!(*((u8 *)gameFlags + 0x11) & 4)) {
            value = *((s8 *)levelSettings + 0x11) + 0xEB;
        }
        break;
    default:
        value = *((s8 *)levelSettings + 0x11) + 0xEB;
        break;
    }
    func_100014C4(value);
    D_800E0A00 = 0;
    func_1500E738();
    modelCacheReset();
    generatedQuadEffectCount = 0;
    D_800E0920 = 0;
    func_15008840();
    audioBufferReleasePending = 1;
    resource = warpDestinationEntries;
    slot = func_1507E114((s32)&resource);
    if (menuState == 2) {
        resource = D_800E0BD1;
    }
    previousLevel = currentLevel;
    currentLevel = nextLevel;
    lightStateReset();
    lightWavesReset();
    frameDeltaHistoryIndex = 0;
    frameDeltaHistoryCount = 0;
    slowMotionDivisor = 0;
    levelNodeListsReset();
    if (D_800BE9ED != 0) {
        func_10003ACC(0xFF, 0xFF, 0xFF);
        D_800BE9ED = 0;
    } else {
        func_10003ACC(0, 0, 0);
    }
    if ((multiplayerActive == 0) && !(*((u8 *)gameFlags + 0x18) & 1)) {
        displayedHealthSlices = healthSliceCount = 3;
        func_15085710(0, 5, 3);
    }
    func_15002F40(currentLevel);
    rumbleStopAll();
    func_15015E80();
    func_150162B0();
    func_15017930(currentLevel);
    dialogueReset();
    func_1501A220(D_800BE9E8, 1);
    func_15012F90();
    func_15008A60();
    func_15000AC0();
    func_15012780();
    recordStateReset();
    func_15044370();
    func_15016670();
    func_15004F00();
    actorMatricesAllocate();
    func_15017868();
    fogPresetsInit(currentLevel);
    func_1502AAF0();
    func_1502AAF8(currentLevel);
    levelAssetsLoad(currentLevel);
    func_150039E0(currentLevel, 1);
    func_15004574();
    func_1511F980();
    collisionSetsBuild(currentLevel);
    collisionTreesBuild();
    func_150039B0(currentLevel);
    func_15017578(currentLevel);
    func_150045C4(currentLevel);
    cutsceneStateReset(currentLevel);
    func_150000B0();
    func_1000F248(currentLevel);
    func_100125CC(currentLevel);
    func_10011FEC();
    func_1501BB20();
    func_15008870(1);
    func_15008930(1);
    func_15016690(currentLevel);
    func_150169A0(currentLevel);
    func_15005290(currentLevel, resource);
    func_15016370();
    func_150006E0(currentLevel);
    func_1510B070(0);
    for (i = 0; i <= maxPlayerIndex; i++) {
        func_15125690(&cameras[i], 1);
    }
    func_1500E70C(currentLevel);
    func_150163D0(currentLevel);
    scenePointsInit();
    func_15000AD0(currentLevel);
    if (currentLevel == 0x1D) {
        menuClearPreviewActors();
    }
    func_1500E470(currentLevel);
    func_15009150(currentLevel);
    pathNodesLoad((void *)currentLevel);
    func_15008DD0();
    viewTintLightUpdate(0);
    func_15080200();
    frameTicks = 2;
    func_15015910();
    func_15004F10();
    func_1501748C(activePlayerMask);
    func_1500C1E0();
    func_15004E00();
    func_15004D50();
    pendingCutsceneStart();
    if (multiplayerActive == 0) {
        func_15085710(0, 9, D_800BE3E4);
    }
    if (func_1509C2A4() != 0) {
        savedWarpEntry = resource & 0xFF;
    }
    autosavePending = 1;
    func_1509BBA0(4);
    func_1509BBA0(1);
    func_15013000();
    if (slot != 0) {
        func_1507DFE4(resource, slot - 1);
    }
    func_151E562C();
    if ((D_800E0B99 != 0) || (D_800DDE38 == 2)) {
        u32 enabled = 1;

        if ((cutsceneState == 1U) || (D_800DDE38 == 1U)) {
            enabled = 0;
        }
        if (enabled) {
            count = effectivePlayerCount();
            for (j = 0; j < count; j++) {
                func_15181E18(j);
            }
        }
        D_800E0B99 = 0;
    }
    healthHudInit();
    levelRomRangesLoad();
    for (i = 0; i < 25; i++) {
        if ((actors[i].field_0 != 0) && (actors[i].field_127 != 0xFF)) {
            scenePointActorUpdate(&actors[i]);
        }
    }
    if ((D_800D18A8 != 0) && (currentLevel != 0x22)) {
        D_800D18A8 = 0;
        func_151BF340(0xFF, 1);
    }
    saveGameOnLevelChange();
    nextLevel = currentLevel;
    func_151D8DE8();
}
extern s32 triggerVolumeList;
extern s32 healthDebrisNodes;
extern s32 D_800D2548;
extern s32 D_800D3668;
extern s32 glowNodes;
extern void *D_800DF7C8[2];

void levelNodeListsReset(void) {
    s32 i;

    D_800D3668 = 0;
    triggerVolumeList = 0;
    glowNodes = 0;
    for (i = 0; i < 2; i++) {
        D_800DF7C8[i] = 0;
    }
    healthDebrisNodes = 0;
    D_800D2548 = 0;
}
extern u8 pendingCutscene;
extern s8 cutsceneSkipState;

void cutsceneRequestClear(void) {
    pendingCutscene = 0;
    cutsceneSkipState = 0;
}
extern u8 cutsceneTrackedActorsOnly;
extern s8 cutsceneStartOverrideSet;
extern s8 cutsceneViewedOverride;
extern s8 D_800C3671;
extern s8 cutsceneHidesSky;
extern s8 cutsceneSkyFill;
extern s8 cutscenePauseDisabled;
typedef struct Game34F20Slot {
    s16 field_0;
    u8 pad2[0xA];
    s8 field_C;
    u8 padD[0x2B];
} Game34F20Slot;

extern Game34F20Slot cutsceneResourceSlots[];
extern Game34F20Slot D_800C3D48[];
void cutsceneReset(s32);

void cutsceneStateReset(s32 unused) {
    s32 i;

    cutsceneTrackedActorsOnly = 0;
    D_800C3671 = 0;
    cutsceneViewedOverride = 0;
    cutsceneReset(0);
    cutsceneReset(1);
    cutsceneStartOverrideSet = 0;
    for (i = 0; i < 3; i++) {
        cutsceneResourceSlots[i].field_0 = 0;
        cutsceneResourceSlots[i].field_C = 0;
    }
    cutsceneHidesSky = 0;
    cutsceneSkyFill = 0;
    cutscenePauseDisabled = 0;
}

void func_1501D348(s32, s32, s32, s32, s32);
extern u8 pendingCutsceneFromIdle;
extern u8 cutsceneStartMode;
extern s32 D_800C3C94;

void pendingCutsceneStart(void) {
    s32 index = pendingCutscene - 1;

    if (pendingCutscene != 0) {
        if (pendingCutsceneFromIdle == 0) {
            cutsceneState = 2;
        }
        pendingCutscene = 0;
        func_1501D348(currentLevel, index, 0, cutsceneStartMode, D_800C3C94);
    }
}
