#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_CC4A0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dispatch_position_groups.md
 *
 * Handlers of the sound category (descriptor type 7) of the command dispatchers commandDispatchResult and
 * commandDispatch (game_C8950.c). They read the words the dispatcher stores in commandWords; commandWordCount
 * holds how many words the current command has.
 */

/* Command words: [0] descriptor, [1] command type, [2..] arguments (the layout depends on the type). */
typedef struct GameCC4A0Command {
    s32 descriptor;
    u32 type;
    union {
        struct {
            s32 volume;
            s32 pitch;
            s32 pan;
        } single;
        struct {
            s32 lastSound;
            s32 unplayedMask;
            s32 volume;
            s32 target;
            s32 nearDistance;
            s32 farDistance;
        } range;
        struct {
            s32 volume;
            s32 actor;
            s32 nearDistance;
            s32 farDistance;
            s32 forcePlay;
        } actorSound;
    } args;
} GameCC4A0Command;

extern s32 commandWordCount;
extern s32 scenePointTable;
void func_100111C8(u16);
void func_15103C14(s32, s32, u32, s32, s32);
s32 func_1000F568(s32, s32);
s32 func_10010344(s32, struct127 *, u32, s16, s32);
s32 func_10010894(struct127 *);
s32 func_10010F30(s32, u16, u8, s16, s32);
s32 func_10010F88(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
void func_100109D0(struct127 *);
void func_10010A3C(struct127 *);
void func_1000F91C(u16, s32, s16, s32, s32, s32, s32, s32, s32, s32);
void func_15114D24(void *, s32, s32, s16, s32, s32);
struct127 *findActorBySpawnIndex(s32);
u32 func_1509F354(s32, s32, u32, u32, s32, s32, s32);
void func_1509F47C(s32, s32, s32, s32, s32, s32);
s32 func_1509F4E8(s32, s32, s32, s32, u32);
s32 func_1509F5A8(); // ORIG: called unprototyped (field10 passed as a full word, lw a2 at 0x1509F15C)
void func_1509F5F4(); // ORIG: called unprototyped (field10 passed as a full word, lw a3 at 0x1509F1A4)
s32 func_1509F6B0(s32, s32, s32, s32);
s32 func_1509F6E8(s32, s32, s32, s32, s32);

s32 func_1509EFF0(s32 sound, GameCC4A0Command *command) {
    s32 result;
    u32 type;
    s32 pitch;
    s32 pan;
    s32 forcePlay;

    if (commandWordCount == 1) {
        result = func_1509F6B0(sound, 0x7FFF, 0, 0x40);
    } else {
        type = command->type;
        switch (type) {
        case 1:
            pan = 0x40;
            if (commandWordCount >= 4) {
                pitch = command->args.single.pitch;
                if (commandWordCount == 5) {
                    pan = command->args.single.pan;
                }
            } else {
                pitch = 0;
            }
            result = func_1509F6B0(sound, command->args.single.volume, pitch, pan);
            break;
        case 0:
            switch (command->args.range.target & 0xF000) {
            case 0x2000:
                return func_1509F354(sound, command->args.range.lastSound & 0xFFF,
                                     command->args.range.unplayedMask, command->args.range.volume,
                                     command->args.range.target & 0xFFF,
                                     command->args.range.nearDistance, command->args.range.farDistance);
            case 0x3000:
                func_1509F47C(sound, command->args.range.lastSound & 0xFFF, command->args.range.volume,
                              command->args.range.target & 0xFFF, command->args.range.nearDistance,
                              command->args.range.farDistance);
                return 0;
            case 0x4000:
                return func_1509F4E8(sound, command->args.range.lastSound & 0xFFF,
                                     command->args.range.volume, command->args.range.target & 0xFFF,
                                     command->args.range.nearDistance);
            default:
                result = func_1509F5A8(sound, command->args.range.lastSound & 0xFFF,
                                       command->args.range.volume);
                break;
            }
            break;
        case 2:
            forcePlay = 0;
            if (commandWordCount >= 7 && command->args.actorSound.forcePlay != 0) {
                forcePlay = 1;
            }
            func_1509F5F4(sound & 0xFFF, command->args.actorSound.volume,
                          command->args.actorSound.actor & 0xFFF, command->args.actorSound.nearDistance,
                          command->args.actorSound.farDistance, forcePlay);
            result = 0;
            break;
        case 3:
            result = func_1509F6E8(sound, command->args.actorSound.actor & 0xFFF,
                                   command->args.actorSound.volume, command->args.actorSound.nearDistance,
                                   command->args.actorSound.farDistance);
            break;
        case 4:
            func_15103C14(sound, command->args.actorSound.actor & 0xFFF, command->args.actorSound.volume,
                          command->args.actorSound.nearDistance, command->args.actorSound.farDistance);
            return 0x7000;
        default:
            return 0;
        }
    }
    if (result != 0) {
        result = (result << 16) | 0x7000;
    }
    return result;
}
s32 func_1509F248(s32 arg0, s32 *words) {
    if (arg0 != 0) {
        func_100111C8((u32)(*words & 0xFFFF0000) >> 16);
    }
    return 1;
}
void func_1509F660(s32, s32);
void func_1509F77C(s32, s32, s32, s32, s32);

s32 func_1509F284(s32 unused, s32 type, s32 *words) {
    switch (type) {
    case 1:
        func_1509F660(words[2] & 0xFFF, 0);
        return 1;
    case 0:
        func_1509F660(words[2] & 0xFFF, 1);
        return 1;
    case 2:
        func_1509F77C((u32)(words[0] & 0xFFFF0000) >> 16, words[2] & 0xFFF, words[3], words[4], words[5]);
        return 1;
    default:
        return 0;
    }
}

s32 func_1509F33C(s32 arg0, s32 arg1, s32 arg2) {
    return 0;
}

u32 func_1509F354(s32 firstSound, s32 lastSound, u32 unplayedMask, u32 volume, s32 actorIndex,
                  s32 nearDistance, s32 farDistance) {
    struct127 *actor;
    u8 variantCount;
    u8 variant;

    actor = findActorBySpawnIndex(actorIndex);
    if (volume >= 0x8000) {
        volume = 0x7FFF;
    }
    if (actor == 0) {
        return unplayedMask;
    }
    if (func_10010894(actor) == 0) {
        variantCount = lastSound - firstSound + 1;
        if (unplayedMask == 0) {
            unplayedMask = -1U >> (32 - variantCount);
        }
        do {
            variant = randomU32() % variantCount;
        } while (!((1 << variant) & unplayedMask));
        if (func_10010344((u16)(variant + firstSound), actor, volume, nearDistance, farDistance) != 0) {
            unplayedMask ^= 1 << variant;
        }
    }
    return unplayedMask;
}

void func_1509F47C(s32 firstSound, s32 lastSound, s32 volume, s32 objectIndex, s32 nearDistance,
                   s32 farDistance) {
    void *object;

    object = placedObjectFindById(objectIndex);
    func_15114D24(object, func_1000F568(firstSound, ((lastSound - firstSound) + 1) & 0xFF),
                  volume, nearDistance, farDistance, 0);
}

s32 func_1509F4E8(s32 firstSound, s32 lastSound, s32 volume, s32 scenePointIndex, u32 nearDistance) {
    struct178 *point;
    s32 farDistance;

    point = (struct178 *)(scenePointIndex * sizeof(struct178) + (u8 *)scenePointTable);
    farDistance = point->radius;
    if (nearDistance >= farDistance) {
        nearDistance = farDistance - 1;
    }
    return func_10010F88(func_1000F568(firstSound, ((lastSound - firstSound) + 1) & 0xFF), volume,
                   0, 0, 0,
                   point->x, point->y, point->z,
                   nearDistance, farDistance);
}

s32 func_1509F5A8(arg0, arg1, arg2) // ORIG: K&R definition: func_1509EFF0 passes field10 unconverted (lw a2 at 0x1509F15C) and this reads arg2 back as u16 from its home slot (lhu)
    s32 arg0;
    s32 arg1;
    u16 arg2;
{
    return func_10010F30(func_1000F568(arg0, ((arg1 - arg0) + 1) & 0xFF), arg2, 0x40, 0, 0);
}
void func_1509F5F4(arg0, arg1, arg2, arg3, arg4, arg5) // ORIG: K&R definition: func_1509EFF0 passes words unconverted (lw a3 at 0x1509F1A4) and this reads arg0 back as u16 from its home slot (lhu)
    u16 arg0;
    u32 arg1;
    s32 arg2;
    s16 arg3;
    s32 arg4;
    s32 arg5;
{
    struct127 *actor;

    actor = findActorBySpawnIndex(arg2);
    if (actor == 0) {
        return;
    }
    if (arg5 == 0) {
        if (func_10010894(actor) != 0) {
            return;
        }
    }
    func_10010344(arg0, actor, arg1, arg3, arg4);
}

void func_1509F660(s32 actorIndex, s32 arg1) {
    struct127 *actor;

    actor = findActorBySpawnIndex(actorIndex);
    if (actor != 0) {
        if (arg1 != 0) {
            func_10010A3C(actor);
            return;
        }
        func_100109D0(actor);
    }
}

s32 func_1509F6B0(s32 sound, s32 volume, s32 pitch, s32 pan) {
    return func_10010F30(sound, volume, pan, pitch, 0);
}

s32 func_1509F6E8(s32 sound, s32 actorIndex, s32 volume, s32 nearDistance, s32 farDistance) {
    struct127 *actor;
    s32 x;
    s32 y;
    s32 z;

    actor = findActorBySpawnIndex(actorIndex);
    if (actor == 0) {
        return 0;
    }
    x = (s32)actor->x_position;
    y = (s32)actor->y_position;
    z = (s32)actor->z_position;
    return func_10010F88(sound, volume, 0, 0, 0, x, y, z, nearDistance, farDistance);
}

void func_1509F77C(s32 sound, s32 actorIndex, s32 arg2, s32 nearDistance, s32 farDistance) {
    s32 x;
    s32 y;
    s32 z;
    struct127 *actor;

    actor = findActorBySpawnIndex(actorIndex);
    x = (s32)actor->x_position;
    y = (s32)actor->y_position;
    z = (s32)actor->z_position;
    func_1000F91C(sound, 0x7FFF, arg2, 0, 0,
                  x, y, z, nearDistance, farDistance);
}
