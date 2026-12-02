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
s32 findDescriptorIndexById(s32);
void *findActorByUniqueId(u8, s32);
extern s32 actorDescriptors;

s32 func_15097910(s32 arg0, u8 arg1) {
    s32 result;
    s32 index;
    s32 selector;
    void *entry;

    selector = arg0 & 0xFF;
    result = findDescriptorIndexById(selector);
    if (result != -1) {
        entry = findActorByUniqueId(((u8 *)&selector)[3], result);
        if (entry == 0) {
            *(u8 *)((u8 *)actorDescriptors + result * 0x30 + 2) = 0;
            if (actorSpawnFromDescriptor((void *)(result * 0x30 + actorDescriptors), result, 0, 0, 0) == 0) {
                return -1;
            }
            index = findDescriptorIndexById(((u8 *)&selector)[3]);
            result = index;
        } else {
            result = *(u8 *)((u8 *)entry + 0x13F);
        }
    }
    if (result != 0) {
        result |= 0x2000;
    }
    return result;
}
void actorDestroy(u8 *, s32);
s32 func_15053430(u8 *);
u8 *findActorBySpawnIndex(s32);
extern u8 actorDescriptorCount;
extern s32 commandWordCount;

s32 func_150979CC(s32 arg0, void *arg1) {
    u8 *object;

    object = findActorBySpawnIndex(arg0);
    if (object == NULL) {
        return 0;
    }
    if (arg0 < actorDescriptorCount) {
        *(u8 *)((u8 *)actorDescriptors + arg0 * 0x30 + 2) = 1;
    }
    if (commandWordCount == 2) {
        if (*(s32 *)((u8 *)arg1 + 4) == 0) {
            actorDestroy(object, 0);
        } else {
            func_15053430(object);
        }
    } else {
        actorDestroy(object, 0);
    }
    return 0xF423F;
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_C4DC0/func_15097A8C.s")
#pragma GLOBAL_ASM("asm/nonmatchings/game_C4DC0/func_15099C14.s")
