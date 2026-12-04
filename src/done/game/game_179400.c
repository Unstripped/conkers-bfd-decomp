#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_179400.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_recovered_pointer_helper_groups.md
 */

void func_1514BF50(void *effect) {
    *(f32 *)((u8 *)effect + 0x40) = (f32) *(f32 *)((u8 *)effect + 0x34);
    *(f32 *)((u8 *)effect + 0x44) = (f32) (*(f32 *)((u8 *)effect + 0x38) + 100.0f);
    *(f32 *)((u8 *)effect + 0x48) = (f32) *(f32 *)((u8 *)effect + 0x3C);
}
void func_1514BF7C(u8 *effect) {
    func_1514BC08(effect, effect + 0x110);
}
void func_1514BF9C(u8 *arg0);
void func_1514BE20(s32 arg0);

extern s32 frameTicks;
extern f32 frameDelta;
extern f32 frameDeltaInverse;

void func_1514BF9C(u8 *effect) {
    u8 *extension;
    Vec3f previous;
    u32 ticks;

    previous = *(Vec3f *)(effect + 0x148);
    extension = effect + 0x110;
    for (ticks = (u32)frameTicks; ticks != 0; ticks--) {
        *(f32 *)(extension + 0x38) *= *(f32 *)(extension + 0x48);
        *(f32 *)(extension + 0x3C) *= *(f32 *)(extension + 0x48);
        *(f32 *)(extension + 0x40) *= *(f32 *)(extension + 0x48);
    }
    {
        f32 delta_x;
        f32 delta_y;
        f32 delta_z;

        *(f32 *)(extension + 0x3C) += *(f32 *)(extension + 0x44) * frameDelta;
        delta_x = (*(f32 *)(extension + 0x38) - previous.x) * frameDeltaInverse;
        delta_y = (*(f32 *)(extension + 0x3C) - previous.y) * frameDeltaInverse;
        delta_z = (*(f32 *)(extension + 0x40) - previous.z) * frameDeltaInverse;
        *(f32 *)(effect + 0x34) +=
            (previous.x + ((0.5f * delta_x) * frameDelta)) * frameDelta;
        *(f32 *)(effect + 0x38) +=
            (previous.y + ((0.5f * delta_y) * frameDelta)) * frameDelta;
        *(f32 *)(effect + 0x3C) +=
            (previous.z + ((0.5f * delta_z) * frameDelta)) * frameDelta;
    }
}
s32 func_1514C258(s32 effect) {
    func_1514BF9C((u8 *)effect);
    func_1514BE20(effect);
    return 1;
}
s32 func_1514C288(s32 effect) {
    func_1514BF9C((u8 *)effect);
    func_1514BF50((void *)effect);
    return 1;
}
s32 func_1514C2B8(void *effect) {
    *(s8 *)((u8 *)effect + 0x72) = 0;
    *(s8 *)((u8 *)effect + 0x71) = 0x24;
    *(s16 *)((u8 *)effect + 0x1C) = (s16) *(s16 *)((u8 *)effect + 0x164);
    *(s32 *)((u8 *)effect + 0x58) = (s32) (*(s32 *)((u8 *)effect + 0x58) | 0x08000000);
    *(f32 *)((u8 *)effect + 0x154) = (f32) *(f32 *)((u8 *)effect + 0x160);
    return 1;
}
