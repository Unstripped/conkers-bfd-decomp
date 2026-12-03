#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_11F5A0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_continued.md
 */

s32 func_10010F30(s32, u16, u8, s16, u8);
s32 func_100114D0(s32, s32, s32, s32, s32, s32, s32 *, s32 *, s32 *);
extern f32 D_800A191C;
extern s32 frameTicks;
extern u8 actors[];
extern u8 ambientSoundCooldown;

void func_150F20F0(s32 actorIndex) {
    f32 z;
    f32 range;
    s32 pan;
    s32 volume;
    s32 distance;
    s32 pad;

    range = *(f32 *)(actorIndex * 0x32C + actors + 0x14);
    z = *(f32 *)(actorIndex * 0x32C + actors + 0x1C);
    range *= range;
    z *= z;
    range = range * range + z * z;
    if (ambientSoundCooldown != 0) {
        if (frameTicks < ambientSoundCooldown) {
            ambientSoundCooldown -= frameTicks;
            return;
        }
        ambientSoundCooldown = 0;
        return;
    }
    if (D_800A191C < range) {
        func_100114D0(0, (s32)*(f32 *)(actorIndex * 0x32C + actors + 0x18), 0, 0x7FFF,
                       0x4E20, 0x4A38, &pan, &volume, &distance);
        pan += 0x80;
        ambientSoundCooldown = (randomU32() & 0x7F) + 0x80;
        func_10010F30((randomU32() % 3U) + 0x6C,
                       0x5DC0, pan, 0, 0);
    }
}
