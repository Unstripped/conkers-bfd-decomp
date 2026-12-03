#include "types.h"

/*
 * Reviewed source unit: src/game/game_C4DC0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_descriptor_callback_families.md
 *
 * TODO: Implement these source-unit functions:
 * - func_15097A8C
 * - func_15099C14
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

s32 actorSpawnFromDescriptor(void *, s32, s32, s32, s32);
s32 findDescriptorIndexById(s32); // ORIG: int parameter: the andi at 0x14 feeds both a0 and the sw at 0x1c (a u8 prototype adds a second andi)
struct127 *findActorByUniqueId(u8);

typedef struct GameC4DC0Descriptor {
    u8 pad0[2];
    u8 field_2;
    u8 pad3[0x2D];
} GameC4DC0Descriptor;

extern GameC4DC0Descriptor *actorDescriptors;

s32 func_15097910(s32 id, u8 unused) {
    s32 spawnIndex;
    s32 pad;
    union {
        s32 word;
        u8 bytes[4];
    } uniqueId;
    struct127 *actor;

    uniqueId.word = id & 0xFF;
    spawnIndex = findDescriptorIndexById(uniqueId.word);
    if (spawnIndex != -1) {
        actor = findActorByUniqueId(uniqueId.bytes[3]);
        if (actor == NULL) {
            actorDescriptors[spawnIndex].field_2 = 0;
            if (actorSpawnFromDescriptor(&actorDescriptors[spawnIndex], spawnIndex, 0, 0, 0) == 0) {
                return -1;
            }
            spawnIndex = findDescriptorIndexById(uniqueId.bytes[3]);
        } else {
            spawnIndex = actor->spawnIndex;
        }
    }
    if (spawnIndex != 0) {
        spawnIndex |= 0x2000;
    }
    return spawnIndex;
}
void actorDestroy(u8 *, s32);
s32 func_15053430(u8 *);
u8 *findActorBySpawnIndex(s32);
extern u8 actorDescriptorCount;
extern s32 commandWordCount;

s32 func_150979CC(s32 spawnIndex, s32 *args) {
    u8 *actor;

    actor = findActorBySpawnIndex(spawnIndex);
    if (actor == NULL) {
        return 0;
    }
    if (spawnIndex < actorDescriptorCount) {
        actorDescriptors[spawnIndex].field_2 = 1;
    }
    if (commandWordCount == 2) {
        if (args[1] == 0) {
            actorDestroy(actor, 0);
        } else {
            func_15053430(actor);
        }
    } else {
        actorDestroy(actor, 0);
    }
    return 999999;
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_C4DC0/func_15097A8C.s")
#pragma GLOBAL_ASM("asm/nonmatchings/game_C4DC0/func_15099C14.s")
