#include "types.h"

/*
 * Reviewed source unit: src/game/game_35EC0.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_compact_multi_function_units.md
 */

void *findActorByUniqueId(u8);
extern void *followTargetActor;
extern f32 followTargetPosition[];
extern void *proximityTargetActor;

void func_15008A10(void) {
    followTargetActor = findActorByUniqueId(1);
    followTargetPosition[0] = 0.0f;
    followTargetPosition[1] = 0.0f;
    followTargetPosition[2] = 0.0f;
    proximityTargetActor = findActorByUniqueId(1);
}
extern s8 screenFadeOut[4];
extern s32 screenFadeElapsed[4];
extern f32 D_800DDDC8[4];
extern f32 D_800DDDD8[4];
extern s16 screenPulseTimer;
extern s32 D_800DDE18;
extern s8 D_800DDE1C[4];
extern s8 D_800DDE20[4];
extern s32 screenFadeDuration[4];
extern s8 D_800DDE38;
extern s8 D_800DDE3C[4];
extern s8 D_800DDE40;

void func_15008A60(void) {
    s32 i;

    screenPulseTimer = 0;
    D_800DDE40 = 0;
    for (i = 0; i < 4; i++) {
        screenFadeOut[i] = 0;
        screenFadeDuration[i] = 0;
        screenFadeElapsed[i] = 0;
        D_800DDE1C[i] = 0;
        D_800DDE20[i] = 0;
        D_800DDDC8[i] = 0.0f;
        D_800DDDD8[i] = 0.0f;
        D_800DDE3C[i] = 0;
    }
    D_800DDE18 = 0;
    D_800DDE38 = 0;
}
