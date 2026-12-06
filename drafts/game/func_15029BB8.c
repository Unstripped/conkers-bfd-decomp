// func_15029BB8 (src/game/game_50D80.c): stage 5: full=192 text=190 reloc=0 shape=13; D11C (base 3cea9413), same size/frame 0xD0/s0,ra. Case 6/10 now matches: the case-5 call-argument ternary func_1503DE70(actor, mode, field4 ? field4-1 : -1) uses a named local (s32 group, replacing the 0x5C block pad) so the alpha-clamp nested ternary gets its own cfe hidden temp (coloured v0, not the shared a2 web; as1 then hoists lw a2 track above the field4 test); fade stores ordered event, owner, index, remaining, total, fadeIn, fadeOut, level, enabled (ring FIFO). Remaining: case 2 next->field4/animFlag/animation one register later in target (v1/t0/t1): the target has an extra v0 candidate live in the next->field4 block; a dead record->field6 guard after the next block (FAKE, not kept) gives t0/t1 but field6 v1/field4 v0 (wrong priority); guards inside the next arms, else arm or before the block change nothing. Case 5 field6==0 loads are coloured v0 in target (an ilod needs >1 ref in its block, Q2210), colour ptr v1; later ring diffs follow.
#include "types.h"
#include "game_functions.h"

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

typedef struct {
    s8 kind;
    u8 step;
    s16 value;
    s8 field4;
    s8 field5;
    s16 field6;
} Game50D80Record;

extern u8 D_800C35E8[];
extern s32 cutsceneTime[];
s32 func_15023BB0(u32, s32, s32, void **, s32, s32, s32, s32, s32, s32, s32);
void func_15023DE0(void **, void **, s32 *, s32 *, s32, s32, s32, s32, s32, s32, s32, s32);

typedef struct D11CAnimInfo {
    u8 pad0[0x18];
    f32 frameCount;
} D11CAnimInfo;

typedef struct D11CActor {
    u8 pad0[4];
    u8 type;
    u8 pad5[0x84 - 0x5];
    u16 animation;
    u8 pad86[0x2D0 - 0x86];
    D11CAnimInfo *animInfo;
} D11CActor;

extern u8 cutsceneFadeColors[];
extern s8 cutsceneLastFadeToBlack;
extern u16 cutsceneStartTime;
extern u8 currentActorIndex;
s32 func_150238D8(Game50D80FadeOwner *, s32, u32 *, s32, s32, s32, s16 *);
s32 func_1000E134(s32);
s32 func_1000E588(s32, s32, s32);
void func_1000D96C(s32, s32, s32);
void func_1000DE1C(s32, s32);
void func_1000DF68(s32, s32, s32);
s32 func_1000E46C(s32, s32, s32, s32);
s32 func_1000E654(s32, s32, s32, s32);
void func_150F5420(s32, s32, s32, s32);
void func_151557FC(s32, s32, f32);
void func_15155F90(void);
void func_15188810(void *, s32, s32);
void func_1518894C(s32, s32, s32);
void func_15188AD0(s32);
void func_151D66F0(s32, s32);
void actorStartAnimation(void *, u16, f32, f32, f32, f32, s32);
void actorDestroy(u8 *, s32);
void ambientParticlesSetRequest(s32);

s32 func_15029BB8(Game50D80Record *record, s32 track, s32 eventIndex, s32 time, s32 set,
                  D11CActor *actor, void *object, Vec3f *position, s32 flag, s32 skip) {
    if (record->kind == 6 || record->kind == 10) {
        {
            s32 alpha;
            s32 duration;
            Game50D80Fade *fade;
            s32 eventTime;
            void *found;
            s32 cents;
            s32 fadeOut;
            s32 fadeIn;
            s32 flags;

            found = NULL;
            flags = 0;
            if (record->field4 == 0 || record->kind == 6) {
                if (record->field6 == 0) {
                    alpha = 0xFF;
                } else {
                    alpha = record->field6 & 0xFF;
                    alpha = (alpha < 0) ? 0 : (alpha > 0xFF) ? 0xFF : alpha;
                }
                duration = func_15023BB0((u32)record, record->kind, track, &found, 1, record->value, 1, 1, 0, 0,
                                         set) - time;
                if (record->kind == 6) {
                    duration = 0xFFFF;
                } else if (found == NULL) {
                    duration = 0xFFFF;
                }
                if (skip != 0 && (record->kind != 10 || found != NULL)) {
                    return 1;
                }
                cents = record->field5 * 50;
                fadeOut = 0;
                fadeIn = 0;
                if (record->kind == 10) {
                    eventTime = func_15023BB0((u32)record, record->kind, track, &found, 1, record->value, 1, 2, 0,
                                              0, set) - time;
                    if (found != NULL && eventTime < duration) {
                        fadeIn = eventTime;
                    }
                    eventTime = func_15023BB0((u32)record, record->kind, track, &found, 1, record->value, 1, 3, 0,
                                              0, set) - time;
                    if (found != NULL && eventTime < duration) {
                        fadeOut = duration - eventTime;
                    }
                } else if (record->field4 == 2) {
                    flags = 0x800;
                } else {
                    flags = 0x400;
                }
                fade = func_10003C40(0x10, 1, 0, 0);
                if (fade != NULL) {
                    fade->event = D_800C35E8[set];
                    fade->owner = set;
                    fade->index = track;
                    fade->remaining = duration;
                    fade->total = duration;
                    fade->fadeIn = fadeIn;
                    fade->fadeOut = fadeOut;
                    fade->level = (alpha * 0x7FFF) >> 8;
                    fade->enabled = record->kind == 10;
                    func_1000FA64(record->value, position->x, position->y, position->z, fade->level, 0x7D00,
                                  0x7918, func_150238D8, (s32)fade, 0, flags, cents);
                }
            }
        }
    } else if (record->kind == 8) {
            s32 duration;
            s32 pad;
            void *found;

            if (record->field4 == 0) {
                if (skip != 0 && func_1000E134(record->value) != 0) {
                    return 1;
                }
                func_1000D96C(record->value, 0, 0);
                if (record->field6 != 0) {
                }
            } else if (record->field4 == 1) {
                func_1000E588(record->value, record->field6 * 100, 1 << (record->field5 + 31));
            } else if (record->field4 == 2) {
                func_1000DF68(record->value, record->field6 * 328, 1);
            } else if (record->field4 == 3) {
            } else if (record->field4 == 4) {
                duration = func_15023BB0((u32)record, record->kind, track, &found, 1, record->value, 1, 5, 1,
                                         record->field5, set) - time;
                if (skip != 0) {
                    func_1000E588(record->value, record->field6, 1 << (record->field5 + 31));
                } else {
                    func_1000E46C(record->value, record->field6, 1 << (record->field5 + 31), duration);
                }
            } else if (record->field4 == 6) {
                duration = func_15023BB0((u32)record, record->kind, track, &found, 1, record->value, 1, 7, 0, 0,
                                         set) - time;
                if (duration < 2) {
                    duration = 1;
                }
                func_1000DF68(record->value, record->field6 * 328, duration);
            } else if (record->field4 == 8) {
                func_1000E654(record->value, record->field6 + 1, 0, -1);
            } else if (record->field4 == 9) {
                func_1000DE1C(record->value, 0);
            }
            } else if (record->kind == 2) {
            f32 speed;
            f32 startFrame;
            f32 duration;
            Game50D80Record *next;
            s32 animFlag;
            s32 animation;

            if (actor == NULL) {
                return 1;
            }
            duration = func_15023BB0((u32)record, record->kind, track, (void **)&next, 0, 0, 0, 0, 0, 0, set) -
                       time;
            if (record->field4 == 0) {
                if (actor->animInfo == NULL) {
                    return 1;
                }
                startFrame = 5.0f;
                animation = record->value;
                if (record->field6 > 0) {
                    startFrame = record->field6 - 1;
                }
                if (time == cutsceneStartTime) {
                    startFrame = 0.0f;
                }
                if (skip != 0) {
                    startFrame = 0.0f;
                }
                if (next != NULL) {
                    animFlag = next->field4 == 0;
                    if (next->field4 == 1 && next->field5 == 1) {
                        animFlag = 1;
                    }
                } else {
                    animFlag = 1;
                }
                if (animation != actor->animation) {
                    actorStartAnimation(actor, animation, 1.0f, startFrame, 0.0f, 0.0f, animFlag);
                }
                if (duration > 0.0f) {
                    speed = (actor->animInfo->frameCount / duration) * 2.0f;
                } else {
                    speed = 0.0f;
                }
                if (record->field5 != 0) {
                    speed = 0.0f;
                }
                actorStartAnimation(actor, animation, speed, startFrame, 0.0f, 0.0f, animFlag);
            }
            } else if (record->kind == 5) {
            if (record->value == 1) {
                void *found;
                s32 duration;
                Game50D80Record *previous;
                s32 nextTime;

                if (record->field4 == 0) {
                    duration = func_15023BB0((u32)record, record->kind, track, &found, 1, record->value, 0, 0, 0, 0,
                                             set) - time;
                    if (skip != 0) {
                        duration = 0;
                    }
                    screenFadeStart(cutsceneFadeColors[record->field5 * 3], cutsceneFadeColors[record->field5 * 3 + 1],
                                    cutsceneFadeColors[record->field5 * 3 + 2], duration, record->field6 == 0, 0);
                    cutsceneLastFadeToBlack = record->field6 == 0;
                } else if (skip != 0) {
                    func_15023DE0((void **)&previous, &found, NULL, &nextTime, track, record->kind, 1, record->value,
                                  1, 0, cutsceneTime[set], set);
                    if (previous != NULL) {
                        screenFadeStart(cutsceneFadeColors[previous->field5 * 3],
                                        cutsceneFadeColors[previous->field5 * 3 + 1],
                                        cutsceneFadeColors[previous->field5 * 3 + 2], 0, previous->field6 == 0, 0);
                        cutsceneLastFadeToBlack = previous->field6 == 0;
                    }
                }
            } else if (record->value == 4) {
                s32 mode;
                s32 group;

                if (actor != NULL) {
                    if (skip == 0) {
                        mode = (actor->type == 0x4B) ? 2 : -1;
                        if (mode != -1) {
                            group = (record->field4 == 0) ? -1 : record->field4 - 1;
                            func_1503DE70(actor, mode, group);
                        }
                    } else {
                        actorDestroy((u8 *)actor, 1);
                    }
                }
            } else if (record->value == 0x5C) {
                void *found;
                s32 fadeIn;
                s32 fadeOut;
                s32 start;

                if (record->field4 == 0 && skip == 0) {
                    start = func_15023BB0((u32)record, record->kind, track, &found, 1, record->value, 1, 1, 1,
                                          record->field5, set);
                    fadeIn = func_15023BB0((u32)record, record->kind, track, &found, 1, record->value, 1, 2, 1,
                                           record->field5, set) - time;
                    if (found == NULL) {
                        fadeIn = 0;
                    }
                    fadeOut = start - func_15023BB0((u32)record, record->kind, track, &found, 1, record->value, 1, 3,
                                                    1, record->field5, set);
                    if (found == NULL) {
                        fadeOut = 0;
                    }
                    func_150F5420(fadeIn, start - time - fadeOut - fadeIn, fadeOut, record->field5);
                }
            } else if (record->value == 0x56) {
                if (record->field4 == 0) {
                    if (skip == 0) {
                        ambientParticlesSetRequest(3);
                    }
                } else if (skip != 0) {
                    ambientParticlesSetRequest(2);
                } else if (record->field5 == 0) {
                    ambientParticlesSetRequest(0);
                } else {
                    ambientParticlesSetRequest(1);
                }
            } else if (record->value == 0x76) {
                s32 mode;

                if (record->field4 == 1) {
                    mode = 0;
                } else if (record->field5 == 1) {
                    mode = 2;
                } else {
                    mode = 1;
                }
                func_151D66F0(record->field6, mode);
            } else if (record->value == 0x2D) {
                s32 duration;
                void *found;

                duration = func_15023BB0((u32)record, record->kind, track, &found, 1, record->value, 0, 0, 0, 0,
                                         set) - time;
                if (object != NULL) {
                    if (record->field4 == 0) {
                        func_1518894C((s32)object, duration, record->field5);
                    } else if (skip != 0) {
                    }
                } else if (actor != NULL) {
                    if (record->field4 == 0) {
                        func_15188810(actor, duration, record->field5);
                    } else if (skip != 0) {
                        func_15188AD0((s32)actor);
                    }
                }
            } else if (record->value == 0x57) {
                void *found;

                if (record->field4 == 0) {
                    func_151557FC(0, func_15023BB0((u32)record, record->kind, track, &found, 1, record->value, 0, 0,
                                                   0, 0, set) - time, 0.0f);
                } else if (skip != 0) {
                    currentActorIndex = 0;
                    func_15155F90();
                }
            }
            } else {
                return 0;
            }
    return 1;
}
