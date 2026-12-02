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

f32 func_150ED1D0(f32 arg0, f32 arg1) {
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

void func_150ED234(Game11A680Position *arg0, Game11A680Position *arg1) {
    func_150ED1D0((f32)(yawFromXZDelta(arg1->field_14 - arg0->field_14,
                                     arg0->field_1C - arg1->field_1C, 0) + 0x4000) * 0.005493164f,
                  arg0->field_40);
}
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
f32 func_15047C00(f32);
f32 func_15047D60(f32);
f32 func_15048408(f32);
f32 func_150484A0(f32, f32);
void matrixTransformPoint(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void func_151EFEB8(void *, s32);

f32 func_150ED298(void *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5) {
    s32 transform;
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

    transform = *(s32 *)((u8 *)arg0 + 0x1D4);
    if (transform != 0) {
        func_151EFEB8(matrix, *(s32 *)((u8 *)arg0 + 0x1D4) + 0xC0); // FAKE: re-reads +0x1D4 instead of using transform so transform takes v1 (Q1642)
        matrixTransformPoint(matrix, 0.0f, 0.0f, 1.0f, &x, &y, &z);
        x -= matrix[12];
        y -= matrix[13];
        z -= matrix[14];
        pitch = func_150484A0(y, sqrtf(x * x + z * z)) * 57.295776f;
        arg1 = pitch;
        if (pitch > 180.0f) {
            arg1 = pitch - 360.0f;
        }
        x = matrix[12];
        y = matrix[13];
        z = matrix[14];
    } else {
        x = *(f32 *)((u8 *)arg0 + 0x14);
        y = *(f32 *)((u8 *)arg0 + 0x18);
        z = *(f32 *)((u8 *)arg0 + 0x1C);
    }
    height = arg3 - y;
    distance = sqrtf((arg2 - x) * (arg2 - x) + (arg4 - z) * (arg4 - z)) - arg5;
    if (distance < 100.0f) {
        distance = 100.0f;
    }
    result = 5000.0f;
    speedX = func_15047C00(arg1 * 0.017453292f) * 148.25f;
    speedY = func_15047D60(arg1 * 0.017453292f) * 148.25f;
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
            if (firstTime == 0) {}  // FAKE: deadsweep dead statement (steers uopt; replace with natural C)
            time *= speedX;
            result = distance - time;
        }
    } else {
        result = (func_15048408(sqrtf(-2.0f * height * -2.5f) * 0.0067453627f) * 57.295776f - arg1) * 1000.0f;
    }
    return result;
}
extern u8 multiplayerActive;
extern u32 *playerPadTable;
extern u8 actors[];

void func_150ED578(void *arg0) {
    u8 var_v0;
    u8 *temp_v0;
    u8 *temp_v0_2;
    u8 *temp_v1;

    temp_v0 = *(u8 **)((u8 *)arg0 + 0x31C);
    if ((temp_v0 != 0) && (*(u8 *)(temp_v0 + 0x84) == 0)) {
        if (multiplayerActive != 0) {
            var_v0 = *(u8 *)((u8 *)arg0 + 0x127);
        } else {
            var_v0 = *(u8 *)((u8 *)arg0 + 0x124);
        }
        if ((*(u16 *)playerPadTable[var_v0] & 0x10) != 0) {
            temp_v1 = actors + (var_v0 * 0x32C);
            if (*(u8 *)(*(u8 **)(temp_v1 + 0x31C) + 0x197) != 0) {
                temp_v0_2 = *(u8 **)(temp_v1 + 0x318);
                if (temp_v0_2 != 0) {
                    *(u8 *)((u8 *)arg0 + 0x2FC) |= (1 << *(u8 *)(temp_v0_2 + 0x23D));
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

void func_150EEC84(u8 *arg0) {
    u8 *temp_v1;
    u8 *temp_s0;
    s32 var_a1;
    arg0[5] = 3;
    *(s16 *)(arg0 + 0xE4) = 0;
    arg0[0x125] = 0xFF;
    arg0[0x328] = 0;
    if (*(u8 **)(arg0 + 0x318) != NULL) {
        temp_s0 = *(u8 **)(arg0 + 0x318);
        var_a1 = 0;
        if (temp_s0[0x23D] == 3) {
            var_a1 = 1;
        }
        func_151254F4(temp_s0, var_a1);
        (*(u8 **)(arg0 + 0x31C))[0x78] = 0x29;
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

void func_150EEDA8(void *arg0) {
    if (*(u8 *)((u8 *)arg0 + 5) != 3) {
        func_151045E0((s32)arg0, 0xF, 0x437A0000);
        *(u8 *)((u8 *)arg0 + 5) = 3;
        *(s16 *)((u8 *)arg0 + 0xE4) = 0;
        *(u8 *)((u8 *)arg0 + 0x125) = 0xFF;
    }
    func_15052590(arg0);
}
