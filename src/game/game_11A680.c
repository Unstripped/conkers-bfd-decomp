#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_11A680.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_state_resource_helpers.md
 *
 * TODO: Implement these source-unit functions:
 * - func_150ED298
 * - func_150ED748
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

/* Call context: wrapDegrees: unique active project prototype */
f32 wrapDegrees(f32);

f32 angleDifferenceDegrees(f32 arg0, f32 arg1) {
    f32 temp_fv0;
    f32 var_fv1;

    arg0 = wrapDegrees(arg0);
    temp_fv0 = wrapDegrees(wrapDegrees(arg1) - arg0);
    var_fv1 = temp_fv0;
    if (temp_fv0 > 180.0f) {
        var_fv1 = -360.0f + temp_fv0;
    }
    return var_fv1;
}
typedef struct {
    u8 pad_0[0x14];
    f32 field_14;
    u8 pad_18[4];
    f32 field_1C;
    u8 pad_20[0x20];
    f32 field_40;
} Game11A680Position;

s32 yawFromXZDelta(f32, f32, s32);

void func_150ED234(Game11A680Position *source, Game11A680Position *target) {
    angleDifferenceDegrees((f32)(yawFromXZDelta(target->field_14 - source->field_14,
                                     source->field_1C - target->field_1C, 0) + 0x4000) * 0.005493164f,
                  source->field_40);
}
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
f32 func_15047C00(f32);
f32 func_15047D60(f32);
f32 func_15048408(f32);
f32 func_150484A0(f32, f32);
void matrixTransformPoint(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void func_151EFEB8(void *, s32);

f32 func_150ED298(struct127 *actor, f32 angle, f32 targetX, f32 targetY, f32 targetZ, f32 targetRadius) {
    struct255 *matrices;
    f32 root;
    f32 discriminant;
    f32 x;
    f32 y;
    f32 z;
    f32 negSpeed;
    f32 speedY;
    f32 speedX;
    f32 firstTime;
    f32 height;
    f32 distance;
    f32 secondTime;
    f32 result;
    f32 time;
    f32 matrix[16];
    f32 pitch;

    if (actor->matrices != NULL) {
        matrices = actor->matrices;
        func_151EFEB8(matrix, (s32)matrices + 0xC0);
        matrixTransformPoint(matrix, 0.0f, 0.0f, 1.0f, &x, &y, &z);
        x -= matrix[12];
        y -= matrix[13];
        z -= matrix[14];
        pitch = func_150484A0(y, sqrtf(x * x + z * z)) * 57.295776f;
        angle = pitch;
        if (pitch > 180.0f) {
            angle = pitch - 360.0f;
        }
        x = matrix[12];
        y = matrix[13];
        z = matrix[14];
    } else {
        x = actor->x_position;
        y = actor->y_position;
        z = actor->z_position;
    }
    height = targetY - y;
    distance = sqrtf((targetX - x) * (targetX - x) + (targetZ - z) * (targetZ - z)) - targetRadius;
    if (distance < 100.0f) {
        distance = 100.0f;
    }
    result = 5000.0f;
    speedX = func_15047C00(angle * 0.017453292f) * 148.25f;
    speedY = func_15047D60(angle * 0.017453292f) * 148.25f;
    discriminant = speedY * speedY + 2 * (height * -2.5f);
    if (discriminant > 0.0f) {
        root = sqrtf(discriminant);
        negSpeed = -speedY;
        firstTime = (negSpeed - root) / -2.5f;
        time = firstTime;
        if (firstTime > 0.0f) {
            secondTime = (negSpeed + root) / -2.5f;
            if (secondTime > 0.0f && firstTime < secondTime) {
                time = secondTime;
            }
        }
        if (time > 0.0f) {
            if (firstTime == 0) {}  // FAKE: keeps firstTime live here so time takes $f2 and speedY spills to 0x98 (Q0908 class 2)
            time *= speedX;
            result = distance - time;
        }
    } else {
        result = (func_15048408(sqrtf(-2.0f * height * -2.5f) * 0.0067453627f) * 57.295776f - angle) * 1000.0f;
    }
    return result;
}
extern u8 multiplayerActive;
extern u32 *playerPadTable;
extern u8 actors[];

void func_150ED578(void *actor) {
    u8 var_v0;
    u8 *temp_v0;
    u8 *temp_v0_2;
    u8 *temp_v1;

    temp_v0 = *(u8 **)((u8 *)actor + 0x31C);
    if ((temp_v0 != 0) && (*(u8 *)(temp_v0 + 0x84) == 0)) {
        if (multiplayerActive != 0) {
            var_v0 = *(u8 *)((u8 *)actor + 0x127);
        } else {
            var_v0 = *(u8 *)((u8 *)actor + 0x124);
        }
        if ((*(u16 *)playerPadTable[var_v0] & 0x10) != 0) {
            temp_v1 = actors + (var_v0 * 0x32C);
            if (*(u8 *)(*(u8 **)(temp_v1 + 0x31C) + 0x197) != 0) {
                temp_v0_2 = *(u8 **)(temp_v1 + 0x318);
                if (temp_v0_2 != 0) {
                    *(u8 *)((u8 *)actor + 0x2FC) |= (1 << *(u8 *)(temp_v0_2 + 0x23D));
                }
            }
        }
    }
}
void func_15062FC0(void *, s32, s32, s32, s32, s32, s32, s32);

void func_150ED638(void *arg0, s32 arg1, s32 arg2) {
    s32 temp;
    s32 width;

    arg1 = (arg1 < -0x2D) ? -0x2D : (arg1 > 0x2D) ? 0x2D : arg1;
    arg2 = (arg2 < -0x2D) ? -0x2D : (arg2 > 0x2D) ? 0x2D : arg2;
    if (*(u8 *)((u8 *)arg0 + 4) == 0x28) {
        width = 0x7C;
    } else {
        temp = arg1;
        arg1 = arg2;
        width = 0x1C;
        arg2 = temp;
    }
    func_15062FC0(arg0, 0, 0, 0x800, 0x800, width, -arg2 * 7, 0);
    func_15062FC0(arg0, 1, width, 0x800, 0x800, width, -arg1 * 7, 0);
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_11A680/func_150ED748.s")
void func_151254F4(void *, s32);
void screenTintStart(s32, s32, s32, s32, s32, s32);
extern u8 D_800BE748[];

void func_150EEC84(u8 *actor) {
    u8 *temp_v1;
    u8 *temp_s0;
    s32 var_a1;
    actor[5] = 3;
    *(s16 *)(actor + 0xE4) = 0;
    actor[0x125] = 0xFF;
    actor[0x328] = 0;
    if (*(u8 **)(actor + 0x318) != NULL) {
        temp_s0 = *(u8 **)(actor + 0x318);
        var_a1 = 0;
        if (temp_s0[0x23D] == 3) {
            var_a1 = 1;
        }
        func_151254F4(temp_s0, var_a1);
        (*(u8 **)(actor + 0x31C))[0x78] = 0x29;
        *(u16 *)(D_800BE748 + (var_a1 * 6)) &= 0xFFEF;
        temp_v1 = actors + var_a1 * 0x32C;
        temp_v1[0x2FC] |= 1 << temp_s0[0x23D];
        if (temp_v1[0x10A] != 0) {
            screenTintStart(0xFF, 0, 0, 0xB4, 0x14, temp_s0[0x23D]);
            temp_v1[0x10A] = 0;
        }
    }
}
void func_151045E0(s32, s32, s32);

void func_150EEDA8(void *actor) {
    if (*(u8 *)((u8 *)actor + 5) != 3) {
        func_151045E0((s32)actor, 0xF, 0x437A0000);
        *(u8 *)((u8 *)actor + 5) = 3;
        *(s16 *)((u8 *)actor + 0xE4) = 0;
        *(u8 *)((u8 *)actor + 0x125) = 0xFF;
    }
    func_15052590(actor);
}
