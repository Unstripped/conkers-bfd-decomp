#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_FDBE0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_continued.md
 */

s32 func_10010F88(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
s32 scenePointActorOutside(s32, s32);
void func_151827D0(void);
extern s32 frameTicks;
extern s32 scenePointTable;
extern u8 ambientSoundCooldown;

void func_150D0730(s32 arg0) {
    s32 selected = 0;
    u32 random;
    u8 *entry;

    func_151827D0();
    if (ambientSoundCooldown != 0) {
        if (frameTicks < (s32)ambientSoundCooldown) {
            ambientSoundCooldown -= frameTicks;
            return;
        }
        ambientSoundCooldown = 0;
        return;
    }
    if (scenePointActorOutside(0, 0x15) == 0) {
        selected = 0x15;
    } else if (scenePointActorOutside(0, 0x1A) == 0) {
        selected = 0x1A;
    } else if (scenePointActorOutside(0, 0x1B) == 0) {
        selected = 0x1B;
    } else if (scenePointActorOutside(0, 0x1C) == 0) {
        selected = 0x1C;
    } else if (scenePointActorOutside(0, 0x1D) == 0) {
        selected = 0x1D;
    } else if (scenePointActorOutside(0, 0x20) == 0) {
        selected = 0x20;
    }
    if (selected != 0) {
        ambientSoundCooldown = (randomU32() & 0x7F) + 0x80;
        random = randomU32();
        entry = ((u8 (*)[0x34])scenePointTable)[selected];
        func_10010F88((random % 3U) + 0x6C, 0x5DC0U, 0, 0, 0,
                      *(s16 *)(entry + 0), *(s16 *)(entry + 2),
                      *(s16 *)(entry + 4), 0x320, 0x5DC);
    }
}
