#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_981E0.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_dispatcher_callback_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - actorCmdPlaySound
 * - func_1506C460
 * - func_1506CE6C
 * - actorResolveSoundCommand
 * - func_15070300
 * - actorCmdStartFollowUpAnimation
 * - func_15073118
 * - func_15073FA0
 * - func_1507490C
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct {
    f32 time;
    u8 pad4[3];
    u8 id;
    s32 parameter;
} Game6AD30Event;

typedef struct {
    u8 pad0[8];
    f32 time;
    u8 padC[0x1C];
    s32 token;
} Game6AD30State;

typedef struct {
    u8 pad0[5];
    u8 kind;
    u8 pad6[0xAE];
    f32 previousTime;
    u8 padB8[0x80];
    u8 index;
    u8 pad139[0x8B];
    Game6AD30Event *events;
    u8 pad1C8[0x108];
    Game6AD30State *state;
} Game6AD30Actor;

typedef void Game6AD30Callback(void);
extern Game6AD30Callback *D_800863FC[];
extern u8 D_80099A30[];
extern u8 D_800C35EA, cutsceneActorEventsRun;
extern s32 commandArg, eventTimelineRunning;
extern f32 commandArgFloat, eventTimelineJumpTime;

f32 actorRunEventTimeline(Game6AD30Actor *actor, f32 time, u8 filterIds) {
    s32 token;
    u8 id;

    if (actor->kind == 4) {
        return 0.0f;
    }
    eventTimelineJumpTime = 0.0f;
    if (time < actor->previousTime) {
        actor->index = 0;
    }
    eventTimelineRunning = 1;
    while (actor->events != 0 && actor->events[actor->index].time <= time && eventTimelineRunning != 0) {
        if (actor->events[actor->index].time < 900.0f) {
            commandArg = actor->events[actor->index].parameter;
            commandArgFloat = *(f32 *)&commandArg;
            token = actor->state->token;
            if (D_800C35EA == 0 || cutsceneActorEventsRun != 0) {
                id = actor->events[actor->index].id;
                if (filterIds) {
                    s32 i;
                    for (i = 0; filterIds; i++) {
                        if (D_80099A30[i] == 0) {
                            id = 0;
                        }
                        if (id == D_80099A30[i]) {
                            break;
                        }
                    }
                }
                if (id != 0) {
                    D_800863FC[id]();
                }
            }
            if (token != actor->state->token) {
                time = actor->state->time;
            } else {
                actor->index++;
            }
        }
    }
    return eventTimelineJumpTime;
}

/* Call context: actorStartAnimation: unique active project prototype */
void actorStartAnimation(u8 *, s32, f32, f32, f32, f32, s32);
extern u8 * currentActor;
void actorPlaySoundDefaultVolume();
extern f32 D_80099D50;
extern f32 D_80099C3C;
void func_1506B634(s32 arg0);

void func_1506AF74(void) {
    s32 flags;

    flags = *(u8 *)((u8 *)currentActor + 0x100);
    if (flags & 8) {
        *(u8 *)((u8 *)currentActor + 0x100) = (u8) (flags | 4);
        flags = *(u8 *)((u8 *)currentActor + 0x100);
    }
    *(u8 *)((u8 *)currentActor + 0x100) = (u8) (flags & 0xF7);
    actorStartAnimation(currentActor, 0x38, 1.0f, 5.0f, 0.0f, 0.0f, 0);
}
extern u8 *currentActor;
extern struct127 actors[];
void func_1507D4F8(s32 arg0);
extern void actorStartAnimation(u8 *arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, s32 arg6);

void func_1506AFE0(void) {
    actorStartAnimation(currentActor, 0x48, 1.0f, 5.0f, 0.0f, 0.0f, 0);
}
/* Call context: actorStartAnimation: unique active project prototype */

void func_1506B020(void) {
    *(s8 *)((u8 *)currentActor + 0x1CB) = 1;
    actorStartAnimation(currentActor, 0x39, 1.0f, 5.0f, 0.0f, 0.0f, 0);
}
void func_1506B070(void) {

}
/* Call context: currentActorStartAnimation: unique active project prototype */
void currentActorStartAnimation(s32, f32, f32);
extern f32 D_80099C34;

void func_1506B078(void) {
    f32 temp_fv0;
    f32 var_fv0;

    temp_fv0 = (*(f32 *)((u8 *)currentActor + 0x18) - (*(f32 *)((u8 *)currentActor + 0x118) - 150.0f)) * D_80099C34;
    if (temp_fv0 < 0.0f) {
        temp_fv0 = 1.0f;
    } else {
        temp_fv0 += 1.0f;
    }
    currentActorStartAnimation(0xD1, temp_fv0, 4.0f);
}
void currentActorStartAnimation(s32 animationId, f32 arg1, f32 arg2) {
    actorStartAnimation(currentActor, (s32)(u16)animationId, arg1, arg2, 0.0f, 0.0f, 0);
}
/* Call context: actorStartAnimation: unique active project prototype */

void currentActorStartNextAnimation(void) {
    actorStartAnimation(currentActor, (*(u16 *)((u8 *)currentActor + 0x84) + 1) & 0xFFFF, *(f32 *)((u8 *)currentActor + 0x4C), 3.0f, 0.0f, 0.0f, 0);
}
/* Call context: actorStartAnimation: unique active project prototype */

void func_1506B198(void) {
    actorStartAnimation(currentActor, (*(u16 *)((u8 *)currentActor + 0x84) + 1) & 0xFFFF, *(f32 *)((u8 *)currentActor + 0x4C), 3.0f, 0.0f, 0.0f, 1);
}
void func_1506B1E8(void) {
    actorStartAnimation(currentActor, 0x3C, 1.0f, 3.0f, 0.0f, 0.0f, 0);
}
void func_1506B228(void) {
    actorStartAnimation(currentActor, 0x54, 1.0f, 3.0f, 0.0f, 0.0f, 0);
}
/* Call context: actorStartAnimation: unique active project prototype */

void func_1506B268(void) {
    *(s8 *)((u8 *)currentActor + 0x83) = 0;
    *(s8 *)((u8 *)currentActor + 0x89) = 0;
    actorStartAnimation(currentActor, 0xF, 1.0f, 6.0f, 0.0f, 0.0f, 0);
}
typedef struct Game981E0ActorRecord {
    u8 pad0[0x65];
    u8 field_65;
    u8 pad66[0x10];
    s16 field_76;
    u8 pad78[0xAD];
    u8 field_125;
    u8 pad126[0xA6];
    f32 field_1CC;
    u8 pad1D0[0x48];
    s32 field_218;
    u8 pad21C[0x16];
    u8 field_232;
    u8 pad233[0x41];
    u8 field_274;
    u8 pad275[0xB7];
} Game981E0ActorRecord;

void *findFirstOwnedActor(void *);

void func_1506B2BC(void) {
    Game981E0ActorRecord *temp_v0;
    Game981E0ActorRecord *base;
    s32 index;

    temp_v0 = findFirstOwnedActor(currentActor);
    if (temp_v0 != 0) {
        base = (Game981E0ActorRecord *)actors;
        index = (temp_v0 - base) + 1;
        if (index == base->field_274) {
            ((Game981E0ActorRecord *)currentActor)->field_218 = 0;
            ((Game981E0ActorRecord *)currentActor)->field_232 = 4;
        }
    }
}
void func_1506B328(void) {
    actorStartAnimation(currentActor, 0x3E, 1.0f, 5.0f, 0.0f, 0.0f, 0);
}
void func_1506B368(void) {

}
void func_1506B370(void) {
    func_1507D4F8((struct127 *)currentActor - actors);
    return;
}
void func_1506B3B0(void) {
}
/* Call context: yawFromXZDelta: unique active declaration in the allowed source */
s32 yawFromXZDelta(f32, f32, s32);
extern u8 D_80099A3C;
extern u8 D_80099A3E;
extern u8 D_80099A43;

void func_1506B3B8(void) {
    s32 diff;
    u8 sign;
    u8 absDiff;
    u8 index;

    index = 0;
    diff = (s16)((((struct127 *)currentActor)->unk7A + (((struct127 *)currentActor)->unk1FD << 8))
                 - yawFromXZDelta(actors[0].x_position - ((struct127 *)currentActor)->x_position,
                                  ((struct127 *)currentActor)->z_position - actors[0].z_position, 0));
    sign = diff >> 8;
    absDiff = diff >> 8;
    if (sign & 0x80) {
        absDiff = -sign;
    }
    if (absDiff < D_80099A3C) {
        index = 1;
    } else {
        if (D_80099A43 < absDiff) {
            index = 5;
        } else if (D_80099A3E < absDiff) {
            index = 2;
        }
        if (diff < 0) {
            index = index + 4;
        } else {
            index = index + 3;
        }
    }
    ((struct127 *)currentActor)->unk138 = 0;
    ((struct127 *)currentActor)->unk244 = (&D_80099A3E)[index - 2]; // FAKE: table read through another symbol (same address 0x80099A3C) so its lda is not CSE'd with the threshold read
    ((struct127 *)currentActor)->unk21C = 0x4E20;
}
void func_1506B4EC(void) {
    func_1506B3B8();
}
extern s32 commandArg;
void func_15141A7C(u8 *arg0, s32 arg1);
void func_1507C8E0();
void idleUpdate(void);
void func_1512D748(void *arg0, s32 arg1, s32 arg2);

void func_1506B50C(void) {
    *(s16 *)(currentActor + 0x21C) = 0;
}
void func_1507CD64(void *, s32);

void func_1506B520(void) {
    f32 var_a2;
    f32 var_a3;
    s32 animationId;
    void *record;

    var_a2 = 1.5f;
    var_a3 = 3.0f;
    if (*(u8 *)((u8 *)currentActor + 0x1CA) != 0) {
        record = *(void **)((u8 *)currentActor + 0x31C);
        if ((record != 0) && (*(u8 *)((u8 *)record + 0x78) == 0x25)) {
            animationId = 0x1AB;
        } else {
            animationId = 0xF0;
        }
        actorStartAnimation(currentActor, animationId & 0xFFFF, var_a2, var_a3, 0.0f, 0.0f, 0);
        return;
    }
    func_1507CD64(currentActor, 1);
}
void func_1506B5A4(void) {
}
void func_1506B5AC(void) {
}
void func_1506B5B4(void) {
    currentActor[0x1CB] = 1;
}
void func_1506B5CC(void) {
    currentActor[0x1CB] = 1;
}
void func_1506160C(u8 *, s32, s32, s32, u8);

void func_1506B5E4(void) {
    func_1506160C(currentActor, 2, 7, 8, 0U);
    *(f32 *)(currentActor + 0x4C) = 0.0f;
    *(f32 *)(*(u8 **)(currentActor + 0x2D0) + 0x10) = 0.0f;
}
void func_1506E8D8(void);
extern s32 currentLevel;
extern u8 D_80099AB4[];
extern u8 D_80099ABC[];
extern f32 D_80099C38;

void func_1506B634(s32 count) {
    u8 choice;
    u32 roll;
    u8 *record;

    roll = (u32)randomU32() % (u8)count;
    choice = roll;
    record = *(u8 **)(currentActor + 0x31C);
    if (record[0x16] != 0) {
        if ((currentLevel == 0x29) && ((roll & 0xFF) == 7)) {
            choice = 0;
        }
        *(s16 *)(record + 0xE) = D_80099ABC[choice];
    } else {
        *(s16 *)(record + 0xE) = D_80099AB4[roll & 0xFF];
    }
    if (*(u16 *)(*(u8 **)(currentActor + 0x31C) + 0xE) == 0xA7) {
        commandArg = 0xFF020144;
        *(s8 *)(*(u8 **)(currentActor + 0x31C) + 0xC) =
            (randomU32() % 3U) + 2;
        func_1506E8D8();
        *(f32 *)(currentActor + 0x3C) *= D_80099C38;
    }
}
void func_1506B740(void) {
    u8 roll;
    s32 remaining;
    u8 *record;

    /* Redundant after u8 conversion, but keeps IDO's move/ANDI/move sequence. */
    roll = randomU32() & 0xFFFF;
    /* Keep this expression shape: a named 0x118 local reverses the FP compare
     * operands in IDO. */
    if (((*(f32 *)((u8 *)currentActor + 0x118)) != D_80099C3C) &&
        (*(f32 *)((u8 *)currentActor + 0x18) < (*(f32 *)((u8 *)currentActor + 0x118)))) {
        *(s16 *)(*(u8 **)((u8 *)currentActor + 0x31C) + 0xE) = 0x2D0;
        return;
    }
    if (*(u16 *)((u8 *)currentActor + 0x84) == 0xA7) {
        record = *(u8 **)((u8 *)currentActor + 0x31C);
        roll = 0xFF;
        remaining = record[0xC];
        if (remaining == 0) {
            roll = 0;
        } else {
            record[0xC] = remaining - 1;
        }
    }
    if (roll < 0x80) {
        func_1506B634(8);
    }
}
void func_1506B634(s32 arg0);

void func_1506B7F4(void) {
    currentActor[0x89] = 0;
    currentActor[0x83] = 0;
    func_1506B634(2);
}
void func_1506B82C(void) {
    *(u8 *)(currentActor + 0x89) = 0;
    *(u8 *)(currentActor + 0x83) = 0;
    idleUpdate();
}
void currentActorStartAnimation(s32 arg0, f32 arg1, f32 arg2);

void func_1506B860(void) {
    currentActorStartAnimation(0xB5, 0.63f, 5.0f);
}
void func_1506B88C(void) {
    currentActorStartAnimation(0xB6, 1.0f, 4.0f);
}
void func_1506B8B4(void) {
    *(u8 *)(*(u8 **)(currentActor + 0x31C) + 0x78) = 0;
    *(u8 *)(currentActor + 0x89) = 0;
    *(u8 *)(currentActor + 0x83) = 0;
    idleUpdate();
}
void func_1506B8F4(void) {
    currentActorStartAnimation(0xDE, 0.75f, 4.0f);
}
void func_1506B91C(void) {
    currentActorStartAnimation(0xBF, 1.0f, 4.0f);
}
/* Call context: currentActorStartAnimation: unique active project prototype */

void func_1506B944(void) {
    *(s8 *)((u8 *)currentActor + 0x89) = 0;
    *(s8 *)((u8 *)currentActor + 0x83) = 0;
    currentActorStartAnimation(0xC5, 1.0f, 4.0f);
}
void func_1506B984(void) {
    currentActorStartAnimation(0xAF, 1.0f, 4.0f);
}
void func_1506B9AC(void) {
    *(s16 *)(currentActor + 0x244) = 0;
}
extern u16 D_800BE720[];
extern u8 currentActorIndex;
extern u8 dialogueMessageId;
extern u8 dialogueSeenFlags[];

void func_1506B9C0(void) {
    u16 *actorFlags;
    u8 *flagByte;
    u8 *record;
    s32 bitIndex;

    actorFlags = &D_800BE720[currentActorIndex];
    *actorFlags |= 0x4000;
    record = *(u8 **)((u8 *)currentActor + 0x31C);
    if (record != 0) {
        *(s8 *)((u8 *)record + 0x78) = 0;
        flagByte = dialogueSeenFlags;
        bitIndex = dialogueMessageId;
        flagByte += bitIndex >> 3;
        *flagByte |= 1 << (bitIndex & 7);
    }
    idleUpdate();
}
void func_10010154(s32, u8 *, u16, s32, s32);
void func_100109D0(s32);

void actorPlayCommandSound(s32 arg0, s32 arg1) {
    if (commandArg == 0) {
        func_100109D0((s32) currentActor);
        return;
    }
    if (*(s32 *)((u8 *)currentActor + 0x318) == 0) {
        func_10010154(commandArg & 0xFFFF, currentActor, 0x6D60, (s32) (s16) arg0, arg1);
        return;
    }
    func_10010154(commandArg & 0xFFFF, currentActor, 0x5DC0, 0x1F4, 0x9C4);
}
void func_10010A3C(s32);
s32 func_10010344(s32, u8 *, u32, s16, s32);

void func_1506BAD8(s32 arg0, s32 arg1) {
    if (commandArg == 0) {
        func_10010A3C((s32) currentActor);
        return;
    }
    if (*(s32 *)((u8 *)currentActor + 0x318) == 0) {
        func_10010344(commandArg & 0xFFFF, currentActor, 0x6D60U, (s16) arg0, arg1);
        return;
    }
    func_10010344(commandArg & 0xFFFF, currentActor, 0x5DC0U, 0x1F4, 0x9C4);
}
extern u16 D_800D1582;
extern void func_10012718(u16 arg0, u8 *arg1, s32 arg2, s16 arg3, s32 arg4);
void func_1506BB64(s32 arg0, s32 arg1) {
    func_10012718(D_800D1582, currentActor, 0x6D60, (s16) arg0, arg1);
}
/* Call context: func_10010154: unique active project prototype */
void func_1506BBA8(s32, s32);

void func_1506BBA8(s32 arg0, s32 arg1) {
    u8 *actor;

    actor = currentActor;
    if (*(s32 *)(actor + 0x318) == 0) {
        func_10010154((s32) D_800D1582, actor, 0x36B0, (s32) (s16) arg0, arg1);
        return;
    }
    func_10010154((s32) D_800D1582, actor, 0x2EE0, 0x1F4, 0x9C4);
}
/* Call context: func_10010344: unique active project prototype */
s32 func_10010344(s32, u8 *, u32, s16, s32);
extern u16 D_800D1582;

void func_1506BC24(s32 arg0, s32 arg1) {
    u8 *actor;

    actor = currentActor;
    if (*(s32 *)(actor + 0x318) == 0) {
        func_10010344((s32) D_800D1582, actor, 0x36B0U, (s16) arg0, arg1);
        return;
    }
    func_10010344((s32) D_800D1582, actor, 0x2EE0U, 0x1F4, 0x9C4);
}
void actorCmdSetYVelocity(void) {
    *(f32 *)((u8 *)currentActor + 0x20) = (f32) commandArg;
}
s32 func_151EF610(u8 **);                           /* extern */

void func_1506BCC8(void) {
    f32 delta;
    u8 *actor;

    actor = currentActor;
    if (*(s32 *)((u8 *)actor) == 0x16) {
        if (*(f32 *)((u8 *)actor + 0x180) == *(f32 *)((u8 *)actor + 0x18)) {
            *(f32 *)((u8 *)currentActor + 0x20) = (f32) ((func_151EF610(&currentActor) % 8) + commandArg);
            actor = currentActor;
            if (0.0f != *(f32 *)(actor + 0x3C)) {
                *(f32 *)(actor + 0x20) *= *(f32 *)(actor + 0x3C) / 40.0f;
            } else {
                *(f32 *)(actor + 0x20) = 0.0f;
            }
        }
    } else {
        delta = *(f32 *)((u8 *)actor + 0x18) - *(f32 *)((u8 *)actor + 0x180);
        if ((delta > -5.0f) && (delta < 5.0f)) {
            *(f32 *)(actor + 0x20) = (f32) commandArg;
        }
    }
}
extern f32 D_80099C40;

void func_1506BDE8(void) {
    if (*(f32 *)((u8 *)currentActor + 0x18) < D_80099C40) {
        *(f32 *)((u8 *)currentActor + 0x20) = (f32) commandArg;
    }
}
void actorCmdSetGravity(void) {
    *(f32 *)((u8 *)currentActor + 0x24) = (f32) commandArg;
}
extern f32 D_80099C44;

void actorCmdSetGravityScaled(void) {
    *(f32 *)((u8 *)currentActor + 0x24) = (f32) ((f32) commandArg * D_80099C44);
}
void actorCmdClearDisableRun(void) {
    currentActor[0x89] = 0;
}
void actorCmdSetTargetSpeed(void) {
    *(f32 *)((u8 *)currentActor + 0xC0) = (f32) commandArg;
}
void actorCmdSetDisableRun(void) {
    currentActor[0x89] = (s8)commandArg;
}
void func_1506BEDC(void) {
    *(s8 *)((u8 *)currentActor + 0xD0) = (s8) commandArg;
    *(f32 *)((u8 *)currentActor + 0x114) = (f32) ((s32) commandArg >> 8);
}
extern void actorCmdPlaySound(void);

void func_1506BF1C(void) {
    if (*(f32 *)(currentActor + 0x118) <= *(f32 *)(currentActor + 0x18)) {
        actorCmdPlaySound();
    }
}
s32 func_1000F568(s32, s32);
extern s32 D_800D187C;
extern s32 maxPlayerIndex;
void func_10010630(u16, void *, u16, s32, s32);
s32 func_10011EB8(s32, u16 *, s32);
s32 func_1001147C(u16);
s32 func_1510F8CC(s32);
extern u8 *D_80086CAC[], *modelInfoTable[];
extern f32 D_80099C48;

void actorCmdPlaySound(void) {
    s32 sound;
    u32 requestedKind;
    u16 volume;
    f32 speed;
    f32 limit;
    s32 kind;
    s32 type;
    u8 *definition;
    u8 model;

    sound = commandArg & 0x7FF;
    model = currentActor[4];
    definition = modelInfoTable[model];
    requestedKind = (u32)commandArg >> 24;
    if (definition[4] != 0) {
        kind = D_80086CAC[definition[5]][0];
    } else {
        kind = model;
    }
    D_800D187C = 0;
    switch (commandArg & 0xC000) {
    case 0x4000:
        if (kind != requestedKind) {
            return;
        }
        break;
    case 0x8000:
        if (kind == requestedKind) {
            return;
        }
    }
    if (commandArg & 0x10000) {
        D_800D187C = commandArg + 1;
        return;
    }
    volume = 32000;
    switch (commandArg & 0x3800) {
    case 0x2000:
        if (maxPlayerIndex >= 2) {
            return;
        }
        type = func_1510F8CC(*(s32 *)(currentActor + 0x184));
        if (type == 12 && (f32)*(s16 *)(currentActor + 0xCC) > -17.0f) {
            sound = func_1000F568(156, 2);
        } else if (D_80099C48 != *(f32 *)(currentActor + 0x118) &&
                   *(f32 *)(currentActor + 0x18) <= *(f32 *)(currentActor + 0x118)) {
            sound = func_10011EB8(8, 0, sound);
            type = 8;
        } else {
            sound = func_10011EB8(type, &volume, sound);
        }
        if (sound == 0) {
            break;
        }
        if (*(f32 **)(currentActor + 0x31C) != NULL) {
            speed = **(f32 **)(currentActor + 0x31C);
        } else {
            speed = *(f32 *)(currentActor + 0x20);
        }
        if (type == 12) {
            limit = 10.0f;
        } else {
            limit = 30.0f;
        }
        if (limit < speed) {
            speed = limit;
        }
        if (speed < 0.0f) {
            speed = 0.0f;
        }
        speed *= 0.50f / limit; // FAKE: second spelling of 0.5f keeps the two separate constant loads (Q0473)
        speed += 0.5f;
        volume = (u32)((f32)(u32)volume * speed);
        if (type == 8) {
            func_10010630(sound, currentActor, volume, 500, 2500);
            return;
        }
        /* fallthrough */
    case 0:
        func_10010154((u16)sound, currentActor, volume, 500, 2500);
        return;
    case 0x1000:
        func_10010344((u16)sound, currentActor, 32000U, 500, 2500);
        return;
    case 0x3800:
        if (func_1001147C(*(u16 *)(currentActor + 0x8E)) != sound) {
            func_10010154((u16)sound, currentActor, volume, 500, 2500);
            return;
        }
        break;
    case 0x3000:
        func_10010630(sound, currentActor, 32000, 500, 2500);
        break;
    }
}


void func_1506C32C(void) {
    s32 selector;
    s32 values[4];

    if (D_800D187C != 0) {
        D_800D187C--;
        values[0] = D_800D187C & 0x7FF;
        values[1] = commandArg & 0x7FF;
        values[2] = (commandArg >> 11) & 0x7FF;
        values[3] = (commandArg >> 22) & 0x7FF;
        if (values[3] != 0) {
            selector = 4;
        } else if (values[2] != 0) {
            selector = 3;
        } else {
            selector = (values[1] != 0) ? 2 : 0;
        }
        if (selector != 0) {
            selector = func_1000F568(values[0], selector) - values[0];
        }
        if (values[selector] != 0) {
            D_800D187C &= 0xFFFEF800;
            commandArg = values[selector] | D_800D187C;
            actorCmdPlaySound();
        }
    }
}
void func_1506C418(void) {
    func_10010A3C((s32) currentActor);
}
void func_1506C43C(void) {
    func_100109D0((s32) currentActor);
}
typedef struct D8BRActor {
    s32 kind;
    u8 pad4[0x1];
    u8 mode;
    u8 pad6[0xE];
    f32 x;
    f32 y;
    f32 z;
    f32 vy;
    f32 vz;
    f32 f28;
    u8 pad2C[0xF];
    u8 f3B;
    f32 speed;
    f32 heading;
    u8 pad44[0x22];
    u8 f66;
    u8 pad67[0xF];
    u16 f76;
    u8 pad78[0x2];
    u16 f7A;
    u8 pad7C[0x3];
    u8 f7F;
    u8 f80;
    u8 f81;
    u8 f82;
    u8 f83;
    u8 pad84[0x34];
    f32 fB8;
    u8 padBC[0x14];
    u8 fD0;
    u8 padD1[0xB];
    f32 fDC;
    f32 fE0;
    s16 fE4;
    s16 fE6;
    u8 padE8[0x4];
    f32 fEC;
    f32 fF0;
    u8 padF4[0x4];
    s32 fF8;
    u8 padFC[0x7];
    u8 f103;
    u8 pad104[0x10];
    f32 f114;
    u8 pad118[0xA];
    u8 f122;
    u8 pad123[0x1];
    u8 f124;
    u8 f125;
    u8 f126;
    u8 pad127[0xF];
    u8 f136;
    u8 pad137[0x15];
    f32 f14C;
    f32 f150;
    u8 pad154[0xC];
    s16 f160;
    u8 pad162[0x68];
    u8 f1CA;
    u8 pad1CB[0x9];
    void *f1D4;
    u8 pad1D8[0x4A];
    u8 f222;
    u8 pad223[0xF];
    u8 f232;
    u8 pad233[0x45];
    s16 f278;
    u8 pad27A[0x8];
    s16 f282;
    u8 f284;
    u8 pad285[0x7B];
    s32 slots[5];
    void *f314;
    u8 pad318[0x4];
    void *f31C;
    u8 pad320[0xC];
} D8BRActor;

typedef struct D8BROffset {
    s16 x, y, z;
    s16 node;
} D8BROffset;

extern D8BROffset D_80099AD8[];
extern u8 D_80099AC4[];
extern f32 D_800CC2E4, D_800CC2E8, D_800CC2EC;
extern u8 multiplayerActive;
extern u8 matricesAreFixedPoint;
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
u8 *actorAllocateSlot(void);
void func_151EFEB8(void *, s32);
void *effectAttachmentViewBufferCreate(s32);
u8 *func_15158BD0(void *, u8, s32);
void matrixTransformPoint(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void computeDirectionOffset(u16, f32, f32, f32 *, f32 *, f32 *);
u8 func_1505DADC(void *, s16 *, s32, s32, s32);
f32 func_150484A0(f32, f32);
void actorDestroy(u8 *, s32);
void *func_10003C40(s32, s32, s32, s32);
void func_100226F0(void *, s32);
void func_1506AC8C(void *, s32, s32);
s32 actorStartActionList(s32, s32, f32, s32);

u8 *func_1506C460(f32 yawDegrees, f32 speed, f32 verticalSpeed, f32 velocityZ, u8 arg4, s32 kind, f32 minHeight, f32 scale, s32 positionOverride, s32 behaviorFlags, s32 needsPlayerData) {
    D8BRActor *actor;
    s16 heading;
    s16 angle;
    s32 slot;
    s32 anim;
    s32 count;
    s32 i;
    void *base;
    f32 x, y, z;
    f32 matrix[4][4];
    u8 other;
    D8BRActor *target;
    s32 yaw;
    f32 ty;
    f32 dist;
    f32 tx, ty2, tz;
    f32 pad3, pad4;
    f32 dx, dy, dz;
    f32 ox, oz, oy;
    D8BRActor *rec;
    f32 pad5;
    f32 pitch;
    f32 oy2;

    count = 0;
    for (i = 0; i < 25; i++) {
        if (((D8BRActor *)&actors)[i].kind == 4) {
            count++;
        }
    }
    if (count >= 5) {
        actor = (D8BRActor *)findActorByState(4, &slot);
        actorDestroy((u8 *)actor, 0);
    } else {
        actor = (D8BRActor *)actorAllocateSlot();
        if ((u32)(actor - (D8BRActor *)&actors) >= 25 && count > 0) {
            actor = (D8BRActor *)findActorByState(4, &slot);
            actorDestroy((u8 *)actor, 0);
        }
    }
    actor->f136 = 0xB;
    actor->kind = 4;
    actor->f1CA = 1;
    actor->f7A = ((D8BRActor *)currentActor)->f7A;
    if (positionOverride != 0) {
        actor->x = ((f32 *)positionOverride)[0];
        actor->y = ((f32 *)positionOverride)[1];
        actor->z = ((f32 *)positionOverride)[2];
    } else if (((D8BRActor *)currentActor)->f1D4 == 0) {
        actor->x = ((D8BRActor *)currentActor)->x;
        actor->y = ((D8BRActor *)currentActor)->y + 50.0f;
        actor->z = ((D8BRActor *)currentActor)->z;
    } else {
        base = ((D8BRActor *)currentActor)->f1D4;
        if (matricesAreFixedPoint != 0) {
            func_151EFEB8(matrix, (s32)base + (D_80099AD8[kind].node << 6));
            base = matrix;
        } else {
            base = (u8 *)base + (D_80099AD8[kind].node << 6);
        }
        matrixTransformPoint(base, (f32)D_80099AD8[kind].x, (f32)D_80099AD8[kind].y, (f32)D_80099AD8[kind].z, &x, &y, &z);
        actor->x = x;
        actor->y = y;
        actor->z = z;
    }
    if (minHeight != 0.0f) {
        if (actor->y < ((D8BRActor *)currentActor)->y + minHeight) {
            actor->y = ((D8BRActor *)currentActor)->y + minHeight;
        }
    }
    actor->f160 = 0x6E;
    actor->f3B = 0xFF - (actor - (D8BRActor *)&actors);
    if (kind == 0 || kind == 1) {
        actor->mode = 2;
        actor->f103 = 1;
    } else {
        actor->mode = 5;
        for (i = 0; i <= maxPlayerIndex; i++) {
            actor->slots[i + 1] = (s32)effectAttachmentViewBufferCreate(1);
        }
        if (actor->slots[i] != 0) {
            ((u8 *)actor)[0x301] = 1;
        }
        actor->f314 = effectAttachmentSharedCreate();
        switch (kind) {
        case 2:
            anim = 0x2A;
            actor->f103 = 1;
            actor->fB8 = 260.0f;
            break;
        case 18:
            anim = 0x22;
            actor->f103 = 1;
            actor->fB8 = 260.0f;
            break;
        case 11:
            anim = 0x6D;
            break;
        case 12:
            anim = 0x6B;
            break;
        case 3:
            anim = 0x39;
            break;
        case 6:
            anim = 0x51;
            break;
        case 15:
            anim = 0x93;
            break;
        case 17:
            anim = 0x39;
            break;
        default:
            anim = 0x50;
            break;
        }
        actorStartActionList((s32)actor, anim, 1.0f, 0);
    }
    angle = (s16)(yawDegrees * 182.04445f) - 0x4000;
    if (multiplayerActive != 0 && !(behaviorFlags & 1) && kind != 5 && kind != 9 && kind != 10 && kind != 4) {
        yaw = yawFromXZDelta(speed, verticalSpeed, 0);
        heading = yaw;
        other = func_1505DADC(actor, &heading, (u8)(yaw >> 8), 0xFF, 0x14);
        if (other != 0xFFU) {
            target = &((D8BRActor *)&actors)[other];
            ty = target->y;
            dist = actorDistanceXZ(currentActor, target);
            angle = heading;
            if (kind == 2 || kind == 18) {
                ty -= 30.0f;
            }
            verticalSpeed = (ty - ((D8BRActor *)currentActor)->y) / (dist / speed);
            velocityZ = 0.0f;
        }
    }
    if (behaviorFlags & 2) {
        angle = yawFromXZDelta(D_800CC2E4 - actor->x, actor->z - D_800CC2EC, 0);
    }
    if (behaviorFlags & 4) {
        verticalSpeed = ((D_800CC2E8 + 60.0f) - actor->y) / (actorDistanceXZ(actor, &actors) / speed);
    }
    if (behaviorFlags & 8) {
        anim = (u16)(randomU32() % 0x1200);
        angle = angle + anim - 0x900;
    }
    if (behaviorFlags & 0x10) {
        rec = &((D8BRActor *)&actors)[((D8BRActor *)currentActor)->f222];
        computeDirectionOffset(rec->f76, rec->speed * 4.0f, 0.0f, &ox, &oz, &oy);
        tx = rec->x + ox;
        tz = rec->z + oz;
        ty2 = rec->y + 30.0f + rec->vy * 4.0f;
        dx = tx - actor->x;
        dy = ty2 - actor->y;
        dz = tz - actor->z;
        pitch = func_150484A0(dy, sqrtf(dx * dx + dz * dz)) * 10430.378f;
        angle = yawFromXZDelta(dx, -dz, 0);
        computeDirectionOffset((s16)pitch, speed, 0.0f, &speed, &verticalSpeed, &oy2);
        verticalSpeed = -verticalSpeed;
    }
    actor->f7A = angle;
    actor->f76 = angle;
    actor->heading = (f32)(s16)(actor->f76 + 0x4000) * 0.0054931640625f;
    actor->vz = velocityZ;
    actor->vy = verticalSpeed;
    actor->speed = speed;
    actor->f83 = arg4;
    actor->f81 = 0;
    actor->f7F = 0;
    actor->f80 = 0xFF;
    if (behaviorFlags & 0x20) {
        u8 owner = ((D8BRActor *)currentActor)->f222;

        actor->f80 = owner;
        actor->f126 = owner;
    }
    actor->f82 = 0x26;
    if (needsPlayerData == 0) {
        actor->fD0 = D_80099AC4[kind] + 1;
    }
    actor->f28 = 100.0f;
    actor->f114 = 255.0f;
    actor->fE4 = 5;
    actor->fE6 = 5;
    actor->fEC = 1.0f;
    actor->fF0 = 1.0f;
    actor->fDC = 1.0f;
    actor->fE0 = 1.0f;
    actor->f124 = currentActorIndex + 1;
    actor->f122 = 0x11;
    actor->f232 = 0;
    actor->f125 = 0xFF;
    actor->fF8 = 0x100E;
    if (needsPlayerData != 0) {
        actor->fF8 |= 0x8000;
        actor->f31C = func_10003C40(0x1C0, 1, 0, 0);
        func_100226F0(actor->f31C, 0x1C0);
        actor->f103 = 1;
    }
    actor->f14C = scale;
    actor->f150 = scale;
    actor->f66 = ((D8BRActor *)currentActor)->f66 & 0xC;
    actor->f278 = kind;
    actor->f284 = needsPlayerData;
    if (kind == 2 || kind == 18) {
        actor->f282 = 0x3C;
    }
    switch (kind) {
    case 1:
        func_1506AC8C(actor, 1, 0);
        actorAddEffect((s32)func_15158BD0(actor, 1, 0), (s32)actor, 0x13);
        break;
    case 15:
        func_1506AC8C(actor, 0xD, 0);
        break;
    case 13:
        func_10010154(0x237, (u8 *)actor, 0x7530, 0x1F4, 0x7D0);
    case 5:
    case 9:
    case 10:
        func_1506AC8C(actor, 0xC, 0);
        break;
    case 0:
        func_1506AC8C(actor, 8, 0);
        actorAddEffect((s32)func_15158BD0(actor, 1, 0), (s32)actor, 0x13);
        break;
    }
    return (u8 *)actor;
}
void directionToYawPitch(void *, f32 *, f32 *);
extern void *D_800CC5EC;

void func_1506CE6C(void) {
    s32 index;
    s32 cmd;
    f32 pitch;
    f32 yaw;
    f32 distance;
    f32 speed;
    f32 outX;
    f32 outY;
    f32 scale;
    f32 outZ;
    f32 horizontal;
    f32 x;
    f32 y;
    f32 z;
    f32 angleY;
    f32 angleX;
    u8 *base;
    s32 flag;
    s32 extra;
    f32 *vector;
    f32 target[3];
    u8 *point;

    extra = 0;
    speed = 0.0f;
    pitch = 45.0f;
    distance = 323.0f;
    scale = 0.5f;
    yaw = (f32)(*(u16 *)(currentActor + 0x7A) + 0x4000) * 0.0054931640625f;
    cmd = commandArg;
    index = -1;
    flag = 0;
    vector = NULL;
    if (cmd == 5 || cmd == 9 || cmd == 10) {
        index = 3;
    }
    if (index != -1) {
        base = *(u8 **)(currentActor + 0x1D4);
        if (D_800CC5EC && D_800CC5EC) {} // FAKE: deadsweep dead read: puts the D_800CC5EC load web in base's block so base/index lose v0 (target v1/t0)
        if (base != NULL) {
            point = base;
            point += index << 6;
            matrixTransformPoint(point, 0.0f, 0.0f, 1.0f, &x, &y, &z);
            x -= *(f32 *)(point + 0x30);
            y -= *(f32 *)(point + 0x34);
            z -= *(f32 *)(point + 0x38);
            angleY = func_150484A0(x, z);
            horizontal = sqrtf(x * x + z * z);
            angleX = func_150484A0(y, horizontal);
            angleY *= 57.295776f;
            angleX *= 57.295776f;
            horizontal = angleX;
            if (angleY > 180.0f) {
                angleY -= 360.0f;
            }
            if (angleX > 180.0f) {
                horizontal = angleX - 360.0f;
            }
            yaw = angleY;
            pitch = horizontal;
        }
    } else {
        if (*(u8 **)(currentActor + 0x318) != NULL && *(s32 *)(*(u8 **)(currentActor + 0x318) + 0x2C) == 0x100) {
            pitch = *(f32 *)(*(u8 **)(currentActor + 0x318) + 0x780);
            if (pitch < 0.0f) {
                pitch = pitch * -0.5f + pitch * -0.2333f + 7.0f;
            } else {
                pitch = pitch * -0.5f + (60.0f - pitch) * 0.133f;
            }
            pitch *= 1.40625f;
        } else {
            pitch = -*(s8 *)(currentActor + 0x1D1);
        }
    }
    switch (cmd) {
    case 2:
    case 11:
    case 12:
    case 18:
        flag = 1;
        break;
    case 15:
        pitch *= 2.2f;
        pitch += 7.0f;
        speed = 3.3f;
        break;
    case 1:
        speed = 2.4f;
        break;
    case 3:
        distance = 500.0f;
        directionToYawPitch((u8 *)D_800CC5EC + 0xE8, &yaw, &pitch);
        target[0] = *(f32 *)((u8 *)D_800CC5EC + 0xDC);
        target[1] = *(f32 *)((u8 *)D_800CC5EC + 0xE0);
        target[2] = *(f32 *)((u8 *)D_800CC5EC + 0xE4);
        flag = 1;
        vector = target;
        pitch = -pitch;
        break;
    case 6:
        flag = 1;
        pitch = 0.0f;
        distance = 500.0f;
        break;
    case 17:
        extra = 0x30;
        pitch = 0.0f;
        distance = 150.0f;
        break;
    case 4:
        distance = 250.0f;
        break;
    case 5:
    case 9:
    case 10:
        flag = 1;
        speed = 5.0f;
        distance = 593.0f;
        scale = 1.5f;
        break;
    }
    computeDirectionOffset((s16)(pitch * 182.04445f), distance, 0.0f, &outX, &outY, &outZ);
    outY = -outY;
    func_1506C460(yaw, outX, outY, speed, 100, cmd, 0.0f, scale, (s32)vector, extra, flag);
}
s32 findDescriptorIndexById(u8);
void *findActorBySpawnIndex(s32);
void func_151A3390(u8 *, u8);
extern f32 D_80099D44;
extern s32 pathPointTables;

void func_1506D2E8(void) {
    u8 *actor;
    f32 x;
    f32 z;
    f32 y;
    s32 heading;
    s32 actor_id;
    f32 offset;

    actor_id = commandArg & 0xFF;
    actor = findActorBySpawnIndex(findDescriptorIndexById(actor_id));
    if (actor != 0) {
        offset = 0.0f;
        func_151A3390(actor, 0xFF);
        if (commandArg & 0xFF00) {
            offset = *(f32 *)(*(u8 **)(currentActor + 0x318) + 0x780) - 15.0f;
        }
        heading = *(u16 *)(currentActor + 0x7A);
        *(u16 *)(actor + 0x78) = heading;
        *(u16 *)(actor + 0x7A) = heading;
        *(u16 *)(actor + 0x76) = heading;
        computeDirectionOffset(heading, 5000.0f, offset, &x, &z, &y);
        *(s16 *)(*(u8 **)(pathPointTables + actor[0x13F] * 4) + 8) = (s32)(*(f32 *)(currentActor + 0x14) + x);
        *(s16 *)(*(u8 **)(pathPointTables + actor[0x13F] * 4) + 0xC) = (s32)(*(f32 *)(currentActor + 0x1C) + z);
        *(s16 *)(*(u8 **)(pathPointTables + actor[0x13F] * 4) + 0xA) = (s32)(*(f32 *)(currentActor + 0x18) + y);
        actor[0x65] = 0;
        *(s32 *)(actor + 0x218) = 0;
        if (commandArg & 0xFF00) {
            *(f32 *)(actor + 0x18) = *(f32 *)(currentActor + 0x18) + 70.0f;
            actor[0x232] = 4;
            *(f32 *)(actor + 0x14C) = 0.25f;
            *(f32 *)(actor + 0x150) = 0.25f;
            return;
        }
        actor[0x232] = 2;
        *(f32 *)(actor + 0x3C) = -15.0f;
        *(f32 *)(actor + 0x20) = 34.0f;
        *(f32 *)(actor + 0x24) = D_80099D44;
        *(f32 *)(actor + 0x14C) = 0.5f;
        *(f32 *)(actor + 0x150) = 0.5f;
    }
}
void func_1506D4EC(void) {
}
void func_1506D4F4(void) {
    actorStartAnimation(currentActor, *(u16 *)(currentActor + 0x84),
                   0.01f, 0.0f, 0.0f, 0.0f, 0);
}
extern u8 D_800C35EA;

void func_1506D538(void) {
    if (D_800C35EA != 1) {
        func_1507D4F8(currentActorIndex);
    }
}
void func_1506D570(void) {
    currentActor[0x6E] = 0;
}
void func_1507E7E4(u8 *, s32, s32, s32, s32);
extern f32 D_80099D48;

void func_1506D584(void) {
    f32 scale;
    s32 packed;
    s32 channel1;
    s32 channel2;

    if (currentActor[0x70] != 0x2A) {
        channel1 = (commandArg >> 24) & 0xFF;
        channel2 = (u16)(commandArg >> 16) & 0xFF;
        packed = commandArg & 0xFFFF;
        packed &= 0xFFFF; // ORIG: in-place andi t0,a3,0xffff at 0x6D5CC (as1 deletes the first mask and loads into a3)
        scale = *(f32 *)(*(u8 **)(currentActor + 0x2D0) + 0x10);
        if (scale == 0.0f) {
            scale = D_80099D48;
        }
        if (packed != 0xFFFF) {
            packed = (u32)((f32)(u32)packed / scale) & 0xFFFF;
        }
        func_1507E7E4(currentActor, channel1, channel2, packed, 0);
    }
}
extern f32 D_80099D4C;
void func_1506D6B4(void) {
    f32 groundY;
    u16 kind;
    struct127 *actor;

    actor = (struct127 *)currentActor;
    groundY = actor->groundY;
    if (actor->groundY == D_80099D4C) {
        return;
    }
    if (groundY < (f32)actor->unk1A6) {
        return;
    }
    if (actor->health >= 2) {
        kind = 0x2C;
    } else {
        kind = 0x29;
    }
    commandArg = ((kind << 10) << 14) | (commandArg & 0xFFFF); // FAKE: two-step shift keeps the separate sll pair (a single kind << 24 changes the schedule)
    func_1506D584();
}

void func_1506D74C(void) {
    f32 offsetX;
    f32 offsetZ;
    f32 offsetY;

    if (currentActor[0xAD] == 0) {
        *(f32 *)(currentActor + 0x24) = 5.0f;
        *(f32 *)(currentActor + 0x20) = 0.0f;
    }
    *(f32 *)(currentActor + 0x18) += 70.0f;
    currentActor[0x137] = 0;
    currentActor[0x89] = 0;
    computeDirectionOffset(*(u16 *)(currentActor + 0x76), (f32)commandArg, 0.0f,
                    &offsetX, &offsetZ, &offsetY);
    actorStartAnimation(currentActor, 0xF, 1.0f, 0.0f, 0.0f, 0.0f, 0);
    *(f32 *)(currentActor + 0x14) += offsetX;
    *(f32 *)(currentActor + 0x1C) += offsetZ;
    currentActor[0x100] |= 2;
    *(f32 *)(currentActor + 0x28) = 0.0f;
    currentActor[0x83] = 0x14;
    (*(u8 **)(currentActor + 0x31C))[0x44] = 0xC;
    (*(u8 **)(currentActor + 0x31C))[0x54] = 0xA;
}
void func_1506D898(void) {
    *(f32 *)(currentActor + 0x18) = (f32) (*(f32 *)(currentActor + 0x18) - 80.0f);
    actorStartAnimation(currentActor, 0x297, 1.0f, 0.0f, 0.0f, 0.0f, 0);
    *(u8 *)(currentActor + 0x100) = (u8) (*(u8 *)(currentActor + 0x100) & 0xFFDF);
    *(u8 *)(currentActor + 0x83) = 0;
    *(u8 *)(currentActor + 0x89) = 0;
    *(u8 *)(*(u8 **)(currentActor + 0x31C) + 0x97) = 0;
    *(u8 *)(*(u8 **)(currentActor + 0x31C) + 0x44) = 0xC;
}
void func_1506D934(void) {
    currentActor[0x103] = (s8)commandArg;
}
void actorCmdNop(void) {
}
extern u8 D_800CC37B;
extern u8 D_800CC3D1;
extern u8 D_800CC335;
extern s32 D_800CC5FC;
extern s32 D_800D121C;

void actorCmdSetOwnedActorFlags(void) {
    s32 id = commandArg & 0xFF;
    s32 flag = (commandArg >> 8) & 0xFF;
    s32 i;

    for (i = 0; i < 25; i++) {
        if (actors[i].interaction_state != 0 && id == actors[i].unkAB
            && currentActorIndex + 1 == actors[i].linkedActorSlot) {
            actors[i].unk101 &= ~1;
            actors[i].unk101 |= flag;
            return;
        }
    }
}
void actorCmdSetImmune(void) {
    currentActor[0x125] = (s8)commandArg;
}
/* Call context: func_15174690: unique active project prototype */
void func_15174690(u8, s32, s32, s32, s32, s32, s32, s32, s32);

void func_1506DA94(void) {
    if ((commandArg != 0) && (*(f32 *)((u8 *)currentActor + 0x44) > 20.0f) && (*(f32 *)((u8 *)currentActor + 0x3C) > 20.0f)) {
        *(s8 *)((u8 *)currentActor + 0x83) = 0;
    }
    func_15174690(currentActorIndex, 0, 0x18, 0, 0x199, 4, 0xAA, 0xFF, 0);
}
void func_15076760(void);
extern s8 scriptOperand0;

void actorCmdSetScriptOperand(void) {
    scriptOperand0 = (s8) commandArg;
    func_15076760();
}
void actorCmdSetXZVelocity(void) {
    *(f32 *)((u8 *)currentActor + 0x3C) = (f32) commandArg;
}
void func_1506DB84(void) {
    currentActor[0x239] = (s8)commandArg;
}
void func_1506DBA0(void) {
    /* Redundant for byte stores, but both masks preserve IDO's register allocation. */
    *(s8 *)((u8 *)currentActor + 0x1E5) = (s8) (commandArg & 0xFFFF);
    *(s8 *)((u8 *)currentActor + 0x1E6) = (s8) (((s32) commandArg >> 8) & 0xFF);
}
void func_15054A5C(u8 *, void *);
void *findOwnedActor(void *, s32);

void func_1506DBD4(void) {
    void *temp_v0;

    temp_v0 = findOwnedActor(currentActor, 0);
    if (temp_v0 != 0) {
        func_15054A5C(temp_v0, currentActor);
    }
}
void func_1506DC10(void) {
    struct127 *actor = (struct127 *)currentActor;
    s32 a0;
    s32 roll;

    if (((actor->groundY - 60.0f) < actor->y_position) || (D_80099D50 == actor->groundY)) {
        roll = randomU32() & 3;
        if (roll >= 2) {
            a0 = roll + 0x612;
        } else {
            a0 = roll + 0x8F;
        }
        actor = (struct127 *)currentActor;
    } else {
        a0 = 9;
    }
    actorPlaySoundDefaultVolume(a0, actor);
}
void func_1506DCA4(void) {
    *(s32 *)(currentActor + 0x2E8) = commandArg;
}
void func_1506DCC0(void) {
    *(s32 *)(currentActor + 0x2EC) = commandArg;
}
void actorCmdSetHealth(void) {
    currentActor[0x1CA] = (s8)commandArg;
}
void func_1506DCF8(void) {
}
void func_1506DD00(void) {
    if (commandArg == 0) {
        *(s32 *)(currentActor + 0xF8) = *(s32 *)(*(u8 **)(currentActor + 0x144) + 0x18);
        return;
    }
    *(s32 *)(currentActor + 0xF8) |= commandArg;
}
void func_1506DD44(void) {
    *(s32 *)((u8 *)currentActor + 0xF8) = (s32) (*(s32 *)((u8 *)currentActor + 0xF8) & ~commandArg);
}
void func_1506DD6C(void) {
    void *record;

    record = *(void **)((u8 *)currentActor + 0x31C);
    if (record != 0) {
        *(s8 *)((u8 *)record + 0x7D) = (s8) (commandArg & 0x7F);
    }
    if (commandArg == 0) {
        *(u16 *)((u8 *)currentActor + 0x76) = (u16) *(u16 *)((u8 *)currentActor + 0x7A);
    }
}
void func_1506DDB8(void) {
}
extern s32 func_15178E50(s32 arg0);
void func_1516EED4(s32 arg0, s32 arg1, u8 arg2, s32 arg3);

void func_1506DDC0(void) {
    if (func_15178E50(currentLevel) != 0) {
        func_1516EED4(currentActorIndex, commandArg, 0xFF, 0);
    }
}
void func_15174690(u8, s32, s32, s32, s32, s32, s32, s32, s32);

void func_1506DE04(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        func_15174690(currentActorIndex, 0xA, 0x12, 0xC, 0x199, 4, 0xAA, 0xFF, 0);
    }
}
void func_1516F1C0(s32, s32, u8, s32);
void func_1516F2F8(u8, s32, s32, s32, u8, s32);
void func_151875E0(f32, f32, f32, s32, s32, s32, f32, f32);
void func_150AFDB0(void);
void func_150AFE64(s32);
void func_1506E0EC(void);
void func_1506E2CC(void);

void func_1506DE84(void) {
    switch (commandArg) {
    case 0:
        if (*(f32 *)(currentActor + 0x28) == 0.0f) {
            func_151875E0(*(f32 *)(currentActor + 0x14),
                          *(f32 *)(currentActor + 0x18),
                          *(f32 *)(currentActor + 0x1C),
                          30, 30, 7, 0.1f, 0.1f);
        }
        return;
    case 1:
        if ((u32)(randomU32() & 0xFF) < 0x40U) {
            func_151875E0(*(f32 *)(currentActor + 0x14),
                          *(f32 *)(currentActor + 0x18),
                          *(f32 *)(currentActor + 0x1C),
                          10, 20, 7, 0.03f, 0.02f);
            commandArg = 0x106;
            actorPlayCommandSound(0x12C, 0x708);
        }
        return;
    case 2:
        func_1516F1C0(currentActorIndex, 0x10, 0xFF, 0);
        return;
    case 3:
        func_1516F1C0(currentActorIndex, 0x28, 0xFF, 0);
        return;
    case 4:
        func_1516F1C0(currentActorIndex, 0x28, 0xFF, 0);
        return;
    case 5:
        func_1516F2F8(currentActorIndex, 30, 20, 2, 0xFF, 0);
        return;
    case 6:
        func_1516F2F8(currentActorIndex, 18, 12, 2, 0xFF, 0);
        return;
    case 7:
        func_1516F2F8(currentActorIndex, 60, 120, 2, 0xFF, 0);
        return;
    case 8:
        func_1506E0EC();
        return;
    case 9:
        func_150AFE64(0);
        return;
    case 10:
        func_150AFE64(1);
        return;
    case 11:
        func_1506E2CC();
        return;
    case 12:
        func_1516F2F8(currentActorIndex, 18, 12, 0, 0xFF, 0);
        return;
    case 13:
        func_150AFDB0();
        break;
    }
}

void func_151700D8(f32 *, f32, f32, s32, f32, s32, s32, s32, s32, s32);
void func_151875E0(f32, f32, f32, s32, s32, s32, f32, f32);

void func_1506E0EC(void) {
    f32 x;
    f32 y;
    f32 z;
    f32 height;
    f32 width;
    f32 depth;
    s32 i;
    f32 vertices[4][3];
    f32 pos_x;
    f32 pos_z;

    if (*(void **)(currentActor + 0x1D4) != 0) {
        width = 270.0f;
        depth = width;
        x = width;
        z = depth;
        height = *(f32 *)(currentActor + 0x180);
        for (i = 0; i < 4; i++) {
            y = 0.0f;
            matrixTransformPoint(*(void **)(currentActor + 0x1D4), x, 0.0f, z, &x, &y, &z);
            vertices[i][0] = x;
            vertices[i][1] = height;
            vertices[i][2] = z;
            func_151875E0(x, y, z, 0x1E, 0x14, 7, 0.13f, 0.1f);
            if (i == 0) {
                z = depth;
                x = -width;
            } else if (i == 1) {
                x = -width;
                z = -depth;
            } else if (i == 2) {
                x = width;
                z = -depth;
            }
        }
        pos_x = *(f32 *)(currentActor + 0x14);
        pos_z = *(f32 *)(currentActor + 0x1C);
        func_151700D8(vertices[0], pos_x, pos_z, 4, *(f32 *)(currentActor + 0x14C), 0, 4, 4, 0xFF, 0);
    }
}
void func_151700D8(f32 *, f32, f32, s32, f32, s32, s32, s32, s32, s32);

void func_1506E2CC(void) {
    f32 x;
    f32 y;
    f32 z;
    f32 height;
    f32 width;
    f32 depth;
    s32 i;
    f32 vertices[4][3];
    f32 pos_x;
    f32 pos_z;

    if (*(void **)(currentActor + 0x1D4) != 0) {
        width = 100.0f;
        depth = width;
        height = *(f32 *)(currentActor + 0x180);
        x = width;
        z = depth;
        for (i = 0; i < 4; i++) {
            y = 0.0f;
            matrixTransformPoint(*(void **)(currentActor + 0x1D4), x, 0.0f, z, &x, &y, &z);
            vertices[i][0] = x;
            vertices[i][1] = height;
            vertices[i][2] = z;
            if (i == 0) {
                z = depth;
                x = -width;
            } else if (i == 1) {
                x = -width;
                z = -depth;
            } else if (i == 2) {
                x = width;
                z = -depth;
            }
        }
        pos_x = *(f32 *)(currentActor + 0x14);
        pos_z = *(f32 *)(currentActor + 0x1C);
        func_151700D8(vertices[0], pos_x, pos_z, 5, *(f32 *)(currentActor + 0x14C) * 0.5f, 0, 4, 4, 0xFF, 0);
    }
}
s32 func_10010894(s32);
s32 func_100107F8(u8 *);
s32 func_151F2CDC(void);
extern u8 *D_800BE5A8[];

s32 actorResolveSoundCommand(u8 *arg0, s32 *arg1, s32 arg2) {
    s32 pad0;
    s32 value;
    s32 pad1;
    s32 pad2;
    s32 pad3;
    u32 field;
    s32 entry;

    value = *arg1;
    field = *arg1 & 0x7FFF;
    if (value & 0x200000) {
        switch (arg2) {
        case 0:
            if (func_100107F8(arg0) != 0) {
                return 0;
            }
            break;
        case 1:
            if (func_10010894((s32)arg0) != 0) {
                return 0;
            }
            break;
        case 2:
            if (func_151F2CDC() == 1) {
                return 0;
            }
            break;
        }
    }
    if (field >= 0x7D0U) {
        entry = *(s32 *)(D_800BE5A8[arg0[0x288]] + field * 4 - 0x1F40);
        if (entry == 0) {
            return 0;
        }
        value &= 0xFF200000;
        if (value != 0) {
            value |= entry & 0xFFFFFF;
        } else {
            value |= entry;
        }
    }
    field = (u32)value >> 16;
    value |= 0; // FAKE: kills copy propagation of field into the field != 0 compare (srl lands in field's v1, no ushr candidate)
    if (field != 0) {
        if ((u32)value >> 24 >= (randomU32() & 0xFF)) {
            u8 count;

            count = field & 0x1F;
            field = value & 0x7FFF;
            value = field;
            if (count) {
                value = func_1000F568(value, count);
            }
        } else {
            return 0;
        }
    }
    *arg1 = value;
    return 1;
}
extern void actorPlayCommandSound(s32 arg0, s32 arg1);
extern s32 actorResolveSoundCommand(u8 *arg0, s32 *arg1, s32 arg2);

void func_1506E5FC(void) {
    if (actorResolveSoundCommand(currentActor, &commandArg, 0) != 0) {
        actorPlayCommandSound(0x12C, 0x708);
    }
}
void func_1506E63C(void) {
    if (actorResolveSoundCommand(currentActor, &commandArg, 0) != 0) {
        actorPlayCommandSound(0x64, 0x320);
    }
}
void func_1506E67C(void) {
    if (actorResolveSoundCommand(currentActor, &commandArg, 0) != 0) {
        actorPlayCommandSound(0xBE, 0x514);
    }
}
void func_1506E6BC(void) {
    if (actorResolveSoundCommand(currentActor, &commandArg, 0) != 0) {
        actorPlayCommandSound(0x12C, 0xBB8);
    }
}
void func_1506E6FC(void) {
    if (actorResolveSoundCommand(currentActor, &commandArg, 0) != 0) {
        actorPlayCommandSound(0x2BC, 0xFA0);
    }
}
void func_1506E73C(void) {
    if (actorResolveSoundCommand(currentActor, &commandArg, 0) != 0) {
        actorPlayCommandSound(0xBB8, 0x1F40);
    }
}
extern void func_1506BBA8(s32 arg0, s32 arg1);

void func_1506E77C(void) {
    if (actorResolveSoundCommand(currentActor, &commandArg, 0) != 0) {
        func_1506BBA8(0x12C, 0x708);
    }
}
void func_1506E7BC(void) {
    if (actorResolveSoundCommand(currentActor, &commandArg, 0) != 0) {
        func_1506BBA8(0x12C, 0xBB8);
    }
}
/* Call context: func_1506E5FC: unique active project prototype */

void func_1506E7FC(void) {
    if ((*(f32 *)((u8 *)currentActor + 0x28) == 0.0f) && (*(u8 *)((u8 *)currentActor + 0x107) == 0)) {
        func_1506E5FC();
    }
}
/* Call context: actorPlayCommandSound: unique active project prototype */
/* Call context: actorResolveSoundCommand: unique active project prototype */
s32 func_1000F4D8(u16);                             /* extern */

void func_1506E848(void) {
    if ((actorResolveSoundCommand(currentActor, &commandArg, 0) != 0) && (func_1000F4D8(D_800D1582) == 0)) {
        actorPlayCommandSound(0x50, 0x320);
    }
}
extern void func_1506BB64(s32 arg0, s32 arg1);

void func_1506E898(void) {
    if (actorResolveSoundCommand(currentActor, &commandArg, 2) != 0) {
        func_1506BB64(0x12C, 0x708);
    }
}
extern void func_1506BAD8(s32 arg0, s32 arg1);

void func_1506E8D8(void) {
    if (actorResolveSoundCommand(currentActor, &commandArg, 1) != 0) {
        func_1506BAD8(0x12C, 0x708);
    }
}
void func_1506E918(void) {
    if (actorResolveSoundCommand(currentActor, &commandArg, 1) != 0) {
        func_1506BAD8(0x64, 0x320);
    }
}
void func_1506E958(void) {
    if (actorResolveSoundCommand(currentActor, &commandArg, 1) != 0) {
        func_1506BAD8(0xBE, 0x514);
    }
}
void func_1506E998(void) {
    if (actorResolveSoundCommand(currentActor, &commandArg, 1) != 0) {
        func_1506BAD8(0x12C, 0xBB8);
    }
}
void func_1506E9D8(void) {
    if (actorResolveSoundCommand(currentActor, &commandArg, 1) != 0) {
        func_1506BAD8(0x2BC, 0xFA0);
    }
}
void func_1506EA18(void) {
    if (actorResolveSoundCommand(currentActor, &commandArg, 1) != 0) {
        func_1506BAD8(0xBB8, 0x1F40);
    }
}
extern void func_1506BC24(s32 arg0, s32 arg1);

void func_1506EA58(void) {
    if (actorResolveSoundCommand(currentActor, &commandArg, 1) != 0) {
        func_1506BC24(0x12C, 0xBB8);
    }
}
u32 actorFindAnimationIndex(s32, void *);
void func_1505E874(u8, void *);

void func_1506EA98(void) {
    u8 index;
    struct127 *actor;
    struct127 *holder;

    holder = (struct127 *)currentActor;
    index = holder->unk13C - 100;
    if (holder->unk13C == 0) {
        return;
    }
    actor = &actors[index];
    if (actor->unk13D >= 100) {
        actor->unk13D = 0;
        actor->xz_velocity = 18.0f;
        actor->y_velocity = 40.0f;
        actor->gravity = 6.0f;
        actor->movingAngle = holder->unk7A;
        actor->linkedActorSlot = 0;
        if (actor->id == 0x20) {
            actor->y_velocity = 0.0f;
            actor->unkF8 |= 0x200;
            actor->gravity = 0.0f;
            actor->xz_velocity = 0.0f;
        }
        actor->stunned = 0xFE;
        actor->unk105 = 0;
        actor->unk106 = actorFindAnimationIndex(0xC, actor);
        actor->animationIndex.uh = 0xFFFF;
        actor->fallStartY = 1000000.0f;
        func_1505E874(index, actor);
        actor->unk25C |= 0x40;
    }
    holder = (struct127 *)currentActor;
    holder->unk13C = 0;
}

void func_1506EBC0(void) {
    u8 index;

    index = ((struct127 *)currentActor)->unk13C - 100;
    if (((struct127 *)currentActor)->unk13C == 0) {
        return;
    }
    if (actors[index].unk13D >= 100) {
        actors[index].linkedActorSlot = 0;
        actors[index].unk13D = 0;
        actors[index].xz_velocity = 0.0f;
        actors[index].y_velocity = 0.0f;
        actors[index].gravity = 6.0f;
        actors[index].fallStartY = 1000000.0f;
    }
    ((struct127 *)currentActor)->unk13C = 0;
}
extern f32 D_800CC2E8;
extern f32 eventTimelineJumpTime;
extern s32 eventTimelineRunning;

void actorCmdLoopWhileAboveGround(void) {
    if ((0.2f < *(f32 *)((u8 *)currentActor + 0x28)) && (!(commandArg & 0x8000) || (D_800CC2E8 < *(f32 *)((u8 *)currentActor + 0x18)))) {
        eventTimelineJumpTime = (f32) (commandArg & 0xFF);
        eventTimelineRunning = 0;
        *(u8 *)((u8 *)currentActor + 0x138) = (u8) (*(u8 *)((u8 *)currentActor + 0x138) - 1);
    }
}
typedef struct Game981E0Flags {
    u8 pad0[4];
    u16 flags;
} Game981E0Flags;

void func_1506ECD0(void) {
    Game981E0Flags *entry = *(Game981E0Flags **)(currentActor + 0x2D0);

    entry->flags |= 0x8000;
}
void func_1506ECF0(void) {
    currentActor[0x3A] = (s8)commandArg;
}
void func_1506ED0C(void) {
    currentActor[0x83] = (s8) commandArg;
    currentActor[0x100] = (s8) (currentActor[0x100] | 0x10);
    (*(u8 **)(currentActor + 0x31C))[0x31] = 1;
}
void func_1506ED4C(void) {
    currentActor[0x100] = (s8)commandArg;
}
void func_1506ED68(void) {
    currentActor[0xA9] = 5;
    (*(u8 **)(currentActor + 0x31C))[0x31] = 0;
}
void func_1506ED90(void) {
    *(s16 *)(currentActor + 0x21C) = (s16)commandArg;
}
void actorCmdSetMoveFlags(void) {
    *(s32 *)(currentActor + 0xF4) = commandArg;
}
void actorCmdClearMoveFlags(void) {
    *(s32 *)((u8 *)currentActor + 0xF4) = (s32) (*(s32 *)((u8 *)currentActor + 0xF4) & ~commandArg);
}
void actorCmdAddMoveFlags(void) {
    *(s32 *)(currentActor + 0xF4) |= commandArg;
}
void func_1506EE14(void) {
    *(s32 *)(currentActor + 0x25C) |= commandArg;
}
void func_1506EE38(void) {
    *(s32 *)((u8 *)currentActor + 0x25C) = (s32) (*(s32 *)((u8 *)currentActor + 0x25C) & ~commandArg);
}
void func_15188810(u8 *arg0, s32 arg1, s32 arg2);
void func_15188A9C(s32 arg0);

void func_1506EE60(void) {
    if (commandArg != 0) {
        func_15188810(currentActor, commandArg & 0xFFFF, (s32)commandArg >> 0x10);
        return;
    }
    func_15188A9C((s32)currentActor);
}
/* Call context: func_151898C0: unique active project prototype */
void func_151898C0(s32, s32);

void func_1506EEAC(void) {
    func_151898C0((s32) currentActor, commandArg);
}
void func_1506EED8(void) {
    currentActor[0x24E] = (s8)commandArg;
}
void func_1506EEF4(void) {
    *(s8 *)((u8 *)currentActor + 0x276) = (s8) (((s32) commandArg >> 0x10) & 0xFF);
    *(s16 *)((u8 *)currentActor + 0x278) = (s16) (((s32) commandArg >> 0x18) & 0xFF);
    *(s16 *)((u8 *)currentActor + 0x282) = (s16) (commandArg & 0xFFFF);
    *(s8 *)((u8 *)currentActor + 0x284) = 0;
    *(s8 *)((u8 *)currentActor + 0x285) = 0;
    *(s8 *)((u8 *)currentActor + 0x286) = 0;
    *(s8 *)((u8 *)currentActor + 0x287) = 0;
}
void func_1506EF5C(void) {
    s32 index;
    s16 first;
    s16 second;

    index = (commandArg >> 16) & 0xFF;
    first = (commandArg >> 8) & 0xFF;
    second = commandArg & 0xFF;
    *(u16 *)(currentActor + 0x282) = 0xFFFF;
    currentActor[0x276] = 5;
    index *= 2;
    currentActor[index + 0x284] = first;
    currentActor[index + 0x285] = second;
}
void func_1506EFB4(void) {
    *(s16 *)(currentActor + 0x282) = 0;
}
s32 func_150BB760(u8 *);

void func_1506EFC8(s32 unused) {
    if (currentActor[4] != 0x8C) {
        func_150BB760(currentActor);
    }
}
s32 func_150BCBBC(u8 *arg0);

void func_1506F004(s32 unused) {
    func_150BCBBC(currentActor);
}

void func_1506F02C(s32 unused) {
    func_150BA4C0(currentActor, 0xFF, 0);
}
s32 func_151925C4(u8 *, s16, u8, s32);

void func_1506F05C(s32 unused) {
    func_151925C4(currentActor, 0x32, 0xFF, 1);
}
void func_1506F090(s32 unused) {
    func_151925C4(currentActor, -1, 0xFF, 1);
}
void func_150C1260(u8 *arg0, s32 arg1);

void func_1506F0C4(s32 unused) {
    func_150C1260(currentActor, 0);
}
void func_1506F0F0(s32 unused) {
    func_150C1260(currentActor, 1);
}
void func_150BABE0(u8 *arg0, u8 arg1, u8 arg2);

void func_1506F11C(s32 unused) {
    func_150BABE0(currentActor, 0, 0xFF);
}
void func_1506F14C(s32 unused) {
    func_150BABE0(currentActor, 1, 0xFF);
}
void func_150AEEB0(u8 *arg0, u8 arg1);

void func_1506F17C(s32 unused) {
    func_150AEEB0(currentActor, 0xFF);
}
/* The provider copies descriptor ranges [0x04,0x50), [0x58,0x9C),
 * [0x9C,0xE0), and [0xE0,0x11C), including the final two halfwords.
 * The internal opaque gaps preserve the copied object representation. */
typedef struct Game981E0FlameDescriptor {
    s32 field_000; /* +0x000 */
    u8 * field_004; /* +0x004 */
    u8 field_008; /* +0x008 */
    u8 field_009; /* +0x009 */
    u8 opaque_00A[0x2];
    f32 field_00C; /* +0x00C */
    f32 field_010; /* +0x010 */
    f32 field_014; /* +0x014 */
    f32 field_018; /* +0x018 */
    f32 field_01C; /* +0x01C */
    f32 field_020; /* +0x020 */
    f32 field_024; /* +0x024 */
    f32 field_028; /* +0x028 */
    f32 field_02C; /* +0x02C */
    f32 field_030; /* +0x030 */
    f32 field_034; /* +0x034 */
    s8 field_038; /* +0x038 */
    s8 field_039; /* +0x039 */
    s8 field_03A; /* +0x03A */
    s8 field_03B; /* +0x03B */
    s8 field_03C; /* +0x03C */
    s8 field_03D; /* +0x03D */
    u8 field_03E; /* +0x03E */
    u8 opaque_03F[0x1];
    f32 field_040; /* +0x040 */
    f32 field_044; /* +0x044 */
    f32 field_048; /* +0x048 */
    s8 field_04C; /* +0x04C */
    u8 opaque_04D[0x3];
    u8 field_050; /* +0x050 */
    u8 field_051; /* +0x051 */
    u8 field_052; /* +0x052 */
    u8 field_053; /* +0x053 */
    u8 field_054; /* +0x054 */
    u8 opaque_055[0x3];
    f32 field_058; /* +0x058 */
    f32 field_05C; /* +0x05C */
    s16 field_060; /* +0x060 */
    s16 field_062; /* +0x062 */
    f32 field_064; /* +0x064 */
    f32 field_068; /* +0x068 */
    f32 field_06C; /* +0x06C */
    f32 field_070; /* +0x070 */
    f32 field_074; /* +0x074 */
    f32 field_078; /* +0x078 */
    f32 field_07C; /* +0x07C */
    f32 field_080; /* +0x080 */
    f32 field_084; /* +0x084 */
    f32 field_088; /* +0x088 */
    s16 field_08C; /* +0x08C */
    s16 field_08E; /* +0x08E */
    f32 field_090; /* +0x090 */
    u8 field_094; /* +0x094 */
    u8 field_095; /* +0x095 */
    u8 opaque_096[0x2];
    f32 field_098; /* +0x098 */
    f32 field_09C; /* +0x09C */
    f32 field_0A0; /* +0x0A0 */
    f32 field_0A4; /* +0x0A4 */
    f32 field_0A8; /* +0x0A8 */
    f32 field_0AC; /* +0x0AC */
    s32 field_0B0; /* +0x0B0 */
    s32 field_0B4; /* +0x0B4 */
    s16 field_0B8; /* +0x0B8 */
    s16 field_0BA; /* +0x0BA */
    f32 field_0BC; /* +0x0BC */
    f32 field_0C0; /* +0x0C0 */
    f32 field_0C4; /* +0x0C4 */
    f32 field_0C8; /* +0x0C8 */
    f32 field_0CC; /* +0x0CC */
    f32 field_0D0; /* +0x0D0 */
    f32 field_0D4; /* +0x0D4 */
    s16 field_0D8; /* +0x0D8 */
    s16 field_0DA; /* +0x0DA */
    s16 field_0DC; /* +0x0DC */
    s16 field_0DE; /* +0x0DE */
    f32 field_0E0; /* +0x0E0 */
    f32 field_0E4; /* +0x0E4 */
    f32 field_0E8; /* +0x0E8 */
    f32 field_0EC; /* +0x0EC */
    f32 field_0F0; /* +0x0F0 */
    s16 field_0F4; /* +0x0F4 */
    s16 field_0F6; /* +0x0F6 */
    s16 field_0F8; /* +0x0F8 */
    s16 field_0FA; /* +0x0FA */
    f32 field_0FC; /* +0x0FC */
    f32 field_100; /* +0x100 */
    f32 field_104; /* +0x104 */
    f32 field_108; /* +0x108 */
    f32 field_10C; /* +0x10C */
    f32 field_110; /* +0x110 */
    f32 field_114; /* +0x114 */
    s16 field_118; /* +0x118 */
    s16 field_11A; /* +0x11A */
} Game981E0FlameDescriptor;

void *characterFlamethrowerCreate(s32, Game981E0FlameDescriptor *, u8, s32);

void func_1506F1A8(s32 unused) {
    Game981E0FlameDescriptor descriptor;

    descriptor.field_004 = currentActor;
    descriptor.field_008 = currentActor[0x3B];
    descriptor.field_009 = 12;
    descriptor.field_00C = 0.0f;
    descriptor.field_010 = 0.0f;
    descriptor.field_014 = 80.0f;
    descriptor.field_018 = 0.0f;
    descriptor.field_01C = 0.0f;
    descriptor.field_020 = 102.0f;
    descriptor.field_024 = 0.122299999f;
    descriptor.field_028 = 0.600000024f;
    descriptor.field_02C = 1200.0f;
    descriptor.field_040 = 0.656000018f;
    descriptor.field_030 = 26.0f;
    descriptor.field_034 = 4.80000019f;
    descriptor.field_03E = 200;
    descriptor.field_038 = -1;
    descriptor.field_039 = 2;
    descriptor.field_03A = -1;
    descriptor.field_03B = 0;
    descriptor.field_03C = 0;
    descriptor.field_03D = 0;
    descriptor.field_044 = -187.0f;
    descriptor.field_048 = 4.63999987f;
    descriptor.field_04C = -1;
    descriptor.field_000 = 15;
    descriptor.field_054 = 1;
    descriptor.field_050 = 60;
    descriptor.field_051 = 255;
    descriptor.field_052 = 235;
    descriptor.field_053 = 82;
    descriptor.field_058 = 0.00502000004f;
    descriptor.field_05C = 0.00300000003f;
    descriptor.field_060 = 30;
    descriptor.field_062 = 15;
    descriptor.field_064 = 0.606000006f;
    descriptor.field_06C = 0.418000013f;
    descriptor.field_068 = 0.239000008f;
    descriptor.field_070 = 0.205000013f;
    descriptor.field_074 = 1.17700005f;
    descriptor.field_078 = 0.572000027f;
    descriptor.field_07C = 0.819000065f;
    descriptor.field_080 = 0.846000016f;
    descriptor.field_084 = 0.940859973f;
    descriptor.field_088 = 0.942411005f;
    descriptor.field_08C = 12;
    descriptor.field_08E = 21;
    descriptor.field_090 = 0.39200002f;
    descriptor.field_094 = 80;
    descriptor.field_095 = 120;
    descriptor.field_098 = 0.00800000038f;
    descriptor.field_09C = 0.0f;
    descriptor.field_0A0 = 5.0f;
    descriptor.field_0A4 = 100.0f;
    descriptor.field_0A8 = 0.249000013f;
    descriptor.field_0AC = 0.352000028f;
    descriptor.field_0B0 = 4;
    descriptor.field_0B4 = 2;
    descriptor.field_0B8 = 30;
    descriptor.field_0BA = 17;
    descriptor.field_0BC = 14.0f;
    descriptor.field_0C0 = 9.0f;
    descriptor.field_0C4 = 0.5f;
    descriptor.field_0C8 = 0.5f;
    descriptor.field_0CC = 25.0f;
    descriptor.field_0D0 = 0.440000027f;
    descriptor.field_0D4 = 0.451000035f;
    descriptor.field_0D8 = 80;
    descriptor.field_0DA = 120;
    descriptor.field_0DC = 16;
    descriptor.field_0DE = 15;
    descriptor.field_0E0 = 0.0f;
    descriptor.field_0E4 = 5.0f;
    descriptor.field_0E8 = 100.0f;
    descriptor.field_0EC = 0.309000015f;
    descriptor.field_0F0 = 0.312000006f;
    descriptor.field_0F4 = 40;
    descriptor.field_0F6 = 15;
    descriptor.field_0F8 = 80;
    descriptor.field_0FA = 80;
    descriptor.field_0FC = 402.0f;
    descriptor.field_100 = 303.0f;
    descriptor.field_104 = 0.101000004f;
    descriptor.field_108 = 0.198000014f;
    descriptor.field_10C = 45.0f;
    descriptor.field_110 = -0.655000031f;
    descriptor.field_114 = 0.308000028f;
    descriptor.field_118 = 20;
    descriptor.field_11A = 12;
    characterFlamethrowerCreate(0, &descriptor, 0xFF, 0);
}
void func_15197A7C();

void func_1506F524(s32 unused) {
    func_15197A7C(currentActor);
}
void func_1506F54C(s32 unused) {
    Game981E0FlameDescriptor descriptor;

    descriptor.field_004 = currentActor;
    descriptor.field_008 = currentActor[0x3B];
    descriptor.field_009 = 13;
    descriptor.field_00C = 22.0f;
    descriptor.field_010 = 22.0f;
    descriptor.field_014 = 165.0f;
    descriptor.field_018 = 22.0f;
    descriptor.field_01C = 22.0f;
    descriptor.field_020 = 193.0f;
    descriptor.field_024 = 1.13800001f;
    descriptor.field_028 = 0.795000017f;
    descriptor.field_02C = 370.0f;
    descriptor.field_040 = 0.61500001f;
    descriptor.field_030 = 17.8000011f;
    descriptor.field_034 = 4.9000001f;
    descriptor.field_03E = 159;
    descriptor.field_038 = 0;
    descriptor.field_039 = -1;
    descriptor.field_03A = 0;
    descriptor.field_03B = 0;
    descriptor.field_03C = 0;
    descriptor.field_03D = 0;
    descriptor.field_044 = -191.0f;
    descriptor.field_048 = 7.8499999f;
    descriptor.field_04C = -1;
    descriptor.field_000 = 15;
    descriptor.field_054 = 1;
    descriptor.field_050 = 60;
    descriptor.field_051 = 255;
    descriptor.field_052 = 235;
    descriptor.field_053 = 82;
    descriptor.field_058 = 0.00289999996f;
    descriptor.field_05C = 0.00234999997f;
    descriptor.field_060 = 35;
    descriptor.field_062 = 10;
    descriptor.field_064 = 0.802000046f;
    descriptor.field_06C = 0.367000014f;
    descriptor.field_068 = 0.589000046f;
    descriptor.field_070 = 0.307000011f;
    descriptor.field_074 = 0.614000022f;
    descriptor.field_078 = 0.299000025f;
    descriptor.field_07C = 0.0f;
    descriptor.field_080 = 0.738000035f;
    descriptor.field_084 = 0.962646008f;
    descriptor.field_088 = 0.961867988f;
    descriptor.field_08C = 15;
    descriptor.field_08E = 17;
    descriptor.field_090 = 0.369000018f;
    descriptor.field_094 = 80;
    descriptor.field_095 = 80;
    descriptor.field_098 = 0.0240000002f;
    descriptor.field_09C = 22.0f;
    descriptor.field_0A0 = 58.0f;
    descriptor.field_0A4 = 212.0f;
    descriptor.field_0A8 = 0.200000003f;
    descriptor.field_0AC = 0.105000004f;
    descriptor.field_0B0 = 3;
    descriptor.field_0B4 = 2;
    descriptor.field_0B8 = 25;
    descriptor.field_0BA = 10;
    descriptor.field_0BC = 6.0f;
    descriptor.field_0C0 = 10.0f;
    descriptor.field_0C4 = 0.300000012f;
    descriptor.field_0C8 = 0.200000003f;
    descriptor.field_0CC = 37.0f;
    descriptor.field_0D0 = 0.751000047f;
    descriptor.field_0D4 = 0.322000027f;
    descriptor.field_0D8 = 80;
    descriptor.field_0DA = 80;
    descriptor.field_0DC = 15;
    descriptor.field_0DE = 17;
    descriptor.field_0E0 = 22.0f;
    descriptor.field_0E4 = 130.0f;
    descriptor.field_0E8 = 306.0f;
    descriptor.field_0EC = 0.208000004f;
    descriptor.field_0F0 = 0.193000004f;
    descriptor.field_0F4 = 35;
    descriptor.field_0F6 = 15;
    descriptor.field_0F8 = 80;
    descriptor.field_0FA = 100;
    descriptor.field_0FC = 198.0f;
    descriptor.field_100 = 102.0f;
    descriptor.field_104 = 0.0400000028f;
    descriptor.field_108 = 0.0400000028f;
    descriptor.field_10C = 89.0f;
    descriptor.field_110 = -0.495000035f;
    descriptor.field_114 = 0.443000019f;
    descriptor.field_118 = 15;
    descriptor.field_11A = 17;
    characterFlamethrowerCreate(0, &descriptor, 0xFF, 0);
}
/* Call context: func_1519EF70: unique active project prototype */
void func_1519EF70(s32, s32, s32);

void func_1506F8C0(s32 unused) {
    func_1519EF70((s32) currentActor, 0, 0);
}
f32 randomUnitFloat(void);
extern f32 D_80099E98;

void func_1506F8F0(s32 actorAddr) {
    register f32 random;

    random = randomUnitFloat();
    actorAddr = (s32)currentActor;
    func_150E2EA4(actorAddr, *(u8 *)(actorAddr + 0x3B), 0x14, -1, 482.0f,
                  -127.0f, -45.0f, D_80099E98, -211.0f, -114.0f,
                  3, 3, 5, 20.0f, (random * 10.0f) + 40.0f,
                  0, 0.0f);
}
void func_1506F9C0(s32 actorAddr) {
    register f32 random;

    random = randomUnitFloat();
    actorAddr = (s32)currentActor;
    func_150E2EA4(actorAddr, *(u8 *)(actorAddr + 0x3B), 0x14, -1, 241.0f,
                  -127.0f, -45.0f, 418.0f, -211.0f, -114.0f,
                  3, 3, 5, 20.0f, (random * 10.0f) + 40.0f,
                  0, 0.0f);
}
extern f32 D_80099E9C;

void func_1506FA90(s32 actorAddr) {
    register f32 random;

    random = randomUnitFloat();
    actorAddr = (s32)currentActor;
    func_150E2EA4(actorAddr, *(u8 *)(actorAddr + 0x3B), 0x1A, -1, -181.0f,
                  -218.0f, -1.0f, D_80099E9C, -584.0f, -2.0f,
                  3, 3, 5, 20.0f, (random * 10.0f) + 40.0f,
                  0, 0.0f);
}
u8 func_151044F4(void);
void func_151C6A28(u8 *, s32, s32, s32);
void func_151C62D0(u8 *, s32, s32, s32, s32, s32, s32);

void func_1506FB60(s32 arg0) {
    if (func_151044F4() != 0) {
        func_151C6A28(currentActor, (arg0 - 0x13) & 0xFF, 0xFF, 0);
        return;
    }
    func_151C62D0(currentActor, (arg0 - 0x13) & 0xFF, 0, 0, -1, 0xFF, 0);
}
void func_151A0A10(u8 *, s16, u8, s32);

void func_1506FBE8(s32 unused) {
    func_151A0A10(currentActor, 0x46, 0xFF, 0);
}
void func_1506FC1C(s32 unused) {
    func_151A0A10(currentActor, 0x28, 0xFF, 0);
}
void func_1506FC50(s32 unused) {
    func_1519E688();
}
void func_1519E6BC(u8 *arg0);

void func_1506FC74(s32 unused) {
    func_1519E6BC(currentActor);
}
void func_150B3AB0();

void func_1506FC9C(s32 unused) {
    func_150B3AB0(currentActor, 0xFF);
}
void *characterFlamethrowerJetCreate(void *arg0, s32 arg1, u8 arg2, s32 arg3);

void func_1506FCC8(s32 unused) {
    characterFlamethrowerJetCreate(currentActor, 6, 0xFF, 0);
}
void func_1506FCFC(s32 unused) {
    characterFlamethrowerJetCreate(currentActor, 5, 0xFF, 0);
}
extern f32 D_80099EA0;

void func_1506FD30(s32 unused) {
    register f32 random;

    random = randomUnitFloat();
    func_150E2EA4((s32)currentActor, *(u8 *)((s32)currentActor + 0x3B), 1, -1,
                  0.0f, 0, D_80099EA0, 0.0f, 0, 414.0f,
                  3, 3, 5, 20.0f, (random * 10.0f) + 40.0f,
                  1, 50.0f);
}
void func_151AABC4(u8 *arg0, s32 arg1);

void func_1506FDF0(s32 unused) {
    func_151AABC4(currentActor, 0);
}
void func_1506FE1C(s32 unused) {
    func_151AABC4(currentActor, 1);
}

void func_1506FE48(s32 unused) {
    func_151AABC4(currentActor, 0);
}
/* Call context: func_151AABC4: unique active project prototype */

void func_1506FE74(s32 unused) {
    func_151AABC4(currentActor, 1);
}
/* Call context: func_151AABC4: unique active project prototype */

void func_1506FEA0(s32 unused) {
    func_151AABC4(currentActor, 2);
}
/* Call context: func_151AABC4: unique active project prototype */

void func_1506FECC(s32 unused) {
    func_151AABC4(currentActor, 3);
}
/* Call context: func_151AB920: unique active project prototype */
void func_151AB920(s32, s32);

void func_1506FEF8(s32 unused) {
    func_151AB920((s32) currentActor, 0);
}
/* Call context: func_151AB920: unique active project prototype */

void func_1506FF24(s32 unused) {
    func_151AB920((s32) currentActor, 1);
}

void func_1506FF50(s32 unused) {
    func_151AB930(currentActor);
}
void func_150CBF80(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);

void func_1506FF78(s32 unused) {
    func_150CBF80(currentActor, 0, 1, 0xFF);
}
void func_1506FFAC(s32 unused) {
    func_150CBF80(currentActor, 1, 1, 0xFF);
}
void func_1506FFE0(s32 unused) {
    func_150CBF80(currentActor, 2, 1, 0xFF);
}
void func_150CA150(u8 *arg0);

void func_15070014(s32 unused) {
    func_150CA150(currentActor);
}
void func_151B01B8(void *, void *);
void *func_151B09BC(void *, u8 *, s16, u8, s32);

void func_1507003C(s32 unused) {
    func_151B01B8(currentActor, 0);
    func_151B09BC(currentActor, 0, 0x3E8, 0xFF, 0);
}
void func_151AECA0(u8 *arg0, s32 arg1, s32 arg2);

void func_15070084(s32 unused) {
    func_151AECA0(currentActor, 0xFF, 1);
}
void func_151B03B8(u8 *arg0, s32 arg1, s32 arg2);

void func_150700B4(s32 unused) {
    func_151B03B8(currentActor, 0xFF, 1);
}
void func_15193660(u8 *arg0, s32 arg1, s32 arg2);

void func_150700E4(s32 unused) {
    func_15193660(currentActor, 0xFF, 1);
}

void func_15070114(s32 unused) {
    func_151937F4(currentActor, 0xFF, 1);
}
void func_151C0698(u8 *, s32, s32 *, u8, u8, s32);
void func_15070144(s32 unused) {
    struct { s32 flags; u8 *owner; s32 zero8; s32 zeroC; } packet;
    s32 var_v0;
    u8 *owner;

    owner = currentActor;
    packet.flags = 1;
    packet.zero8 = 0;
    packet.zeroC = 0;
    packet.owner = owner;
    if (currentLevel == 0x2B) {
        var_v0 = 3;
    } else {
        var_v0 = 0;
    }
    func_151C0698(owner, 0, &packet.flags, var_v0, 0xFF, 1);
    func_151C1FB8(currentActor);
}
void func_151C5280(void *arg0, u8 arg1, s32 arg2);

void func_150701C4(s32 unused) {
    func_151C5280(currentActor, 0xFF, 1);
}
void func_151C9740(u8 *arg0, u8 arg1, s32 arg2);

void func_150701F4(s32 unused) {
    func_151C9740(currentActor, 0xFF, 1);
}
s32 lightEffectCreate(GameLightDescriptor *, s32 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);

void func_15070224(s32 unused) {
    GameLightDescriptor descriptor;
    s32 position[3];

    descriptor.flags = 3;
    descriptor.updateIndex = -1;
    descriptor.lifetime = (randomU32() % 5U) + 4;
    descriptor.typeIndex = 0;
    position[0] = (s32)*(f32 *)(currentActor + 0x14);
    position[1] = (s32)*(f32 *)(currentActor + 0x18);
    position[2] = (s32)*(f32 *)(currentActor + 0x1C);
    lightEffectCreate(&descriptor, position,
                  (randomU32() % 3U) + 4,
                  0xFF, 0xFF, 0xFF, 0xFF, 0, 0, 0xFF, 1);
}
typedef struct Game981E0CopiedVector {
    f32 values[3];
} Game981E0CopiedVector;

s32 *findFirstActiveOwnedActor();
void func_1506CE6C(void);
void matrixTransformOffsets(f32 **, f32 **, s32, s32);
void func_151C1860(void *, u8, s32);
void *func_15102B38(s32, u8, s32, s32, f32 *, s16, u8, f32, s32, u8, s32, s16, u8, s32);
extern Game981E0CopiedVector D_80099B70, D_80099B7C;
extern f32 D_80099EA4, D_80099EA8;
extern s8 partnerActorIndex[];

void func_15070300(s32 arg0) {
    u8 active;
    s8 slot;
    u8 *owner;
    u8 mode;
    u8 *partner;
    s32 kind;
    struct { s32 flags; u8 *owner; u8 *partner; u8 *source; } request;
    Game981E0CopiedVector input;
    Game981E0CopiedVector second;
    f32 ranges[2];
    f32 transformed[3];
    f32 *inputPointer;
    f32 *outputPointer;

    partner = NULL;
    kind = currentActor[4];
    if (kind == 0x77) {
        s32 index;

        mode = 1;
        index = ((Game981E0ActorRecord *)currentActor - (Game981E0ActorRecord *)actors) & 0xFF;
        owner = currentActor;
        if (index < 2 && (slot = partnerActorIndex[index], active = 1, slot != 0)) {
            partner = (u8 *)((Game981E0ActorRecord *)actors + slot);
        } else {
            active = (*(u8 **)(owner + 0x31C))[0x197] != 0 ? 1 : 0;
        }
    } else if (kind == 0x28) {
        owner = (u8 *)findFirstActiveOwnedActor(currentActor);
        mode = 0;
        active = (*(u8 **)(owner + 0x31C))[0x197] != 0 ? 1 : 0;
    } else {
        return;
    }
    func_151C1FB8(owner);
    if (partner != NULL) {
        func_151C1FB8(partner);
    }
    if (multiplayerActive != 0) {
        if ((*(u8 **)(currentActor + 0x31C))[0x128] & 0x10) {
            commandArg = 10;
            mode = 2;
            (*(u16 **)(currentActor + 0x31C))[0x12C / 2] -= 1;
        } else {
            commandArg = 9;
        }
    } else {
        commandArg = 5;
    }
    if (active != 0) {
        request.flags = 3;
        request.owner = owner;
        request.partner = partner;
        request.source = currentActor;
        func_151C0698(owner, (s32)partner, &request.flags, mode, 0xFF, 1);
    } else {
        func_1506CE6C();
    }
    if (*(s32 *)(currentActor + 0x1D4) != 0 && (currentActor[0x74] & 0xF) != 0xF) {
        u32 secondRandom;
        u32 firstRandom;

        input = D_80099B70;
        second = D_80099B7C;
        ranges[0] = randomUnitFloat() * 30.0f + 40.0f;
        ranges[1] = randomUnitFloat() * D_80099EA4 + D_80099EA8;
        inputPointer = input.values;
        outputPointer = transformed;
        matrixTransformOffsets(&inputPointer, &outputPointer,
                      *(s32 *)(currentActor + 0x1D4) + 0x100, 1);
        firstRandom = randomU32();
        secondRandom = randomU32();
        func_15102B38((s32)currentActor, 4, (s32)&input, (s32)&second,
                      ranges, firstRandom % 5U + 5, secondRandom % 56U + 200,
                      randomUnitFloat() * 510.0f + 1296.0f,
                      (s32)transformed, 0xFF, 0, -1, 0xFF, 1);
        func_151C1860(transformed, 0xFF, 1);
    }
}

void func_150EEE00(u8 *arg0, s32 arg1, s32 arg2);

void func_15070690(s32 arg0) {
    func_150EEE00(currentActor, (arg0 - 0x3E) & 0xFF, arg0);
}
void func_150EEF40(u8 *arg0, s32 arg1, s32 arg2);

void func_150706C4(s32 arg0) {
    func_150EEF40(currentActor, (arg0 - 0x3E) & 0xFF, arg0);
}
typedef struct {
    u8 pad_0[0x94];
    s32 flags_94;
} Game981E0ActionState;

void *func_150F03F8(Game981E0ActionState *, s32, s32, s32);

void func_150706F8(s32 unused) {
    s32 flags;
    Game981E0ActionState *actor;

    actor = (Game981E0ActionState *)currentActor;
    flags = actor->flags_94;
    if (!(flags & 0x10)) {
        func_150F03F8(actor, 0, 0xFF, 1);
        actor = (Game981E0ActionState *)currentActor;
        flags = actor->flags_94;
    }
    if (!(flags & 8)) {
        func_150F03F8(actor, 1, 0xFF, 1);
    }
}
void func_150EBEC0(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);

void func_15070760(s32 unused) {
    func_150EBEC0(currentActor, 0, 0xFF, 1);
}
void func_15070794(s32 unused) {
    func_150EBEC0(currentActor, 1, 0xFF, 1);
}

void func_150707C8(s32 unused) {
    func_150FDDA0(currentActor, 0xFF, 1);
}

void func_150707F8(s32 unused) {
    func_150FDF38(currentActor, 0xFF, 1, 0, 0);
}

void func_15070830(s32 unused) {
    func_150FE320(currentActor, 0xFF, 1);
}

void func_15070860(s32 unused) {
    func_150FE49C(currentActor, 0xFF, 1, 0, 0);
}

void func_15070898(s32 unused) {
    Game981E0FlameDescriptor descriptor;

    descriptor.field_004 = currentActor;
    descriptor.field_008 = currentActor[0x3B];
    descriptor.field_009 = 9;
    descriptor.field_00C = -4.73400116f;
    descriptor.field_010 = -111.957596f;
    descriptor.field_014 = 33.4733963f;
    descriptor.field_018 = -8.83799744f;
    descriptor.field_01C = -159.75f;
    descriptor.field_020 = 33.4733963f;
    descriptor.field_024 = 0.277999997f;
    descriptor.field_028 = 0.828000069f;
    descriptor.field_02C = 312.0f;
    descriptor.field_040 = 0.324999988f;
    descriptor.field_030 = 7.0999999f;
    descriptor.field_034 = 5.0f;
    descriptor.field_03E = 0xB4;
    descriptor.field_038 = -1;
    descriptor.field_039 = 1;
    descriptor.field_03A = -1;
    descriptor.field_03B = -1;
    descriptor.field_03C = -1;
    descriptor.field_03D = -1;
    descriptor.field_044 = -232.0f;
    descriptor.field_048 = 9.06999969f;
    descriptor.field_04C = -1;
    descriptor.field_000 = 0xF;
    descriptor.field_054 = 0x11;
    descriptor.field_050 = 0x3C;
    descriptor.field_051 = 0xFF;
    descriptor.field_052 = 0xEB;
    descriptor.field_053 = 0x52;
    descriptor.field_058 = 0.00688999984f;
    descriptor.field_05C = 0.0103799999f;
    descriptor.field_060 = 0x19;
    descriptor.field_062 = 0xA;
    descriptor.field_064 = 0.367000014f;
    descriptor.field_06C = 0.256000012f;
    descriptor.field_068 = 0.350000024f;
    descriptor.field_070 = 0.205000013f;
    descriptor.field_074 = 0.776000023f;
    descriptor.field_078 = 0.811000049f;
    descriptor.field_07C = 0.125f;
    descriptor.field_080 = 1.31100011f;
    descriptor.field_084 = 0.935118973f;
    descriptor.field_088 = 0.943452001f;
    descriptor.field_08C = 0xC;
    descriptor.field_08E = 0x15;
    descriptor.field_090 = 0.307000011f;
    descriptor.field_094 = 0x50;
    descriptor.field_095 = 0x50;
    descriptor.field_098 = 0.00200000009f;
    descriptor.field_09C = -8.83799744f;
    descriptor.field_0A0 = -159.75f;
    descriptor.field_0A4 = 33.4733963f;
    descriptor.field_0A8 = 0.300000012f;
    descriptor.field_0AC = 0.401000023f;
    descriptor.field_0B0 = 4;
    descriptor.field_0B4 = 2;
    descriptor.field_0B8 = 0x1A;
    descriptor.field_0BA = 0x10;
    descriptor.field_0BC = 6.0f;
    descriptor.field_0C0 = 5;
    descriptor.field_0C4 = 0.300000012f;
    descriptor.field_0C8 = 0.300000012f;
    descriptor.field_0CC = 50.0f;
    descriptor.field_0D0 = 0.0f;
    descriptor.field_0D4 = 0.712000012f;
    descriptor.field_0D8 = 0x50;
    descriptor.field_0DA = 0x78;
    descriptor.field_0DC = 0xF;
    descriptor.field_0DE = 0x11;
    descriptor.field_0E0 = -8.83799744f;
    descriptor.field_0E4 = -159.75f;
    descriptor.field_0E8 = 33.4733963f;
    descriptor.field_0EC = 0.204000011f;
    descriptor.field_0F0 = 0.504000008f;
    descriptor.field_0F4 = 0x1E;
    descriptor.field_0F6 = 0xF;
    descriptor.field_0F8 = 0x50;
    descriptor.field_0FA = 0x50;
    descriptor.field_0FC = 140.0f;
    descriptor.field_100 = 182.0f;
    descriptor.field_104 = 0.160000011f;
    descriptor.field_108 = 0.113000005f;
    descriptor.field_10C = 42.0f;
    descriptor.field_110 = -0.518000007f;
    descriptor.field_114 = 0.376000017f;
    descriptor.field_118 = 0xA;
    descriptor.field_11A = 0x19;
    characterFlamethrowerCreate(0, &descriptor, 0xFF, 0);
}
void func_15199834();

void func_15070C18(s32 unused) {
    func_15199834(currentActor);
}
void func_15070C40(u8 arg0);

void func_15103E40(struct127 *, struct127 *, struct17 *, u8, s32, u8, s32);

void func_15070C40(u8 arg0) {
    struct17 position;
    struct127 *actor = (struct127 *)currentActor;

    position.unk0 = actor->x_position;
    position.unk4 = actor->y_position;
    position.unk8 = actor->z_position;
    func_15103E40(
        actor->unk124 ? &actors[actor->unk124 - 1] : actor,
        actor, &position, arg0, 0, 0xFF, 0);
}
void func_15070CDC(s32 unused) {
    func_15070C40(1);
}
void func_15070D00(s32 unused) {
    func_15070C40(0);
}

extern Game981E0CopiedVector D_80099B88;
extern Game981E0CopiedVector D_80099B94;
extern f32 D_80099F2C;
void matrixTransformOffset(f32 *, f32 *, s32);
void *func_15102B38(s32, u8, s32, s32, f32 *, s16, u8, f32, s32, u8, s32, s16, u8, s32);

void func_15070D24(s32 unused) {
    Game981E0CopiedVector input;
    Game981E0CopiedVector second;
    f32 ranges[2];
    f32 transformed[3];
    GameLightDescriptor descriptor;
    s32 position[3];

    input = D_80099B88;
    second = D_80099B94;
    if ((*(s32 *)(currentActor + 0x1D4) != 0) &&
        ((currentActor[0x74] & 0xF) != 0xF)) {
        ranges[0] = randomUnitFloat() * 101.0f + 151.0f;
        ranges[1] = randomUnitFloat() * 4.0f + 4.0f;
        matrixTransformOffset(input.values, transformed,
                      *(s32 *)(currentActor + 0x1D4) + 0x40);
        func_15102B38((s32)currentActor, 1, (s32)&input, (s32)&second,
                      ranges, randomU32() % 6U + 5,
                      randomU32() % 156U + 100,
                      randomUnitFloat() * 2496.0f + D_80099F2C,
                      (s32)transformed, 0xFF, 0, -1, 0xFF, 0);
        descriptor.flags = 3;
        descriptor.updateIndex = -1;
        descriptor.lifetime = randomU32() % 6U + 10;
        descriptor.typeIndex = 0;
        position[0] = (s32)transformed[0];
        position[1] = (s32)transformed[1];
        position[2] = (s32)transformed[2];
        lightEffectCreate(&descriptor, position,
                      randomU32() % 201U + 55,
                      0xFF, 0xFF, 0xFF, 0xFF, 0, 0, 0xFF, 0);
    }
}
void func_15070F60(u8 arg0);

extern Game981E0CopiedVector D_80099BA0, D_80099BAC;
void func_151D5334(f32 *, f32, f32, f32, s32, s32, s32);

void func_15070F60(u8 arg0) {
    Game981E0CopiedVector input;
    Game981E0CopiedVector second;
    f32 ranges[2];
    f32 transformed[3];
    GameLightDescriptor descriptor;
    s32 position[3];

    input = D_80099BA0;
    second = D_80099BAC;
    if ((*(s32 *)(currentActor + 0x1D4) != 0) &&
        ((currentActor[0x74] & 0xF) != 0xF)) {
        ranges[0] = randomUnitFloat() * 180.0f + 150.0f;
        ranges[1] = 2.0f * randomUnitFloat() + 2.5f;
        matrixTransformOffset(input.values, transformed,
                      *(s32 *)(currentActor + 0x1D4) + ((arg0 ? 1 : 2) << 6));
        func_15102B38((s32)currentActor, arg0 ? 1 : 2,
                      (s32)&input, (s32)&second, ranges,
                      randomU32() % 5U + 5,
                      randomU32() % 156U + 100,
                      randomUnitFloat() * 4000.0f + 4000.0f,
                      (s32)transformed, 0xFF, 0, -1, 0xFF, 0);
        descriptor.flags = 3;
        descriptor.updateIndex = -1;
        descriptor.lifetime = randomU32() % 5U + 3;
        descriptor.typeIndex = 0;
        position[0] = (s32)transformed[0];
        position[1] = (s32)transformed[1];
        position[2] = (s32)transformed[2];
        lightEffectCreate(&descriptor, position,
                      randomU32() % 201U + 55,
                      0xFF, 0xFF, 0xFF, 0xFF, 0, 0, 0xFF, 0);
        func_151D5404(transformed, 506.0f, 1013.0f,
                      0.0009871669f, 0xF, 0x14, 0xFF, 0);
        func_151D5334(transformed, 506.0f, 1013.0f,
                      0.0009871669f, 5, 0xFF, 0);
    }
}
void func_15071230(s32 unused) {
    func_15070F60(0);
}
void func_15071254(s32 unused) {
    func_15070F60(1);
}
struct Game128D70Actor;
void func_150FC438(struct Game128D70Actor *arg0, struct Game128D70Actor *arg1, u8 arg2, u8 arg3);

void func_15071278(s32 unused) {
    func_150FC438((struct Game128D70Actor *)currentActor, 0, 1, currentActor[0x85]);
}
void func_150FE860(u8 *, u8, s32);
void *func_151D8868(s8 *, s32, u8, s32);

void func_150712AC(s32 unused) {
    struct {
        s8 field_0;
        s8 pad1;
        s16 field_2;
        s8 field_4;
        s8 field_5;
        s8 field_6;
    } packet;

    func_150FE860(currentActor, 0xFF, 1);
    if (*(void **)((u8 *)currentActor + 0x318) != 0) {
        packet.field_0 = 1;
        packet.field_2 = (s16) ((randomU32() % 7U) + 0xA);
        packet.field_5 = (s8) (1 << *(u8 *)((u8 *)*(void **)((u8 *)currentActor + 0x318) + 0x23D));
        packet.field_4 = (s8) ((randomU32() % 7U) + 2);
        packet.field_6 = -1;
        func_151D8868(&packet.field_0, 0, 0xFF, 1);
    }
}
u8 func_151044F4(void);
void func_150FED30(u8 *, u8, s32);
void func_150FF084(u8 *, u8, s32);

void func_15071360(s32 unused) {
    struct {
        s8 field_0;
        s8 pad1;
        s16 field_2;
        s8 field_4;
        s8 field_5;
        s8 field_6;
    } packet;

    if (func_151044F4() != 0) {
        func_150FF084(currentActor, 0xFF, 1);
    } else {
        func_150FED30(currentActor, 0xFF, 1);
    }
    if (*(void **)((u8 *)currentActor + 0x318) != 0) {
        packet.field_0 = 1;
        packet.field_2 = (s16)((randomU32() % 5U) + 0xF);
        packet.field_5 = (s8)(1 << *(u8 *)((u8 *)*(void **)((u8 *)currentActor + 0x318) + 0x23D));
        packet.field_4 = (s8)((randomU32() & 3) + 3);
        packet.field_6 = -1;
        func_151D8868(&packet.field_0, 0, 0xFF, 1);
    }
}
void func_150FF840(u8 *, u8, u8, u8, s32);

void func_15071434(s32 unused) {
    func_150FF840(currentActor, 1, 0, 0xFF, 1);
}
void func_15071470(s32 unused) {
    func_150FF840(currentActor, 0, 0, 0xFF, 1);
}
void func_150714AC(s32 unused) {
    func_150FF840(currentActor, 0, 1, 0xFF, 1);
}
void func_151D5714(void *, void *, void *, u8, f32, u8, s32);
extern u8 D_80088BB0;
extern u8 D_800A2148;
extern u8 D_800A2154;

void func_150714E8(s32 unused) {
    func_151D5714(currentActor, &D_800A2148, &D_800A2154, D_80088BB0, 1.0f, 0xFF, 1);
}
extern void func_151D4668(void *arg0);
void func_151D469C(u8 *, u8, s16, u8, s32);

void func_15071544(s32 unused) {
    func_151D4668(currentActor);
    func_151D469C(currentActor, 4, 0x78, 0xFF, 1);
}
void func_1507158C(s32 unused) {
    func_151D4668(currentActor);
    func_151D469C(currentActor, 2, 0x78, 0xFF, 1);
}
void func_150715D4(s32 unused) {
    func_151D4668(currentActor);
    func_151D469C(currentActor, 3, 0x78, 0xFF, 1);
}
void func_1507161C(s32 unused) {

}

void func_15071628(s32 arg0) {
    func_151D0058(currentActor, arg0 - 0x55, 0xFF, 1);
}

void func_15071668(s32 unused) {
    func_151D0024(currentActor);
}
void func_150B60E0(void *, f32 *);
void func_150B5C38();

void func_15071690(s32 unused) {
    f32 sp1C[3];

    if ((*(s32 *)((u8 *)currentActor + 0x1D4) != 0) && ((*(u8 *)((u8 *)currentActor + 0x74) & 0xF) != 0xF)) {
        func_150B60E0(currentActor, &sp1C[0]);
        func_150B5C38(&sp1C[0], 0xFF, 1);
    }
}

typedef struct {
    u8 pad0[0x14];
    Vec3f position;
} Game981E0PositionSource;


void func_150716EC(s32 unused) {
    Vec3f position;
    Game981E0PositionSource *source;

    source = (Game981E0PositionSource *)currentActor;
    position.x = source->position.x;
    position.y = source->position.y;
    position.z = source->position.z;
    func_151D5404(&position, 1502.0f, 3000.0f, 0.00033333333f, 0xC, 0xF, 0xFF, 0);
}
void *findActorByUniqueId(u8);
void func_150F0BEC(void *);
void func_150F10D4(void *);

void func_15071764(s32 unused) {
    void *object;

    object = findActorByUniqueId(0x12);
    if (object != 0) {
        func_150F0BEC(object);
        func_150F10D4(object);
        func_15161E24(object, 1, 2, 0x12C, 0x46, 0xFF, 0x82, 0, 0xFF, 1);
    }
}

void func_150717E0(s32 unused) {
    struct {
        struct127 *ptr;
        u8 id;
        u8 pad[3];
    } sp20;
    void *temp_v0 = findActorByUniqueId(0x12);
    if (temp_v0 != 0) {
        sp20.ptr = temp_v0;
        sp20.id = ((struct127 *)temp_v0)->unique_id;
        /* Both callees take pointers, but the integer address (s32)&sp20 is
         * what IDO saves once and reloads for the second call; a plain &sp20
         * is recomputed per call (CURRENT 300). */
        func_15131D4C((void *)(s32)&sp20, 0x43);
        func_151494E0((void *)(s32)&sp20, 0x43);
    }
}
void func_150F9BB0(u8 *arg0, u8 arg1, s32 arg2);

void func_15071830(s32 unused) {
    func_150F9BB0(currentActor, 0xFF, 1);
}
void func_1519072C(u8 *arg0);

void func_15071860(s32 unused) {
    func_1519072C(currentActor);
}
extern u8 D_80088B90;
extern f32 D_80099F30;
extern u8 D_800A1FB0;
extern u8 D_800A1FBC;

void func_15071888(s32 unused) {
    func_151D5714(currentActor, &D_800A1FB0, &D_800A1FBC, D_80088B90, D_80099F30, 0xFF, 1);
}
void func_151C329C(f32 *, u8, s32);
typedef union Game981E0JointSet {
    s32 word;
    u8 joints[4];
} Game981E0JointSet;
extern Game981E0JointSet D_80099BB8;
extern f32 D_800A5480[];

void func_150718E4(s32 unused) {
    struct {
        Game981E0JointSet joints;
        f32 vector[3];
    } packet;

    packet.joints = D_80099BB8;
    if ((*(s32 *)(currentActor + 0x1D4) != 0) ||
        ((*(u8 *)(currentActor + 0x74) & 0xF) == 0xF)) {
        matrixTransformOffset(&D_800A5480[0], packet.vector,
                      *(s32 *)(currentActor + 0x1D4) +
                      (packet.joints.joints[randomU32() & 3] << 6));
        packet.vector[1] = *(f32 *)(currentActor + 0x180) + 20.0f;
        func_151C329C(packet.vector, 0xFF, 1);
    }
}
void func_150FA520(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);

void func_15071998(s32 unused) {
    func_150FA520(currentActor, 0, 0xFF, 1);
}
void func_150719CC(s32 unused) {
    func_150FA520(currentActor, 1, 0xFF, 1);
}
void func_15071A00(s32 unused) {
    func_150FA520(currentActor, 2, 0xFF, 1);
}
void func_151D09A8(u8 *arg0, s32 arg1, s32 arg2);

void func_15071A34(s32 unused) {
    func_151D09A8(currentActor, 0xFF, 1);
}
void collisionHitFromState(void *, void *);
void func_151DC484(f32 *, void *, u8, u8, s32);
extern f32 D_80099BBC;

void func_15071A64(s32 unused) {
    struct {
        u8 packet[0x24];
        f32 result;
        u8 pad[8];
    } locals;

    if (!(randomU32() & 1) &&
        (*(s32 *)((u8 *)currentActor + 0x1D4) != 0) &&
        ((*(u8 *)((u8 *)currentActor + 0x74) & 0xF) != 0xF) &&
        (actors[0].stunned != 0) &&
        (actors[0].health > 0)) {
        collisionHitFromState(locals.packet, currentActor);
        matrixTransformOffset(&D_80099BBC, &locals.result,
                      *(s32 *)((u8 *)currentActor + 0x1D4) + 0x3C0);
        func_151DC484(&locals.result, locals.packet, 0, 0xFF, 1);
    }
}
typedef struct Game981E0EffectPoint {
    f32 values[3];
} Game981E0EffectPoint;

typedef struct Game981E0SmokeConfig {
    s32 kind;
    s32 count;
    Game981E0EffectPoint position;
    s16 zero14;
    s16 alpha;
    s16 minimum;
    s16 maximum;
    f32 size0;
    f32 size1;
    f32 range0;
    f32 range1;
    s16 lifetime;
    s16 rate;
    f32 value0;
    f32 value1;
    f32 value2;
} Game981E0SmokeConfig;

void func_151DC260(f32 *, void *, u8, u8, s32);
void func_15152190(void *, void *, void *, u32, f32, u8, u8, s32);
extern f32 D_80099BC8[3][3];
extern u8 D_80099BEC[];
extern u8 D_80099C04[];
extern f32 D_80099F34;
extern f32 D_80099F38;
extern f32 D_80099F3C;
extern f32 D_80099F40;
extern f32 D_80099F44;

void func_15071B18(s32 unused) {
    Game981E0EffectPoint point;
    u8 collision[0x24];

    if ((*(s32 *)(currentActor + 0x1D4) != 0) &&
        ((currentActor[0x74] & 0xF) != 0xF)) {
        matrixTransformOffset(D_80099BC8[randomU32() % 3U], point.values,
                      *(s32 *)(currentActor + 0x1D4) + 0x1C0);
        collisionHitFromState(collision, currentActor);
        if (randomU32() & 1) {
            if (randomU32() & 1) {
                func_151DC260(point.values, collision, 0, 0xFF, 1);
            } else {
                func_151DC484(point.values, collision, 0, 0xFF, 1);
            }
        }
        if (randomU32() & 1) {
            Game981E0SmokeConfig config;

            config.kind = 8;
            config.count = 5;
            config.position = point;
            config.zero14 = 0;
            config.alpha = 0xFF;
            config.minimum = -0x40;
            config.maximum = 0x3C;
            config.size0 = 10.0f;
            config.size1 = 10.0f;
            config.lifetime = 0x19;
            config.rate = 0x14;
            config.range0 = D_80099F34;
            config.range1 = D_80099F38;
            config.value0 = D_80099F3C;
            config.value1 = D_80099F40;
            config.value2 = D_80099F44;
            func_15152190(&config, D_80099BEC, D_80099C04,
                          6, 25.0f, 0, 0xFF, 1);
        }
    }
}

void func_15071D08(s32 unused) {
    func_150F2230(currentActor, 0xFF, 1);
}
extern void (*actorEffectHandlers[])(s32);

void actorCmdRunEffectHandler(void) {
    void (*temp_v0)(s32);

    temp_v0 = actorEffectHandlers[commandArg];
    if (temp_v0 != 0) {
        temp_v0(commandArg);
    }
}
/* Call context: actorCmdRunEffectHandler: unique active project prototype */
/* Call context: findFirstOwnedActor: unique active project prototype */
void * findFirstOwnedActor(void *);

void actorCmdRunEffectHandlerOnOwnedActor(void) {
    u8 *actor;
    u8 *saved;

    actor = findFirstOwnedActor(currentActor);
    if (actor != 0) {
        saved = currentActor;
        currentActor = actor;
        actorCmdRunEffectHandler();
        currentActor = saved;
    }
}
void func_15071DC8(void) {
    func_15141A7C(currentActor, commandArg);
}
void func_15071DF4(void) {
    func_15192800(currentActor, commandArg);
}
void func_15071E20(void) {
    currentActor[0x247] = (s8)commandArg;
}
void func_15071E3C(void) {
    currentActor[0x248] = (s8)commandArg;
}
/* Call context: actorStartAnimation: unique active project prototype */

void func_15071E58(void) {
    eventTimelineJumpTime = (f32) (commandArg & 0xFF);
    *(u16 *)((u8 *)currentActor + 0x244) = (u16) (((s32) commandArg >> 8) & 0xFF);
    actorStartAnimation(currentActor, (s32) *(u16 *)((u8 *)currentActor + 0x244), 1.2f, 3.0f, eventTimelineJumpTime, 0.0f, 0);
}
void func_15071ED4(void) {
    actorStartAnimation(currentActor, 0x59, 1.0f, 3.0f, 0.0f, 0.0f, 0);
}
void func_15071F14(void) {
    actorStartAnimation(currentActor, 0x24, 1.0f, 3.0f, 0.0f, 0.0f, 0);
}
void func_15071F54(void) {
    func_1507C8E0(currentActor, commandArg);
}
extern u8 D_800C35EA;

void func_15071F80(void) {
    if (D_800C35EA == 1) {
        *(u8 *)((u8 *)currentActor + 0x138) = (u8) (*(u8 *)((u8 *)currentActor + 0x138) + 1);
    }
}
void func_15071FB0(void) {
    if (*(f32 *)((u8 *)currentActor + 0x28) == 0.0f) {
        *(s16 *)((u8 *)currentActor + 0x10C) = 0;
    }
}
/* Call context: actorStartAnimation: unique active project prototype */
extern f32 D_80099F48;
extern f32 D_800CC2F0;
extern f32 D_800CC2F4;
extern f32 D_800CC30C;
extern u16 D_800CC346;
extern s8 D_800CC351;
extern f32 D_800CC49C;
extern u8 D_800CC544;
extern void *D_800CC5E8;

void func_15071FDC(void) {
    Game981E0ActorRecord *base;
    Game981E0ActorRecord *entry;
    s32 found;
    s32 mode;
    s32 visible;
    s32 i;

    visible = 1;
    mode = 0x194;
    base = (Game981E0ActorRecord *)actors;
    if (commandArg == 0) {
        found = -1;
        entry = base;
        for (i = 0; i < 0x19; i++) {
            if (entry->field_65 == (currentActorIndex + 1)) {
                found = i;
                break;
            }
            entry++;
        }
        if ((found + 1) != base->field_274) {
            return;
        }
        base->field_76 = *(u16 *)(currentActor + 0x76) + 0x8000;
        base->field_1CC = D_80099F48;
    } else {
        if (*(s32 *)(currentActor + 0x2E8) >= 0x71) {
            mode = 0x2E5;
            *(f32 *)(currentActor + 0x2E0) = 0.0f;
        } else {
            mode = 0x32;
            base->field_76 = *(u16 *)(currentActor + 0x76);
            if (*(u8 *)(currentActor + 0x251) != 0) {
                base->field_1CC = D_800CC2E8 + 800.0f;
            }
            visible = 0;
        }
        *(s32 *)(currentActor + 0x2E4) = 0x32;
    }
    *(f32 *)((u8 *)base + 0x20) = *(f32 *)(currentActor + 0x2D8);
    *(f32 *)((u8 *)base + 0x24) = *(f32 *)(currentActor + 0x2DC);
    *(f32 *)((u8 *)base + 0x3C) = *(f32 *)(currentActor + 0x2E0);
    *((u8 *)base + 0x81) = 1;
    actorStartAnimation((u8 *)base, mode & 0xFFFF, 1.0f, 2.0f, 6.0f, 0.0f, 0);
    *(s8 *)((u8 *)D_800CC5EC + 0x31) = visible;
    if (*(u8 **)((u8 *)base + 0x318) != 0) {
        *(s32 *)(*(u8 **)((u8 *)base + 0x318) + 0x5F0) |= 0x400;
    }
}
extern void func_1506160C(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4);

void func_150721A4(void) {
    s32 green;
    u8 red;

    green = (u16)commandArg >> 8;
    red = commandArg >> 16;
    func_1506160C(currentActor, red & 0xFF, commandArg & 0xFF, green & 0xFF, 0U);
}
void *findOwnedActor(void *arg0, s32 arg1);

void *findFirstOwnedActor(void *owner) {
    return findOwnedActor(owner, 0);
}
extern u8 D_800CC335;
extern s32 D_800CC5FC;
extern s32 D_800D121C;

void *findOwnedActor(void *owner, s32 matchIndex) {
    s32 id;
    s32 count;
    s32 i;
    struct127 *actor;

    id = ((struct127 *)owner - actors) + 1;
    count = 0;
    for (i = 0; i < 25; i++) {
        actor = &actors[i];
        if (id == actor->linkedActorSlot) {
            if (count == matchIndex) {
                return actor;
            }
            count++;
        }
    }
    return NULL;
}
void func_150722F0(void) {
    u8 *actor;
    s32 hi;
    u8 lo;

    actor = findFirstOwnedActor(currentActor);
    if (actor != 0) {
        hi = commandArg >> 8;
        lo = commandArg;
        func_1506160C(actor, 2, hi & 0xFF, lo & 0xFF, 0);
    }
}
void actorCmdShowOnlyParts(void) {
    *(s32 *)(currentActor + 0x94) = ~(commandArg | 1);
}
void actorCmdShowParts(void) {
    *(s32 *)((u8 *)currentActor + 0x94) = (s32) (*(s32 *)((u8 *)currentActor + 0x94) & ~commandArg);
}
void actorCmdHideParts(void) {
    *(s32 *)(currentActor + 0x94) |= commandArg;
}
/* Call context: actorDestroy: unique active project prototype */
/* Call context: findActorByUniqueId: unique active project prototype */
void * findActorByUniqueId(u8);
extern u8 D_800D1583;

void actorCmdDestroyActorById(void) {
    u8 *actor;

    actor = findActorByUniqueId(D_800D1583);
    if (actor != 0) {
        actorDestroy(actor, 0);
    }
}
/* Call context: actorDestroy: unique active project prototype */
/* Call context: findActorByUniqueId: unique active project prototype */

void actorCmdDestroyActorByIdIfOwned(void) {
    u8 *actor;

    actor = findActorByUniqueId(D_800D1583);
    if ((actor != 0) && (*(u8 *)((u8 *)actor + 0x65) != 0)) {
        actorDestroy(actor, 0);
    }
}
typedef struct {
    u8 pad0[2];
    u8 field2;
    u8 pad3[0x2D];
} Game72420Entry;

typedef struct {
    u8 pad0[4];
    u8 kind;
    u8 pad5[0xF];
    f32 x, y, z;
    u8 pad20[0x3C];
    s32 parameter;
    u8 pad60[5];
    u8 parent;
    u8 pad66[0x2E];
    s32 flags;
    u8 pad98[0x69];
    u8 mode;
    u8 pad102[0x22];
    u8 owner;
    u8 pad125[0xFD];
    u8 child;
    u8 pad223[0xF];
    u8 value;
    u8 pad233[0xF9];
} Game72420Actor;

void actorResetSlot(u32);
s32 actorSpawnFromDescriptor(Game72420Entry *, s32, s32, s32, s32);
extern Game72420Entry *actorDescriptors;
extern u8 *descriptorActorSlots;

void actorCmdSpawnFromDescriptor(void) {
    u8 *object;
    s32 value;
    s32 parameter;
    s32 index;
    s32 result;
    s32 enabled;
    Game72420Actor *actor;

    parameter = (commandArg >> 8) & 0x7F;
    enabled = (commandArg >> 15) & 1;
    value = (commandArg >> 16) & 0xFF;
    result = findDescriptorIndexById(commandArg);
    if (result != -1) {
        descriptorActorSlots[result] = 0;
        index = result;
        if (!(value & 0x80)) {
            index = result;
            object = findActorBySpawnIndex(result);
            if (object != 0) {
                actorDestroy(object, 0);
                actorResetSlot((u32)object);
            }
        }
        actorDescriptors[index].field2 = 0;
        result = actorSpawnFromDescriptor(&actorDescriptors[index], index, 0, 0, 0);
        if (result != 0) {
            actor = (Game72420Actor *)actors + result - 1;
            if (actor != 0) {
                actor->parent = ((Game72420Actor *)currentActor - (Game72420Actor *)actors) + 1;
                actor->parameter = parameter;
                if (enabled != 0) {
                    actor->mode = 0;
                } else {
                    actor->mode = 4;
                }
                actor->value = value & 0x7F;
                actor->owner = currentActorIndex + 1;
                actor->x = ((Game72420Actor *)currentActor)->x;
                actor->y = ((Game72420Actor *)currentActor)->y;
                actor->z = ((Game72420Actor *)currentActor)->z;
                if (multiplayerActive != 0 && ((Game72420Actor *)currentActor)->kind == 0x53) {
                    ((Game72420Actor *)currentActor)->child = actor - (Game72420Actor *)actors;
                }
                if (currentLevel == 0x3F && actor->kind == 0x16) {
                    actor->flags |= 2;
                }
            }
        }
    }
}
struct Game1E3050Data;
void func_151B5BA0(struct Game1E3050Data *, struct Game1E3050Data *);

void func_1507266C(void) {
    typedef struct {
        u8 bytes[0x32C];
    } ActorSlot;
    s32 high_value;
    u8 value;
    u8 *actor;
    ActorSlot *slots;

    slots = (ActorSlot *)actors;
    if ((multiplayerActive == 0) && (*(u8 *)((u8 *)currentActor + 0x222) == 0)) {
        return;
    }
    value = commandArg;
    high_value = commandArg >> 16;
    actor = slots[*(u8 *)((u8 *)currentActor + 0x222)].bytes;
    actor[0x65] = currentActorIndex + 1;
    *(s32 *)(actor + 0x5C) = high_value;
    actor[0x101] = 4;
    actor[0x104] = 0;
    actor[0x125] = 0xFF;
    *(s32 *)(actor + 0x218) = 0;
    *(s16 *)(actor + 0xE4) = 0;
    *(s16 *)(actor + 0xE6) = 0;
    actor[0x232] = value;
    *(f32 *)(actor + 0xEC) = 1.0f;
    *(f32 *)(actor + 0xF0) = 1.0f;
    *(f32 *)(actor + 0xDC) = 1.0f;
    *(f32 *)(actor + 0xE0) = 1.0f;
    func_151B5BA0((struct Game1E3050Data *) slots[currentActorIndex].bytes, (struct Game1E3050Data *) actor);
}
void func_15072740(void);

void func_15072740(void) {
    s32 value = commandArg >> 16;
    struct127 *record = &actors[((struct127 *)currentActor)->unk222];

    record->linkedActorSlot = currentActorIndex + 1;
    record->unk5C = value;
    record->unk101 = 4;
}
extern f32 D_80099F4C;

void actorCmdSetAnimationSpeed(void) {
    *(f32 *)(currentActor + 0x4C) = (f32) commandArg * D_80099F4C;
    *(f32 *)(*(u8 **)(currentActor + 0x2D0) + 0x10) = *(f32 *)(currentActor + 0x4C);
}

void func_150727F0(void) {
    s32 i;

    for (i = 0; i < 25; i++) {
        if (actors[i].interaction_state != 0
            && currentActorIndex + 1 == actors[i].linkedActorSlot) {
            actors[i].unk218 = 0;
            actors[i].unk232 = commandArg;
        }
    }
}
void actorDestroy(u8 *arg0, s32 arg1);

void actorCmdDestroySelf(void) {
    actorDestroy(currentActor, 0);
}
void func_15072940(void) {
    actorDestroy(currentActor, 1);
}
/* Call context: actorStartAnimation: unique active project prototype */

void func_15072968(void) {
    actorStartAnimation(currentActor, 0x2C, 1.5f, 12.0f, 0.0f, 0.0f, 0);
    *(s8 *)((u8 *)currentActor + 0x89) = 0x19;
}
void func_150729B4(void) {
    *(s32 *)(currentActor + 0x2E4) = commandArg;
}
void actorSetDefaultExpression();

void func_150729D0(void) {
    *(s16 *)(*(u8 **)(currentActor + 0x31C) + 8) = 1;
    actorSetDefaultExpression(currentActor, 0x15);
    func_1506B82C();
}
void func_15072A14(void) {
    *(s16 *)(*(u8 **)(currentActor + 0x31C) + 0x66) = 0;
    idleUpdate();
}
void func_15072A40(void) {
    *(s8 *)((u8 *)(*(void **)(currentActor + 0x31C)) + 0x19B) = 0;
    *(s8 *)((u8 *)(*(void **)(currentActor + 0x31C)) + 0x78) = 0;
    idleUpdate();
}
typedef struct {
    u8 pad0[0x1A9];
    u8 counter;
} Game981E0CounterState;

typedef struct {
    u8 pad0[0x31C];
    Game981E0CounterState *counter_state;
} Game981E0CounterOwner;

void func_15072A7C(void) {
    Game981E0CounterState *counter_state;

    counter_state = ((Game981E0CounterOwner *)currentActor)->counter_state;
    if (counter_state != 0) {
        counter_state->counter++;
        if ((u32)(randomU32() & 7) <
            ((Game981E0CounterOwner *)currentActor)->counter_state->counter) {
            actorStartAnimation(currentActor, 0x18A, 1.0f, 4.0f, 0.0f, 0.0f, 0);
        }
    }
}

/* Call context: actorStartAnimation: unique active project prototype */

void func_15072AF8(void) {
    actorStartAnimation(currentActor, (*(u16 *)((u8 *)currentActor + 0x84) + 1) & 0xFFFF, 1.0f, 6.0f, 0.0f, 0.0f, 0);
}
void actorCmdStartFollowUpAnimation(void) {
    s32 model;
    s32 next;

    next = -1;
    model = *(u16 *)(currentActor + 0x84);
    switch (model) {
    case 0x26F:
    case 0x270:
    case 0x271:
    case 0x272:
    case 0x273:
        next = model + 1;
        break;
    case 0x274:
        next = 0x26F;
        break;
    case 0x1D6:
        next = 0x1D7;
        break;
    case 0x1D7:
        next = 0x1D8;
        break;
    case 0x175:
        next = 0x177;
        break;
    case 0x176:
        next = 0x177;
        break;
    case 0x35:
        next = 0x3A;
        break;
    case 0x3F:
        next = 0x3A;
        break;
    case 0x1CD:
        next = 0x1CE;
        break;
    case 0x1CF:
        next = 0x1CE;
        break;
    case 0xFD:
        next = 0xFE;
        break;
    case 0x10A:
        next = 0x10A;
        break;
    case 0x12C:
        next = 0x12D;
        break;
    case 0x142:
        next = 0x12D;
        break;
    case 0x138:
        next = 0x3E;
        break;
    case 0x10C:
        if ((*(u8 **)(currentActor + 0x31C))[0x197] != 0) {
            next = 0x10A;
        } else {
            idleUpdate();
        }
        break;
    case 0x156:
        if ((*(u8 **)(currentActor + 0x31C))[0x197] != 0) {
            next = 0x157;
        } else {
            idleUpdate();
        }
        break;
    case 0x167:
        if ((*(u8 **)(currentActor + 0x31C))[0x197] != 0) {
            next = 0x165;
        } else {
            idleUpdate();
        }
        break;
    default:
        if (model == 0xBE || (model == 0xC1 &&
            !(*(s32 *)(*(u8 **)(currentActor + 0x31C) + 0x38) & 0x2000))) {
            next = 0xBF;
        }
        break;
    }
    if (next != -1) {
        actorStartAnimation(currentActor, next & 0xFFFF, 1.0f, 4.0f, 0.0f, 0.0f, 0);
    }
}
void func_15072DA0(void) {
    *(u16 *)((u8 *)currentActor + 0x2F8) = (u16) (*(u16 *)((u8 *)currentActor + 0x2F8) & 0xFFF8);
    *(u16 *)((u8 *)currentActor + 0x2F8) = (u16) (*(u16 *)((u8 *)currentActor + 0x2F8) | commandArg);
}
/* Call context: actorStartActionList: unique active project prototype */

void actorCmdStartAction(void) {
    void *record;

    actorStartActionList((s32)currentActor, commandArg, 1.0f, 0);
    record = *(void **)((u8 *)currentActor + 0x31C);
    if ((record != 0) && (*(u8 *)((u8 *)record + 0x11A) == 1)) {
        *(u8 *)((u8 *)record + 0x11A) = 2U;
    }
}
extern void actorStopActionList(u8 *arg0, s32 arg1);

void actorCmdStopAction(void) {
    u8 *record;

    actorStopActionList(currentActor, commandArg);
    record = *(u8 **)(currentActor + 0x31C);
    if (record != 0) {
        record[0x11A] = 0;
    }
}
void func_15072E7C(void) {
    *(s16 *)(currentActor + 0x10C) = (s16)commandArg;
}
extern f32 commandArgFloat;

void func_15072E98(void) {
    void *record;

    record = *(void **)((u8 *)currentActor + 0x2D0);
    *(f32 *)((u8 *)record + 0x10) = (f32) (*(f32 *)((u8 *)record + 0x10) * commandArgFloat);
}
void func_15072EC0(void) {
    u8 *record;

    record = *(u8 **)((u8 *)currentActor + 0x2D0);
    if (*(f32 *)(record + 0x10) < commandArgFloat) {
        *(s16 *)((u8 *)currentActor + 0x10C) = 0;
    }
}
void func_15072EF4(void) {
    currentActor[0x104] = (s8)commandArg;
}
s32 func_150E1570(u8 *, f32, f32, f32, f32, f32, f32, s32, s32);
extern f32 D_8009A094;

typedef struct D3DActorPos {
    u8 pad0[0x14];
    f32 x;
    f32 y;
    f32 z;
    u8 pad20[0xB6];
    s16 unkD6;
} D3DActorPos;

void func_15072F10(void) {
    f32 offsetX;
    f32 offsetZ;
    f32 offsetY;
    s32 angle;
    u8 *obj;

    angle = (s16)(*(s8 *)(currentActor + 0x1D1) * 0xC8);
    obj = *(u8 **)(currentActor + 0x31C);
    *(s16 *)(obj + 0x24) -= 1;
    computeDirectionOffset(*(u16 *)(currentActor + 0x7A) - *(s16 *)(*(u8 **)(currentActor + 0x31C) + 0x12),
                  2000.0f, (f32)angle * 0.005493164f, &offsetX, &offsetZ, &offsetY);
    offsetX = offsetX * D_8009A094 + ((D3DActorPos *)currentActor)->x;
    offsetZ = offsetZ * D_8009A094 + ((D3DActorPos *)currentActor)->z;
    offsetY = offsetY * D_8009A094 + ((D3DActorPos *)currentActor)->y;
    func_150E1570(currentActor, ((D3DActorPos *)currentActor)->x,
                  ((D3DActorPos *)currentActor)->y + (f32)((D3DActorPos *)currentActor)->unkD6,
                  ((D3DActorPos *)currentActor)->z, offsetX, offsetY, offsetZ, currentActorIndex, 0x12);
}
void func_1507304C(void) {
}
void func_15073054(void) {
    *(s16 *)(currentActor + 0x22E) = (s16)commandArg;
}

void func_15073070(void) {
}
void func_15073078(void) {
    func_1512D748(0, commandArg, 1);
}
void func_150730A4(void) {
    *(s8 *)((u8 *)currentActor + 0x1FF) = 3;
    *(s8 *)((u8 *)currentActor + 0x200) = (s8) commandArg;
}
void func_150730D0(void) {
    if (commandArg == 1) {
        *(u16 *)((u8 *)currentActor + 0x2F8) = (u16) (*(u16 *)((u8 *)currentActor + 0x2F8) | 0x100);
        return;
    }
    *(u16 *)((u8 *)currentActor + 0x2F8) = (u16) (*(u16 *)((u8 *)currentActor + 0x2F8) & 0xFEFF);
}
extern f32 D_8009A098;

u8 *func_15073118(u8 *owner, s32 jointIndex, s32 arg2, f32 localX, f32 localY,
                  f32 localZ, f32 angleOffset, f32 arg7, f32 arg8, f32 arg9, s32 arg10) {
    u8 *actor;
    f32 matrix[4][4];
    u8 *transform;
    f32 x, y, z;
    s32 i;

    actor = actorAllocateSlot();
    *(f32 *)(actor + 0x24) = arg9;
    *(f32 *)(actor + 0x20) = arg8;
    *(f32 *)(actor + 0x3C) = arg7;
    actor[0x83] = arg10;
    if (*(u8 **)(owner + 0x1D4) != NULL && jointIndex != -1) {
        transform = *(u8 **)(owner + 0x1D4) + (jointIndex << 6);
        if (matricesAreFixedPoint != 0) {
            func_151EFEB8(matrix, (s32)transform);
            transform = (u8 *)matrix;
        }
        matrixTransformPoint(transform, localX, localY, localZ, &x, &y, &z);
    } else {
        x = *(f32 *)(owner + 0x14);
        y = *(f32 *)(owner + 0x18);
        z = *(f32 *)(owner + 0x1C);
    }
    *(f32 *)(actor + 0x14) = x;
    *(f32 *)(actor + 0x18) = y;
    *(f32 *)(actor + 0x1C) = z;
    *(u16 *)(actor + 0x76) = *(u16 *)(actor + 0x7A) = (f32)(u32)*(u16 *)(owner + 0x7A) + angleOffset * D_8009A098;
    *(s32 *)actor = 0x21;
    actor[0x125] = 0xFF;
    *(s32 *)(actor + 0xF8) = 2;
    if (arg2 != 0x42) *(s32 *)(actor + 0xF8) = 0x100E;
    actor[0x66] = owner[0x66] & 0xC;
    *(s16 *)(actor + 0xE4) = 10;
    *(s16 *)(actor + 0xE6) = 10;
    *(f32 *)(actor + 0xEC) = 1.0f;
    *(f32 *)(actor + 0xF0) = 1.0f;
    *(f32 *)(actor + 0xDC) = 1.0f;
    *(f32 *)(actor + 0xE0) = 1.0f;
    *(f32 *)(actor + 0x14C) = 0.5f;
    *(f32 *)(actor + 0x150) = 0.5f;
    if (arg2 == 0x1F) *(f32 *)(actor + 0xC8) = 10.0f;
    *(s16 *)(actor + 0x278) = arg2;
    actor[5] = 5;
    actor[0x3B] = 0xFFU - ((struct127 *)actor - actors); // FAKE: unsigned 255 merges the two 255 constants into one coloured v1 (Q1243)
    actorStartActionList((s32)actor, arg2, 1.0f, 0);
    for (i = 0; i <= maxPlayerIndex; i++) {
        *(s32 *)(actor + 0x304 + i * 4) = (s32)effectAttachmentViewBufferCreate(1);
    }
    if (*(s32 *)(actor + 0x300 + i * 4) != 0) actor[0x301] = 1;
    *(void **)(actor + 0x314) = effectAttachmentSharedCreate();
    actorAddEffect((s32)func_15158BD0(actor, 1, 0), (s32)actor, 0x13);
    return actor;
}
s32 actorJointPointWithinAngle(s32, s32, s32, f32, f32, f32, f32 *, f32, s32, s32);
f32 func_150484A0(f32, f32);
u8 *func_15073118(u8 *, s32, s32, f32, f32, f32, f32, f32, f32, f32, s32);
extern f32 D_8009A09C;
extern f32 D_8009A0A0;
extern f32 D_8009A0A4;
extern f32 D_8009A0A8;
extern f32 D_8009A0AC;
extern f32 D_8009A0B0;
extern f32 D_8009A0B4;
extern f32 D_8009A0B8;
extern f32 D_8009A0BC;
extern f32 D_8009A0C0;
extern f32 D_8009A0C4;
extern f32 D_8009A0C8;
extern f32 D_8009A0CC;
extern f32 D_8009A0D0;
extern f32 D_8009A0D4;

void func_1507342C(void) {
    u8 *obj;
    s32 rot;
    f32 y;
    f32 x;
    f32 unk84[7];

    if (commandArg == 0) {
        f32 dist;
        u8 *target;
        s32 hit;
        f32 dx;
        f32 dy;
        f32 dz;
        f32 angle;
        f32 unk48;

        hit = 0;
        target = *(u8 **)(currentActor + 0x318);
        if (actorJointPointWithinAngle((struct127 *)currentActor - actors, 0x17, 0x17,
                          *(f32 *)(target + 0x2F8), *(f32 *)(target + 0x2FC), *(f32 *)(target + 0x300),
                          &dist, 30.0f, 0, 0) != 0 &&
            randomU32() % 1000 < 200) {
            hit = 1;
        }
        obj = func_15073118(currentActor, 0x17, 0x1F, 0.0f, 0.0f, 16.0f, 0.0f, D_8009A09C, D_8009A0A0, D_8009A0A4, 100);
        *(s32 *)(obj + 0xF8) |= 0x01000000;
        if (hit != 0) {
            dx = *(f32 *)(target + 0x2F8) - *(f32 *)(obj + 0x14);
            dy = *(f32 *)(target + 0x2FC) - *(f32 *)(obj + 0x18);
            dz = *(f32 *)(target + 0x300) - *(f32 *)(obj + 0x1C);
            angle = func_150484A0(dx, dz) * D_8009A0A8;
            unk48 = angle;
            if (angle > 180.0f) {
                unk48 = angle - 360.0f;
            }
            angle = *(f32 *)(obj + 0x3C) * dy / sqrtf(dx * dx + dz * dz);
            *(f32 *)(obj + 0x20) = angle;
            *(f32 *)(obj + 0x24) = 0.0f;
            *(s32 *)(obj + 0x2E4) = 1;
            rot = (s16)(unk48 * D_8009A0AC) - 0x4000;
            *(s16 *)(obj + 0x7A) = rot;
            *(s16 *)(obj + 0x76) = rot;
        } else {
            *(s32 *)(obj + 0x2E4) = 0;
        }
    } else if (commandArg == 1) {
        f32 t;
        f32 spread;

        spread = *(s32 *)(currentActor + 0x2E4) * D_8009A0B0;
        t = (s32)(randomU32() % 40 - 20) * spread;
        y = D_8009A0B4 + t;
        t = (s32)(randomU32() % 40 - 20) * spread;
        x = D_8009A0B8 + t;
        func_15073118(currentActor, 0xE, 0x42, 0.0f, 0.0f, 16.0f, (s32)(randomU32() % 40 - 20) * spread, x, y, D_8009A0BC, 100);
    } else if (commandArg == 2) {
        obj = func_15073118(currentActor, 9, 0x35, 0.0f, D_8009A0C0, 0.0f, 180.0f, D_8009A0C4, D_8009A0C8, 3.5f, 100);
        *(f32 *)(obj + 0xB8) = 180.0f;
        *(s32 *)(obj + 0xF8) |= 0x01000000;
    } else if (commandArg == 3) {
        f32 t;

        t = (s32)(randomU32() % 40 - 20) * 10.0f;
        y = D_8009A0CC + t;
        t = (s32)(randomU32() % 40 - 20) * 10.0f;
        x = D_8009A0D0 + t;
        func_15073118(currentActor, 0xE, 0x88, 0.0f, 0.0f, 16.0f, (s32)(randomU32() % 40 - 20) * 10.0f, x, y, D_8009A0D4, 100);
    }
}
/* Call context: actorStartAnimation: unique active project prototype */

void func_150738E8(void) {
    struct127 *record;
    u8 index;

    index = ((struct127 *)currentActor)->unk13C - 0x64;
    if (((struct127 *)currentActor)->unk13C != 0) {
        ((struct127 *)currentActor)->unk13C = 0U;
        record = &actors[index];
        record->unkF8 = 0x8200;
        record->unk13D = 0;
        record->movingAngle = ((struct127 *)currentActor)->unk7A;
        record->linkedActorSlot = 0;
        record->unk232 = 6;
        record->unk218 = NULL;
        record->stunned = 0;
        record->unk7A = 0xE000;
        actorStartAnimation(currentActor, 0x97, 1.0f, 5.0f, 0.0f, 0.0f, 0);
    }
}
void actorCmdSetLoopCounter(void) {
    currentActor[0x64] = (s8)commandArg;
}
extern u8 frameSteps;

void actorCmdLoopWhileCounter(void) {
    *(s8 *)((u8 *)currentActor + 0x64) = (s8) (*(s8 *)((u8 *)currentActor + 0x64) - frameSteps);
    if (*(s8 *)((u8 *)currentActor + 0x64) >= 0) {
        eventTimelineRunning = 0;
        *(u8 *)((u8 *)currentActor + 0x138) = (u8) (*(u8 *)((u8 *)currentActor + 0x138) - 1);
        eventTimelineJumpTime = (f32) commandArg;
    }
}
void actorCmdSetMoveSpeed(void) {
    *(f32 *)((u8 *)currentActor + 0x44) = (f32) commandArg;
}
/* Call context: func_1505D024: unique active project prototype */
s32 func_1505D024(void *, s32, u16, s32);
extern f32 D_8009A0D8;

void func_15073A50(void) {
    u8 *parent;
    s32 flags;
    s32 index;

    parent = currentActor;
    index = parent[0x124];
    if (((Game981E0ActorRecord *)actors + index)->field_65 != 0) {
        flags = commandArg;
        parent[0x13C] = 0;
        ((Game981E0ActorRecord *)actors + index)->field_125 = 0;
        func_1505D024((Game981E0ActorRecord *)actors + index, commandArg & 0xFF00FF, 0, currentActorIndex);
        ((Game981E0ActorRecord *)actors + index)->field_1CC = D_8009A0D8;
        if (flags & 0x40000000) {
            ((Game981E0ActorRecord *)actors + index)->field_1CC = *(f32 *)(currentActor + 0x18);
        }
        ((Game981E0ActorRecord *)actors + index)->field_125 = 0x14;
        ((Game981E0ActorRecord *)actors + index)->field_76 = *(u16 *)(currentActor + 0x7A) + flags;
    }
}
void func_15073B38(void) {
    f32 a;
    f32 b;

    a = commandArg & 0xFFFF;
    ((struct127 *)currentActor)->playerData->unkA8 = a;
    b = (commandArg >> 0x10) & 0xFF;
    ((struct127 *)currentActor)->playerData->unkAC = b;
    ((struct127 *)currentActor)->playerData->unkAD = (commandArg >> 0x18) & 0xFF;
}
void func_15073C28(void) {
    idleUpdate();
}
void func_15073C48(void) {
}
void func_15073C50(void) {
    struct127 *actor = (struct127 *)currentActor;

    actor->unk224 = (s32)(actors[actor->unk222].y_position + commandArg);
}
/* Call context: findActorById: unique active project prototype */
struct127 *findActorById(s32);

void func_15073CB8(void) {
    void *actor;

    actor = findActorById(0x53U);
    if ((actor != 0) && (*(u16 *)((u8 *)actor + 0x244) == 0x1F)) {
        *(s16 *)((u8 *)actor + 0x21C) = 0;
    }
}
/* Call context: actorSetWidthFromScale: unique active project prototype */
void actorSetWidthFromScale(void *, f32);

void actorCmdSetWidthFromScale(void) {
    actorSetWidthFromScale(currentActor, (f32) commandArg);
}
/* Call context: actorSetHeightFromScale: unique active project prototype */
void actorSetHeightFromScale(void *, f32);

void actorCmdSetHeightFromScale(void) {
    actorSetHeightFromScale(currentActor, (f32) commandArg);
}
void *findActorByUniqueId(u8);                            /* extern */
extern u8 D_800D1583;

void actorCmdClearActorOwnerById(void) {
    void *actor;

    actor = findActorByUniqueId(D_800D1583);
    if (actor != 0) {
        *(s8 *)((u8 *)actor + 0x65) = 0;
    }
}
/* Call context: func_1506C460: unique active project prototype */
u8 *func_1506C460(f32, f32, f32, f32, u8, s32, f32, f32, s32, s32, s32);

void func_15073DA4(void) {
    s32 var_v0;

    if (commandArg != 0) {
        var_v0 = 0x12;
    } else {
        var_v0 = 2;
    }
    func_1506C460(*(f32 *)((u8 *)currentActor + 0x40), 150.0f, 0.0f, 0.0f, 0x64, var_v0, 60.0f, 0.5f, 0, 0, 1);
}
typedef struct {
    u8 pad0[0x40];
    f32 field_40;
} Game981E0Field40Source;


void func_15073E2C(void) {
    func_1506C460(((Game981E0Field40Source *)currentActor)->field_40, 80.0f, 0.0f, 0.0f, 0x64, 0xB, 40.0f, 0.5f, 0, 0xE, 1);
}
void func_15073EA4(void) {
    func_1506C460(((Game981E0Field40Source *)currentActor)->field_40, 60.0f, 0.0f, 0.0f, 0x64, 0xC, 40.0f, 0.5f, 0, 0xE, 1);
}
void *coreNodeFind(u8 *arg0, s32 arg1, s32 arg2);

void func_15073F1C(void) {
    void *temp_v0;

    temp_v0 = coreNodeFind(currentActor, 0x3C, 0);
    if (temp_v0 != 0) {
        *(s32 *)((u8 *)temp_v0 + 0x38) = 0x960;
    }
}
void func_15073F54(void) {
}
void func_15073F5C(void) {
    currentActor[0x2CB] = (s8)commandArg;
}
void func_15073F78(void) {
    *(u8 *)((u8 *)currentActor + 0x10B) = (u8) (*(u8 *)((u8 *)currentActor + 0x10B) & ~commandArg);
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_981E0/func_15073FA0.s")
typedef struct Game981E0NestedState {
    u8 pad0[0x11A];
    s8 field_11A;
} Game981E0NestedState;

void func_15074644(void) {
    (*(Game981E0NestedState **)(currentActor + 0x31C))->field_11A = (s8)commandArg;
}
typedef struct Game981E0FlagState {
    u8 pad0[0x94];
    u8 field_94;
} Game981E0FlagState;

void func_10011FDC(s32);

void func_15074664(void) {
    Game981E0FlagState *state;

    state = *(Game981E0FlagState **)((u8 *)currentActor + 0x31C);
    if (state != 0) {
        if (commandArg == 1) {
            func_10011FDC(5);
            state = *(Game981E0FlagState **)((u8 *)currentActor + 0x31C);
        } else if (state->field_94 == 1) {
            func_10011FDC(0);
            state = *(Game981E0FlagState **)((u8 *)currentActor + 0x31C);
        }
        state->field_94 = (u8) commandArg;
    }
}
void screenTintStart(s32, s32, s32, s32, s32, s32);

void actorCmdApplyDamage(void)
{
  struct108 *camera;
  struct126 *playerData;
  struct127 *target;
  u8 pad;
  target = 0;
  if (multiplayerActive != 0)
  {
    target = (struct127 *)currentActor;
  }
  else
  {
    if (((struct127 *)currentActor)->unk13C != 0)
    {
      target = actors;
    }
  }
  if (target != 0)
  {
    ;
    if (commandArg >= ((s32) target->health))
    {
      target->health = 0;
      ((struct127 *)currentActor)->health = 0;
      if (target->interaction_state == 1)
      {
        target->immune = 0xFF;
        func_1507CD64(target, 6);
      }
    }
    else
    {
      playerData = target->playerData;
      target->health = target->health - commandArg;
      if (playerData != 0)
      {
        camera = target->camera;
        if ((camera != 0) && (playerData->aimMode != 0))
        {
          screenTintStart(0xFF, 0, 0, 0xB4, 0x14, (s32) camera->playerIndex);
        }
      }
    }
  }
}
void func_150747E4(void) {
    s32 slot = ((struct127 *)currentActor)->linkedActorSlot;
    s32 index = slot;
    if (slot != 0) {
        struct127 *linked;
        index--;
        linked = &actors[index];
        linked->unk232 = commandArg;
        linked->unk218 = 0;
    }
}
void func_15074840(void) {
    void *record;

    record = *(void **)((u8 *)currentActor + 0x31C);
    if (record != 0) {
        *(s16 *)((u8 *)record + 0x1AA) = (s16) (*(s16 *)((u8 *)record + 0x1AA) + commandArg);
    }
}
void func_15074870(void) {
    currentActor[0x24F] = (s8)commandArg;
}
void actorCmdSkipEventsOnFlag(void) {
    u8 index;
    u8 mask;
    u8 enabled;

    index = commandArg >> 0x10;
    mask = commandArg >> 8;
    enabled = commandArg & 1;
    if (((s32 *)(currentActor + 0x2E4))[index] & mask) {
        enabled ^= 1;
    }
    if (enabled != 0) {
        *(u8 *)(currentActor + 0x138) += (u8)(commandArg >> 0x18);
    }
}
extern s8 D_800CC3D7;

void func_150748F4(void) {
    D_800CC3D7 = (s8)commandArg;
}
void func_1507490C(void) {
    u8 index;
    struct127 *actor;

    index = ((struct127 *)currentActor)->unk13C - 100;
    actor = &actors[index];
    if (((struct127 *)currentActor)->unk13C != 0) {
        if (actor->unk13D >= 100) {
            actor->unk232 = commandArg;
            actor->unk218 = 0;
            actor->stunned = 0;
        }
    }
}
extern s8 playerActorCount;

void func_15074980(void) {
    f32 range;
    s32 i;
    struct127 *actor;
    struct126 *playerData;

    range = commandArg * 8;
    for (i = 0; i < playerActorCount; i++) {
        actor = &actors[i];
        if (actorDistance3D(currentActor, actor) < range) {
            playerData = actor->playerData;
            if (playerData != 0) {
                playerData->chasing = 20;
            }
        }
    }
}
void func_15074A44(void) {
    void *record;

    record = *(void **)((u8 *)currentActor + 0x31C);
    if (record != 0) {
        *(s8 *)((u8 *)record + 0x26) = (s8) commandArg;
    }
}
void func_15074A6C(void) {
    if (*(u8 *)((u8 *)currentActor + 0x13C) == 0) {
        *(u8 *)((u8 *)currentActor + 0x138) = (u8) (*(u8 *)((u8 *)currentActor + 0x138) + 1);
    }
}
extern f32 D_8009A0E8;
extern f32 D_8009A0EC;
extern f32 D_8009A0F0;
extern f32 D_8009A0F4;
extern f32 D_8009A0F8;
extern f32 D_8009A0FC;

void func_15074A94(void) {
    f32 distance;
    f32 temp_f14;
    f32 var_f2;
    f32 *new_var = &D_8009A0F4;

    distance = actorDistance3D(actors, currentActor);
    if (((struct127 *)currentActor)->unk148 < D_8009A0E8) {
        ((struct127 *)currentActor)->unk148 = ((struct127 *)currentActor)->unk154;
    }
    if (distance < 200.0f) {
        var_f2 = D_8009A0EC;
    } else {
        temp_f14 = ((struct127 *)currentActor)->unk148;
        if (D_8009A0F0 < distance) {
            var_f2 = temp_f14;
        } else {
            f32 temp_f12;
            temp_f12 = temp_f14 - *new_var;
            var_f2 = *new_var;
            var_f2 = var_f2 + (((distance - 200.0f) / D_8009A0F8) * temp_f12);
            temp_f14 = ((struct127 *)currentActor)->unk148;
        }
    }
    ((struct127 *)currentActor)->unk158 = var_f2;
    ((struct127 *)currentActor)->unk154 = ((struct127 *)currentActor)->unk158;
    ((struct127 *)currentActor)->unk15C = D_8009A0FC;
}
extern f32 D_8009A100;

void actorCmdSetAnimationTime(void) {
    eventTimelineRunning = 0;
    eventTimelineJumpTime = (f32) commandArg;
    if (commandArg == 0) {
        eventTimelineJumpTime = D_8009A100;
        *(u8 *)((u8 *)currentActor + 0x1FC) = (u8) (*(u8 *)((u8 *)currentActor + 0x1FC) | 4);
        *(s8 *)((u8 *)currentActor + 0x138) = 0;
    }
}
void func_15074BD8(s32 unusedA, s32 unusedB, s32 unusedC) {
}
void func_15074BEC(s32 unusedA, s32 unusedB, s32 unusedC) {
}
typedef struct Game981E0SightActor {
    u8 pad0[0x239];
    u8 field_239;
} Game981E0SightActor;

void func_150C04C0(void *, s32, s32, u8, u8, s32);
extern f32 D_800CC2C0;
extern f32 D_800CC2C4;
extern f32 D_800CC2C8;

void func_15074C00(s32 unusedA, Game981E0SightActor *arg1, s32 unusedB) {
    f32 sp44[3];
    u8 sp20[0x24];

    if ((arg1->field_239 & 0x7F) == 5) {
        collisionHitFromState(sp20, arg1);
        sp44[0] = D_800CC2C0;
        sp44[1] = D_800CC2C4;
        sp44[2] = D_800CC2C8;
        func_150C04C0(sp44, (s32) sp20, 0x16, 1, 0xFF, 0);
    }
}
typedef struct Game981E0BeamActor {
    u8 pad0[0x14];
    f32 field14;
    f32 field18;
    f32 field1C;
    f32 field20;
    u8 pad24[0x18];
    f32 field3C;
    u8 pad40[0x36];
    u16 field76;
    u8 pad78[0x152];
    u8 field1CA;
    u8 pad1CB[0xAD];
    u16 field278;
} Game981E0BeamActor;

typedef struct Game981E0BeamEvent {
    s32 kind;
    u8 pad4[0x1C6];
    u8 field1CA;
} Game981E0BeamEvent;

void func_151942E8(s32, s32, s32);
void func_15166118(s32, s32, s32, s32, s32, s32, s32, s32, u8, s32);
extern f32 D_8009A104;

void func_15074C80(Game981E0BeamActor *arg0, Game981E0BeamEvent *arg1, s32 arg2) {
    s32 effect;

    if (arg0->field278 == 0x11) {
        func_151942E8((s32)arg0, (s32)arg1, arg2);
    }
    if ((arg0->field278 == 2) || (arg0->field278 == 0x12) || (arg0->field278 == 3) || (arg0->field278 == 6)) {
        if (arg1->field1CA == 0) {
            if (arg0->field278 == 2) {
                effect = 0x2A;
            } else if (arg0->field278 == 0x12) {
                effect = 0x2F;
            } else if (arg0->field278 == 3) {
                effect = 0x39;
            } else {
                effect = 0x51;
            }
            func_150335C8(arg0, arg1, effect, 0xC, 1, 0);
        }
        arg0->field1CA = 0;
    }
    if (arg1->kind == 0x19) {
        func_15166118((s32)(256.0f - (func_150484A0(arg0->field20, arg0->field3C) * D_8009A104)), 0xC0 - ((s32)arg0->field76 >> 8), (s32)arg0->field14, (s32)arg0->field18, (s32)arg0->field1C, 0x10, 0x14, 0, 0xFF, 0);
    }
}
void func_15074DEC(u8 *arg0, s32 unusedA, s32 unusedB) {
    *(s32 *)(arg0 + 0x2E8) = 1;
}
void func_1516FE1C(s32, s32, u8, s32);
void *func_1518D1C0(void *, s16, s16, u8, u8, s32, void *);
extern u8 D_80099C1C;

void func_15074E04(s32 unusedA, void *arg1, s32 unusedB) {
    func_1516FE1C((struct127 *)arg1 - actors, 0xB4, 0xFF, 0);
    func_1518D1C0(arg1, 0xB, 0, 1, 0xFF, 0, &D_80099C1C);
}

typedef struct Game981E0EventObject {
    s32 kind;
    u8 pad4[0x121];
    u8 field125;
} Game981E0EventObject;

void func_15194794();

void func_15074E80(Game981E0EventObject *arg0, Game981E0EventObject *arg1, s32 unused) {
    s8 sp1F = 0;

    func_15194794(arg0, arg1, &sp1F);
    if (arg1->kind == 1) {
        arg0->field125 = 0xFF;
        arg1->field125 = 0xC8;
        commandArg = 0x60000;
        func_15072740();
    }
}

void func_15074EE8(u8 *arg0, u8 *arg1, s32 unused) {
    if (*(s32 *)arg1 == 1) {
        arg0[0x125] = 0xFF;
        arg1[0x125] = 0xC8;
        commandArg = 0x70000;
        func_15072740();
    }
}
void func_15074F30(u8 *arg0, u8 *arg1, s32 unused) {
    arg0[0x232] = arg1[0x109];
    *(s32 *)(arg0 + 0x218) = 0;
}
/* Call context: yawFromXZDelta: unique active project prototype */
/* Call context: func_15194408: unique active project prototype */
void func_15194408(s32, s32);
extern f32 D_8009A108;
extern f32 D_8009A10C;
extern f32 D_8009A110;
void func_15074F48(void *arg0, void *arg1, s32 unused) {
    f32 temp_fa0;
    f32 temp_fa1;

    temp_fa0 = D_8009A108 - *(f32 *)((u8 *)arg0 + 0x14);
    temp_fa1 = *(f32 *)((u8 *)arg0 + 0x1C) - D_8009A10C;
    *(s16 *)((u8 *)arg1 + 0x76) = yawFromXZDelta(temp_fa0, temp_fa1, 0);
    *(f32 *)((u8 *)arg1 + 0x3C) = (f32) (sqrtf((temp_fa0 * temp_fa0) + (temp_fa1 * temp_fa1)) * D_8009A110);
    func_15194408((s32) arg0, (s32) arg1);
}
/* Call context: func_15072740: unique active project prototype */
/* Call context: func_151942B0: unique active project prototype */
void func_151942B0(s32, s32, s32);

void func_15074FD4(void *arg0, void *arg1, s32 arg2) {
    if (*(s32 *)((u8 *)arg1) == 1) {
        *(u8 *)((u8 *)arg0 + 0x125) = 0xFF;
        *(u8 *)((u8 *)arg1 + 0x125) = 0xC8;
        commandArg = 0x60000;
        if (*(u8 *)((u8 *)arg0 + 4) == 0x8E) {
            commandArg = 0x140000;
        }
        func_15072740();
    }
    func_151942B0((s32) arg0, (s32) arg1, arg2);
}
void func_15075050(void *arg0, s32 unusedA, s32 unusedB) {
    *(f32 *)((u8 *)arg0 + 0xB8) = 5.0f;
    if (*(f32 *)((u8 *)arg0 + 0x3C) > 0.0f) {
        *(f32 *)((u8 *)arg0 + 0xB8) = -5.0f;
    }
    *(f32 *)((u8 *)arg0 + 0x24) = 5.0f;
    *(f32 *)((u8 *)arg0 + 0x20) = 12.0f;
}
void func_150750A4(f32 *arg0, s32 unusedA, s32 unusedB) {
    arg0[9] = 5.0f;
}
/* Call context: func_15145A50: unique active project prototype */
void func_15145A50(u8 *);

void func_150750C4(Game981E0EventObject *arg0, Game981E0EventObject *arg1, s8 *arg2) {
    if ((arg1->pad4[0] == 0x88) && ((s32) arg0->pad4[0x103] < 0x37)) {
        *(u8 *)((u8 *)arg0 + 0x138) = (u8) (*(u8 *)((u8 *)arg0 + 0x138) + 3);
    }
    func_15194794(arg0, arg1, arg2);
    if (arg1->pad4[0] != 0x53) {
        func_15145A50((u8 *) arg1);
        *(s8 *)((u8 *)arg1 + 0x1CA) = 0;
        func_1507CD64(arg1, 8);
        *arg2 = 0x27;
    }
}
extern u8 D_800CC2D4;
extern u8 D_800CC335;
extern s32 D_800CC5FC;

s32 *findFirstActiveOwnedActor(s32 owner) {
    struct127 *p;
    s32 i;

    p = actors;
    for (i = 0; i < 26; i++, p++) {
        if ((p->interaction_state != 0) && (p->id != 0xFF) && (p->linkedActorSlot == ((struct127 *)owner - actors) + 1)) {
            return (s32 *)p;
        }
    }
    return NULL;
}

/* Callback table at 0x80086388 (87 entries), indexed through D_800863FC (entry 29). */
void func_15155F3C(void);

Game6AD30Callback *actorCommandHandlers[87] = {
    (Game6AD30Callback *)func_1506B3B8,
    func_1506B50C,
    func_1506B520,
    func_15071ED4,
    func_15071F14,
    func_1506B740,
    func_1506B82C,
    func_1506B7F4,
    actorCmdDestroySelf,
    func_15072968,
    func_150729D0,
    actorCmdStartFollowUpAnimation,
    func_15072A14,
    func_1506B860,
    func_1506B88C,
    func_1506B8B4,
    func_1506B91C,
    func_1506B984,
    func_15073C28,
    func_15073C48,
    func_1506B944,
    func_1506B8F4,
    func_15073F54,
    func_1506B9AC,
    func_1506B9C0,
    func_15072A40,
    func_15072A7C,
    func_15072940,
    func_1506D898,
    actorCmdNop,
    actorCmdSetYVelocity,
    func_1506BCC8,
    actorCmdSetGravity,
    actorCmdClearDisableRun,
    actorCmdSetTargetSpeed,
    actorCmdSetDisableRun,
    func_1506BEDC,
    func_1506BF1C,
    actorCmdPlaySound,
    func_1506C32C,
    func_1506CE6C,
    (Game6AD30Callback *)func_1506D584,
    func_1506D570,
    func_1506EF5C,
    actorCmdNop,
    func_1506D4EC,
    func_1506EFB4,
    func_1506D4F4,
    func_1506D538,
    func_15074870,
    actorCmdNop,
    func_1506D74C,
    actorCmdSetGravityScaled,
    func_1507490C,
    func_1506EBC0,
    func_1506D934,
    actorCmdNop,
    func_15155F3C,
    actorCmdSetOwnedActorFlags,
    func_150748F4,
    actorCmdSetImmune,
    func_1506DA94,
    func_15074980,
    actorCmdSetScriptOperand,
    func_15074A44,
    actorCmdSetXZVelocity,
    func_1506DCC0,
    func_1506DB84,
    func_1506DBA0,
    func_1506DC10,
    func_1506DBD4,
    actorCmdSetHeightFromScale,
    func_1506DCA4,
    actorCmdSetHealth,
    func_1506DCF8,
    func_15074A6C,
    func_15074A94,
    func_1506DD00,
    func_1506DD6C,
    func_1506DDB8,
    func_1506DDC0,
    func_1506DE04,
    func_1506E5FC,
    func_1506EA98,
    func_1506EA18,
    func_1506E73C,
    actorCmdSetAnimationTime,
};
