#include "types.h"

/*
 * Reviewed source unit: src/game/game_C98F0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_descriptor_callback_families.md
 *
 * TODO: Implement these source-unit functions:
 * - func_1509C440
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

/* Call context: func_1501D348: unique active project prototype */
/* Call context: func_15022190: unique active declaration in the allowed source */
/* Call context: func_150221E8: unique active declaration in the allowed source */
void func_1501D348(s32, s32, s32, s32, s32);
void func_15022190(s16, s16, s16, f32);
void func_150221E8(s16, s16, s16, f32);
extern s32 currentLevel;
extern s8 followUpCutscene;
extern s8 followUpCutsceneLevel;
extern s8 cutsceneHasFollowUp;
extern s8 cutsceneSkipBlocked;
extern s32 commandWordCount;
extern u8 cutsceneState;

void func_1509C8FC(s32, s32);

s32 func_1509C440(s32 arg0, s32 arg1, s32 *arg2) {
    s32 level;
    s32 savedLevel;
    s32 level3;
    s32 mode;
    s32 extra;

    switch (arg1) {
    case 1:
        if (cutsceneState == 0) {
            level = currentLevel;
            if (commandWordCount == 6) {
                func_15022190(arg2[2], arg2[3], arg2[4], arg2[5] * 0.0000152587890625f);
            } else if (commandWordCount == 3) {
                if ((arg2[2] & 0xF000) == 0x2000) {
                    func_1509C8FC(arg2[2], 0);
                } else {
                    level = arg2[2];
                }
            }
            func_1501D348(level, arg0, 0, 0, 0);
            return 1;
        }
        return 0;
    case 4:
        if (cutsceneState == 0) {
            if (commandWordCount == 6) {
                func_15022190(arg2[2], arg2[3], arg2[4], arg2[5] * 0.0000152587890625f);
            }
            savedLevel = currentLevel;
            currentLevel = 0x25;
            func_1501D348(currentLevel, arg0, 0, 0, 0);
            currentLevel = savedLevel;
            return 1;
        }
        return 0;
    case 3:
        if (cutsceneState == 0) {
            mode = arg2[2];
            extra = arg2[3];
            level3 = currentLevel;
            if (commandWordCount == 8) {
                func_15022190(arg2[4], arg2[5], arg2[6], arg2[7] * 0.0000152587890625f);
            } else if (commandWordCount == 5) {
                level3 = arg2[4];
            }
            func_1501D348(level3, arg0, 0, mode, extra);
            return 1;
        }
        return 0;
    case 2: {
        s32 nextLevel = currentLevel;

        followUpCutscene = arg0 + 1;
        followUpCutsceneLevel = nextLevel;
        cutsceneHasFollowUp = 1;
        if (commandWordCount == 6) {
            func_150221E8(arg2[2], arg2[3], arg2[4], arg2[5] * 0.0000152587890625f);
        } else if (commandWordCount == 3) {
            s32 type = arg2[2];

            if ((type & 0xF000) == 0x2000) {
                func_1509C8FC(type, 1);
            } else {
                followUpCutsceneLevel = type;
            }
        }
        break;
    }
    case 5:
        followUpCutscene = arg0 + 1;
        followUpCutsceneLevel = 0x25;
        if (commandWordCount == 6) {
            func_150221E8(arg2[2], arg2[3], arg2[4], arg2[5] * 0.0000152587890625f);
        }
        break;
    case 6:
        cutsceneSkipBlocked = 1;
        break;
    }
}

extern u8 pendingCutscene;
extern u8 cutsceneIndex;
extern u8 D_800C3C98;

extern u8 cutsceneWasSkipped;

s32 func_1509C7C8(s32 arg0, s32 arg1, s32 arg2) {
    switch (arg1) {
    case 1:
        if (pendingCutscene != 0) {
            return 0;
        }
        if (cutsceneState == 0) {
            return 1;
        }
        if (arg0 == D_800C3C98) {
            return 0;
        }
        return 1;
    case 2:
        if ((cutsceneState == 1) && (arg0 == D_800C3C98)) {
            return 1;
        }
        return 0;
    case 3:
        if ((cutsceneState == 1) && (arg0 == cutsceneIndex)) {
            return 1;
        }
        return 0;
    case 4:
        return cutsceneState != 1;
    case 5:
        return cutsceneWasSkipped;
    case 6:
        if ((cutsceneState == 1) && (arg0 == cutsceneIndex)) {
            return 1;
        }
        return 0;
    }
}
/* Call context: func_15022190: unique active project prototype */
/* Call context: func_150221E8: unique active project prototype */
void func_15022190(s16, s16, s16, f32);
void func_150221E8(s16, s16, s16, f32);
s32 *findActorBySpawnIndex(s32);
extern void *cameras;

void func_1509C8FC(s32 arg0, s32 arg1) {
    f32 var_fv0;
    void *temp_v0;

    temp_v0 = findActorBySpawnIndex(arg0 & 0xFFF);
    if (temp_v0 != 0) {
        if (*(s32 *)((u8 *)cameras + 0x2C) & 0x100) {
            var_fv0 = *(f32 *)((u8 *)cameras + 0x760);
        } else {
            var_fv0 = *(f32 *)((u8 *)cameras + 0x37C);
        }
        if (arg1 != 0) {
            func_150221E8((s16) (s32) *(f32 *)((u8 *)temp_v0 + 0x14), (s16) (s32) *(f32 *)((u8 *)temp_v0 + 0x18), (s16) (s32) *(f32 *)((u8 *)temp_v0 + 0x1C), var_fv0 + 180.0f);
            return;
        }
        func_15022190((s16) (s32) *(f32 *)((u8 *)temp_v0 + 0x14), (s16) (s32) *(f32 *)((u8 *)temp_v0 + 0x18), (s16) (s32) *(f32 *)((u8 *)temp_v0 + 0x1C), var_fv0 + 180.0f);
    }
}
