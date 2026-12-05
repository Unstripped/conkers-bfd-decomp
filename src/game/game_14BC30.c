#include "types.h"

/*
 * Reviewed source unit: src/game/game_14BC30.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_callback_table_runs.md
 *
 * TODO: Implement these source-unit functions:
 * - func_1511E780
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

extern s32 frameTicks;

extern s16 moverSounds[][6];
u32 randomU32();
f32 func_15047D60(f32);
void func_15114D24(s32, s32, s32, s16, s32, s32);

void func_1511E780(void *mover) {
    f32 step;
    f32 range;
    f32 rate;
    s32 state;
    s32 snd;
    s32 soundSlot;
    s32 kind;

    state = *(u8 *)((u8 *)mover + 0x73) & 3;
    soundSlot = -1;
    if (*(s32 *)((u8 *)mover + 0x80) == 1) {
        if (state == 0 || state == 1) {
            state = 2;
            soundSlot = 0;
        }
        step = 1.0f;
    } else if (*(s32 *)((u8 *)mover + 0x80) == 0) {
        if (state == 3 || state == 2) {
            state = 1;
            soundSlot = 1;
        }
        step = -1.0f;
    } else {
        step = 90.0f;
    }
    if (soundSlot != -1) {
        snd = *(s32 *)((u8 *)mover + 0x3C); // FAKE: snd first holds the f3C word so its lw lands in a1 (the call argument) and (u16) stays an andi; a separate row local takes v0
        snd = moverSounds[(u16)snd][soundSlot];
        if (snd > 0) {
            func_15114D24((s32)mover, snd, 0x5DC0, 0xC8, 0x9C4, 0);
        }
    }
    step *= (f32)frameTicks;
    range = 70.0f;
    rate = 6.0f;
    kind = *(s32 *)((u8 *)mover + 0x3C) >> 16;
    if (kind != 2 && kind != 4) {
        if (kind == 6) {
            rate = 3.0f;
            range = 82.0f;
        }
    } else {
        range = 80.0f;
    }
    switch (*(s32 *)((u8 *)mover + 0x3C) >> 16) { // FAKE: re-reads f3C >> 16 while kind holds it (target loads f3C once at 0xfc); the switch ushr candidate takes v1 after kind takes v0
    case 0:
        if (*(s32 *)((u8 *)mover + 0x7C) == 0) {
            *(f32 *)((u8 *)mover + 0x84) = *(f32 *)((u8 *)mover + 0x8);
        }
        *(f32 *)((u8 *)mover + 0x8) = *(f32 *)((u8 *)mover + 0x8) - step * rate;
        if (*(f32 *)((u8 *)mover + 0x84) < *(f32 *)((u8 *)mover + 0x8)) {
            *(f32 *)((u8 *)mover + 0x8) = *(f32 *)((u8 *)mover + 0x84);
            state = 0;
        }
        if (*(f32 *)((u8 *)mover + 0x8) < -110.0f) {
            *(f32 *)((u8 *)mover + 0x8) = -110.0f;
            state = 3;
        }
        break;
    case 3:
        if (*(s32 *)((u8 *)mover + 0x7C) == 0) {
            *(f32 *)((u8 *)mover + 0x84) = *(f32 *)((u8 *)mover + 0x4);
        }
        *(f32 *)((u8 *)mover + 0x4) = *(f32 *)((u8 *)mover + 0x4) - step * 3.0f;
        if (*(f32 *)((u8 *)mover + 0x4) < 260.0f) {
            *(f32 *)((u8 *)mover + 0x4) = 260.0f;
            state = 3;
        }
        if (*(f32 *)((u8 *)mover + 0x84) < *(f32 *)((u8 *)mover + 0x4)) {
            *(f32 *)((u8 *)mover + 0x4) = *(f32 *)((u8 *)mover + 0x84);
            state = 0;
        }
        break;
    case 2:
    case 8:
        if (*(s32 *)((u8 *)mover + 0x7C) == 0) {
            *(f32 *)((u8 *)mover + 0x84) = *(f32 *)((u8 *)mover + 0x4);
        }
        *(f32 *)((u8 *)mover + 0x4) = *(f32 *)((u8 *)mover + 0x4) + step * rate;
        if (*(f32 *)((u8 *)mover + 0x84) + range < *(f32 *)((u8 *)mover + 0x4)) {
            *(f32 *)((u8 *)mover + 0x4) = *(f32 *)((u8 *)mover + 0x84) + range;
            state = 3;
        }
        if (*(f32 *)((u8 *)mover + 0x4) < *(f32 *)((u8 *)mover + 0x84)) {
            *(f32 *)((u8 *)mover + 0x4) = *(f32 *)((u8 *)mover + 0x84);
            state = 0;
        }
        break;
    case 4:
    case 6:
    case 7:
        if (*(s32 *)((u8 *)mover + 0x7C) == 0) {
            *(f32 *)((u8 *)mover + 0x84) = *(f32 *)((u8 *)mover + 0x4);
        }
        *(f32 *)((u8 *)mover + 0x4) = *(f32 *)((u8 *)mover + 0x4) - step * rate;
        if (*(f32 *)((u8 *)mover + 0x84) < *(f32 *)((u8 *)mover + 0x4)) {
            *(f32 *)((u8 *)mover + 0x4) = *(f32 *)((u8 *)mover + 0x84);
            state = 0;
        }
        if (*(f32 *)((u8 *)mover + 0x4) < *(f32 *)((u8 *)mover + 0x84) - range) {
            *(f32 *)((u8 *)mover + 0x4) = *(f32 *)((u8 *)mover + 0x84) - range;
            state = 3;
        }
        break;
    case 10:
        *(f32 *)((u8 *)mover + 0x84) = *(f32 *)((u8 *)mover + 0x84) + 0.01f;
    case 11:
        *(f32 *)((u8 *)mover + 0x84) = *(f32 *)((u8 *)mover + 0x84) + 0.04f * (f32)frameTicks;
        *(f32 *)((u8 *)mover + 0x8) = func_15047D60(*(f32 *)((u8 *)mover + 0x84)) * 10.0f;
        if (12.566371f < *(f32 *)((u8 *)mover + 0x84)) {
            *(f32 *)((u8 *)mover + 0x84) -= 12.566371f * (f32)((randomU32() & 4) + 1);
            func_15114D24((s32)mover, 0x503, 0x1F40, 0x96, 0x258, 0);
        }
        break;
    case 12:
        *(f32 *)((u8 *)mover + 0x84) = *(f32 *)((u8 *)mover + 0x84) + 0.01f;
    case 13:
        *(f32 *)((u8 *)mover + 0x84) = *(f32 *)((u8 *)mover + 0x84) + 0.04f * (f32)frameTicks;
        *(f32 *)((u8 *)mover + 0x8) = 180.0 - func_15047D60(*(f32 *)((u8 *)mover + 0x84)) * 10.0f;
        break;
    }
    *(s32 *)((u8 *)mover + 0x7C) = 1;
    *(u8 *)((u8 *)mover + 0x73) &= 0xFFFC;
    *(u8 *)((u8 *)mover + 0x73) |= state;
}

void func_1511EC50(void *arg0) {
    f32 temp_fa0;
    f32 temp_fa0_2;
    f32 var_fv1;

    if (*(s32 *)((u8 *)arg0 + 0x7C) == 0) {
        *(f32 *)((u8 *)arg0 + 0x84) = (f32) *(s16 *)((u8 *)arg0 + 0x12);
    }
    var_fv1 = (f32) frameTicks * 4.0f;
    if (*(s32 *)((u8 *)arg0 + 0x3C) != 0) {
        var_fv1 *= 0.25f;
    }
    if (*(s32 *)((u8 *)arg0 + 0x80) != 0) {
        *(s16 *)((u8 *)arg0 + 0x12) = (s16) (s32) ((f32) *(s16 *)((u8 *)arg0 + 0x12) + var_fv1 * 5.0f);
        temp_fa0 = *(f32 *)((u8 *)arg0 + 0x84) + 500.0f;
        if (temp_fa0 < (f32) *(s16 *)((u8 *)arg0 + 0x12)) {
            *(s16 *)((u8 *)arg0 + 0x12) = (s16) (s32) temp_fa0;
            *(s8 *)((u8 *)arg0 + 0x6E) = 1;
        }
    } else {
        temp_fa0_2 = *(f32 *)((u8 *)arg0 + 0x84);
        *(s16 *)((u8 *)arg0 + 0x12) = (s16) (s32) ((f32) *(s16 *)((u8 *)arg0 + 0x12) - var_fv1);
        if ((f32) *(s16 *)((u8 *)arg0 + 0x12) < temp_fa0_2) {
            *(s16 *)((u8 *)arg0 + 0x12) = (s16) (s32) temp_fa0_2;
        }
    }
    *(s32 *)((u8 *)arg0 + 0x7C) = 1;
}
void func_1511ED84(void *arg0) {
    f32 step;
    s32 direction;

    if (*(s32 *)((u8 *)arg0 + 0x7C) == 0) {
        *(f32 *)((u8 *)arg0 + 0x84) = (f32) *(s16 *)((u8 *)arg0 + 0x14);
    }
    step = (f32) frameTicks * 4.0f;
    direction = 1 - (*(u8 *)((u8 *)arg0 + 0x72) & 1);
    if (*(s32 *)((u8 *)arg0 + 0x80) != 0) {
        if (direction & 1) {
            *(s16 *)((u8 *)arg0 + 0x14) = (s16) (s32) ((f32) *(s16 *)((u8 *)arg0 + 0x14) + step);
            if (*(f32 *)((u8 *)arg0 + 0x84) < (f32) *(s16 *)((u8 *)arg0 + 0x14)) {
                *(s16 *)((u8 *)arg0 + 0x14) = (s16) (s32) *(f32 *)((u8 *)arg0 + 0x84);
            }
        } else {
            *(s16 *)((u8 *)arg0 + 0x14) = (s16) (s32) ((f32) *(s16 *)((u8 *)arg0 + 0x14) - step);
            if ((f32) *(s16 *)((u8 *)arg0 + 0x14) < *(f32 *)((u8 *)arg0 + 0x84)) {
                *(s16 *)((u8 *)arg0 + 0x14) = (s16) (s32) *(f32 *)((u8 *)arg0 + 0x84);
            }
        }
    } else if (direction & 1) {
        *(s16 *)((u8 *)arg0 + 0x14) = (s16) (s32) ((f32) *(s16 *)((u8 *)arg0 + 0x14) - step);
        if ((f32) *(s16 *)((u8 *)arg0 + 0x14) < (*(f32 *)((u8 *)arg0 + 0x84) - 350.0f)) {
            *(s16 *)((u8 *)arg0 + 0x14) = (s16) (s32) (*(f32 *)((u8 *)arg0 + 0x84) - 350.0f);
        }
    } else {
        *(s16 *)((u8 *)arg0 + 0x14) = (s16) (s32) ((f32) *(s16 *)((u8 *)arg0 + 0x14) + step);
        if ((*(f32 *)((u8 *)arg0 + 0x84) + 350.0f) < (f32) *(s16 *)((u8 *)arg0 + 0x14)) {
            *(s16 *)((u8 *)arg0 + 0x14) = (s16) (s32) (*(f32 *)((u8 *)arg0 + 0x84) + 350.0f);
        }
    }
    *(s32 *)((u8 *)arg0 + 0x7C) = 1;
}
