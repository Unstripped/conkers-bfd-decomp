#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_AC030.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_resource_helper_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_1507EFD0
 * - func_1507F640
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

extern s32 currentLevel;

void func_1507EB80(u8 *arg0, s32 *arg1, u8 arg2) {
    s32 temp_v0;
    u8 *temp_v1;

    temp_v0 = *arg1;
    if ((temp_v0 + 1) < 0x28) {
        temp_v1 = arg0 + temp_v0;
        *temp_v1 = arg2;
        *arg1 += 1;
    }
}
void func_10023A10(void *, void *, s32);
extern void *D_80086C24[];
extern u8 D_8009BBF0[];

void func_1507EBB8(u8 *arg0, s32 *arg1, s32 arg2) {
    struct { s32 count; void *source; } copy;

    copy.source = D_80086C24[arg2];
    copy.count = D_8009BBF0[arg2];
    if ((*arg1 + copy.count) < 0x28) {
        func_10023A10(copy.source, (void *)(*arg1 + arg0), (s32) copy.count);
        *arg1 += copy.count;
    }
}
s32 func_1507EC38(u8 *candidates, s32 candidate_count, u8 *output,
                   s32 *output_count, u8 *history) {
    s32 result;
    s32 i;
    s32 j;
    s32 duplicate;
    s32 scratch_count;
    u8 scratch[5];
    s32 take;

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
    scratch_count = 0;
    if (*output_count == 0) {
        for (i = 0; i < 5; i++) {
            if (history[i] != 0) {
                j = 0;
                if (candidate_count > 0) {
                    do {
                        if (history[i] == candidates[j]) {
                            scratch[scratch_count] = history[i];
                            scratch_count++;
                            break;
                        }
                        j++;
                    } while (j != candidate_count);
                }
            }
        }
        if (scratch_count == 0) {
            output[0] = 0;
            *output_count = 1;
        } else {
            take = scratch_count >> 1;
            if (take == 0) {
                take = 1;
            }
            while (take != 0) {
                scratch_count--;
                output[*output_count] = scratch[scratch_count];
                *output_count += 1;
                take--;
            }
            result = 1;
        }
    }
    return result;
}
void func_1507EEB8(u8, u8 *);

void func_1507EE58(u8 arg0, u8 *arg1) {
    func_1507EEB8(arg0, arg1);
    if (arg0 == 0x11) {
        func_1507EEB8(0x12, arg1);
    } else if (arg0 == 0x12) {
        func_1507EEB8(0x11, arg1);
    }
}
void func_1507EEB8(u8 arg0, u8 *arg1) {
    s32 index;

    for (index = 4; index != 0; index--) {
        arg1[index] = arg1[index - 1];
    }
    arg1[0] = arg0;
}
extern void *currentActor;

void func_1507EEF4(void) {
    u8 *temp_v1;
    s32 temp_v0;

    temp_v1 = (void *)(*(void **)((u8 *)currentActor + 0x31C));
    temp_v0 = *(u8 *)((u8 *)temp_v1 + 0x64);
    temp_v1 += 0x58;
    if (temp_v0 == 0) {
        *(s8 *)((u8 *)temp_v1 + 0xC) = 1;
        *(u8 *)((u8 *)temp_v1 + 0xD) = 0;
        return;
    }
    if (temp_v0 == 1) {
        func_150ADA20();
        if ((s32) *(u8 *)((u8 *)temp_v1 + 0xD) >= 3) {
            *(s8 *)((u8 *)temp_v1 + 0xC) = 2;
            *(u8 *)((u8 *)temp_v1 + 0xD) = 0;
            return;
        }
    } else {
        if ((s32) *(u8 *)((u8 *)temp_v1 + 0xD) >= ((s32)(func_150ADA20() & 3) + 8)) {
            *(s8 *)((u8 *)temp_v1 + 0xC) = 1;
            *(u8 *)((u8 *)temp_v1 + 0xD) = 0U;
        }
    }
}
void func_1507EFA0(s32 arg0, u8 *arg1) {
    s32 i;

    for (i = 4; i >= 0; i--) {
        if (arg0 == arg1[i]) {
            arg1[i] = 0;
            return;
        }
    }
}
void *func_1503195C(void *, s32, s32);
u8 func_1515942C(void *, s16, s16, s16, s16, s16);
s32 func_1507FFD8(void *);
s32 func_1507F4C0(s32);
void func_1507FF94(void *);
extern u8 currentActorIndex;
extern u8 D_800D18C0;
extern u8 actors[];

void func_1507EFD0(void) {
    u8 *state;
    u8 candidates[40];
    u8 output[40];
    s32 count;
    s32 output_count;
    s32 index;
    u32 random;
    s32 choice;
    s32 found;
    s32 id;

    state = (u8 *)*(void **)((u8 *)currentActor + 0x31C) + 0x58;
    count = 0;
    if (*((u8 *)currentActor + 0x13A) != 0) {
        if (*((u8 *)currentActor + 0x139) < 0x21) {
            func_1507EB80(candidates, &count, *((u8 *)currentActor + 0x139));
        }
    } else if (D_800D18C0 & 2) {
        func_1507EB80(candidates, &count, 3);
        D_800D18C0 = 0;
    } else if (*(s16 *)(*(u8 **)((u8 *)currentActor + 0x31C) + 0x66) != 0 &&
               *(*(u8 **)((u8 *)currentActor + 0x31C) + 0x78) == 0) {
        if (*(u16 *)(state + 2) >= 0x79) {
            *(s16 *)(*(u8 **)((u8 *)currentActor + 0x31C) + 0x66) = 0;
            *(u16 *)(state + 2) = 0;
            state[0xC] = 0;
            id = 0xC;
            func_1507FF94(currentActor);
        } else {
            id = 0xB;
        }
        func_1507EB80(candidates, &count, id);
    } else if (*((u8 *)currentActor + 0x1CA) < 2) {
        func_1507EB80(candidates, &count, 0);
    } else if (func_1515942C(actors + currentActorIndex * 0x32C, 0, 0, -1, -1, -1) != 0) {
        func_1507EB80(candidates, &count, 0);
    } else if (*(u16 *)(state + 2) >= func_1507F4C0(state[0xC])) {
        func_1507EEF4();
        choice = -1;
        if (*(u16 *)((u8 *)currentActor + 0x2F8) & 0x200) {
            choice = 2;
        } else if (*(*(u8 **)((u8 *)currentActor + 0x31C) + 0x78) == 9) {
            choice = 5;
        } else if (*(*(u8 **)((u8 *)currentActor + 0x31C) + 0x78) == 0x23) {
            choice = 9;
        } else if (*(*(u8 **)((u8 *)currentActor + 0x31C) + 0x78) == 0x16) {
            choice = 0xA;
        } else if (func_1503195C(currentActor, 0x17, 0) != NULL) {
            choice = 6;
        } else if (currentLevel == 0x31) {
            if (D_800D18C0 & 4) {
                choice = 8;
            } else {
                choice = 7;
            }
        } else if (*((u8 *)currentActor + 4) == 0x96 || currentLevel == 0x10 ||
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
            func_1507EBB8(candidates, &count, choice);
        } else if (state[0xC] == 1) {
            func_1507EBB8(candidates, &count, 0);
        } else {
            func_1507EBB8(candidates, &count, 1);
            if (state[0xC] == 2 && state[0xD] >= 4 && func_1507FFD8(currentActor) != 0) {
                func_1507EBB8(candidates, &count, 3);
            }
        }
    } else {
        func_1507EB80(candidates, &count, 0);
    }
    found = func_1507EC38(candidates, count, output, &output_count, state + 7);
    if (output_count >= 2) {
        random = func_150ADA20();
        index = random % output_count;
    } else {
        index = 0;
    }
    state[4] = output[index];
    state[5] = 0;
    state[0xD]++;
    if (state[0xC] != 0) {
        *(u16 *)(state + 2) = 0;
    }
    if (found) {
        func_1507EFA0(state[4], state + 7);
    }
    func_1507EE58(state[4], state + 7);
}
typedef struct GameAC030AnimationState {
    u8 mode;
    u8 pad1;
    u16 timer;
    u8 sequence;
    u8 frame;
    u8 pad6[6];
    u8 field_C;
    u8 field_D;
    s16 delay;
} GameAC030AnimationState;

typedef struct GameAC030NestedState {
    u8 pad0[0x58];
    GameAC030AnimationState animation;
} GameAC030NestedState;

typedef struct GameAC030RootState {
    u8 pad0[0x127];
    u8 field_127;
    u8 pad128[0x12];
    u8 cooldown;
    u8 pad13B[0x1E1];
    GameAC030NestedState *nested;
} GameAC030RootState;

extern u8 *D_80086BA0[];

s32 func_1507F454(void) {
    GameAC030AnimationState *animation;
    u8 sequence;
    s32 next;

    animation = &((GameAC030RootState *)currentActor)->nested->animation;
    sequence = animation->sequence;
    if (sequence == 0) {
        return 1;
    }
    animation->frame++;
    next = D_80086BA0[sequence][animation->frame];
    if (next == 0) {
        animation->sequence = 0;
        animation->frame = 0;
        return 1;
    }
    return 0;
}
s32 func_1507F4C0(s32 arg0) {
    u32 random;
    s32 base;
    u32 range;

    if (arg0 == 0) {
        base = 0xB4;
        range = 0x3C;
    } else {
        if (currentLevel == 0x31) {
            return 0;
        }
        base = 0;
        if (arg0 == 1) {
            base = 0x3C;
            range = 0x3C;
        } else {
            range = 0x1E;
        }
    }
    random = func_150ADA20(range);
    return (random % range) + base;
}
void actorStartAnimation(u8 *, s32, f32, f32, f32, f32, s32);
extern u8 D_800B85A4[];

void func_1507F54C(u8 *arg0) {
    s32 id;
    s32 index;

    index = arg0[0x13C];
    if (index >= 0x64) {
        switch (D_800B85A4[index * 0x32C]) {
        default:
            id = 0xD8;
            break;
        case 0x57:
            id = 0x115;
            break;
        case 0x8C:
            id = 0x1A5;
            break;
        case 0xA8:
        case 0xA9:
            id = 0x1AF;
            break;
        case 0x89:
        case 0xBA:
            id = 0x1FA;
            break;
        }
        actorStartAnimation(arg0, id & 0xFFFF, 1.0f, 4.0f,
                      0.0f, 0.0f, 0);
        return;
    }
    actorStartAnimation(arg0, 0xF, 1.0f, 3.0f, 0.0f, 0.0f, 0);
}
typedef struct GameFC2CFrame { u16 anim; u8 speed; u8 blend; u8 next; u8 pad5; u8 flags; u8 pad7; } GameFC2CFrame;
extern GameFC2CFrame D_8009B8B0[];
extern u8 D_800C35EA;
extern s8 playerActorCount;
extern u8 multiplayerActive;
void func_1507CD64(void *, s32);

void func_1507F640(void) {
    u8 seq;
    u8 frame;
    GameFC2CFrame *entry;
    GameAC030AnimationState *state;
    s32 anim;
    f32 speed;
    f32 blend;

    speed = 1.0f;
    blend = 4.0f;
    if (D_800C35EA == 1) {
        return;
    }
    if (((u8 *)currentActor)[5] == 4) {
        return;
    }
    if (currentActorIndex >= playerActorCount) {
        return;
    }
    state = &((GameAC030RootState *)currentActor)->nested->animation;
    state->mode = 1;
    if (*(u16 *)((u8 *)currentActor + 0x2F8) & 0x20) {
        return;
    }
    if ((*(u8 **)((u8 *)currentActor + 0x31C))[0x120] != 0) {
        return;
    }
    if (state->pad1 > 0) {
        state->pad1--;
        state->timer = 0;
        return;
    }
    if (((u8 *)currentActor)[0x1CA] == 0) {
        func_1507CD64(currentActor, 0);
        return;
    }
    if (((u8 *)currentActor)[0x89] >= 0xFA) {
        ((u8 *)currentActor)[0x89] = 0;
    }
    if (((u8 *)currentActor)[0x8A] == 0xFF) {
        ((u8 *)currentActor)[0x8A] = 0;
    }
    ((u8 *)currentActor)[0x83] = 0;
    ((u8 *)currentActor)[0xAA] = 0;
    *(u16 *)((u8 *)currentActor + 0x76) = *(u16 *)((u8 *)currentActor + 0x7A);
    ((u8 *)currentActor)[0x100] &= 0xFE;
    *(u16 *)((u8 *)currentActor + 0x2F8) &= 0xFFF8;
    *(u16 *)((u8 *)currentActor + 0x2F8) |= 0;
    if ((*(u8 **)((u8 *)currentActor + 0x31C))[0x17] != 0) {
        s32 idle;

        idle = 0x4F;
        if (func_150ADA20() & 3) {
            idle = 0x4D;
        }
        actorStartAnimation(currentActor, idle & 0xFFFF, speed, blend, 0.0f, 0.0f, 0);
        return;
    }
    anim = -1;
    switch ((*(u8 **)((u8 *)currentActor + 0x31C))[0x78]) {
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
    if ((*(u8 **)((u8 *)currentActor + 0x31C))[0x1B2] != 0 && (*(u8 **)((u8 *)currentActor + 0x31C))[0x78] == 0x16) {
        anim = 0x2C5;
    }
    if ((*(u8 **)((u8 *)currentActor + 0x31C))[0x4E] == 2) {
        anim = 5;
    }
    if (*(s16 *)((*(u8 **)((u8 *)currentActor + 0x31C)) + 8) != 0) {
        blend = 8.0f;
        speed = 1.5f;
        anim = 0xAB;
    }
    if ((*(u8 **)((u8 *)currentActor + 0x31C))[0x1A] != 0) {
        anim = 0x63;
        blend = 8.0f;
    }
    if (*(u16 *)((*(u8 **)((u8 *)currentActor + 0x31C)) + 0x32) & 2) {
        anim = 0x6B;
        blend = 8.0f;
    } else if (*(u16 *)((*(u8 **)((u8 *)currentActor + 0x31C)) + 0x32) & 1) {
        anim = 0xAF;
        blend = 8.0f;
    }
    if (anim != -1) {
        actorStartAnimation(currentActor, anim & 0xFFFF, speed, blend, 0.0f, 0.0f, 0);
        return;
    }
    if (((u8 *)currentActor)[0x13C] >= 0x64) {
        func_1507F54C(currentActor);
        return;
    }
    if (multiplayerActive != 0 && (*(u8 **)((u8 *)currentActor + 0x31C))[0x78] != 0x23 && (*(u8 **)((u8 *)currentActor + 0x31C))[0x78] != 0x16 && (*(u8 **)((u8 *)currentActor + 0x31C))[0x78] != 9) {
        actorStartAnimation(currentActor, 0xF, 1.0f, 3.0f, 0.0f, 0.0f, 0);
        return;
    }
    if (func_1507F454() != 0) {
            if ((*(u8 **)((u8 *)currentActor + 0x31C))[0x198] != 0 && state->sequence == 0) {
            switch ((*(u8 **)((u8 *)currentActor + 0x31C))[0x78]) {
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
            if (anim != -1) {
                actorStartAnimation(currentActor, anim & 0xFFFF, 1.0f, 4.0f, 0.0f, 0.0f, 0);
                return;
            }
        }
        func_1507EFD0();
    }
    seq = state->sequence;
    frame = state->frame;
    entry = &D_8009B8B0[D_80086BA0[seq][frame]];
    if (D_80086BA0[seq][frame] == 0) {
        s32 alt;

        alt = -1;
        switch ((*(u8 **)((u8 *)currentActor + 0x31C))[0x78]) {
        case 9:
            alt = 0x3A;
            break;
        case 0x23:
            alt = 0x42;
            break;
        case 0x16:
            alt = 0x44;
            break;
        default:
            if (((u8 *)currentActor)[0x1CA] == 1) {
                alt = 0xE;
            } else if ((*(u8 **)((u8 *)currentActor + 0x31C))[0x1A] != 0) {
                alt = 0x25;
            }
            break;
        }
        if (alt != -1) {
            entry = &D_8009B8B0[alt];
        }
    }
    actorStartAnimation(currentActor, entry->anim, (u32)entry->speed * 0.01f, (u32)entry->blend * 0.1f, 0.0f, 0.0f, 0);
    state->pad1 = entry->next;
    state->mode = 1;
}
typedef struct GameFC2CSequence { u8 pad0[4]; u8 id; u8 frame; u8 flags; u8 pad7; } GameFC2CSequence;
extern s32 D_800418B0[][16];
extern u8 D_800419A0;
extern s32 D_800D18C4;
void func_1000E7A0(u32, s32);
void func_1000E8C4(s32);
void func_1000D96C(s32, s32, s32);
void func_1000DE1C(s32, s32);
void func_100109D0(s32);

void func_1507FC2C(void *arg0) {
    GameFC2CFrame *frame;
    u8 group;
    s32 flags;
    s32 old;
    GameFC2CSequence *sequence;
    s32 index;
    f32 fade;
    u8 *light;
    s32 changed;

    sequence = (GameFC2CSequence *)((u8 *)((GameAC030RootState *)arg0)->nested + 0x58);
    if (sequence->id != 0) {
        group = sequence->id;
        index = sequence->frame;
        frame = &D_8009B8B0[D_80086BA0[group][index]];
        flags = frame->flags;
    } else {
        flags = 0;
    }
    if (flags & 0x10) {
        fade = D_800418B0[D_800419A0][0];
        if (fade >= 0.0f) {
            light = *(u8 **)((u8 *)arg0 + 0x2D0);
            *(f32 *)(light + 8) = *(f32 *)(light + 0x18) * (32768.0f - fade) / 32768.0f;
        }
    }
    old = sequence->flags;
    if (flags != old) {
        changed = flags ^ old;
        if ((changed & flags & 1) == 1) {
            *(u16 *)((u8 *)arg0 + 0x2F8) |= 1;
        } else if ((changed & old & 1) == 1) {
            *(u16 *)((u8 *)arg0 + 0x2F8) &= 0xFFFE;
        }
        if ((changed & flags & 2) == 2) {
            func_1000E7A0(1, 0);
        } else if ((changed & old & 2) == 2) {
            func_1000E8C4(1);
        }
        if ((changed & flags & 4) == 4) {
            if (D_800D18C4 == 0) {
                D_800D18C4 = 0x15;
            } else if (D_800D18C4++ == 0x17) {
                D_800D18C4 = 0x15;
            }
            func_1000D96C(D_800D18C4, 0, 0);
        } else if ((changed & old & 4) == 4) {
            func_1000DE1C(D_800D18C4, 0);
        }
        if ((changed & flags & 8) != 8 && (changed & old & 8) == 8) {
            func_100109D0((s32)arg0);
        }
        sequence->flags = flags;
    }
}


void func_1507FC2C(void *);
void func_1507FF94(void *);
extern s32 frameTicks;

void func_1507FEA0(GameAC030RootState *arg0) {
    GameAC030AnimationState *anim;
    u8 cooldown;
    u16 timer;
    s16 delay;
    s32 limit;

    if ((arg0->nested == NULL) || (arg0->field_127 == 0xFF)) {
        return;
    }
    cooldown = arg0->cooldown;
    anim = &arg0->nested->animation;
    if (cooldown != 0) {
        arg0->cooldown = cooldown - 1;
    }
    if ((anim->mode == 1) && (D_800C35EA != 1)) {
        limit = 0xFFFF - frameTicks;
        timer = anim->timer;
        if (timer < limit) {
            anim->timer = timer + frameTicks;
        }
    } else {
        anim->timer = 0;
        anim->sequence = 0;
        anim->frame = 0;
        anim->field_C = 0;
        anim->field_D = 0;
    }
    delay = arg0->nested->animation.delay;
    if (delay != 0) {
        if (frameTicks < delay) {
            arg0->nested->animation.delay = delay - frameTicks;
        } else {
            func_1507FF94(arg0);
            arg0->nested->animation.delay = 0;
        }
    }
    func_1507FC2C(arg0);
}
void func_15191B8C();

void func_1507FF94(void *arg0) {
    struct {
        void *object;
        u8 kind;
    } descriptor;

    descriptor.object = arg0;
    descriptor.kind = *(u8 *)((u8 *)arg0 + 0x3B);
    func_15191B8C((u8 *)(s32)&descriptor, 0xD);
    func_151494E0((s32 *)(s32)&descriptor, 0xD);
}
typedef struct GameAC030Position {
    u8 pad0[0x14];
    f32 position[3];
} GameAC030Position;

typedef struct GameAC030Target {
    u8 pad0[8];
    struct GameAC030Target *next;
    u8 padC[0x8C];
    f32 position[3];
} GameAC030Target;

typedef struct GameAC030TargetGroups {
    s32 entries[3];
} GameAC030TargetGroups;

s32 func_150A3194(s32, s32, s32, s32, s32);
s32 actorJointPointWithinAngle(s32, s32, s32, f32, f32, f32, f32 *, f32, s32, s32);
extern GameAC030TargetGroups D_80086C50;
extern GameAC030Target *effectListHeads[];

s32 func_1507FFD8(void *arg0) {
    s32 found;
    f32 z;
    f32 limit;
    GameAC030TargetGroups groups;
    f32 x;
    f32 y;
    f32 dx;
    f32 dy;
    f32 output[3];
    f32 squared;
    s32 i;
    s32 id;
    GameAC030Target *target;

    found = func_150A3194(4, 5, (s32)((GameAC030Position *)arg0)->position[0],
                          (s32)((GameAC030Position *)arg0)->position[1],
                          (s32)((GameAC030Position *)arg0)->position[2]);
    if (found == 0) {
        found = func_150A3194(4, 11, (s32)((GameAC030Position *)arg0)->position[0],
                              (s32)((GameAC030Position *)arg0)->position[1],
                              (s32)((GameAC030Position *)arg0)->position[2]);
    }
    if (found != 0) {
        groups = D_80086C50;
        limit = 1000000.0f;
        for (i = 0; i < 3; i++) {
            id = groups.entries[i];
            target = effectListHeads[id];
            if (target != 0) {
                do {
                    x = target->position[0];
                    y = target->position[1];
                    z = target->position[2];
                    dx = x - ((GameAC030Position *)arg0)->position[0];
                    dy = y - ((GameAC030Position *)arg0)->position[1];
                    squared = dx * dx + dy * dy;
                    squared += (z - ((GameAC030Position *)arg0)->position[2]) *
                               (z - ((GameAC030Position *)arg0)->position[2]);
                    if (squared < limit &&
                        actorJointPointWithinAngle(((u8 *)arg0 - actors) / 812, 0, 0, x, y, z,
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
