#include "types.h"

/*
 * Reviewed source unit: src/game/game_137ED0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_subranges.md
 *
 * TODO: Implement these source-unit functions:
 * - func_1510AA44
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

void ambientParticlesUpdate(s32);

void func_1510AA20(s32 unused) {
    ambientParticlesUpdate(0);
}
/* Call context: func_15114D24: unique active declaration in the allowed source */
void func_15114D24(void *, s32, s32, s16, s32, s32);
extern s32 D_800BE3E4;
extern s32 frameTicks;

void func_1510AA44(u8 *arg0) {
    s32 prevHour;
    s32 hour;
    s32 minutes;
    f32 angle;

    prevHour = *(s32 *)(arg0 + 0x3C) / 3600 % 60;
    if (*(s32 *)(arg0 + 0x84) == 0 && D_800BE3E4 != 0) {
        *(s32 *)(arg0 + 0x84) = 1;
        *(s32 *)(arg0 + 0x3C) = (u32)(D_800BE3E4 * 180) % 43200;
        *(s32 *)(arg0 + 0x3C) *= 60;
        prevHour = *(s32 *)(arg0 + 0x3C) / 3600 % 60;
    }
    if (prevHour < 0) {
        prevHour += 60;
    }
    *(s32 *)(arg0 + 0x3C) += frameTicks;
    if (*(s32 *)(arg0 + 0x3C) >= 2592000) {
        *(s32 *)(arg0 + 0x3C) -= 2592000;
    }
    minutes = *(s32 *)(arg0 + 0x3C) / 60;
    hour = minutes / 60;
    angle = (f32)(minutes / 300) * 2.5f;
    if (angle > 360.0f) {
        *(s32 *)(arg0 + 0x3C) -= 2592000;
    }
    hour %= 60;
    if (hour < 0) {
        hour += 60;
    }
    if (prevHour != hour && prevHour / 15 != hour / 15) {
        if (!((hour / 15) & 3)) {
            *(s32 *)(arg0 + 0x7C) = angle / 30.0f;
            if (*(s32 *)(arg0 + 0x7C) == 0) {
                *(s32 *)(arg0 + 0x7C) = 12;
            }
        } else {
            *(s32 *)(arg0 + 0x7C) = 1;
        }
        *(s32 *)(arg0 + 0x80) = -1;
    }
    if (*(s32 *)(arg0 + 0x7C) != 0 && minutes != *(s32 *)(arg0 + 0x80)) {
        *(s32 *)(arg0 + 0x80) = minutes;
        *(s32 *)(arg0 + 0x7C) -= 1;
        func_15114D24(arg0, 0x4CC, 0x7FFF, 0xC8, 0x3E8, 0xC);
    }
    *(f32 *)(arg0 + 0x68) = 5.0f;
    *(f32 *)(arg0 + 0x108) = 5.0f;
    *(f32 *)(arg0 + 0x8) = -(hour * 6.0f);
    *(f32 *)(arg0 + 0xA8) = -angle;
}

f32 func_15047C00(f32);
extern f32 D_800A26B0;
extern f32 D_800A26B4;
extern f32 D_800A26B8;

typedef struct Game137ED0Oscillator {
    f32 offset;
    u8 pad4[0x60 - 0x4];
    f32 offsetDelta;
    u8 pad64[0x7C - 0x64];
    s32 halfCycle;
    f32 phase;
} Game137ED0Oscillator;

void func_1510ADD8(Game137ED0Oscillator *osc) {
    f32 offset;
    f32 period;

    osc->phase += (D_800A26B0 * (f32) frameTicks) / 60.0f;
    offset = func_15047C00(osc->phase) * 10.0f;
    osc->offsetDelta = osc->offset - offset;
    osc->offset = offset;
    if (osc->halfCycle == 0) {
        if (osc->phase >= D_800A26B4) {
            osc->halfCycle = 1;
            func_15114D24(osc, 0x4CA, 0x2EE0, 0xC8, 0x3E8, 4);
        }
    } else {
        period = D_800A26B8;
        if (osc->phase >= period) {
            osc->halfCycle = 0;
            osc->phase -= period;
            func_15114D24(osc, 0x4CB, 0x2EE0, 0xC8, 0x3E8, 4);
        }
    }
}
