#include "types.h"

/*
 * Reviewed source unit: src/game/game_487D0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_record_transform_state_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - viewTintLightDirectionUpdate
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

extern u8 gamePaused;
extern struct108 *cameras;
extern s32 D_800DBFF4;
extern f32 D_80096910;
extern f32 D_80096914;
extern f32 D_80096918;
extern f32 D_8009691C;
extern f32 viewTintLightPitch[];
extern f32 viewTintLightYaw[];
extern u8 viewTintLightDirection[4][3];
f32 angleDeltaDegrees(f32, f32);
f32 func_15047D60(f32);
f32 func_15047C00(f32);
f32 fabsf(f32);
#pragma intrinsic(fabsf)

void viewTintLightDirectionUpdate(s32 arg0) {
    f32 sinPitch;
    f32 angle;
    f32 rad;
    f32 rate;
    f32 diff;
    f32 negSinYaw;
    f32 cosYaw;
    s32 sign;
    f32 target;
    f32 pad;

    if (gamePaused == 0) {
        if (cameras[arg0].unk698 != 0) {
            rate = D_80096910;
        } else if (D_800DBFF4 != 0) {
            rate = 1.0f;
        } else {
            rate = D_80096914;
        }
        angle = cameras[arg0].unk388;
        target = cameras[arg0].viewYawDegrees;
        if (angle < 0.0f) {
            angle += 360.0f;
        } else if (angle >= 360.0f) {
            angle -= 360.0f;
        }
        if (angle > 180.0f) {
            angle -= 360.0f;
        }
        diff = angle - viewTintLightPitch[arg0];
        viewTintLightPitch[arg0] += diff * rate;
        diff = angleDeltaDegrees(viewTintLightYaw[arg0], target);
        viewTintLightYaw[arg0] += rate * diff;
        if (viewTintLightYaw[arg0] < 0.0f) {
            viewTintLightYaw[arg0] += 360.0f;
        } else if (viewTintLightYaw[arg0] >= 360.0f) {
            viewTintLightYaw[arg0] -= 360.0f;
        }
        diff = angleDeltaDegrees(viewTintLightYaw[arg0], target);
        if (fabsf(diff) > 90.0f) {
            sign = (diff < 0) ? -1 : 1;
            viewTintLightYaw[arg0] = target - sign * 90.0f;
        }
        if (viewTintLightYaw[arg0] < 0.0f) {
            viewTintLightYaw[arg0] += 360.0f;
        } else if (viewTintLightYaw[arg0] >= 360.0f) {
            viewTintLightYaw[arg0] -= 360.0f;
        }
        rad = viewTintLightPitch[arg0] * D_80096918;
        negSinYaw = -func_15047D60(rad);
        cosYaw = func_15047C00(rad);
        rad = viewTintLightYaw[arg0] * D_8009691C;
        sinPitch = func_15047D60(rad) * cosYaw;
        cosYaw = func_15047C00(rad) * cosYaw;
        viewTintLightDirection[arg0][0] = (s8)(sinPitch * 127.0f);
        viewTintLightDirection[arg0][1] = (s8)(negSinYaw * 127.0f);
        viewTintLightDirection[arg0][2] = (s8)(cosYaw * 127.0f);
    }
}
void viewTintLightDirectionUpdate(s32);
void viewTintLightUpdate(s32 arg0) {
    viewTintLightDirectionUpdate(arg0);
}
