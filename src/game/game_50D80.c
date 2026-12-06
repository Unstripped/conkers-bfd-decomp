#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_50D80.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_core_state_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_150238D8
 * - func_150241B4
 * - func_150242F8
 * - func_1502460C
 * - func_150265CC
 * - func_15029BB8
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

void func_150238D0(void) {

}
typedef struct {
    u8 bytes[0x44];
} Game50D80DispatchState;
typedef struct Game50D80Fade {
    u8 owner, index, enabled, pad3;
    u16 remaining, total, fadeIn, fadeOut, level;
    u8 event;
} Game50D80Fade;
typedef struct Game50D80FadeOwner {
    u16 pad0;
    s16 x, y, z;
    u8 pad8[8];
    u32 flags;
    u8 pad14[4];
    Game50D80Fade *fade;
} Game50D80FadeOwner;
void func_10004074(s32);
extern s32 frameTicks, cutsceneTime[], cutsceneDuration[];
extern u8 cutsceneIndex[], cutsceneSkipState, cutsceneSkipTimer;
extern Game50D80DispatchState *D_800C3958[];

#if 0 /* CONKER_DEFERRED_CANDIDATE func_150238D8 CURRENT (1150) */
s32 func_150238D8(Game50D80FadeOwner *arg0, s32 arg1, u32 *arg2,
    s32 arg3, s32 arg4, s32 arg5, s16 *arg6) {
    Game50D80Fade *fade;
    Game50D80DispatchState *state;
    s32 owner, remaining, ramp;
    u32 level;

    fade = arg0->fade;
    if ((fade->enabled != 0 && cutsceneTime[fade->owner] >= cutsceneDuration[fade->owner]) ||
        (arg0->flags & 0x80)) {
        *arg2 = 0;
        *arg6 = 0;
        func_10004074((s32)fade);
        return 1;
    }
    owner = fade->owner;
    if (fade->event == cutsceneIndex[owner]) {
        state = D_800C3958[owner];
        if (state != 0) {
            arg0->x = (s16)(s32)*(f32 *)(state[fade->index].bytes + 0);
            state = &D_800C3958[fade->owner][fade->index];
            arg0->y = (s16)(s32)(*(f32 *)(state->bytes + 0x38) + *(f32 *)(state->bytes + 4));
            arg0->z = (s16)(s32)*(f32 *)(D_800C3958[fade->owner][fade->index].bytes + 8);
        }
    }
    remaining = fade->remaining;
    if (remaining != 0xFFFF) {
        if (frameTicks < remaining) {
            fade->remaining = remaining - frameTicks;
        } else {
            *arg2 = 0;
            *arg6 = 0;
            func_10004074((s32)fade);
            return 1;
        }
    }
    level = fade->level;
    *arg2 = level;
    ramp = fade->fadeOut;
    remaining = fade->remaining;
    if (remaining < ramp) {
        if (remaining != 0) {
            *arg2 = level * remaining / (u32)ramp;
        }
    } else {
        ramp = fade->fadeIn;
        if (ramp != 0 && fade->total - ramp < remaining) {
            *arg2 = *arg2 * (fade->total - remaining) / (u32)ramp;
        }
    }
    if (fade->remaining != 0xFFFF && cutsceneSkipState != 0) {
        *arg2 = *arg2 * cutsceneSkipTimer / 30U;
        if (frameTicks >= cutsceneSkipTimer) {
            *arg2 = 0;
            *arg6 = 0;
            func_10004074((s32)fade);
            return 1;
        }
    }
    return 0;
}
#endif /* CONKER_DEFERRED_CANDIDATE func_150238D8 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_50D80/func_150238D8.s")

typedef struct {
    s8 kind;
    u8 step;
    s16 value;
    s8 field4;
    s8 field5;
    u8 pad6[2];
} Game50D80Record;

extern u16 *cutsceneTrackEventCounts[];
extern s32 cutsceneDuration[];
extern u8 cutsceneTrackEvents[];

s32 func_15023BB0(u32 afterAddress, s32 kind, s32 track, void **found, s32 checkValue, s32 value,
                  s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 set) {
    Game50D80Record **slot;
    Game50D80Record *record;
    s32 offset;
    s32 time;
    u32 count;

    slot = (Game50D80Record **)(cutsceneTrackEvents + set * 0x78 + track * 4);
    if (*slot != NULL) {
        time = (*slot)->value;
        record = *slot + 4;
        offset = (u8 *)record - (u8 *)*slot;
        count = cutsceneTrackEventCounts[set][track];
        while ((u32)(offset >> 3) < count) {
            if (record->step == 0 && record->kind == 0) {
                time = record->value;
            } else {
                if ((afterAddress < (u32)record) && (kind == record->kind) &&
                    ((checkValue == 0) || ((checkValue == 1) && (value == record->value))) &&
                    ((arg6 == 0) || ((arg6 == 1) && (arg7 == record->field4))) &&
                    ((arg8 == 0) || ((arg8 == 1) && (arg9 == record->field5)))) {
                    *found = record;
                    return time;
                }
                while (record->step == 0) {
                    if (record->kind == 0) {
                        time = record->value;
                        break;
                    }
                    offset += 8;
                    record++;
                    if ((u32)(offset >> 3) >= count) {
                        break;
                    }
                    if ((afterAddress < (u32)record) && (kind == record->kind) &&
                        ((checkValue == 0) || ((checkValue == 1) && (value == record->value))) &&
                        ((arg6 == 0) || ((arg6 == 1) && (arg7 == record->field4))) &&
                        ((arg8 == 0) || ((arg8 == 1) && (arg9 == record->field5)))) {
                        *found = record;
                        return time;
                    }
                }
                time += record->step;
            }
            offset += 8;
            record++;
        }
    }
    *found = NULL;
    return cutsceneDuration[set];
}

void func_15023DE0(void **previousRecord, void **nextRecord, s32 *previousTime, s32 *nextTime,
                   s32 track, s32 kind, s32 checkValue, s32 value,
                   s32 arg8, s32 arg9, s32 arg10, s32 set) {
    Game50D80Record **slot;
    Game50D80Record *record;
    s32 offset;
    s32 time;
    u32 count;

    if (previousRecord != NULL) {
        *previousRecord = NULL;
    }
    *nextRecord = NULL;
    if (previousTime != NULL) {
        *previousTime = 0;
    }
    *nextTime = cutsceneDuration[set];
    slot = (Game50D80Record **)(cutsceneTrackEvents + set * 0x78 + track * 4);
    if (*slot == NULL) {
        return;
    }
    record = *slot + 4;
    offset = (u8 *)record - (u8 *)*slot;
    count = cutsceneTrackEventCounts[set][track];
    time = (*slot)->value;
    while ((u32)(offset >> 3) < count) {
        if (record->step == 0 && record->kind == 0) {
            time = record->value;
        } else {
            if ((arg10 >= time) && (kind == record->kind) &&
                ((checkValue == 0) || ((checkValue == 1) && (value == record->value))) &&
                ((arg8 == 0) || ((arg8 == 1) && (arg9 == record->field4)))) {
                if (previousRecord != NULL) {
                    *previousRecord = record;
                }
                if (previousTime != NULL) {
                    *previousTime = time;
                }
            }
            if ((arg10 < time) && (kind == record->kind) &&
                ((checkValue == 0) || ((checkValue == 1) && (value == record->value))) &&
                ((arg8 == 0) || ((arg8 == 1) && (arg9 == record->field4)))) {
                *nextRecord = record;
                *nextTime = time;
                return;
            }
            offset = (u8 *)record - (u8 *)*slot;
            count = cutsceneTrackEventCounts[set][track];
            while (record->step == 0) {
                if (record->kind == 0) {
                    time = record->value;
                    break;
                }
                offset += 8;
                record++;
                if ((u32)(offset >> 3) >= count) {
                    break;
                }
                if ((cutsceneTime[set] >= time) && (kind == record->kind) &&
                    ((checkValue == 0) || ((checkValue == 1) && (value == record->value))) &&
                    ((arg8 == 0) || ((arg8 == 1) && (arg9 == record->field4)))) {
                    if (previousRecord != NULL) {
                        *previousRecord = record;
                    }
                    if (previousTime != NULL) {
                        *previousTime = time;
                    }
                    offset = (u8 *)record - (u8 *)*slot;
                    count = cutsceneTrackEventCounts[set][track];
                } else if ((cutsceneTime[set] < time) && (kind == record->kind) &&
                    ((checkValue == 0) || ((checkValue == 1) && (value == record->value))) &&
                    ((arg8 == 0) || ((arg8 == 1) && (arg9 == record->field4)))) {
                    *nextRecord = record;
                    *nextTime = time;
                    return;
                }
            }
            time += record->step;
        }
        offset += 8;
        record++;
    }
}

void func_1502A8A0(void *, s32, s32, s32, s32);
extern s32 cutsceneEventQueue;

typedef struct Game50D80QueueEntry {
    s32 record;
    s32 time;
    u8 track;
    u8 pad9;
    u16 eventIndex;
} Game50D80QueueEntry;

void func_15024130(s32 count, s32 set) {
    s32 i;
    Game50D80QueueEntry *entry;

    for (i = 0; i < count; i++) {
        entry = (Game50D80QueueEntry *)cutsceneEventQueue + i;
        func_1502A8A0((void *)entry->record, entry->track, entry->eventIndex, entry->time, set);
    }
}
extern u16 D_800C3C9A;

void func_150241B4(u8 *queue, s32 *count, s32 record, s32 track, s32 eventIndex, s32 time, s32 set) {
    s32 i;
    s32 pos;

    if (*count >= D_800C3C9A) {
        func_15024130(*count, set);
        *count = 0;
        return;
    }
    pos = *count;
    for (i = 0; i < *count; i++) {
        if (((Game50D80QueueEntry *)queue)[i].time >= time) {
            pos = i;
            break;
        }
    }
    for (i = *count - 1; i >= pos; i--) {
        ((Game50D80QueueEntry *)queue)[i + 1] = ((Game50D80QueueEntry *)queue)[i];
    }
    ((Game50D80QueueEntry *)queue)[pos].record = record;
    ((Game50D80QueueEntry *)queue)[pos].track = track;
    ((Game50D80QueueEntry *)queue)[pos].eventIndex = eventIndex;
    ((Game50D80QueueEntry *)queue)[pos].time = time;
    *count += 1;
}
void func_15024130(s32, s32);
void func_150241B4(u8 *, s32 *, s32, s32, s32, s32, s32);
extern s32 cutscenePreviousTime[];
extern u8 cutsceneEventsDispatched[], cutsceneState[], cutsceneTrackCount[], cutsceneEndHoldState;
extern u8 cutsceneTrackedActorsOnly;

#if 0 /* CONKER_DEFERRED_CANDIDATE func_150242F8 CURRENT (4995) */
void func_150242F8(s32 mode, s32 owner) {
    u8 *record;
    s32 time;
    s32 track;
    s32 queued;

    if (cutsceneEndHoldState != 2 && cutsceneState[owner] == 1 && D_800C3C9A != 0) {
        cutsceneTrackedActorsOnly = 0;
        queued = 0;
        for (track = 0; track < cutsceneTrackCount[owner]; track++) {
            if (*(u8 **)(cutsceneTrackEvents + owner * 0x78 + track * 4) != NULL &&
                cutscenePreviousTime[owner] != cutsceneTime[owner]) {
                record = *(u8 **)(cutsceneTrackEvents + owner * 0x78 + track * 4) + 0x20;
                time = ((Game50D80Record *)*(u8 **)(cutsceneTrackEvents + owner * 0x78 + track * 4))->value;
                while ((u32)(((s32)(record - *(u8 **)(cutsceneTrackEvents + owner * 0x78 + track * 4)) >> 3)) < cutsceneTrackEventCounts[owner][track]) {
                    if (((Game50D80Record *)record)->step == 0 && ((Game50D80Record *)record)->kind == 0) {
                        time = ((Game50D80Record *)record)->value;
                    } else {
                        if (cutsceneTime[owner] >= time && cutscenePreviousTime[owner] < time) {
                            while (1) {
                                if ((u32)(((s32)(record - *(u8 **)(cutsceneTrackEvents + owner * 0x78 + track * 4)) >> 3)) >= cutsceneTrackEventCounts[owner][track]) break;
                                if ((mode == 0 && ((Game50D80Record *)record)->kind != 0x11) || (mode == 1 && ((Game50D80Record *)record)->kind == 0x11)) {
                                    func_150241B4((u8 *)cutsceneEventQueue, &queued, (s32)record, track,
                                        ((s32)(record - *(u8 **)(cutsceneTrackEvents + owner * 0x78 + track * 4)) >> 3), time, owner);
                                }
                                if (((Game50D80Record *)record)->step != 0 || (((Game50D80Record *)record)->step == 0 && ((Game50D80Record *)record)->kind == 0)) break;
                                record += 8;
                            }
                        }
                        if (cutsceneTime[owner] < time) break;
                        while (((Game50D80Record *)record)->step == 0) {
                            if (((Game50D80Record *)record)->kind == 0) {
                                time = ((Game50D80Record *)record)->value;
                                break;
                            }
                            record += 8;
                            if ((u32)(((s32)(record - *(u8 **)(cutsceneTrackEvents + owner * 0x78 + track * 4)) >> 3)) >= cutsceneTrackEventCounts[owner][track]) break;
                        }
                        time += ((Game50D80Record *)record)->step;
                    }
                    record += 8;
                }
            }
        }
        func_15024130(queued, owner);
        cutsceneTrackedActorsOnly = 1;
        if (mode == 0) cutsceneEventsDispatched[owner] = 1;
    }
}
#endif /* CONKER_DEFERRED_CANDIDATE func_150242F8 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_50D80/func_150242F8.s")
#pragma GLOBAL_ASM("asm/nonmatchings/game_50D80/func_1502460C.s")
#pragma GLOBAL_ASM("asm/nonmatchings/game_50D80/func_150265CC.s")
#pragma GLOBAL_ASM("asm/nonmatchings/game_50D80/func_15029BB8.s")
typedef struct {
    u16 kind;
    u8 index;
    u8 pad3[5];
} Game50D80DispatchEntry;


extern u8 cutsceneIndex[];
extern Game50D80DispatchEntry *cutsceneTrackTargets[];
extern Game50D80DispatchState *D_800C3958[];
extern u8 cutsceneSkipState;
void *findActorByUniqueId(u8);
s32 func_1502460C(void *, s32, s32, s32, s32, void *, void *, void *, s32);
s32 func_150265CC(void *, s32, s32, s32, s32, void *, void *, void *, s32);
s32 func_15029BB8(void *, s32, s32, s32, s32, void *, void *, void *, s32, s32);

void func_1502A8A0(void *record, s32 track, s32 eventIndex, s32 time, s32 set) {
    void *actor;
    void *object;
    void *state;
    Game50D80DispatchEntry *entry;
    s32 flag;

    actor = 0;
    object = 0;
    flag = cutsceneIndex[set];
    entry = &cutsceneTrackTargets[set][track];
    state = 0;
    if (entry->kind == 2) {
        actor = findActorByUniqueId(entry->index);
        if (actor == 0) {
            return;
        }
        state = (u8 *)actor + 0x14;
    } else if (entry->kind == 3) {
        object = placedObjectFindById(entry->index);
        if (object == 0) {
            return;
        }
    }
    if (state == 0) {
        state = &D_800C3958[set][track];
    }
    if (cutsceneSkipState != 2) {
        if (func_1502460C(record, track, eventIndex, time, set, actor, object, state, flag) != 0) {
            return;
        }
        if (func_150265CC(record, track, eventIndex, time, set, actor, object, state, flag) != 0) {
            return;
        }
        if (func_15029BB8(record, track, eventIndex, time, set, actor, object, state, flag, 0) != 0) {
            return;
        }
    } else {
        if (func_1502460C(record, track, eventIndex, time, set, actor, object, state, flag) != 0) {
            return;
        }
        func_15029BB8(record, track, eventIndex, time, set, actor, object, state, flag, 1);
    }
}
