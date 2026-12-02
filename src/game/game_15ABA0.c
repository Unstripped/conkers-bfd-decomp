#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_15ABA0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_parser_actor_state_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_1512D980
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

extern u8 D_800DC2C0[];

void func_1512D6F0(void *arg0) {
    void *temp_v0;

    temp_v0 = D_800DC2C0 + (*(u8 *)((u8 *)arg0 + 0x23D) * 0x68);
    *(s32 *)((u8 *)temp_v0 + 0x50) = 5;
    *(f32 *)((u8 *)temp_v0 + 0x54) = 0.0f;
    *(f32 *)((u8 *)temp_v0 + 0x58) = 0.0f;
    *(f32 *)((u8 *)temp_v0 + 0x5C) = 0.0f;
    *(f32 *)((u8 *)temp_v0 + 0x60) = 0.0f;
    *(f32 *)((u8 *)temp_v0 + 0x2C) = 0.0f;
    *(f32 *)((u8 *)temp_v0 + 0x28) = -1.0f;
}
typedef struct Game15ABA0Envelope {
    f32 preset[10];
    f32 elapsed;
    f32 amplitude;
    f32 threshold[4];
    f32 rate[4];
    s32 state;
    f32 output[4];
    s32 mode;
} Game15ABA0Envelope;

extern u8 D_800895D0[];

void func_1512D748(void *view, s32 preset_index, s32 mode) {
    Game15ABA0Envelope *envelope;
    u8 *preset;
    f32 sustain;
    f32 rise;
    f32 fall;
    f32 release;
    f32 peak;
    f32 fall_end;
    f32 sustain_end;
    f32 release_end;

    envelope = (Game15ABA0Envelope *)(D_800DC2C0 +
        (*(u8 *)((u8 *)view + 0x23D) * 0x68));
    if (*(u8 *)((u8 *)*(void **)((u8 *)view + 0x3D4) + 0x120) == 0) {
        preset = D_800895D0 + preset_index * 10;
        envelope->preset[0] = (f32)(u32)preset[0];
        envelope->preset[1] = (f32)(u32)preset[1];
        envelope->preset[2] = (f32)(u32)preset[2];
        envelope->preset[3] = (f32)(u32)preset[3];
        envelope->preset[4] = (f32)(u32)preset[4];
        envelope->preset[5] = (f32)(u32)preset[5];
        envelope->preset[6] = (f32)(u32)preset[6];
        envelope->preset[7] = (f32)(u32)preset[7];
        envelope->preset[8] = (f32)(u32)preset[8];
        envelope->preset[9] = (f32)(u32)preset[9];
        rise = envelope->preset[4];
        fall = envelope->preset[5];
        fall_end = fall + rise;
        sustain_end = envelope->preset[6] + fall_end;
        release = envelope->preset[7];
        peak = envelope->preset[8];
        release_end = release + sustain_end;
        envelope->threshold[3] = release_end;
        envelope->threshold[1] = fall_end;
        envelope->threshold[2] = sustain_end;
        envelope->threshold[0] = rise;
        envelope->elapsed = 0.0f;
        envelope->amplitude = 0.0f;
        envelope->rate[0] = peak / rise;
        sustain = envelope->preset[9];
        envelope->rate[1] = (peak - sustain) / fall;
        envelope->rate[2] = 0.0f;
        envelope->rate[3] = sustain / release;
        envelope->state = 0;
        envelope->mode = mode;
    }
}
/* Call context: func_15047D60: unique active project prototype */
/* Call context: func_1512D6F0: unique active declaration in the allowed source */
f32 func_15047D60(f32);
extern f32 D_800A36F0;
extern f32 D_800A36F4;
extern f32 D_800A36F8;
extern f32 D_800A36FC;
extern f32 D_800A3700;
extern f32 D_800A3704;
extern f32 D_800A3708;
extern f32 D_800A370C;
extern u8 frameSteps;
extern f32 frameDelta;

/* The four per-channel wave rates at the head of Game15ABA0Envelope::preset: this function reads
 * them as named members (an array element load would make cfe evaluate it before the phase product). */
typedef struct D8RGame15ABA0Waves {
    f32 rate0, rate1, rate2, rate3;
} D8RGame15ABA0Waves;

void func_1512D980(void *view) {
    Game15ABA0Envelope *envelope;
    f32 sign;

    envelope = (Game15ABA0Envelope *)(D_800DC2C0 + (*(u8 *)((u8 *)view + 0x23D) * 0x68));
    if (randomU32() & 1) {
        sign = 1.0f;
    } else {
        sign = -1.0f;
    }
    if (-1.0f != envelope->elapsed && envelope->state != 5 && !(*(s32 *)((u8 *)view + 0x84) & 0x80000)) {
        envelope->output[0] = func_15047D60(envelope->elapsed * D_800A36F0 * ((D8RGame15ABA0Waves *)envelope)->rate0 * 360.0f * D_800A36F4) *
                              (sign * envelope->amplitude);
        sign = 1.0f;
        envelope->output[1] = func_15047D60(envelope->elapsed * D_800A36F8 * ((D8RGame15ABA0Waves *)envelope)->rate1 * 360.0f * D_800A36FC) *
                              (sign * envelope->amplitude);
        sign = -1.0f;
        envelope->output[2] = func_15047D60(envelope->elapsed * D_800A3700 * ((D8RGame15ABA0Waves *)envelope)->rate2 * 360.0f * D_800A3704) *
                              (sign * envelope->amplitude);
        envelope->output[3] = func_15047D60(envelope->elapsed * D_800A3708 * ((D8RGame15ABA0Waves *)envelope)->rate3 * 360.0f * D_800A370C) *
                              (sign * envelope->amplitude);
        if (envelope->elapsed <= envelope->threshold[3] && envelope->amplitude >= 0.0f) {
            if (envelope->elapsed <= envelope->threshold[0]) {
                if (envelope->state == 0 && envelope->mode != 0) {
                    envelope->state = 1;
                }
                envelope->amplitude += envelope->rate[0] * frameDelta;
            } else if (envelope->elapsed <= envelope->threshold[1]) {
                if (envelope->state == 1 && envelope->mode != 0) {
                    envelope->state = 2;
                }
                envelope->amplitude -= envelope->rate[1] * frameDelta;
            } else if (envelope->elapsed <= envelope->threshold[2]) {
                if (envelope->state == 2 && envelope->mode != 0) {
                    envelope->state = 3;
                }
            } else if (envelope->elapsed < envelope->threshold[3]) {
                if (envelope->state == 3 && envelope->mode != 0) {
                    envelope->state = 4;
                }
                envelope->amplitude -= envelope->rate[3] * frameDelta;
            } else {
                func_1512D6F0(view);
            }
            envelope->elapsed += (f32)frameSteps;
        } else {
            envelope->state = 5;
        }
    }
}
