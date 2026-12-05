#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1A0100.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_slot_view_controller_groups.md
 */

extern s8 warpDestinationLevels[];
extern u8 warpDestinationEntries[];

void warpsReset(s32 entry) {
    s32 i;

    for (i = 0; i < 16; i++) {
        warpDestinationLevels[i] = -1;
        warpDestinationEntries[i] = 0;
    }
    warpDestinationEntries[0] = entry;
}

void warpComplete(s32 slot) {
    s8 *destination;

    destination = &warpDestinationLevels[slot];
    if (*destination != -1) {
        *destination = -1;
        screenFadeStart(0, 0, 0, 0, 1, slot);
        screenFadeStart(0, 0, 0, 0x32, 0, slot);
    }
}
void actorPlaceAtEntry(void *, s32, s32);
extern u8 levelJustLoaded;

void warpArriveActor(void *actor, s32 entry) {
    void *playerData;

    actorPlaceAtEntry(actor, entry, 1);
    *(u16 *)((u8 *)actor + 0x2F8) &= 0xFFEF;
    if (levelJustLoaded == 0) {
        playerData = *(void **)((u8 *)actor + 0x31C);
        if (playerData != 0) {
            *(s8 *)((u8 *)playerData + 0x56) = 3;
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
    void *camera;
    Game1A0100Attachment *attachment;
    u8 pad320[0xC];
} Game1A0100Actor;

extern Game1A0100Actor actors[];

void warpUpdate(s32 slot) {
    if (warpDestinationLevels[slot] != -1) {
        if (actors[slot].active == 0) {
            warpDestinationLevels[slot] = -1;
            screenFadeStart(0, 0, 0, 0x32, 0, slot);
        }
        if (screenFadeIsDone(slot) != 0) {
            if (currentLevel != warpDestinationLevels[slot]) {
                func_1501C730(1, warpDestinationLevels[slot], 0, 0, 0);
                return;
            }
            warpComplete(slot);
            warpArriveActor(&actors[slot], warpDestinationEntries[slot]);
        }
    }
}
void warpStart(Game1A0100Actor *actor, s32 level, s32 entry) {
    s32 slot;

    slot = actor->slot;
    if (actor->active != 0 &&
        (actor->attachment == 0 || actor->attachment->state <= 0)) {
        if (actor->camera != 0) {
            if (warpDestinationLevels[slot] == -1) {
                screenFadeStart(0, 0, 0, 0xA, 1, slot);
                actor->flags |= 0x10;
                warpDestinationLevels[slot] = level;
                warpDestinationEntries[slot] = entry;
            }
        } else if (level == currentLevel) {
            warpArriveActor(actor, entry);
        }
    }
}
