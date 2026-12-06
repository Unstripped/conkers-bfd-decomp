#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_20AE20.c (game 0x1DD970..0x1E84B0)
 * One original TU: the former units game_20AE20, done/game_20B050, game_20B0D0, game_20BDA0
 * and game_20F9A0 (docs/evidence/boundaries/game/families/game_20ae20_single_tu.md).
 *
 * TODO: Implement these source-unit functions:
 * - modeOptionsResetDefaults
 * - func_151DDC20
 * - func_151DE8F0
 * - func_151DF574
 * - func_151E0424
 * - func_151E1744
 * - func_151E2834
 * - menuModeOptionsListUpdate
 * - func_151E43DC
 * - func_151E50C8
 * - func_151E565C
 * - func_151E5FF4
 * - func_151E6C1C
 * - menuClearPreviewActors
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

/* The TU's .bss, 0x800E0A80..0x800E0C2F, in address order; config/game/us-rodata.ld places it:
 * docs/evidence/data-layout/game_20ae20_bss.md. */
s16 textBlockIndex;
s16 D_800E0A82;
s8 D_800E0A84;
s8 D_800E0A85;
s8 D_800E0A86;
void (*fadeCompleteCallback)(void);
u8 D_800E0A8C;
s32 menuStateTimer;
u8 menuOpacity;
u8 menuFadeAlpha;
s8 menuPendingScreen;
u8 D_800E0A97;
u8 D_800E0A98;
s8 D_800E0A99;
s16 cachedScores[4];
u8 D_800E0AA8;
s8 D_800E0AA9;
s8 D_800E0AAA;
s8 D_800E0AB0[16];
s8 D_800E0AC0[16];
u8 D_800E0AD0[0x20];
u8 D_800E0AF0[0x98];
u8 **D_800E0B88;
u8 choicePickEnabled;
s8 D_800E0B90[4];
u8 menuState;
u8 previousMenuState;
u8 fadeOverlayAlpha;
u8 menuPulseAlpha;
u8 menuPulseFalling;
u8 D_800E0B99;
s16 menuButtons;
u8 *previewActors[4];
s8 D_800E0BB0;
s8 D_800E0BB1;
u8 D_800E0BB8[16];
s8 D_800E0BC8[4];
s16 D_800E0BCC;
s8 partnerActorIndex[2];
s8 D_800E0BD0;
u8 D_800E0BD1;
s8 D_800E0BD2;
s8 loadedTextKind;
u8 *textResource;
u8 **textStringTable;
u8 D_800E0BDC;
s8 modeOptions[0x1C];
s8 D_800E0C00[16];
s16 bestLapTimes[2];
s32 raceTotalTimes[2];
s8 matchOver;

extern s8 modeOptionDefaults[23];
extern s8 modeOptionMinimums[23];
extern s8 modeOptionMaximums[23];

void modeOptionsResetDefaults(void) {
    s32 i;

    for (i = 0; i < 23; i++) {
        modeOptions[i] = modeOptionDefaults[i];
    }
}

void modeOptionsValidate(void) {
    s32 i;

    for (i = 0; i < 23; i++) {
        if (modeOptions[i] < modeOptionMinimums[i] || modeOptionMaximums[i] < modeOptions[i]) {
            modeOptions[i] = modeOptionDefaults[i];
        }
    }
}
s32 func_151DDB94(s32 arg0) {
    return ~arg0;
}
void func_1501C730(s32, s32, s32, s32, s32);
void playerControllerChannelsReset(void);
void func_1000E934(void);
void func_1000F1A8(void);
extern s8 playerActorCount;
extern s8 humanPlayerCount;
extern s8 saveLoadStep;
extern s8 pauseRequested;
extern u8 D_800D2E40;

void func_151DDBA0(void) {
    D_800D2E40 = 0;
    func_1501C730(6, 0x1D, 0, 0, 1);
    menuState = 3;
    saveLoadStep = 0;
    pauseRequested = 0;
    playerControllerChannelsReset();
    func_1000F1A8();
    func_1000E934();
    playerActorCount = 1;
    humanPlayerCount = 1;
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_20AE20/func_151DDC20.s")
void func_151DE6CC(void) {

}
void menuFadeInUpdate(void);
extern s32 D_80000300;
extern u8 actors[];
extern s8 inputLockoutFrames;

void func_151DE6D4(void) {
    s32 timer;

    menuFadeInUpdate();
    *(s32 *)(actors + 0x25C) |= 0x200;
    *(f32 *)(actors + 0x18) = 1000.0f;
    if (D_80000300 == 0) {
        menuStateTimer = 0;
    }
    timer = menuStateTimer;
    if ((timer >= 0x14B) && (menuButtons & 0x8000)) {
        if (timer < 0x1E0) {
            menuStateTimer = 0x1E0;
            timer = menuStateTimer;
        }
        if ((timer >= 0x259) && (timer < 0x2D0)) {
            menuStateTimer = 0x2D0;
            timer = menuStateTimer;
        }
    }
    if (timer >= 0x349) {
        inputLockoutFrames = 2;
        menuState = 1;
        D_800D2E40 = 0;
        func_1501C730(6, 0x21, 0, 0, 1);
        fadeOverlayAlpha = 0xFF;
    }
}
void func_151DE85C(void);

void func_151DE7D4(void) {
    menuStateTimer = 0;
    menuPulseAlpha = 0;
    menuPulseFalling = 0;
    D_800E0A8C = 0;
    inputLockoutFrames = 2;
    func_151DE85C();
}
void saveRequestLoadOptions(void);
extern u8 fadeSpeed;
extern s8 optionsLoaded;

void func_151DE81C(void) {
    fadeSpeed = 4;
    fadeOverlayAlpha = 0;
    if (optionsLoaded == 0) {
        saveRequestLoadOptions();
    }
}
/* Call context: func_1501C730: unique active project prototype */
extern u8 D_8008FD80;
extern u8 *D_8008FDD4;

void func_151DE85C(void) {
    D_800D2E40 = 0;
    func_1501C730(6, 0x1D, 0, 0, 1);
    menuState = 3;
    D_8008FD80 = 1;
    inputLockoutFrames = 2;
    saveLoadStep = 0;
    *(s8 *)((u8 *)D_8008FDD4 + 0x3E) = 0;
    *(s8 *)((u8 *)D_8008FDD4 + 0x2B) = 5;
    *(s8 *)((u8 *)D_8008FDD4 + 0x2C) = (s8) *(s8 *)((u8 *)D_8008FDD4 + 0x2B);
}
void func_151DE8E8(void) {

}
#pragma GLOBAL_ASM("asm/nonmatchings/game_20AE20/func_151DE8F0.s")
typedef struct GameDF1BCActor {
    u8 pad0[0x1FF];
    u8 active;
    u8 pad200;
    s8 duration;
    u8 pad202[0x16];
    s32 animation;
    s16 frame;
    u8 pad21E[0x14];
    u8 animationId;
} GameDF1BCActor;
void func_1000DE1C(s32, s32);
void func_1001263C(s32, s32, s32);
u16 func_1000EA94(s32);
void saveRequestSaveOptions(void);
s32 actorFindScript(s32, s32);
void *findActorByUniqueId(u8);
s32 func_151F2CDC(void);
void soundOutputModeApply(void);
extern f32 menuSlideOffset;
extern u8 optionsCursor;
extern s8 D_8008FEF8;
extern u8 D_800AB800[];
extern s8 D_800BE9EC, currentActorIndex;
extern void *currentActor;
enum SoundOutputMode {
    SOUND_OUTPUT_STEREO = 0,
    SOUND_OUTPUT_SURROUND = 1,
    SOUND_OUTPUT_MONO = 2
};

extern s8 D_800E0BE9;
extern s32 unlockFlags;
void menuModeOptionsListUpdate();
extern s32 frameTicks;

void func_151DF1BC(void) {
    u32 buttons;
    s32 alpha;
    s32 animation;
    GameDF1BCActor *actor;

    actor = findActorByUniqueId(9);
    if (menuPendingScreen != -1) {
        alpha = menuFadeAlpha - (frameTicks << 5);
        if (alpha <= 0) {
            alpha = 0;
            D_8008FEF8 = D_8008FEF8 == 0;
            if (D_8008FEF8 == 0) {
                animation = 0xE;
                func_1001263C((randomU32() & 1) + 0xC8, 0x7D00, 0x40);
            } else {
                animation = 0xF;
                func_1001263C(randomU32() % 3U + 0xBE, 0x7D00, 0x40);
            }
            if (actor != NULL) {
                actor->animationId = animation;
                currentActor = actor;
                currentActorIndex = ((u8 *)currentActor - actors) / 0x32C;
                actor->animation = actorFindScript(0, actor->animationId);
                actor->frame = 0;
                actor->duration = 0x14;
            }
            menuPendingScreen = -1;
        }
        *(u16 *)(D_8008FDD4 + 0x20) &= 0xFFCF;
    } else {
        alpha = menuFadeAlpha + (frameTicks << 5);
        if (alpha >= 0x100) alpha = 0xFF;
    }
    menuFadeAlpha = alpha;
    alpha = (menuOpacity * alpha) >> 8;
    if (alpha >= 0xFE) alpha = 0xFF;
    if (D_8008FEF8 == 0) {
        menuModeOptionsListUpdate(0x200200, 0, 1, (u8)alpha, 1);
        if (optionsCursor == 9 && (*(u16 *)(D_8008FDD4 + 0x20) & 0xC)) {
            soundOutputModeApply();
            func_1000DE1C(D_800E0A97, 0);
            D_800E0A97 = func_1000EA94(D_800E0BE9);
        }
        buttons = *(u16 *)(D_8008FDD4 + 0x20);
        if ((buttons & 0x10) && optionsCursor == 0x15 && menuSlideOffset == 0.0f) {
            menuPendingScreen = 1;
            *(u16 *)(D_8008FDD4 + 0x20) &= 0xFFCF;
        }
        if (*(u16 *)(D_8008FDD4 + 0x20) & 0x20) saveRequestSaveOptions();
    }
    if (actor != NULL) {
        if (func_151F2CDC() == 1) {
            if (actor->active == 0) actor->active = 1;
        } else actor->active = 0;
    }
    if (D_8008FEF8 != 0) {
        if (*(u16 *)(D_8008FDD4 + 0x20) & 0x20) menuPendingScreen = 1;
        *(u16 *)(D_8008FDD4 + 0x20) &= 0xFFDF;
        if (D_8008FEF8 != 0) {
            hudLayoutSetPrimaryColor(0xFF, 0, 0, alpha);
            hudLayoutQueueAt(0x94, 0x14, 0x81, D_800AB800, 0x10);
        }
        D_800BE9EC = 0;
        if (unlockFlags & 0x400000) D_800BE9EC = 1;
        if (unlockFlags & 0x800000) D_800BE9EC = 2;
    }
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_20AE20/func_151DF574.s")
typedef struct Game20BDA0Record {
    u32 time;
    s32 score;
    s32 index;
    s8 status;
    u8 padD;
    s8 character;
    u8 padF;
} Game20BDA0Record;

void func_10010F30(s32, s32, s32, s32, s32);
void saveRequestLoadGame(s32);
void saveRequestEraseGame(s32);
void func_15017790(void);
void hudLayoutSetScale(f32);
void hudLayoutSetPosition(s16, s16);
void menuLoadSavedGame(void);
extern s8 D_80082BC0;
extern s8 activeSaveSlot;
extern s8 menuChoice;
extern u8 saveSlotScoreFormat[];
extern u8 saveSlotTimeFormat[];
extern u8 D_800AB828[];
extern u8 D_800AB82C[];
extern u8 D_800AB830[];
extern u8 D_800AB834[];
extern u8 D_800AB838[];
extern u8 D_800AB83C[];
extern u8 D_800AB840[];
extern s16 D_800BE3DC;
extern s8 savedGameLevel;
extern u8 savedWarpEntry;
extern s32 D_800BE3E4;
extern Game20BDA0Record saveSlots[];

void menuSaveSlotScreen(void) {
    s32 slot;
    u8 alpha;
    s32 sound;
    s32 score;

    alpha = menuOpacity;
    sound = 0;
    slot = *(s8 *)(D_8008FDD4 + 0x2C) - 3;
    if (menuChoice < 2) {
        if (*(u16 *)(D_8008FDD4 + 0x20) & 0xC) {
            menuChoice = 1 - menuChoice;
            sound = 0x62D;
        }
    } else if (*(u16 *)(D_8008FDD4 + 0x20) & 0xC) {
        menuChoice = 5 - menuChoice;
        sound = 0x62D;
    }
    hudLayoutSetPosition(0x94, 0x46);
    if (saveSlots[slot].index == -1) {
        menuChoice = 0;
    }
    if (slot == 2) {
        hudLayoutSetPrimaryColor(0xFF, 0x37, 0x37, alpha);
    } else if (slot == 1) {
        hudLayoutSetPrimaryColor(0x78, 0xFF, 0x16, alpha);
    } else {
        hudLayoutSetPrimaryColor(0x20, 0x55, 0xFF, alpha);
    }
    if (saveSlots[slot].index != -1) {
        s32 y;

        score = saveSlots[slot].score;
        y = 0;
        if (score == 0x7D00) {
            score = 1000000;
            hudLayoutSetScale(0.75f);
            y = 2;
        }
        hudLayoutQueueAt(0x70, y + 0x33, 0, saveSlotScoreFormat, score);
        hudLayoutSetScale(1.0f);
        {
            u32 seconds;
            u32 minutes;
            u32 time;

            time = saveSlots[slot].time;
            seconds = time % 60;
            time /= 60;
            minutes = time % 60;
            hudLayoutQueueAt(0xA4, 0x33, 0, saveSlotTimeFormat, time / 60, minutes, seconds);
        }
    }
    hudLayoutSetPrimaryColor(0xFF, 0xFF, 0xFF, alpha);
    if (saveSlots[slot].index >= 0) {
        hudLayoutQueueAt(0x94, 0xAF, 1, D_800AB828, 0x1A);
        hudLayoutSetPosition(0x58, 0xAF);
        if (menuChoice < 2) {
            hudLayoutQueue(D_800AB82C, (menuChoice == 0) + 0x16);
        } else {
            hudLayoutQueueAt(0x94, 0x91, 1, D_800AB830, 0x19);
        }
    } else {
        hudLayoutQueueAt(0x94, 0x6E, 1, D_800AB834, 0x31);
    }
    hudLayoutSetPosition(0xD0, 0xAF);
    if (menuChoice < 2) {
        if (saveSlots[slot].index >= 0) {
            hudLayoutQueue(D_800AB838, (menuChoice != 0) + 0x18);
        }
        if (menuChoice == 0) {
            if (*(u16 *)(D_8008FDD4 + 0x20) & 0x10) {
                s32 character;

                menuState = 7;
                fadeCompleteCallback = menuLoadSavedGame;
                fadeSpeed = 3;
                activeSaveSlot = slot;
                D_800BE3DC = -1;
                D_80082BC0 = 0;
                character = saveSlots[slot].character;
                saveRequestLoadGame(character);
                sound = 0x500;
            }
        } else if (*(u16 *)(D_8008FDD4 + 0x20) & 0x10) {
            menuChoice = 2;
            sound = 0x500;
        }
    } else {
        hudLayoutQueueAt(0x6C, 0xAF, 1, D_800AB83C, (menuChoice == 3) + 0x1F);
        hudLayoutQueueAt(0xBC, 0xAF, 1, D_800AB840, (menuChoice == 2) + 0x1D);
        if (*(u16 *)(D_8008FDD4 + 0x20) & 0x10) {
            if (menuChoice == 3) {
                menuChoice = 0;
                saveRequestEraseGame(slot);
                savedGameLevel = 0x29;
                savedWarpEntry = 0;
                D_800BE3E4 = 0;
                func_15017790();
                saveSlots[slot].status = 0x18;
                saveSlots[slot].score = 0;
                saveSlots[slot].index = -1;
                saveLoadStep = 0;
            } else {
                menuChoice = 1;
            }
            sound = 0x500;
        } else if (*(u16 *)(D_8008FDD4 + 0x20) & 0x20) {
            menuChoice = 1;
        }
        *(u16 *)(D_8008FDD4 + 0x20) &= 0xFFDF;
    }
    if (sound != 0) {
        func_10010F30(sound, 0x4650, 0x40, 0, 0);
    }
}
void func_151E22BC(void);
extern s8 D_8008FDA0;
extern s8 D_8008FDC4;
extern s8 D_8008FDDC;
extern s8 modeOptionsChanged;
extern s8 D_8008FE40;
extern s8 menuPageEntryCounts[];
extern s8 D_8008FE9C[];
extern s8 defaultSlotChoices[];
extern s8 modeMenuEntries[];
extern s8 D_800AB691[];
extern u8 D_800AB844[];
extern u8 D_800AB848[];
extern u8 D_800AB84C[];
extern f32 D_800AB990;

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
    s32 v;

    alpha = menuOpacity;
    if (*(s8 *)(D_8008FDD4 + 0x2C) != 0) {
        shade = alpha;
        if (menuPendingScreen != -1) {
            *(u16 *)(D_8008FDD4 + 0x20) &= 0xFFDF;
            fade = menuFadeAlpha - (frameTicks << 5);
            if (fade <= 0) {
                menuFadeAlpha = 0;
                D_8008FDD4[0x3F] = menuPendingScreen;
                if (menuPendingScreen == 2) {
                    modeOptionsChanged = 0;
                    D_8008FDDC = 1;
                    optionsCursor = 0;
                }
                func_151E22BC();
                menuPendingScreen = -1;
                return;
            }
            menuFadeAlpha = fade;
            alpha = menuFadeAlpha;
            if (menuPendingScreen != 2) {
                shade = alpha;
            }
        } else {
            fade = menuFadeAlpha + (frameTicks << 5);
            if (fade >= 0x100) {
                fade = 0xFF;
            }
            menuFadeAlpha = fade;
            alpha = (alpha * fade) >> 8;
            if (alpha >= 0xFE) {
                alpha = 0xFF;
            }
        }
        count = menuPageEntryCounts[*(s8 *)(D_8008FDD4 + 0x2C)];
        D_8008FDA0 = 0;
        D_8008FDC4 = 0;
        choicePickEnabled = 0;
        if (*(u16 *)(D_8008FDD4 + 0x20) & 0xC) {
            menuChoice = 1 - menuChoice;
            func_10010F30(0x62D, 0x4650, 0x40, 0, 0);
        }
        hudLayoutSetPrimaryColor(0xFF, 0xFF, 0xFF, shade);
        hudLayoutQueueAt(0x94, 0x7E, 1, D_800AB844, 0x1A);
        hudLayoutSetPrimaryColor(0xFF, 0xFF, 0xFF, alpha);
        hudLayoutQueueAt(0xD5, 0x7E, 1, D_800AB848, (menuChoice == 1) + 0x1B);
        if (alpha == 0xFF && menuChoice == 0) {
            if (count != 5 || (count == 5 && menuSlideOffset == 0.0f)) { // FAKE: redundant count == 5 re-test keeps the branch layout
                if (*(u16 *)(D_8008FDD4 + 0x20) & 1) {
                    menuSlideOffset = 1.0f;
                    *(s8 *)(D_8008FDD4 + 0x41) = *(s8 *)(D_8008FDD4 + 0x41) - 1;
                    func_10010F30(0x62D, 0x4650, 0x40, 0, 0);
                } else if (*(u16 *)(D_8008FDD4 + 0x20) & 2) {
                    menuSlideOffset = -1.0f;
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
                hudLayoutSetPosition(0x53, x);
                item = *(s16 *)((u8 *)modeMenuEntries + (sum + fade) * 10);
                if (fade == sel && menuChoice == 0) {
                    item += 1;
                }
                hudLayoutQueue(D_800AB84C, item);
                x += 0x1C;
            }
        } else {
            step = (f32)frameTicks * D_800AB990;
            if (menuSlideOffset < 0.0f) {
                menuSlideOffset += step;
                if (menuSlideOffset > 0.0f) {
                    menuSlideOffset = 0.0f;
                }
            } else if (menuSlideOffset > 0.0f) {
                menuSlideOffset -= step;
                if (menuSlideOffset < 0.0f) {
                    menuSlideOffset = 0.0f;
                }
            }
            if (menuChoice == 0 && menuSlideOffset != 0.0f) {
                *(u16 *)(D_8008FDD4 + 0x20) &= 0xFFEF;
            }
        }
        if (alpha == 0xFF && (*(u16 *)(D_8008FDD4 + 0x20) & 0x10)) {
            *(u16 *)(D_8008FDD4 + 0x20) &= 0xFFDF;
            if (menuChoice == 0) {
                menuPendingScreen = 4;
                modeOptions[0] = *(s8 *)(D_8008FDD4 + 0x41);
                v = D_800AB691[*(s8 *)(D_8008FDD4 + 0x42) * 10];
                if (v < 0) {
                    D_800E0B90[0] = defaultSlotChoices[(-v - 1) << 2];
                } else {
                    D_800E0B90[0] = 0;
                }
                D_8008FE40 = 1;
            } else {
                menuPendingScreen = 2;
                *(u16 *)(D_8008FDD4 + 0x20) &= 0xFFDF;
            }
        }
    }
}

void hudLayoutSetFlags(u8);
void func_151E2404(void);
extern s8 D_800AB690[];
extern s32 modeOptionRowMasks[];
extern u8 D_800AB850[];

void func_151E09DC(void) {
    s32 sp24;
    s32 alpha;

    hudLayoutSetPrimaryColor(0xFF, 0xFF, 0xFF, 0xFF);
    hudLayoutQueueAt(0x94, 0x7E, 1, D_800AB850, 0x1A);
    hudLayoutSetFlags(0x81);
    sp24 = modeOptionRowMasks[D_800AB690[*(s8 *)(D_8008FDD4 + 0x42) * 10]];
    if (menuPendingScreen == 0) {
        *(u16 *)(D_8008FDD4 + 0x20) &= 0xFFDF;
        alpha = menuFadeAlpha - (frameTicks << 5);
        if (alpha <= 0) {
            D_8008FDD4[0x3F] = 0;
            if (modeOptionsChanged != 0) {
                func_151E2404();
            }
            modeOptionsChanged = 0;
            menuPendingScreen = -1;
            return;
        }
        menuFadeAlpha = alpha;
    } else {
        alpha = menuFadeAlpha + (frameTicks << 5);
        if (alpha >= 0x100) {
            alpha = 0xFF;
        }
    }
    menuFadeAlpha = alpha;
    if (alpha != 0xFF) {
        *(u16 *)(D_8008FDD4 + 0x20) = 0;
    }
    menuModeOptionsListUpdate(sp24, 1, 0, alpha & 0xFF, 0);
    if (*(u16 *)(D_8008FDD4 + 0x20) & 0x20) {
        menuPendingScreen = 0;
    }
    *(u16 *)(D_8008FDD4 + 0x20) &= 0xFFDF;
}
typedef struct Game20BDA0G20BRec {
    s8 pad0[5];
    s8 field5;
    s8 pad6[2];
    s8 field8;
    s8 pad9;
} Game20BDA0G20BRec;
extern s8 D_8008FE44[];
extern s32 baseChoiceMasks[];
extern u8 D_800AB854[];
extern u16 D_800BE930[];
void menuSpawnPreviewActor(s32, s32);
void actorDestroy(u8 *, s32);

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
    if (menuPendingScreen != -1) {
        *(u16 *)(D_8008FDD4 + 0x20) &= 0xFFDF;
        alpha = menuFadeAlpha - (frameTicks << 5);
        if (alpha <= 0) {
            menuFadeAlpha = 0;
            D_8008FDD4[0x3F] = menuPendingScreen;
            menuPendingScreen = -1;
            for (i = 0; i < 4; i++) {
                if (previewActors[i] != 0) {
                    actorDestroy(previewActors[i], 1);
                    previewActors[i] = 0;
                }
            }
            return;
        }
        menuFadeAlpha = alpha;
    } else {
        alpha = menuFadeAlpha + (frameTicks << 5);
        if (alpha >= 0x100) {
            alpha = 0xFF;
        }
        menuFadeAlpha = alpha;
    }
    hudLayoutSetPrimaryColor(0xFF, 0xFF, 0xFF, alpha);
    if (((Game20BDA0G20BRec *)modeMenuEntries)[*(s8 *)(D_8008FDD4 + 0x42)].field5 < 0) {
        mode = 5;
        i = -((Game20BDA0G20BRec *)modeMenuEntries)[*(s8 *)(D_8008FDD4 + 0x42)].field5 - 1;
        map = (s8 *)((u8 *)defaultSlotChoices + (i << 2));
        mask = baseChoiceMasks[i];
        if (unlockFlags & 0x20) {
            mask |= 0x8000;
        }
        if (unlockFlags & 0x10) {
            mask |= 0x10000;
        }
        if (unlockFlags & 0x40) {
            mask |= 0x30;
        }
        if (unlockFlags & 0x80) {
            mask |= 0x43C0;
        }
        if (unlockFlags & 0x100) {
            mask |= 0xE0800;
        }
        if (unlockFlags & 0x10000) {
            mask |= 0xA;
        }
        if (unlockFlags & 0x20000) {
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
    choicePickEnabled = 0;
    if (mode == 5 && ((Game20BDA0G20BRec *)modeMenuEntries)[*(s8 *)(D_8008FDD4 + 0x42)].field8 != 8) {
        if (previewActors[0] == 0) {
            menuSpawnPreviewActor(0, D_800E0B90[0]);
        }
        hudLayoutQueueAt(0x94, 0x9B, 1, D_800AB854, 0x1A);
        choicePickEnabled = 1;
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
                if (previewActors[i] != 0) {
                    changed = 1;
                }
            }
        }
    }
    for (i = 0; i < D_8008FE40; i++) {
        D_800E0C00[i] = i;
        if (choicePickEnabled != 0) {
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
                menuSpawnPreviewActor(idx, D_800E0B90[i]);
            }
        }
    }
    for (i = D_8008FE40; i < 16; i++) {
        D_8008FE44[i] = -1;
    }
    if (alpha == 0xFF) {
        if (*(u16 *)(D_8008FDD4 + 0x20) & 0x10) {
            fadeSpeed = 8;
            func_10010F30(0x500, 0x7D00, 0x40, 0, 0);
            menuPendingScreen = mode;
        }
        if (*(u16 *)(D_8008FDD4 + 0x20) & 0x20) {
            menuPendingScreen = 0;
            menuChoice = 0;
        }
    }
    *(u16 *)(D_8008FDD4 + 0x20) &= 0xFFDF;
}
void func_151E2834(void);
void func_151E4314(void);
extern s8 D_8008FEE3[];
extern s8 D_800AB74C[][4];
extern u8 D_800AB858[];
extern u8 D_800AB85C[];
extern u8 D_800AB860[];

void func_151E1214(void) {
    s32 alpha;
    s8 *limits;
    s32 limit;
    s32 i;
    s32 x;

    if (menuPendingScreen != -1) {
        *(u16 *)(D_8008FDD4 + 0x20) &= 0xFFDF;
        alpha = menuFadeAlpha - (frameTicks << 5);
        if (alpha <= 0) {
            menuFadeAlpha = 0;
            D_8008FDD4[0x3F] = menuPendingScreen;
            menuPendingScreen = -1;
            return;
        }
        menuFadeAlpha = alpha;
    } else {
        alpha = menuFadeAlpha + (frameTicks << 5);
        if (alpha >= 0x100) {
            alpha = 0xFF;
        }
        menuFadeAlpha = alpha;
    }
    hudLayoutSetPrimaryColor(0xFF, 0xFF, 0xFF, alpha);
    limits = D_800AB74C[D_8008FEE3[-D_800AB690[*(s8 *)(D_8008FDD4 + 0x42) * 10 + 1]]];
    limit = *(limits - 1 + D_8008FE40);
    for (i = 0; i < D_8008FE40; i++) {
        if (D_8008FE44[i] >= 0) {
            if (((u16 *)(D_8008FDD4 + 0x22))[D_8008FE44[i]] & 9) {
                D_8008FDA0++;
                if (limit >= D_8008FE40 + D_8008FDA0) {
                    func_10010F30(0x4FF, 0x4650, 0x40, 0, 0);
                }
            }
            if (((u16 *)(D_8008FDD4 + 0x22))[D_8008FE44[i]] & 6) {
                D_8008FDA0--;
                if (D_8008FDA0 >= 0) {
                    func_10010F30(0x4FF, 0x4650, 0x40, 0, 0);
                }
            }
            if (D_8008FDA0 < 0) {
                D_8008FDA0 = 0;
            }
        }
    }
    if (limit < D_8008FE40 + D_8008FDA0) {
        D_8008FDA0 = limit - D_8008FE40;
    }
    limit = D_8008FE40 + D_8008FDA0;
    if (limit < 2) {
        limit = 2;
    }
    D_8008FDA0 = limit - D_8008FE40;
    for (i = D_8008FE40; i < limit; i++) {
        D_8008FE44[i] = -2;
        D_800E0C00[i] = 0;
    }
    for (i = limit; i < 16; i++) D_8008FE44[i] = -1;
    if (alpha == 0xFF && (*(u16 *)(D_8008FDD4 + 0x20) & 0x10)) {
        menuState = 7;
        fadeSpeed = 8;
        func_10010F30(0x500, 0x7D00, 0x40, 0, 0);
        if (D_800AB690[*(s8 *)(D_8008FDD4 + 0x42) * 10 + 2] == -1) {
            fadeCompleteCallback = func_151E2834;
        } else {
            fadeCompleteCallback = func_151E4314;
        }
    }
    hudLayoutQueueAt(0x94, 0x55, 1, D_800AB858, 0x1A);
    x = 0xA1 - D_8008FE40 * 13 - D_8008FDA0 * 10;
    for (i = 0; i < limit; i++) {
        hudLayoutSetPosition(x, 0x82);
        if (D_8008FE44[i] >= 0) {
            hudLayoutQueue(D_800AB85C, D_8008FE44[i] + 1);
            x += 0x1A;
        } else {
            hudLayoutQueue(D_800AB860, 5);
            x += 0x14;
        }
    }
    if (alpha == 0xFF && (*(u16 *)(D_8008FDD4 + 0x20) & 0x20)) {
        menuPendingScreen = 4;
    }
    *(u16 *)(D_8008FDD4 + 0x20) &= 0xFFDF;
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_20AE20/func_151E1744.s")
void func_151E43DC(void);

void func_151E2284(void) {
    D_8008FD80 = 3;
    menuFadeInUpdate();
    func_151E43DC();
    D_8008FD80 = 0;
}
extern s8 *D_80082BBC;

#define G20A_STATE ((s8 *)modeOptions)
void func_151E22BC(void) {
    s32 index;
    u8 *record;

    index = D_800AB690[*(s8 *)(D_8008FDD4 + 0x42) * 10];
    record = (u8 *)(D_80082BBC + index * 10);
    if (record[3] >= 5) {
        record[3] = 4;
    }
    if (record[3] < 0) {
        record[3] = 0;
    }
    if (*(s8 *)(record + 1) <= 0) {
        record[1] = 1;
    }
    G20A_STATE[2] = *(s8 *)(record + 1);
    G20A_STATE[3] = *(s8 *)(record + 2);
    G20A_STATE[0xB] = 0;
    G20A_STATE[0x10] = record[3];
    G20A_STATE[0x11] = record[4];
    switch (index) {
        case 0:
            G20A_STATE[4] = record[5];
            break;
        case 1:
        case 2:
            G20A_STATE[0xD] = record[5];
            G20A_STATE[0xE] = record[6];
            break;
        case 7:
            G20A_STATE[0x12] = record[5];
            break;
        case 5:
            G20A_STATE[0x11] = 0;
            G20A_STATE[0x12] = record[5];
            break;
        case 8:
        case 9:
            G20A_STATE[7] = record[5];
            G20A_STATE[0x13] = record[6];
            G20A_STATE[0x11] = 1;
            G20A_STATE[3] = 2;
            break;
        default: // FAKE: empty default block lowers the state-address web priority below record (record v0, state v1)
            break;
    }
    G20A_STATE[0x16] = record[8];
    G20A_STATE[6] = record[9];
    modeOptionsValidate();
}
#undef G20A_STATE
/* Unprototyped: the raw call passes modeOptions, which the callee ignores. */
void saveRequestSaveRecords();

void func_151E2404(void) {
    s8 *record;
    s32 index;

    index = D_800AB690[*(s8 *)(D_8008FDD4 + 0x42) * 10];
    record = D_80082BBC + (index * 10);
    record[0] = 0;
    record[1] = modeOptions[2];
    record[2] = modeOptions[3];
    record[3] = modeOptions[0x10];
    record[4] = modeOptions[0x11];
    switch (index) {
        case 0:
            record[5] = modeOptions[4];
            break;
        case 1:
        case 2:
            record[5] = modeOptions[0xD];
            record[6] = modeOptions[0xE];
            break;
        case 5:
        case 7:
            record[5] = modeOptions[0x12];
            break;
        case 8:
        case 9:
            record[5] = modeOptions[7];
            record[6] = modeOptions[0x13];
            break;
    }
    record[8] = modeOptions[0x16];
    record[9] = modeOptions[6];
    saveRequestSaveRecords(modeOptions);
}
extern u8 D_8008FE48[];
extern s8 D_800AB694[];
extern u8 connectedControllerMask;
extern s8 D_800E0BEE;
extern s8 D_80087270;

s32 func_151E24F0(s32 *outSlots) {
    s32 count;
    s32 i;
    s32 old;
    s32 slot;
    s8 used[4];
    s8 allowed[4];
    u8 mask;
    s16 available;

    if (outSlots == NULL) {
        partnerActorIndex[0] = 0;
        partnerActorIndex[1] = 0;
    }
    if (D_800AB694[*(s8 *)((u8 *)D_8008FDD4 + 0x42) * 10] == 8) {
        mask = 0;
        count = 0;
        if (D_800E0BEE != 0) {
            for (i = 0; i < 4; i++) {
                used[i] = 0;
            }
            for (i = 0; i < 4; i++) {
                if (D_8008FE44[i] >= 0) {
                    count++;
                    used[D_8008FE44[i]] = 1;
                    mask |= 1 << D_8008FE44[i];
                }
            }
            available = connectedControllerMask;
            mask = available & ~mask;
            if (count < 3 && mask != 0) {
                for (i = 0; i < 4; i++) {
                    allowed[i] = 1;
                    if (count == 1 && !(available & (1 << i))) {
                        allowed[i] = 0;
                    }
                }
                slot = 0;
                if (outSlots == NULL) {
                    for (slot = 16; slot >= count * 2; slot--) {
                        D_8008FE44[slot] = D_8008FE44[slot - count];
                        D_800E0C00[slot] = D_800E0C00[slot - count];
                    }
                    slot = count;
                    for (i = 0; i < 4 && slot < count * 2; i++) {
                        if (used[i] == 0 && allowed[i] != 0) {
                            old = slot - count;
                            D_8008FE44[slot] = i;
                            D_800E0C00[slot] = D_800E0C00[old];
                            partnerActorIndex[old] = slot;
                            (&D_80087270)[slot] = 10;
                            slot++;
                        }
                    }
                } else {
                    for (i = 0; i < 4 && slot < count; i++) {
                        if (used[i] == 0 && allowed[i] != 0) {
                            outSlots[slot] = i;
                            slot++;
                        }
                    }
                }
                return count;
            }
        }
    }
    return 0;
}

#pragma GLOBAL_ASM("asm/nonmatchings/game_20AE20/func_151E2834.s")
void func_1509CC94();
void propagateDescriptorDependencies(s32);
s32 loadResourceTable(s32, s32 *);
void unloadResourceTable(void);
u16 getDescriptorNextLevel(s32);
s32 getDescriptorWarpEntries(s32);
void func_15085710(s16, s32, s32);
void func_151E7EF8(void);
extern s8 D_80087260;
extern s8 D_8008FD70;
extern s8 D_8008FD94;
extern s16 D_8008FDAC;
extern u8 D_8008FDB4;
extern s16 D_8008FDBC;
extern s8 D_8008FF00;
extern u8 D_8008FF04;
extern s32 nextLevel;
extern s8 D_800BE618;
extern s8 D_800D18A8;
extern s8 D_800D23A8;
extern u8 warpDestinationEntries;

void func_151E30C4(void) {
    s32 sp2C;
    s32 sp28;
    s32 sp24;

    sp24 = 0;
    if (D_8008FDB4 != 0) {
        sp28 = D_8008FDAC;
    } else {
        loadResourceTable(D_8008FF00, &sp2C);
        lookupResourceDependencies(D_8008FF00, D_8008FF04, &sp28, &sp24);
        unloadResourceTable();
    }
    func_15017790();
    func_1509CC94(sp28);
    propagateDescriptorDependencies(sp28);
    nextLevel = getDescriptorNextLevel(sp28);
    func_15085710(0, 9, sp24);
    D_800BE3E4 = sp24;
    warpDestinationEntries = getDescriptorWarpEntries(sp28);
    if (D_8008FDB4 == 2) {
        warpDestinationEntries = D_800E0BD1;
    }
    D_8008FD70 = 0;
    D_800D23A8 = 0;
    D_8008FDBC = 0;
    activeSaveSlot = -1;
    menuState = 0;
    D_800E0B99 = 1;
    playerActorCount = 1;
    humanPlayerCount = 1;
    D_8008FD94 = 1;
    D_800BE618 = 1;
    D_80087260 = 3;
    if (unlockFlags & 0x200) {
        D_80087260 = 0x33;
    }
    D_80087270 = 0;
    D_800D18A8 = 0;
    D_800E0BB1 = 1;
    func_151E7EF8();
    D_800D2E40 = 1;
    func_1501C730(6, nextLevel, getDescriptorWarpEntries(sp28), 0, 1);
}
/* Call context: func_1501C730: unique active declaration in the allowed source */
extern void func_151F2D6C(s32 arg0, s32 arg1);
extern u8 cutsceneState;

void menuLoadSavedGame(void) {
    D_80087260 = 3;
    if (unlockFlags & 0x200) {
        D_80087260 = 0x33;
    }
    D_80087270 = 0;
    playerActorCount = 1;
    humanPlayerCount = 1;
    D_8008FD94 = 1;
    D_8008FDBC = 0;
    D_800BE618 = 1;
    D_800D23A8 = 0;
    menuState = 0;
    D_800D2E40 = 0;
    func_1501C730(6, (s32) savedGameLevel, (s32) savedWarpEntry, 0, 1);
    D_800E0B99 = 1;
    D_800E0BB1 = 1;
    func_151E7EF8();
}
f32 func_15047D60(f32);
f32 catmullRomEvaluate(f32 *, s32, f32);
extern f32 D_8008FE38;
extern f32 D_8008FE3C;
extern s8 D_8008FDE4;
extern s8 D_800E0BE3;
extern s8 D_800AB64C[];
extern u8 D_800AB89C[];
extern u8 D_800AB8A0[];
extern u8 D_800AB8A4[];
extern u8 D_800AB8A8[];
extern u8 D_800AB8AC[];
extern u8 D_800AB8B0[];
extern u8 D_800AB8B4[];
extern u8 D_800AB8B8[];
extern u8 D_800AB8BC[];
extern u8 D_800AB8C4[];
extern u8 D_800AB8C8[];

void menuModeOptionsListUpdate(mask, animate, slide, alpha, fade)
s32 mask;
s32 animate;
s32 slide;
u8 alpha;
s8 fade;
{
    s32 i;
    s32 j;
    s32 x;
    s32 y;
    s32 row;
    s32 count;
    s32 k;
    s32 half;
    s32 top;
    s32 rows;
    s32 step;
    s32 offset;
    s32 value;
    s32 orig;
    s32 kind;
    s32 selRow;
    s32 itemAlpha;
    f32 xs[15];
    f32 ys[14];
    f32 t;
    s8 shown;
    s32 old;
    s32 yoff;
    s32 x0;
    s32 x1;

    count = 0;
    for (i = 0; i < 23; i++) {
        if ((1 << i) & mask) {
            count++;
        }
    }
    half = count >> 1;
    k = half;
    if (slide && menuSlideOffset != 0.0f) {
        *(u16 *)(D_8008FDD4 + 0x20) &= ~3;
    }
    top = 0x46;
    if (animate) {
        rows = half;
        if (count >= 4 && (count & 1)) {
            rows = half + 1;
        }
        step = 0x82 / (rows + 1);
        if (count >= 4) {
            step -= 5;
        }
        for (i = 0; i < count; i++) {
            j = i + 1;
            ys[i + 1] = top;
            if (i == 0) {
                xs[j] = 148.0f;
                top += step;
            } else if (i < half) {
                xs[j] = 222.0f;
                top += step;
                if (i + 1 != half || (count & 1)) {
                    top += 0x10;
                }
            } else if (i == half) {
                if (count & 1) {
                    xs[j] = 222.0f;
                } else {
                    xs[j] = 148.0f;
                    top -= step;
                }
            } else {
                top -= step;
                top -= 0x10;
                xs[j] = 74.0f;
            }
        }
        top = 0x46;
        xs[0] = xs[count];
        ys[0] = ys[count];
        xs[count + 1] = xs[1];
        ys[count + 1] = ys[1];
        xs[count + 2] = xs[2];
        ys[count + 2] = ys[2];
        t = func_15047D60(D_8008FE38 * 3.14159f - 1.570795f) * 0.5f + 0.5f;
        k = 0;
        for (i = 0; i < 23; i++) {
            if (i < optionsCursor && ((1 << i) & mask)) {
                k++;
            }
        }
        if (k >= count) {
            k = 0;
        }
    }
    if (fade) {
        D_800E0A82 += 0x5C;
        if (D_800E0A82 >= 0x100) {
            D_800E0A82 = 0xFF;
        }
        itemAlpha = D_800E0A82;
        if (itemAlpha < 0) {
            itemAlpha = -itemAlpha;
        }
        itemAlpha = (alpha * itemAlpha) >> 8;
        if (itemAlpha >= 0xFE) {
            itemAlpha = 0xFF;
        }
        if (D_800E0A82 < 0) {
            shown = D_800E0A84;
        } else {
            shown = modeOptions[optionsCursor];
        }
    } else {
        D_800E0A82 = 0xFF;
        itemAlpha = alpha;
    }
    selRow = 0;
    offset = 0;
    row = 0;
    for (i = 0; i < 23; i++) {
        kind = D_800AB64C[offset + 1];
        if ((1 << i) & mask) {
            value = modeOptions[i];
            if (i == optionsCursor) {
                selRow = row;
            }
            if (animate) {
                x = catmullRomEvaluate(xs, k, t);
                y = catmullRomEvaluate(ys, k, t);
                k--;
                if (k < 0) {
                    k += count;
                }
            } else {
                y = top;
                x = 0x94;
                top += 0x22;
            }
            hudLayoutSetPrimaryColor(0xFF, 0xFF, 0xFF, itemAlpha);
            hudLayoutSetPosition(x, y);
            if (D_800AB64C[offset] >= 0) {
                hudLayoutQueue(textStringTable[D_800AB64C[offset]]);
            } else if (D_800AB64C[offset] < -1) {
                hudLayoutSetPosition(x, y + 9);
                hudLayoutQueue(D_800AB89C, -D_800AB64C[offset]);
                hudLayoutSetPosition(x, y + 0x16);
            }
            if (i == optionsCursor && D_8008FE38 <= 0.0f) {
                hudLayoutSetPrimaryColor(0xFF, 0xFF, 0xFF, itemAlpha);
                if (fade) {
                    value = shown;
                }
            } else if (fade) {
                hudLayoutSetPrimaryColor(0xFF, 0xFF, 0xFF, alpha);
            } else {
                hudLayoutSetPrimaryColor(0xFF, 0xFF, 0xFF, alpha >> 2);
            }
            if (kind < 0) {
                if (kind < -1) {
                    hudLayoutQueue(D_800AB8A0, value - kind);
                }
            } else {
                switch (kind) {
                case 0x7F:
                    hudLayoutQueue(textStringTable[value != 0]);
                    break;
                case 0x7E:
                    hudLayoutQueue(D_800AB8A4, value);
                    break;
                case 0x7A:
                    if (value == 0) {
                        hudLayoutQueue(D_800AB8A8, textStringTable[0x73]);
                    } else {
                        hudLayoutQueue(D_800AB8AC, value);
                    }
                    break;
                case 0x7B:
                    if (D_800E0BE3 >= 3) {
                        hudLayoutQueue(D_800AB8B0, textStringTable[0x2D]);
                    } else {
                        hudLayoutQueue(D_800AB8B4, value);
                    }
                    break;
                case 0x7C:
                    hudLayoutQueue(D_800AB8B8, value * 1000);
                    break;
                case 0x7D:
                    if (value >= 3) {
                        hudLayoutQueue(D_800AB8BC, value, textStringTable[0x72]);
                    } else {
                        hudLayoutQueue(textStringTable[0x73]);
                    }
                    break;
                default:
                    hudLayoutQueue(textStringTable[D_800AB64C[offset + value + 1]]);
                    break;
                }
            }
            row++;
        }
        switch (kind) {
        case 0x7A:
        case 0x7B:
        case 0x7C:
        case 0x7D:
        case 0x7E:
        case 0x7F:
            offset += 2;
            break;
        default:
            if (kind >= 0) {
                offset += modeOptionMaximums[i] + 2;
            } else {
                offset += 2;
            }
            break;
        }
        if (modeOptions[i] < modeOptionMinimums[i]) {
            modeOptions[i] = modeOptionMinimums[i];
            modeOptionsChanged = 1;
        }
        if (modeOptionMaximums[i] < modeOptions[i]) {
            modeOptions[i] = modeOptionMaximums[i];
            modeOptionsChanged = 1;
        }
    }
    offset = optionsCursor;
    top = 1;
    if (D_800E0A82 != 0xFF) {
        *(u16 *)(D_8008FDD4 + 0x20) = 0;
    }
    old = modeOptions[offset];
    orig = offset;
    if (D_8008FE38 <= 0.0f) {
        i = 0;
        if (animate) {
            if (*(u16 *)(D_8008FDD4 + 0x20) & 1) {
                modeOptions[offset]++;
                modeOptionsChanged = 1;
                i = 1;
            } else if (*(u16 *)(D_8008FDD4 + 0x20) & 2) {
                modeOptions[offset]--;
                modeOptionsChanged = 1;
                i = 1;
            } else if (*(u16 *)(D_8008FDD4 + 0x20) & 8) {
                D_8008FE3C = 0.075f;
            } else if (*(u16 *)(D_8008FDD4 + 0x20) & 4) {
                offset--;
                if (offset < 0) {
                    offset += 23;
                }
                top = 0;
                D_8008FE3C = -0.075f;
                D_8008FE38 = 1.0f;
            }
            if (i && offset == 2) {
                modeOptions[3] = 2;
            }
        } else {
            if (*(u16 *)(D_8008FDD4 + 0x20) & 4) {
                modeOptions[offset]--;
                modeOptionsChanged = 1;
                i = 1;
            } else if (*(u16 *)(D_8008FDD4 + 0x20) & 8) {
                modeOptions[offset]++;
                modeOptionsChanged = 1;
                i = 1;
            } else if (*(u16 *)(D_8008FDD4 + 0x20) & 2) {
                D_8008FE3C = 1.0f;
            } else if (*(u16 *)(D_8008FDD4 + 0x20) & 1) {
                offset--;
                if (offset < 0) {
                    offset += 23;
                }
                top = 0;
                D_8008FE38 = 0.0f;
            }
            if (i && offset == 2) {
                modeOptions[3] = 2;
            }
        }
        if (*(u16 *)(D_8008FDD4 + 0x20) & 0xF) {
            func_10010F30(0x4FF, 0x4650, 0x40, 0, 0);
        }
        if (modeOptions[offset] < modeOptionMinimums[offset]) {
            modeOptions[offset] = modeOptionMaximums[offset];
            modeOptionsChanged = 1;
        }
        if (modeOptionMaximums[offset] < modeOptions[offset]) {
            modeOptions[offset] = modeOptionMinimums[offset];
            modeOptionsChanged = 1;
        }
    }
    D_8008FE38 += D_8008FE3C * frameTicks;
    if (D_8008FE38 >= 1.0f) {
        offset++;
        if (offset >= 23) {
            offset -= 23;
        }
        D_8008FE3C = 0.0f;
        D_8008FE38 = 0.0f;
    } else if (D_8008FE38 <= 0.0f) {
        D_8008FE3C = 0.0f;
        D_8008FE38 = 0.0f;
    }
    while (top && !((1 << offset) & mask)) {
        offset++;
        if (offset >= 23) {
            offset -= 23;
        }
    }
    while (!top && !((1 << offset) & mask)) {
        offset--;
        if (offset < 0) {
            offset += 23;
        }
    }
    if (offset == orig && old != modeOptions[offset]) {
        D_800E0A82 = -0xFF;
        D_800E0A84 = old;
    }
    optionsCursor = offset;
    if (slide) {
        x0 = 100;
        x1 = 100;
        i = (x0 + menuSlideOffset * (x1 - x0)) * 0.5f;
        yoff = (D_8008FDE4 * 0x22 + 0x46) + menuSlideOffset * ((selRow - D_8008FDE4) * 0x22);
        i += 20.0f * func_15047D60(menuSlideOffset * 3.1415f);
        hudLayoutSetPrimaryColor(0xFF, 0xFF, 0xFF, alpha);
        hudLayoutQueueAt(i + 0x94, yoff, 1, D_800AB8C4, 0x1A);
        hudLayoutQueueAt(0x94 - i, yoff, 1, D_800AB8C8, 0x1A);
        if (selRow != D_8008FDE4) {
            menuSlideOffset += 0.1f * frameTicks;
            if (menuSlideOffset >= 1.0f) {
                D_8008FDE4 = selRow;
                menuSlideOffset = 0.0f;
            }
        }
    }
}
void func_151E4264(void) {
    if (D_8008FD80 != 0) {
        D_8008FD80 = 0;
        return;
    }
    menuFadeInUpdate();
    if ((menuButtons != 0) || (cutsceneState != 1)) {
        if ((cutsceneState == 1) && (func_151F2CDC() == 1)) {
            func_151F2D6C(0, 0x2DE0);
        }
        menuState = 7;
        fadeCompleteCallback = func_151E2834;
        fadeSpeed = 8;
    }
}
typedef struct {
    s16 value;
    s8 alternate;
    s8 selected;
} Game20F9A0Selection;

void func_1501D348(s32, s32, s32, u8, s32);
extern s8 D_800AB692[];
extern Game20F9A0Selection D_800AB7A4[];

void func_151E4314(void) {
    Game20F9A0Selection *entry;
    s8 index;
    s8 choice;

    index = D_800AB692[*(s8 *)((u8 *)D_8008FDD4 + 0x42) * 10];
    if (index >= 0) {
        entry = &D_800AB7A4[index];
        if (D_800E0C00[0] != 0) {
            choice = entry->selected;
        } else {
            choice = entry->alternate;
        }
        func_1501D348(entry->value, choice, 0, 0, 0);
        D_8008FD80 = 1;
        menuState = 5;
        playerActorCount = 1;
        humanPlayerCount = 1;
    } else {
        func_151E2834();
    }
}
extern Game20F9A0Selection D_800AB7BC[];
extern u16 D_8008FDC0;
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
            if (cutsceneState == 1 && func_151F2CDC() == 1) {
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

void func_151E4BD8(void) {
    s16 selection;
    s8 alternate;
    s8 count;
    s32 i;

    menuChoice = 0;
    pauseRequested = 0;
    saveLoadStep = 0;
    menuStateTimer = 0;
    count = 0;
    alternate = modeMenuEntries[*(s8 *)((u8 *)D_8008FDD4 + 0x42) * 10 + 7];
    D_8008FDC0 &= 0xF369;
    if (modeMenuEntries[*(s8 *)((u8 *)D_8008FDD4 + 0x42) * 10 + 5] >= 0) {
        for (i = 0; i < 4; i++) {
            if (D_800E0AC0[i] == 1) count++;
        }
        count = count >= 2;
    }
    if (alternate < 0 || count != 0) {
        if (alternate == -2 && D_800E0A86 == 0) {
            menuState = 6;
            D_8008FD80 = 2;
            D_8008FDC0 = 0;
            return;
        }
        selection = 0x1D;
        if (count == 0) {
            menuState = 3;
        } else {
            menuState = 6;
            D_8008FD80 = 4;
        }
    } else {
        selection = D_800AB7BC[alternate].value;
        menuState = 6;
        D_8008FD80 = 1;
    }
    D_800D2E40 = 0;
    func_1501C730(6, selection, 0, 0, 1);
    playerControllerChannelsReset();
    playerActorCount = 1;
    humanPlayerCount = 1;
}

void func_151E4DC4(void) {
    menuState = 0xA;
}

void func_151E4DD8(void) {
    if (menuButtons & 0x8020) {
        menuState = 4;
    }
}

void func_151E4E00(void) {
    D_8008FDCC = 0;
    playerControllerChannelsReset();
    menuState = 3;
    saveLoadStep = 0;
    D_8008FD80 = 0;
    D_800D2E40 = 0;
    func_1501C730(6, 0x1D, 0, 0, 1);
}
void func_151E55A8(void);

void func_151E4E64(void) {
    menuFadeInUpdate();
    func_151E55A8();
    if (menuStateTimer >= 0x4B1) {
        menuButtons |= 0x8000;
    }
    if (menuButtons != 0) {
        menuState = 7;
        fadeCompleteCallback = func_151E4E00;
        fadeSpeed = 8;
    }
}
extern f32 D_8008FDD0;
extern f32 D_800ABA2C;
extern f32 D_800ABA30;
extern f32 D_800ABA34;
extern f32 D_800DDDC8;
extern f32 D_800DDDD8;

void menuFadeOutUpdate(void) {
    s32 alpha;

    D_8008FDD0 = 1.0f - (f32)(u32)fadeOverlayAlpha / 255.0f;
    if (fadeSpeed == 0xFF) {
        if (D_800ABA2C < D_800DDDC8) {
            fadeOverlayAlpha += frameTicks;
            if (fadeOverlayAlpha < 0x55) {
                D_800DDDD8 = D_800ABA30;
            } else {
                D_800DDDD8 = D_800ABA34;
            }
        }
        if (D_800DDDC8 < 1.0f) {
            return;
        }
        if (fadeOverlayAlpha < 0x6E) {
            return;
        }
    } else if (fadeOverlayAlpha != 0xFF) {
        alpha = fadeOverlayAlpha + frameTicks * fadeSpeed;
        if (alpha >= 0x100) {
            alpha = 0xFF;
        }
        fadeOverlayAlpha = alpha;
        return;
    }
    fadeOverlayAlpha = 0xFF;
    fadeSpeed = 8;
    D_8008FDD0 = 1.0f;
    fadeCompleteCallback();
}

void func_151E5034(void) {
    *(f32 *)((u8 *)D_8008FDD4) = 0.0f;
    *(f32 *)((u8 *)D_8008FDD4 + 4) = 0.0f;
    *(s8 *)((u8 *)D_8008FDD4 + 0x2B) = 0;
    *(s16 *)((u8 *)D_8008FDD4 + 0x20) = 0;
    *(s8 *)((u8 *)D_8008FDD4 + 0x3E) = 0;
    *(s8 *)((u8 *)D_8008FDD4 + 0x3F) = 0;
    *(s8 *)((u8 *)D_8008FDD4 + 0x41) = 0;
    *(s8 *)((u8 *)D_8008FDD4 + 0x43) = 0;
    *(s8 *)((u8 *)D_8008FDD4 + 0x44) = 0;
    *(f32 *)((u8 *)D_8008FDD4 + 0x10) = 0.0f;
    *(s8 *)((u8 *)D_8008FDD4 + 0x2A) = 0;
    *(f32 *)((u8 *)D_8008FDD4 + 0x14) = 0.0f;
    *(f32 *)((u8 *)D_8008FDD4 + 0x18) = 0.0f;
    *(f32 *)((u8 *)D_8008FDD4 + 0x1C) = 0.0f;
    *(f32 *)((u8 *)D_8008FDD4 + 0xC) = 0.0f;
    *(f32 *)((u8 *)D_8008FDD4 + 8) = 0.0f;
}
void textBankReset(void);

extern u8 D_800AB570[];

void func_151E50C8(void) {
    s32 i;

    i = 0;
    do {
        modeOptions[i] = modeOptionDefaults[i];
        i++;
    } while (i < 23);
    menuStateTimer = 0;
    textBankReset();
    if (D_8008FDD4 == 0) {
        D_8008FDD4 = D_800E0AF0;
        func_151E5034();
        if (*(s8 *)((u8 *)D_8008FDD4 + 0x3E) == 1) {
            *(s8 *)((u8 *)D_8008FDD4 + 0x2C) = D_800AB570[*(s8 *)((u8 *)D_8008FDD4 + 0x2C)];
        }
    }
    func_15017790();
    menuState = 0xB;
    D_800D2E40 = 0;
    func_1501C730(6, 0x25, 0, 0, 1);
    previousMenuState = menuState;
}

void textBankLoad(s32);
extern s32 activityCode;
extern void (*menuStateHandlers[])(void);

void func_151E51EC(void) {
    u8 previousState;

    previousState = menuState;
    activityCode = 0x08000000;
    D_800E0BDC = 0xFF;
    hudLayoutSetFlags(0x81);
    menuButtons = D_800BE930[0];
    if (inputLockoutFrames != 0) {
        inputLockoutFrames -= 1;
        menuButtons = 0;
    }
    if (menuState == 0) {
        textBankLoad(2);
    } else if (menuState == 8) {
        textBankLoad(4);
    } else {
        textBankLoad(1);
    }
    menuStateHandlers[menuState]();
    if (menuState != 7) {
        menuStateTimer += frameTicks;
        if (menuState != previousState) {
            previousMenuState = previousState;
            menuStateTimer = 0;
        }
    }
    activityCode = 0;
}

void menuFadeInUpdate(void) {
    f32 temp_fv0;
    s32 alpha;

    if (menuState != 2) {
        if (fadeOverlayAlpha != 0) {
            alpha = fadeOverlayAlpha - (frameTicks * fadeSpeed);
            if (alpha < 0) {
                alpha = 0;
            }
            fadeOverlayAlpha = (u8) alpha;
        }
        if ((D_8008FDD4 != 0) && (*(s8 *)((u8 *)D_8008FDD4 + 0x2B) == 0) && (*(f32 *)((u8 *)D_8008FDD4 + 0xC) > 0.0f)) {
            temp_fv0 = *(f32 *)((u8 *)D_8008FDD4 + 8);
            if (temp_fv0 > 0.5f) {
                alpha = (s32) ((temp_fv0 - 0.5f) * 524.0f);
                if (alpha >= 0x100) {
                    alpha = 0xFF;
                }
                fadeOverlayAlpha = (u8) alpha;
            }
        }
    }
}
void func_151E4BD8(void);
extern u8 multiplayerActive;

void func_151E53E8(s32 arg0) {
    s32 i;

    menuStateTimer = 0;
    menuChoice = 0;
    D_80087270 = 0;
    if (multiplayerActive != 0) {
        menuState = 7;
        fadeSpeed = 8;
        if (modeMenuEntries[(*(s8 *)((u8 *)D_8008FDD4 + 0x42) * 10) + 7] != -1) {
            *(s8 *)((u8 *)D_8008FDD4 + 0x3F) = 4;
            fadeCompleteCallback = func_151E4BD8;
        } else {
            *(s8 *)((u8 *)D_8008FDD4 + 0x3F) = 3;
            fadeCompleteCallback = func_151DDBA0;
        }
        for (i = 0; i < humanPlayerCount; i++) {
            *(s16 *)((u8 *)D_8008FDD4 + i * 0xC + 0x6C) = *(s16 *)(*(u8 **)(actors + i * 0x32C + 0x31C) + 0x1AA);
        }
        D_8008FDC0 &= 0xE35F;
        D_800E0A86 = arg0;
        if (modeMenuEntries[(*(s8 *)((u8 *)D_8008FDD4 + 0x42) * 10) + 7] == -2) {
            if (arg0 == 0) {
                func_151E4BD8();
                return;
            }
            fadeCompleteCallback = func_151DDBA0;
            *(s8 *)((u8 *)D_8008FDD4 + 0x3F) = 3;
        }
    } else {
        menuState = 4;
    }
}
extern u8 playerControllerChannel[4];

void playerControllerChannelsReset(void) {
    playerControllerChannel[0] = 0;
    playerControllerChannel[1] = 1;
    playerControllerChannel[2] = 2;
    playerControllerChannel[3] = 3;
}

void func_151E55A8(void) {
    s32 value;
    s32 step;

    if (menuPulseFalling == 0) {
        step = frameTicks * 8;
    } else {
        step = -frameTicks * 8;
    }
    value = menuPulseAlpha;
    value += step;
    if (value >= 0x100) {
        value = 0x1FE - value;
        menuPulseFalling ^= 1;
    } else if (value < 0) {
        value = -value;
        menuPulseFalling ^= 1;
    }
    menuPulseAlpha = (u8)value;
}

void func_151E562C(void) {
    if (D_800E0A8C != 0) {
        D_800E0A8C = 0;
    }
}
extern s8 D_8008FDC8;

s8 func_151E564C(void) {
    return D_8008FDC8;
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_20AE20/func_151E565C.s")

s32 func_151E5F64(s32 arg0) {
    s8 var_v1;

    if ((multiplayerActive != 0) || (menuState != 0)) {
        var_v1 = D_800E0C00[(s32)arg0];
        if (var_v1 < 0) {
            var_v1 = 0;
        }
        return var_v1;
    }
    return arg0;
}
extern s8 D_800E0BEB;

s8 effectivePlayerCount(void) {
    if (D_800E0BEB != 0) {
        if (playerActorCount >= 5) {
            return humanPlayerCount;
        }
        return playerActorCount;
    }
    return humanPlayerCount;
}
typedef struct D10GPlayerTally {
    s16 kills;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
} D10GPlayerTally;

typedef struct D10GMatchState {
    u8 pad0[0x42];
    u8 mode;
    u8 pad43[3];
    s16 score[16];
    D10GPlayerTally tally[4];
} D10GMatchState;

#define D10G_MATCH ((D10GMatchState *)D_8008FDD4)

s32 func_1000F568(s32, s32);
void func_10010558(u16, void *, s32, s32, s32, s32);
void func_10010630(u16, void *, s32, s32, s32);

void func_151E5FF4(u8 *victim, u8 *killer, s32 cause) {
    u8 *owner;
    s32 killerIndex;
    s32 victimIndex;
    s32 pad1;
    s32 sound;
    s32 delay;
    s32 variant;
    s32 pad2[2];

    owner = victim;
    victimIndex = (victim - actors) / 0x32C;
    if (victimIndex >= playerActorCount) {
        victimIndex = victim[0x124] - 1;
        if (victimIndex >= 0) {
            owner = &actors[(u32)(victimIndex | 0) * 0x32C]; // FAKE: `| 0` keeps the (u32) cast (uopt drops a cast on a bare variable), so 0x32C gets a u32 constant of its own and expands to shifts instead of reusing the divisions' coloured s32 divisor
        }
    }
    if (victimIndex < 0 || victimIndex >= playerActorCount || victimIndex >= playerActorCount) {
        return;
    }
    killerIndex = (killer - actors) / 0x32C;
    D_800E0BB8[killerIndex] = victimIndex | 0x80;
    if (victimIndex < humanPlayerCount) {
        if (D_800E0C00[victimIndex] != D_800E0C00[killerIndex]) {
            D10G_MATCH->tally[victimIndex].kills++;
            if (cause == 0x2E) {
                D10G_MATCH->tally[victimIndex].unk4++;
            }
        }
        if (killer[0x1CA] <= 0 && D_800E0C00[victimIndex] == D_800E0C00[killerIndex] && cause != 0x2D) {
            D10G_MATCH->tally[victimIndex].unkA++;
        }
    }
    if (killer[0x1CA] <= 0) {
        if (D10G_MATCH->score[victimIndex] < 9999 && D_800E0C00[victimIndex] != D_800E0C00[killerIndex]) {
            D10G_MATCH->score[victimIndex]++;
            if ((u16)D_8008FDBC & 0x200) {
                func_15085710(D_800E0C00[victimIndex] != 0, 10, 1);
            }
        }
    }
    if (killerIndex < humanPlayerCount) {
        D10G_MATCH->tally[killerIndex].unk8++;
    }
    if (owner != killer && *(u8 **)(killer + 0x31C) != NULL && owner[0x1CA] != 0) {
        sound = 0;
        delay = 0;
        (*(u8 **)(owner + 0x31C))[0xAF] = 0;
        variant = 0;
        if (cause == 0x33) {
            if ((*(u8 **)(killer + 0x31C))[0x78] == 0x21 || (*(u8 **)(killer + 0x31C))[0x78] == 0x22) {
                func_10010630(0x510, killer, 0x61A8, 0x12C, 0x190);
            }
        } else if (owner[4] == 0x75 && killer[0x1CA] <= 0) {
            if (killer[4] == owner[4]) {
                if (killerIndex < humanPlayerCount && D10G_MATCH->tally[killerIndex].unkA >= 4) {
                    sound = 0x665;
                    variant = 4;
                }
            } else if (cause == 0x34) {
                if ((randomU32() & 3) == 3) {
                    sound = 0x52A;
                }
            } else {
                sound = 0x4D1;
                variant = 3;
            }
            if (sound != 0) {
                if (variant != 0) {
                    sound = func_1000F568(sound, variant);
                }
                func_10010558(sound, owner, 0x6D60, 0x320, 0xBB8, 0);
            }
        } else if (owner[4] == 0x80) {
            s32 kind = -1;

            if (victim != owner && *(s32 *)victim == 4) {
                kind = *(u16 *)(victim + 0x278);
            }
            if (killer[4] == owner[4]) {
                if (killerIndex < humanPlayerCount && D10G_MATCH->tally[killerIndex].unkA >= 4) {
                    variant = 8;
                    sound = 0x65A;
                }
            } else if (kind == 2) {
                if (killer[0x1CA] <= 0 || (randomU32() & 7) == 0) {
                    variant = 3;
                    sound = 0x571;
                }
            } else if ((*(u8 **)(killer + 0x31C))[0x1AC] != 0) {
                if (cause != 0x21) {
                    if (killer[0x1CA] <= 0 || (randomU32() & 3) == 3) {
                        variant = 4;
                        sound = 0x582;
                        delay = 0x1E;
                    }
                }
            } else if (cause == 0x2E) {
                delay = 0x1E;
                if ((*(u8 **)(owner + 0x31C))[0x78] == 0x23 && (randomU32() & 3) == 0) {
                    sound = 0x587;
                } else {
                    sound = 0x579;
                    variant = 3;
                }
            } else if (cause == 0x2F) {
                if (randomU32() & 1) {
                    sound = 0x588;
                    delay = 0x1E;
                }
            } else if (cause == 0x2C) {
                sound = 0x56D;
                variant = 7;
                delay = 0x3C;
            } else if (cause == 0x21 || cause == 0x20 || cause == 0x31) {
                if (killer[0x1CA] <= 0 || (randomU32() & 7) == 3) {
                    sound = 0x571;
                    variant = 3;
                    delay = 0x1E;
                }
            }
            if (sound != 0) {
                if (variant != 0) {
                    sound = func_1000F568(sound, variant);
                }
                func_10010558(sound, owner, 0x7D00, 0x258, 0x7D0, delay);
            }
        } else if (owner[4] == 0x3B) {
            s32 kind = -1;

            if (victim != owner && *(s32 *)victim == 4) {
                kind = *(u16 *)(victim + 0x278);
            }
            if (kind == 2) {
                if (killer[0x1CA] <= 0 || (randomU32() & 7) == 7) {
                    sound = 0x538;
                    variant = 3;
                }
            } else if (cause == 0x2E) {
                sound = 0x52F;
                variant = 3;
                delay = 0x1E;
            } else if (cause == 0x2C || cause == 0x2F) {
                sound = 0x540;
                variant = 2;
                delay = 0x3C;
            } else if (cause == 0x25 || cause == 0x26) {
                if (victimIndex & 1) {
                    if (killer[0x1CA] >= 2) {
                        sound = 0x55F - killer[0x1CA];
                        delay = 0x1E;
                    }
                } else {
                    sound = 0x565 - killer[0x1CA];
                    delay = 0x1E;
                }
            } else if (cause == 0x21) {
                if ((randomU32() & 3) == 3) {
                    sound = 0x52C;
                    delay = 0x1E;
                }
            } else if (cause == 0x20) {
                s32 roll = randomU32() & 0xF;

                if (roll != 0) {
                    roll++;
                }
                if (roll < 4) {
                    sound = roll + 0x52B;
                    delay = 0x1E;
                }
            }
            if (sound != 0) {
                if (variant != 0) {
                    sound = func_1000F568(sound, variant);
                }
                func_10010558(sound, owner, 0x7D00, 0x258, 0x7D0, delay);
            }
        } else if (owner[4] == 0x88 && killer[0x1CA] <= 0) {
            if (cause == 0x34) {
                if ((randomU32() & 3) == 3) {
                    sound = 0x52A;
                }
            } else if (cause == 0x21) {
                sound = 0x41A;
            } else {
                sound = 0x415;
                delay = 0x1E;
                variant = 5;
            }
            if (sound != 0) {
                if (variant != 0) {
                    sound = func_1000F568(sound, variant);
                }
                func_10010558(sound, owner, 0x6D60, 0x320, 0xBB8, delay);
            }
        }
    }
}
void *func_10003C40(s32, s32, s32, s32);
void func_10004074(s32);
s32 func_1502B5C8(u32 *, s32, ...);
extern u8 textResourceIndex;
extern s8 D_800E0BEA;
extern u8 *D_8008FDD8;

void textBankLoad(s32 kind) {
    u8 *cursor;
    u8 *end;
    s32 i;
    u32 length;

    if (D_800E0BEA != textResourceIndex) {
        textResourceIndex = D_800E0BEA;
        loadedTextKind = 0;
    }
    if (kind == loadedTextKind) {
        return;
    }
    if (textResource != NULL) {
        func_10004074((s32)textResource);
        textResource = NULL;
        if (D_8008FDD8 != NULL) {
            func_10004074((s32)D_8008FDD8);
            func_10004074((s32)D_800E0B88);
            func_10004074((s32)textStringTable);
            D_8008FDD8 = NULL;
        }
    }
    loadedTextKind = kind;
    if (loadedTextKind != 0) {
        textResource = (u8 *)func_1502B5C8(&length, 3, 0x1C, textResourceIndex, kind - 1);
        cursor = textResource;
        end = cursor + length;
        i = 0;
        do {
            while (*cursor != 0) {
                cursor++;
            }
            while (*cursor == 0) {
                cursor++;
            }
            i++;
        } while (cursor < end);
        textStringTable = func_10003C40((i + 1) << 2, 1, 0, 0);
        cursor = textResource;
        end = cursor + length;
        i = 0;
        do {
            textStringTable[i] = cursor;
            i++;
            while (*cursor != 0) {
                cursor++;
            }
            while (*cursor == 0) {
                cursor++;
            }
        } while (cursor < end);
        if (kind == 1) {
            D_8008FDD8 = (u8 *)func_1502B5C8(&length, 3, 0x1C, textResourceIndex, 2);
            D_800E0B88 = func_10003C40(0x140, 1, 0, 0);
            cursor = D_8008FDD8;
            for (i = 0; i < 0x50; i++) {
                D_800E0B88[i] = cursor;
                while (*cursor != 0) {
                    cursor++;
                }
                while (*cursor == 0) {
                    cursor++;
                }
            }
        }
    }
}

void textBankReset(void) {
    loadedTextKind = 0;
    textResource = 0;
    D_8008FDD8 = 0;
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_20AE20/func_151E6C1C.s")
extern u8 D_8008FFB0[];
extern f32 D_800ABA8C;

void func_151E7DC0(void) {
    s32 index;
    u8 id;
    void *resource;

    if ((*(f32 *)((u8 *)D_8008FDD4 + 8) < D_800ABA8C) && (*(s8 *)((u8 *)D_8008FDD4 + 0x3E) == 0)) {
        return;
    }
    for (index = 0; index < 2; index++) {
        if (*(s8 *)((u8 *)D_8008FDD4 + 0x3E) == 0) {
            id = ((u8 (*)[6])D_8008FFB0)[index][*(s8 *)((u8 *)D_8008FDD4 + 0x2C)];
        } else {
            id = D_8008FFB0[index * 6];
        }
        resource = placedObjectFindById(id);
        if (resource != 0) {
            *(s32 *)((u8 *)resource + 0x80) = 2;
        }
    }
}
void func_10017870(s32);

void soundOutputModeApply(void) {
    if (D_800E0BE9 == SOUND_OUTPUT_MONO) {
        func_10017870(1);
        return;
    }
    if (D_800E0BE9 == SOUND_OUTPUT_STEREO) {
        func_10017870(2);
        return;
    }
    func_10017870(4);
}
extern s32 D_10003330[];
extern s32 func_151DDC20[];

void func_151E7EF8(void) {
    u32 cursor;
    u32 checksum;
    u32 end;

    soundOutputModeApply();
    cursor = (u32)func_151DDC20;
    end = (u32)func_151DE7D4;
    checksum = 0;
    if (cursor < end) {
        do {
            checksum += *(u32 *)cursor;
            cursor += 4;
        } while (cursor < end);
    }
    if (checksum != 0xBFC924E3U) {
        *(s32 *)(u32)D_10003330 = 0;
    }
}
typedef struct Game20F9A0SpawnConfig {
    f32 scale;
    s8 yOffset;
    u8 model, appearance, pad7;
} Game20F9A0SpawnConfig;

typedef struct Game20F9A0SpawnPosition {
    s16 x, y, z;
    u8 angle, pad7;
} Game20F9A0SpawnPosition;

s32 findDescriptorIndexById(u8);
void func_100226F0(void *, u32);
s32 actorSpawnFromDescriptor(void *, s32, s32, s32, s32);
void func_15083384(void *, s32);
void actorStartAnimation(void *, s32, f32, f32, f32, f32, s32);
extern Game20F9A0SpawnConfig previewActorConfigs[];
extern Game20F9A0SpawnPosition previewActorPositions[];
extern u8 *actorDescriptors;

void menuSpawnPreviewActor(s32 slot, s32 choice) {
    s32 objectId;
    s32 descriptorId;
    s32 positionId;
    u8 *descriptor;
    s32 model;
    u8 *actor;

    if (previewActors[slot] != NULL) {
        actorDestroy(previewActors[slot], 1);
    }
    descriptorId = findDescriptorIndexById(slot + 0x10);
    descriptor = actorDescriptors + descriptorId * 0x30;
    model = previewActorConfigs[choice].model;
    positionId = slot;
    if (*(s8 *)((u8 *)D_8008FDD4 + 0x2C) == 7) {
        positionId = slot + 1;
    }
    descriptor[4] = model;
    *(s16 *)(descriptor + 6) = previewActorPositions[positionId].x;
    *(s16 *)(descriptor + 8) = previewActorPositions[positionId].y;
    *(s16 *)(descriptor + 8) += previewActorConfigs[choice].yOffset;
    *(s16 *)(descriptor + 0xA) = previewActorPositions[positionId].z;
    descriptor[0xC] = previewActorPositions[positionId].angle;
    if (model == 0x53) {
        descriptor[0xD] = 0x24;
    } else {
        descriptor[0xD] = 0xE;
    }
    objectId = actorSpawnFromDescriptor(descriptor, descriptorId, 0, 0, 0);
    if (objectId != 0) {
        actor = actors + (objectId - 1) * 0x32C;
        previewActors[slot] = actor;
        actor[5] = 7;
        *(u16 *)(actor + 0x2F8) |= 3;
        *(f32 *)(actor + 0x14C) = *(f32 *)(actor + 0x150) = previewActorConfigs[choice].scale;
        if (actor[4] == 0 || actor[4] == 0x80) {
            *(void **)(actor + 0x31C) = func_10003C40(0x1C0, 1, 0, 0);
            func_100226F0(*(void **)(actor + 0x31C), 0x1C0);
        }
        if (model == 0x3B) {
            actor[0x68] = slot + 1;
        }
        func_15083384(actor, previewActorConfigs[choice].appearance);
        actorStartAnimation(actor, 0xF, 1.0f, 0.0f, 0.0f, 0.0f, 0);
    }
}
extern s8 menuCutsceneSkipRequest;

void menuClearPreviewActors(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        previewActors[i] = 0;
    }
    menuCutsceneSkipRequest = 0;
}

s32 func_1517EFDC();                                /* extern */
extern u8 autosavePending;

void func_151E8214(void) {
    if (menuState != 8) {
        if (func_1517EFDC() == 0) {
            menuStateTimer = 0;
        }
        if (menuStateTimer >= 0xA1) {
            D_8008FDCC = 0;
            menuState = 8;
            playerActorCount = 1;
            humanPlayerCount = 1;
            saveLoadStep = 0;
            textBlockIndex = -2;
            menuStateTimer = 0;
            autosavePending = 1;
        }
    }
}

void func_151E82B8(void) {
    menuFadeInUpdate();
    if ((textBlockIndex == -1) && (menuStateTimer >= 0x79)) {
        menuState = 9;
        menuStateTimer = 0;
        D_8008FDCC = 0xFF;
        textBlockIndex = 0;
        func_1501C730(6, 0x1D, 0, 0, 1);
        return;
    }
    if (textBlockIndex == -2) {
        textBlockIndex = 0;
    }
    if ((menuStateTimer >= 0x1BE) && (textBlockIndex >= 0)) {
        if (textStringTable[textBlockIndex][0] != 0x2A) {
            do {
                textBlockIndex += 1;
            } while (textStringTable[textBlockIndex][0] != 0x2A);
        }
        textBlockIndex += 1;
        if (textStringTable[textBlockIndex][0] == 0x3D) {
            textBlockIndex = -1;
        }
        menuStateTimer = 0;
    }
}
/* Call context: func_1501C730: unique active declaration in the allowed source */
/* Call context: func_1501D348: unique active project prototype */
/* Call context: func_151E5034: unique active declaration in the allowed source */
/* Call context: menuFadeInUpdate: unique active declaration in the allowed source */

void func_151E83E8(void) {
    if (textBlockIndex == 0) {
        textBlockIndex = -1;
        func_1501D348(0x1D, 6, 0, 0U, 0);
    }
    menuFadeInUpdate();
    if (func_1517EFDC() == 0) {
        menuStateTimer = 0;
    }
    if (menuStateTimer >= 0x65) {
        func_151E5034();
        saveLoadStep = 0;
        menuState = 1;
        menuStateTimer = 0;
        D_800D2E40 = 0;
        func_1501C730(6, 0x21, 0, 0, 1);
    }
}
