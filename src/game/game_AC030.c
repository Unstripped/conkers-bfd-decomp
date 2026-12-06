#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_AC030.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_resource_helper_groups.md
 *
 * Every function of this unit is matched C.
 */

extern s32 currentLevel;
extern struct127 *currentActor;
extern u8 currentActorIndex;

void idleCandidatesAdd(u8 *candidates, s32 *count, u8 sequence) {
    s32 length;
    u8 *slot;

    length = *count;
    if ((length + 1) < 0x28) {
        slot = candidates + length;
        *slot = sequence;
        *count += 1;
    }
}
void func_10023A10(void *, void *, s32);
extern void *idleGroupSequences[];
extern u8 idleGroupSequenceCounts[];

void idleCandidatesAddGroup(u8 *candidates, s32 *count, s32 group) {
    struct { s32 count; void *source; } copy; // FAKE: struct local keeps both values in frame memory; two plain locals change the register allocation

    copy.source = idleGroupSequences[group];
    copy.count = idleGroupSequenceCounts[group];
    if ((*count + copy.count) < 0x28) {
        func_10023A10(copy.source, (void *)(*count + candidates), (s32) copy.count);
        *count += copy.count;
    }
}
s32 idleFilterCandidates(u8 *candidates, s32 candidate_count, u8 *output,
                   s32 *output_count, u8 *history) {
    s32 result;
    s32 i;
    s32 j;
    s32 duplicate;
    s32 recent_count;
    u8 recent_matches[5];
    s32 pick_count;

    result = 0;
    *output_count = 0;
    i = 0;
    if (candidate_count > 0) {
        do {
            duplicate = 0;
            for (j = 0; j < *output_count; j++) {
                if (output[j] == candidates[i]) {
                    duplicate = 1;
                    break;
                }
            }
            if (duplicate == 0) {
                for (j = 0; j != 5; j++) {
                    if (history[j] == candidates[i]) {
                        duplicate = 1;
                        break;
                    }
                }
                if (duplicate == 0) {
                    output[*output_count] = candidates[i];
                    *output_count += 1;
                }
            }
            i++;
        } while (i != candidate_count);
    }
    recent_count = 0;
    if (*output_count == 0) {
        for (i = 0; i < 5; i++) {
            if (history[i] != 0) {
                j = 0;
                if (candidate_count > 0) {
                    do {
                        if (history[i] == candidates[j]) {
                            recent_matches[recent_count] = history[i];
                            recent_count++;
                            break;
                        }
                        j++;
                    } while (j != candidate_count);
                }
            }
        }
        if (recent_count == 0) {
            output[0] = 0;
            *output_count = 1;
        } else {
            pick_count = recent_count >> 1;
            if (pick_count == 0) {
                pick_count = 1;
            }
            while (pick_count != 0) {
                recent_count--;
                output[*output_count] = recent_matches[recent_count];
                *output_count += 1;
                pick_count--;
            }
            result = 1;
        }
    }
    return result;
}
void idleHistoryPush(u8, u8 *);

void func_1507EE58(u8 sequence, u8 *history) {
    idleHistoryPush(sequence, history);
    if (sequence == 0x11) {
        idleHistoryPush(0x12, history);
    } else if (sequence == 0x12) {
        idleHistoryPush(0x11, history);
    }
}
void idleHistoryPush(u8 sequence, u8 *history) {
    s32 index;

    for (index = 4; index != 0; index--) {
        history[index] = history[index - 1];
    }
    history[0] = sequence;
}

void idleAdvancePhase(void) {
    ActorIdleAnimation *state;
    s32 phase;

    state = &currentActor->playerData->animation;
    phase = state->idlePhase;
    if (phase == 0) {
        state->idlePhase = 1;
        state->idlePickCount = 0;
        return;
    }
    if (phase == 1) {
        randomU32();
        if ((s32) state->idlePickCount >= 3) {
            state->idlePhase = 2;
            state->idlePickCount = 0;
            return;
        }
    } else {
        if ((s32) state->idlePickCount >= ((s32)(randomU32() & 3) + 8)) {
            state->idlePhase = 1;
            state->idlePickCount = 0U;
        }
    }
}
void func_1507EFA0(s32 sequence, u8 *history) {
    s32 i;

    for (i = 4; i >= 0; i--) {
        if (sequence == history[i]) {
            history[i] = 0;
            return;
        }
    }
}
void *coreNodeFind(void *, s32, s32);
u8 func_1515942C(void *, s16, s16, s16, s16, s16);
s32 func_1507FFD8(struct127 *);
s32 idleRollDelay(s32);
void func_1507FF94(struct127 *);
extern u8 D_800D18C0;
extern u8 actors[];

void idlePickSequence(void) {
    ActorIdleAnimation *state;
    u8 candidates[40];
    u8 output[40];
    s32 count;
    s32 output_count;
    s32 index;
    u32 random;
    s32 choice;
    s32 found;
    s32 sequence;

    state = &currentActor->playerData->animation;
    count = 0;
    if (*((u8 *)currentActor + 0x13A) != 0) {
        if (*((u8 *)currentActor + 0x139) < 0x21) {
            idleCandidatesAdd(candidates, &count, *((u8 *)currentActor + 0x139));
        }
    } else if (D_800D18C0 & 2) {
        idleCandidatesAdd(candidates, &count, 3);
        D_800D18C0 = 0;
    } else if (currentActor->playerData->animation.delay != 0 && // ORIG: reloads playerData (lw v0,0x31C(a0)) at 0x1507F03C and reads delay as lh 0x66(v0) at 0x1507F058, not via state (sp+0x94)
               currentActor->playerData->playerMode == 0) {
        if (state->timer >= 0x79) {
            currentActor->playerData->animation.delay = 0; // ORIG: stores delay as sh zero,0x66(v0) through playerData at 0x1507F088, before state is reloaded from sp+0x94 at 0x1507F08C
            state->timer = 0;
            state->idlePhase = 0;
            sequence = 0xC;
            func_1507FF94(currentActor);
        } else {
            sequence = 0xB;
        }
        idleCandidatesAdd(candidates, &count, sequence);
    } else if (currentActor->health < 2) {
        idleCandidatesAdd(candidates, &count, 0);
    } else if (func_1515942C(actors + currentActorIndex * 0x32C, 0, 0, -1, -1, -1) != 0) {
        idleCandidatesAdd(candidates, &count, 0);
    } else if (state->timer >= idleRollDelay(state->idlePhase)) {
        idleAdvancePhase();
        choice = -1;
        if (currentActor->unk2F8 & 0x200) {
            choice = 2;
        } else if (currentActor->playerData->playerMode == 9) {
            choice = 5;
        } else if (currentActor->playerData->playerMode == 0x23) {
            choice = 9;
        } else if (currentActor->playerData->playerMode == 0x16) {
            choice = 0xA;
        } else if (coreNodeFind(currentActor, 0x17, 0) != NULL) {
            choice = 6;
        } else if (currentLevel == 0x31) {
            if (D_800D18C0 & 4) {
                choice = 8;
            } else {
                choice = 7;
            }
        } else if (currentActor->id == MODEL_CONKER_BLACK_OUTFIT || currentLevel == 0x10 ||
                   currentLevel == 0x1B || currentLevel == 0x1E || currentLevel == 0x26 ||
                   currentLevel == 0x2F || currentLevel == 0xE || currentLevel == 0x28 ||
                   currentLevel == 0x23 || currentLevel == 0x1C || currentLevel == 0x36 ||
                   currentLevel == 0x3A) {
            choice = 2;
        } else if (D_800D18C0 != 0) {
            if (D_800D18C0 & 1) {
                choice = 4;
            }
            D_800D18C0 = 0;
        }
        if (choice != -1) {
            count = 0;
            idleCandidatesAddGroup(candidates, &count, choice);
        } else if (state->idlePhase == 1) {
            idleCandidatesAddGroup(candidates, &count, 0);
        } else {
            idleCandidatesAddGroup(candidates, &count, 1);
            if (state->idlePhase == 2 && state->idlePickCount >= 4 && func_1507FFD8(currentActor) != 0) {
                idleCandidatesAddGroup(candidates, &count, 3);
            }
        }
    } else {
        idleCandidatesAdd(candidates, &count, 0);
    }
    found = idleFilterCandidates(candidates, count, output, &output_count, state->history);
    if (output_count >= 2) {
        random = randomU32();
        index = random % output_count;
    } else {
        index = 0;
    }
    state->sequence = output[index];
    state->frame = 0;
    state->idlePickCount++;
    if (state->idlePhase != 0) {
        state->timer = 0;
    }
    if (found) {
        func_1507EFA0(state->sequence, state->history);
    }
    func_1507EE58(state->sequence, state->history);
}

extern u8 *idleSequenceFrames[];

s32 idleAdvanceFrame(void) {
    ActorIdleAnimation *animation;
    u8 sequence;
    s32 next;

    animation = &currentActor->playerData->animation;
    sequence = animation->sequence;
    if (sequence == 0) {
        return 1;
    }
    animation->frame++;
    next = idleSequenceFrames[sequence][animation->frame];
    if (next == 0) {
        animation->sequence = 0;
        animation->frame = 0;
        return 1;
    }
    return 0;
}
s32 idleRollDelay(s32 phase) {
    u32 random;
    s32 base;
    u32 range;

    if (phase == 0) {
        base = 0xB4;
        range = 0x3C;
    } else {
        if (currentLevel == 0x31) {
            return 0;
        }
        base = 0;
        if (phase == 1) {
            base = 0x3C;
            range = 0x3C;
        } else {
            range = 0x1E;
        }
    }
    random = randomU32(range);
    return (random % range) + base;
}
void actorStartAnimation(struct127 *, u16, f32, f32, f32, f32, s32);
extern u8 D_800B85A4[];

void func_1507F54C(struct127 *actor) {
    s32 animation;
    s32 index;

    index = actor->unk13C;
    if (index >= 0x64) {
        switch (D_800B85A4[index * 0x32C]) {
        default:
            animation = 0xD8;
            break;
        case 0x57:
            animation = 0x115;
            break;
        case 0x8C:
            animation = 0x1A5;
            break;
        case 0xA8:
        case 0xA9:
            animation = 0x1AF;
            break;
        case 0x89:
        case 0xBA:
            animation = 0x1FA;
            break;
        }
        actorStartAnimation(actor, animation, 1.0f, 4.0f,
                      0.0f, 0.0f, 0);
        return;
    }
    actorStartAnimation(actor, 0xF, 1.0f, 3.0f, 0.0f, 0.0f, 0);
}
typedef struct GameFC2CFrame { u16 anim; u8 speed; u8 blend; u8 next; u8 pad5; u8 flags; u8 pad7; } GameFC2CFrame;
extern GameFC2CFrame idleFrameRecords[];
extern u8 cutsceneState;
extern s8 playerActorCount;
extern u8 multiplayerActive;
void func_1507CD64(void *, s32);

void idleUpdate(void) {
    u8 sequence;
    u8 frame;
    GameFC2CFrame *entry;
    ActorIdleAnimation *state;
    s32 anim;
    f32 speed;
    f32 blend;

    speed = 1.0f;
    blend = 4.0f;
    if (cutsceneState == 1) {
        return;
    }
    if (currentActor->unk5 == 4) {
        return;
    }
    if (currentActorIndex >= playerActorCount) {
        return;
    }
    state = &currentActor->playerData->animation;
    state->mode = 1;
    if (currentActor->unk2F8 & 0x20) {
        return;
    }
    if (currentActor->playerData->deathState != 0) {
        return;
    }
    if (state->holdUpdates > 0) {
        state->holdUpdates--;
        state->timer = 0;
        return;
    }
    if (currentActor->health == 0) {
        func_1507CD64(currentActor, 0);
        return;
    }
    if (currentActor->disable_run >= 0xFA) {
        currentActor->disable_run = 0;
    }
    if (currentActor->disable_jump == 0xFF) {
        currentActor->disable_jump = 0;
    }
    currentActor->unk83 = 0;
    currentActor->unkAA = 0;
    currentActor->movingAngle = currentActor->unk7A;
    currentActor->unk100 &= 0xFE;
    currentActor->unk2F8 &= 0xFFF8;
    currentActor->unk2F8 |= 0; // ORIG: reloads and stores +0x2F8 unchanged (lhu/sh, no or) at 0x1507F77C
    if (((u8 *)currentActor->playerData)[0x17] != 0) {
        s32 idle;

        idle = 0x4F;
        if (randomU32() & 3) {
            idle = 0x4D;
        }
        actorStartAnimation(currentActor, idle, speed, blend, 0.0f, 0.0f, 0);
        return;
    }
    anim = -1;
    switch (currentActor->playerData->playerMode) {
    case 2:
    case 19:
        anim = 0x3E;
        break;
    case 56:
        anim = 0x1DF;
        break;
    case 57:
        anim = 0x1EA;
        break;
    case 55:
        anim = 0x1F3;
        break;
    case 59:
        anim = 0x221;
        break;
    case 38:
        anim = 0x177;
        break;
    case 58:
        anim = 0x1FA;
        break;
    case 37:
        anim = 0xD8;
        break;
    case 45:
    case 46:
        anim = 0x1AF;
        break;
    case 21:
        anim = 0xE2;
        break;
    case 12:
        anim = 0xBD;
        break;
    case 20:
    case 63:
        anim = 0xF9;
        break;
    case 34:
        anim = 0x15A;
        break;
    case 33:
        anim = 0x122;
        break;
    case 25:
    case 64:
        anim = 0x10F;
        break;
    case 18:
        anim = 0x10A;
        break;
    case 24:
    case 65:
        anim = 0xC5;
        break;
    case 36:
        anim = 0x153;
        break;
    }
    if (((u8 *)currentActor->playerData)[0x1B2] != 0 && currentActor->playerData->playerMode == 0x16) {
        anim = 0x2C5;
    }
    if (currentActor->playerData->unk4E == 2) {
        anim = 5;
    }
    if (*(s16 *)((u8 *)currentActor->playerData + 8) != 0) {
        blend = 8.0f;
        speed = 1.5f;
        anim = 0xAB;
    }
    if (((u8 *)currentActor->playerData)[0x1A] != 0) {
        anim = 0x63;
        blend = 8.0f;
    }
    if (*(u16 *)((u8 *)currentActor->playerData + 0x32) & 2) {
        anim = 0x6B;
        blend = 8.0f;
    } else if (*(u16 *)((u8 *)currentActor->playerData + 0x32) & 1) {
        anim = 0xAF;
        blend = 8.0f;
    }
    if (anim != -1) {
        actorStartAnimation(currentActor, anim, speed, blend, 0.0f, 0.0f, 0);
        return;
    }
    if (currentActor->unk13C >= 0x64) {
        func_1507F54C(currentActor);
        return;
    }
    if (multiplayerActive != 0 && currentActor->playerData->playerMode != 0x23 && currentActor->playerData->playerMode != 0x16 && currentActor->playerData->playerMode != 9) {
        actorStartAnimation(currentActor, 0xF, 1.0f, 3.0f, 0.0f, 0.0f, 0);
        return;
    }
    if (idleAdvanceFrame() != 0) {
        if (currentActor->playerData->unk198 != 0 && state->sequence == 0) {
            switch (currentActor->playerData->playerMode) {
            case 3:
                anim = 0x2C;
                break;
            case 0x16:
                anim = 0xBD;
                break;
            case 9:
                anim = 0x7F;
                break;
            case 0x23:
                anim = 0x165;
                break;
            default:
                func_1507F54C(currentActor);
                return;
            }
            if (anim != -1) { // ORIG: compares anim with -1 after the switch (li at,-1; beq v0,at) at 0x1507FA7C/0x1507FA80
                actorStartAnimation(currentActor, anim, 1.0f, 4.0f, 0.0f, 0.0f, 0);
                return;
            }
        }
        idlePickSequence();
    }
    sequence = state->sequence;
    frame = state->frame;
    entry = &idleFrameRecords[idleSequenceFrames[sequence][frame]];
    if (idleSequenceFrames[sequence][frame] == 0) {
        s32 fallback_entry;

        fallback_entry = -1;
        switch (currentActor->playerData->playerMode) {
        case 9:
            fallback_entry = 0x3A;
            break;
        case 0x23:
            fallback_entry = 0x42;
            break;
        case 0x16:
            fallback_entry = 0x44;
            break;
        default:
            if (currentActor->health == 1) {
                fallback_entry = 0xE;
            } else if (((u8 *)currentActor->playerData)[0x1A] != 0) {
                fallback_entry = 0x25;
            }
            break;
        }
        if (fallback_entry != -1) {
            entry = &idleFrameRecords[fallback_entry];
        }
    }
    actorStartAnimation(currentActor, entry->anim, (u32)entry->speed * 0.01f, (u32)entry->blend * 0.1f, 0.0f, 0.0f, 0);
    state->holdUpdates = entry->next;
    state->mode = 1;
}
extern s32 D_800418B0[][16];
extern u8 D_800419A0;
extern s32 idleFrameSoundIndex;
void func_1000E7A0(u32, s32);
void func_1000E8C4(s32);
void func_1000D96C(s32, s32, s32);
void func_1000DE1C(s32, s32);
void func_100109D0(s32);

void idleApplyFrameFlags(struct127 *actor) {
    GameFC2CFrame *frame;
    u8 sequence_id;
    s32 flags;
    s32 applied_flags;
    ActorIdleAnimation *state;
    s32 frame_index;
    f32 fade;
    struct197 *light;
    s32 changed;

    state = &actor->playerData->animation;
    if (state->sequence != 0) {
        sequence_id = state->sequence;
        frame_index = state->frame;
        frame = &idleFrameRecords[idleSequenceFrames[sequence_id][frame_index]];
        flags = frame->flags;
    } else {
        flags = 0;
    }
    if (flags & 0x10) {
        fade = D_800418B0[D_800419A0][0];
        if (fade >= 0.0f) {
            light = actor->unk2D0;
            light->unk8 = light->unk18 * (32768.0f - fade) / 32768.0f;
        }
    }
    applied_flags = state->appliedFlags;
    if (flags != applied_flags) {
        changed = flags ^ applied_flags;
        if ((changed & flags & 1) == 1) {
            actor->unk2F8 |= 1;
        } else if ((changed & applied_flags & 1) == 1) {
            actor->unk2F8 &= 0xFFFE;
        }
        if ((changed & flags & 2) == 2) {
            func_1000E7A0(1, 0);
        } else if ((changed & applied_flags & 2) == 2) {
            func_1000E8C4(1);
        }
        if ((changed & flags & 4) == 4) {
            if (idleFrameSoundIndex == 0) {
                idleFrameSoundIndex = 0x15;
            } else if (idleFrameSoundIndex++ == 0x17) {
                idleFrameSoundIndex = 0x15;
            }
            func_1000D96C(idleFrameSoundIndex, 0, 0);
        } else if ((changed & applied_flags & 4) == 4) {
            func_1000DE1C(idleFrameSoundIndex, 0);
        }
        if ((changed & flags & 8) != 8 && (changed & applied_flags & 8) == 8) {
            func_100109D0((s32)actor);
        }
        state->appliedFlags = flags;
    }
}

extern s32 frameTicks;

void idleTick(struct127 *actor) {
    ActorIdleAnimation *anim;
    u8 forcedSequenceTimer;
    u16 timer;
    s16 delay;
    s32 limit;

    if ((actor->playerData == NULL) || (actor->playerIndex == 0xFF)) {
        return;
    }
    forcedSequenceTimer = *((u8 *)actor + 0x13A);
    anim = &actor->playerData->animation;
    if (forcedSequenceTimer != 0) {
        *((u8 *)actor + 0x13A) = forcedSequenceTimer - 1;
    }
    if ((anim->mode == 1) && (cutsceneState != 1)) {
        limit = 0xFFFF - frameTicks;
        timer = anim->timer;
        if (timer < limit) {
            anim->timer = timer + frameTicks;
        }
    } else {
        anim->timer = 0;
        anim->sequence = 0;
        anim->frame = 0;
        anim->idlePhase = 0;
        anim->idlePickCount = 0;
    }
    delay = actor->playerData->animation.delay; // ORIG: reloads playerData after the anim stores (lw a1,0x31C(a2) at 0x1507FF20/0x1507FF38) and reads lh 0x66(a1) at 0x1507FF3C
    if (delay != 0) {
        if (frameTicks < delay) {
            actor->playerData->animation.delay = delay - frameTicks; // ORIG: stores sh t2,0x66(a1) through the reloaded playerData at 0x1507FF64, not via anim
        } else {
            func_1507FF94(actor);
            actor->playerData->animation.delay = 0; // ORIG: reloads playerData after the call (lw t3,0x31C(a2)) at 0x1507FF74 and stores sh zero,0x66(t3) at 0x1507FF78
        }
    }
    idleApplyFrameFlags(actor);
}
void func_15191B8C(void *, u8);

void func_1507FF94(struct127 *actor) {
    struct {
        void *object;
        u8 kind;
    } descriptor;

    descriptor.object = actor;
    descriptor.kind = actor->unique_id;
    func_15191B8C((u8 *)(s32)&descriptor, 0xD); // FAKE: pointer to int round trip steers the argument setup; the plain address fails fdiff
    func_151494E0((s32 *)(s32)&descriptor, 0xD); // FAKE: pointer to int round trip steers the argument setup; the plain address fails fdiff
}
typedef struct GameAC030Target {
    u8 pad0[8];
    struct GameAC030Target *next;
    u8 padC[0x8C];
    f32 position[3];
} GameAC030Target;

typedef struct GameAC030TargetGroups {
    s32 entries[3];
} GameAC030TargetGroups;

s32 scenePointFindAtPoint(s32, s32, s32, s32, s32);
s32 actorJointPointWithinAngle(s32, s32, s32, f32, f32, f32, f32 *, f32, s32, s32);
extern GameAC030TargetGroups D_80086C50;
extern GameAC030Target *effectListHeads[];

s32 func_1507FFD8(struct127 *actor) {
    s32 found;
    f32 z;
    f32 max_distance_squared;
    GameAC030TargetGroups groups;
    f32 x;
    f32 y;
    f32 dx;
    f32 dy;
    f32 output[3];
    f32 squared;
    s32 i;
    s32 list_id;
    GameAC030Target *target;

    found = scenePointFindAtPoint(4, 5, (s32)actor->x_position,
                          (s32)actor->y_position,
                          (s32)actor->z_position);
    if (found == 0) {
        found = scenePointFindAtPoint(4, 11, (s32)actor->x_position,
                              (s32)actor->y_position,
                              (s32)actor->z_position);
    }
    if (found != 0) {
        groups = D_80086C50;
        max_distance_squared = 1000000.0f;
        for (i = 0; i < 3; i++) {
            list_id = groups.entries[i];
            target = effectListHeads[list_id];
            if (target != 0) {
                do {
                    x = target->position[0];
                    y = target->position[1];
                    z = target->position[2];
                    dx = x - actor->x_position;
                    dy = y - actor->y_position;
                    squared = dx * dx + dy * dy;
                    squared += (z - actor->z_position) *
                               (z - actor->z_position);
                    if (squared < max_distance_squared &&
                        actorJointPointWithinAngle(((u8 *)actor - actors) / 812, 0, 0, x, y, z,
                                      output, 90.0f, 0, 0) != 0) {
                        return 1;
                    }
                    target = target->next;
                } while (target != 0);
            }
        }
    }
    return 0;
}
