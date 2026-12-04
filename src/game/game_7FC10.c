#include "types.h"
#include "game_path.h"

/*
 * Reviewed source unit: src/game/game_7FC10.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_internal_call_callback_clusters.md
 *
 * TODO: Implement these source-unit functions:
 * - func_150528C8
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

extern f32 D_80099348;
extern f32 D_8009934C;
extern s16 actorFrameDeltaPercent;

void func_15052760(void *arg0, s16 arg1) {
    f32 temp_fv1;
    f32 var_fv0;
    s8 direction;
    s32 var_a1;
    s32 var_v0;
    s32 temp_v1;
    s32 temp_v1_2;

    arg1 = (arg1 & 0xFFFF) - *(u16 *)((u8 *)arg0 + 0x76);
    var_v0 = (arg1 * 0x64) / (s16) actorFrameDeltaPercent;
    temp_v1 = *(u8 *)((u8 *)arg0 + 4);
    if (((temp_v1 == 0x29) || (temp_v1 != 8)) && !(*(u16 *)((u8 *)arg0 + 0x22C) & 8)) {
        var_fv0 = D_80099348;
        var_a1 = 7;
        if (temp_v1 == 0xA) {
            var_a1 = 0x28;
        }
        if (*(u8 *)((u8 *)arg0 + 0x226) == 0xFF) {
            direction = (s8) (var_v0 >> 8);
            if ((*(u8 *)((u8 *)arg0 + 0x87) ^ direction) & 0x80) {
                var_v0 = 0;
            }
            var_fv0 = D_8009934C;
            var_a1 = 4;
            *(u8 *)((u8 *)arg0 + 0x87) = direction;
        }
        temp_v1_2 = *(u8 *)((u8 *)arg0 + 0x1E5);
        if (temp_v1_2 != 0) {
            temp_fv1 = *(f32 *)((u8 *)arg0 + 0xC4);
            *(f32 *)((u8 *)arg0 + 0xC4) = (f32) ((f32) temp_fv1 + ((f32) (var_v0 / (s32) (temp_v1_2 * var_a1)) - temp_fv1) * var_fv0);
        }
    }
}
extern struct127 actors[];
extern f32 frameDelta;
extern s32 frameTicks;
extern u8 multiplayerActive;
extern u8 currentActorIndex;
extern s8 humanPlayerCount;
extern f32 D_80099350;
extern f32 D_80099354;
extern f32 D_80099358;
extern f32 D_8009935C;
extern f32 D_80099360;
extern f32 D_80099364;
s32 yawFromXZDelta(f32, f32, s32);
void func_150D7790(u8 *, s32);
void func_1504CA60(u8 *);
void actorLimitVerticalMotion(void *, f32, f32, f32, f32, f32, f32);
void func_150585F0(u8 *, f32);
void func_15056B08(u8 *);
void func_15059140(u8 *);
s32 func_150535F4(u8 *);
void cutsceneApplyTrackToActor(void *, s32, s32);

void func_150528C8(u8 *arg0) {
    f32 height;
    f32 speed;
    u32 value;
    u16 original;
    f32 ceiling;
    s32 flag;
    s32 mode;

    speed = (f32)(s8)arg0[0x22B];
    original = *(u16 *)(arg0 + 0x76);
    ceiling = (f32)pathPointTables[arg0[0x13F]][0].y;
    mode = 0;
    flag = 1;
    if (arg0[4] == 0x4F) {
        value = arg0[0x65];
        if (value != 0 && *(s32 *)(arg0 + 0x1D4) != 0) {
            *(f32 *)(arg0 + 0x18) =
                actors[value].y_position +
                actors[(s32)(value - 1)].y_scale * 284.0f; // FAKE: signed index keeps this 0x32C multiply a shift chain, off the coloured u32 constant
        }
    }
    *(s32 *)(arg0 + 0xF8) |= 0x10000;
    arg0[0x80] = 10;
    if (arg0[4] == 0xA) {
        height = actors[arg0[0x222]].y_position + 80.0f;
    } else {
        height = (f32)pathPointTables[arg0[0x13F]][arg0[0x21E] + 1].y;
    }
    if (*(s16 *)(arg0 + 0x224) != 0) {
        height = (f32)*(s16 *)(arg0 + 0x224);
    }
    if (arg0[0x223] == 14 || arg0[0x223] == 3) {
        height = actors[arg0[0x222]].y_position - 40.0f;
    }
    if (arg0[4] == 0x4F || arg0[4] == 0x83) {
        if (arg0[0x251] == 1) {
            flag = 0;
            value = yawFromXZDelta(*(f32 *)(arg0 + 0x3C), *(f32 *)(arg0 + 0x20), 0);
            *(f32 *)(arg0 + 0xB8) = (f32)value * -0.005493164f;
        } else {
            mode = 1;
            if (actors[arg0[0x124] - 1].playerIndex == 0xFF) {
                *(f32 *)(arg0 + 0xB8) *= D_80099350;
            }
        }
    }
    if (arg0[4] == 8) {
        height = actors[arg0[0x222]].y_position - 40.0f;
        if (*(s16 *)(arg0 + 0x224) != 0) {
            height = (f32)*(s16 *)(arg0 + 0x224);
        }
        if (ceiling < *(f32 *)(arg0 + 0x18) && *(f32 *)(arg0 + 0x20) > 0.0f) {
            *(f32 *)(arg0 + 0x20) *= D_80099354;
        }
        if (arg0[0x223] != 3) {
            mode = 1;
        }
    }
    if (ceiling < height) {
        height = ceiling;
    }
    if (mode != 0) {
        f32 step = speed * frameDelta;
        f32 diff = height - *(f32 *)(arg0 + 0x18);

        if (diff < step && -step < diff) {
            mode = 2;
            *(f32 *)(arg0 + 0x18) += diff * D_80099358;
            *(f32 *)(arg0 + 0x20) = 0.0f;
            *(f32 *)(arg0 + 0x24) = 0.0f;
        }
    }
    value = arg0[0x226];
    if (value == 0xFF) {
        if (*(u8 **)(arg0 + 0x31C) != NULL) {
            if (frameTicks < *(u16 *)(*(u8 **)(arg0 + 0x31C) + 0x12C)) {
                *(u16 *)(*(u8 **)(arg0 + 0x31C) + 0x12C) -= frameTicks;
                if (arg0[0x1CA] > 0) {
                    *(f32 *)(arg0 + 0x3C) = 254.0f;
                }
            } else {
                *(u16 *)(*(u8 **)(arg0 + 0x31C) + 0x12C) = 0;
            }
            if ((*(u16 *)(*(u8 **)(arg0 + 0x31C) + 0x8C) & 0x2000) && arg0[0x1CA] != 0) {
                func_150D7790(arg0, (*(u8 **)(arg0 + 0x31C))[0x75] & 0x7F);
            }
        }
        {
            f32 pitch;

            func_1504CA60(arg0);
            pitch = -*(f32 *)(arg0 + 0x20);
            if (30.0f < pitch) {
                pitch = 30.0f;
            }
            *(f32 *)(arg0 + 0xB8) += (pitch - *(f32 *)(arg0 + 0xB8)) * D_8009935C;
        }
    } else {
        if (mode != 2 && value != 0) {
            f32 range = (f32)value * D_80099360;

            actorLimitVerticalMotion(arg0, height, range, height, -range, speed, -speed);
        }
        if (flag && arg0[4] != 0x49 && !(*(u16 *)(arg0 + 0x22C) & 8)) {
            *(f32 *)(arg0 + 0xB8) += (*(f32 *)(arg0 + 0x20) * -2.5f - *(f32 *)(arg0 + 0xB8)) * D_80099364;
        }
    }
    if (arg0[0x104] != 0) {
        func_150585F0(arg0, 0.05f);
    } else {
        func_15056B08(arg0);
    }
    *(f32 *)(arg0 + 0x40) = (f32)(s16)(*(u16 *)(arg0 + 0x7A) + 0x4000) * 0.005493164f;
    func_15059140(arg0);
    if (flag) {
        func_15052760(arg0, (s16)original);
    }
    if (arg0[4] == 0x9E) {
        *(s32 *)(arg0 + 0x2E4) = 0;
    }
    if ((multiplayerActive && currentActorIndex < humanPlayerCount) || func_150535F4(arg0) == 0) {
        cutsceneApplyTrackToActor(arg0, 0, -1);
    }
}
