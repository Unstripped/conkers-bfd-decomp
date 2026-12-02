#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_F4890.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_continued.md
 *
 * TODO: Implement these source-unit functions:
 * - func_150C73E0
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct GameF4890LightState {
    u8 pad0[0x13];
    u8 state;
    u8 pad14[0x24];
    s32 remaining;
    s32 brightness;
} GameF4890LightState;

void func_10010F30(s32, s32, s32, s32, s32);
extern f32 D_800A04B0;
extern s32 frameTicks;

typedef struct GameF4890Owner {
    u8 pad0[0x2E4];
    s32 lightSound;
} GameF4890Owner;

s32 func_150C73E0(GameF4890LightState *arg0, GameF4890Owner *arg1) {
    f32 brightness;
    f32 t;

    brightness = (f32)arg0->brightness / 255.0f;
    if (arg0->remaining == 0) {
        arg0->state = 0xC;
        if (arg1->lightSound != 0) {
            lightBroadcastMessage(0x11, 0x41, 0);
            arg1->lightSound = 0;
        }
        return 0;
    }
    if (arg0->remaining < 60) {
        brightness = (f32)(randomU32() & 1) * (((f32)arg0->remaining / 60.0f) * 0.25f);
    } else if (arg0->remaining < 300) {
        t = (f32)(arg0->remaining - 60) / 240.0f;
        brightness = t * 0.75f + 0.25f;
    } else if ((f32)arg0->remaining < 330.0f) {
        t = 0.25;
        if (1.0f - t < brightness) {
            brightness = 0.25f;
        } else {
            brightness += t;
        }
    } else {
        brightness += (1.0f - brightness) * D_800A04B0;
    }
    if (frameTicks >= arg0->remaining) {
        arg0->remaining = 0;
    } else {
        arg0->remaining -= frameTicks;
    }
    arg0->brightness = brightness * 255.0f;
    if (brightness != 0.0f) {
        if (arg0->state != 2) {
            func_10010F30((randomU32() & 7) + 0x44B, 0x7D00, 0x40, 0, 0);
        }
        arg0->state = 2;
        if (arg1->lightSound != 1) {
            lightBroadcastMessage(0x11, 0x40, 0);
            arg1->lightSound = 1;
        }
    } else {
        arg0->state = 0xC;
        if (arg1->lightSound != 0) {
            lightBroadcastMessage(0x11, 0x41, 0);
            arg1->lightSound = 0;
        }
    }
    return 0;
}
