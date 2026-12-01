#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_44A90.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_compact_multi_function_units.md
 */

extern u8 multiplayerActive;
extern u8 healthSliceCount;
extern u8 displayedHealthSlices;
extern void *gameFlags;

void func_150175E0(void) {
    if ((multiplayerActive == 0) && !(*(u8 *)((u8 *)gameFlags + 0x18) & 1)) {
        displayedHealthSlices = healthSliceCount = 3;
        return;
    }
    displayedHealthSlices = healthSliceCount = 6;
}

void func_100226F0(void *arg0, s32 arg1, void *arg2);
void func_15048134(void *arg0, void *arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6);

extern f32 D_800968B0;

extern s16 healthHudPositions[3];
extern u8 hudProjection;
extern f32 healthSliceScale;
extern Vec3f healthHudPosition;
extern Vec3f healthHudWobble;
extern s32 healthHudTimer;
extern u8 hudPerspNorm;
extern u8 D_800D2458;
extern s32 healthDebrisNodes;
extern u8 screenParticles;
extern u8 D_800D246D;
extern u8 D_800D247D;
extern s32 screenParticleCooldown;
extern u8 D_800D24C8;
extern s32 healthSliceModel;

void func_15017640(void) {
    f32 *value;
    u8 *entry;
    s32 entryIndex;

    D_800D2458 = 0;
    healthSliceModel = 0;
    healthHudWobble.x = 0.0f;
    healthHudWobble.y = 0.0f;
    healthHudWobble.z = 0.0f;
    healthHudPosition.x = healthHudPositions[0];
    healthHudPosition.y = healthHudPositions[1];
    healthHudPosition.z = healthHudPositions[2];
    healthHudTimer = 0;
    healthDebrisNodes = 0;

    for (entryIndex = 0; entryIndex < 6; entryIndex++) {
        (&healthSliceScale)[entryIndex] = 1.0f;
    }

    for (entryIndex = 0; entryIndex < 6; entryIndex++) {
        entry = &screenParticles + (entryIndex * 0x10);
        entry[0x0D] = 0;
    }
    screenParticleCooldown = 0;

    func_100226F0(&D_800D24C8, 0xC0, &healthHudWobble);
    func_15048134(&hudProjection, &hudPerspNorm, 50.0f, 60.6f, 53.0f, D_800968B0, 1.0f);
}
