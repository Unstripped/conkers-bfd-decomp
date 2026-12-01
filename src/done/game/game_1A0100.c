#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1A0100.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_slot_view_controller_groups.md
 */

extern s8 warpDestinationLevels[];
extern u8 warpDestinationEntries[];

void warpsReset(s32 arg0) {
    s32 i;

    for (i = 0; i < 16; i++) {
        warpDestinationLevels[i] = -1;
        warpDestinationEntries[i] = 0;
    }
    warpDestinationEntries[0] = arg0;
}

void warpComplete(s32 arg0) {
    s8 *temp_v0;

    temp_v0 = &warpDestinationLevels[arg0];
    if (*temp_v0 != -1) {
        *temp_v0 = -1;
        screenFadeStart(0, 0, 0, 0, 1, arg0);
        screenFadeStart(0, 0, 0, 0x32, 0, arg0);
    }
}
void actorPlaceAtEntry(void *, s32, s32);
extern u8 levelJustLoaded;

void warpArriveActor(void *arg0, s32 arg1) {
    void *temp_v0;

    actorPlaceAtEntry(arg0, arg1, 1);
    *(u16 *)((u8 *)arg0 + 0x2F8) &= 0xFFEF;
    if (levelJustLoaded == 0) {
        temp_v0 = *(void **)((u8 *)arg0 + 0x31C);
        if (temp_v0 != 0) {
            *(s8 *)((u8 *)temp_v0 + 0x56) = 3;
        }
    }
}
void func_1501C730(s32, s32, s32, s32, s32);
s32 screenFadeIsDone(s32);
extern s32 currentLevel;
typedef struct Game1A0100Attachment {
    u8 pad0[0x23];
    s8 state;
} Game1A0100Attachment;

typedef struct Game1A0100Actor {
    u8 pad0[0x127];
    u8 slot;
    u8 pad128[0xA2];
    u8 active;
    u8 pad1CB[0x12D];
    u16 flags;
    u8 pad2FA[0x1E];
    void *field318;
    Game1A0100Attachment *attachment;
    u8 pad320[0xC];
} Game1A0100Actor;

extern Game1A0100Actor actors[];

void warpUpdate(s32 arg0) {
    if (warpDestinationLevels[arg0] != -1) {
        if (actors[arg0].active == 0) {
            warpDestinationLevels[arg0] = -1;
            screenFadeStart(0, 0, 0, 0x32, 0, arg0);
        }
        if (screenFadeIsDone(arg0) != 0) {
            if (currentLevel != warpDestinationLevels[arg0]) {
                func_1501C730(1, warpDestinationLevels[arg0], 0, 0, 0);
                return;
            }
            warpComplete(arg0);
            warpArriveActor(&actors[arg0], warpDestinationEntries[arg0]);
        }
    }
}
void warpStart(Game1A0100Actor *arg0, s32 arg1, s32 arg2) {
    s32 slot;

    slot = arg0->slot;
    if (arg0->active != 0 &&
        (arg0->attachment == 0 || arg0->attachment->state <= 0)) {
        if (arg0->field318 != 0) {
            if (warpDestinationLevels[slot] == -1) {
                screenFadeStart(0, 0, 0, 0xA, 1, slot);
                arg0->flags |= 0x10;
                warpDestinationLevels[slot] = arg1;
                warpDestinationEntries[slot] = arg2;
            }
        } else if (arg1 == currentLevel) {
            warpArriveActor(arg0, arg2);
        }
    }
}
