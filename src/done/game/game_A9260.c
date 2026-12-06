#include "types.h"

/*
 * Reviewed source unit: src/game/game_A9260.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_call_connected_segments_continued.md
 */

typedef struct GameA9260Anim {
    void (*callback)(f32);
    u16 flags;
    u8 pad6[2];
    f32 time;
    u8 padC[4];
    f32 speed;
    u8 pad14[4];
    f32 end;
    u8 pad1C[4];
    f32 start;
    u8 pad24[4];
    s32 id;
    u8 pad2C[0xE];
    s16 step;
    s16 countdown;
} GameA9260Anim;

typedef struct GameA9260Character {
    s32 interactionState;
    u8 pad4;
    u8 unk5;
    u8 pad6[0x42];
    f32 unk48;
    u8 pad4C[0x2A];
    u16 frame0;
    u16 frame2;
    u16 frame1;
    u8 pad7C[0x38];
    f32 animTime;
    u8 padB8[0x3C];
    s32 state;
    u8 padF8[0x14];
    s16 unk10C;
    u8 pad10E[0x2A];
    s8 unk138;
    u8 pad139[0x8B];
    s32 unk1C4;
    u8 pad1C8[0x34];
    u8 animFlags;
    u8 frameStep;
    u8 pad1FE[0x1E];
    s16 unk21C;
    u8 pad21E[0x3E];
    s32 unk25C;
    u8 pad260[0x70];
    GameA9260Anim *anim;
    u8 pad2D4[0x26];
    u8 unk2FA;
    u8 pad2FB[0x31];
} GameA9260Character;

f32 actorRunEventTimeline(void *, f32, u8);
extern f32 frameDelta;
extern s32 frameTicks;
extern u8 slowMotionDivisor;
extern u8 cutsceneState[];
extern u8 cutsceneActorEventsRun[];
extern s8 currentActorIndex;
extern GameA9260Character *currentActor;
extern GameA9260Character actors[];

void func_1507BDB0(GameA9260Anim *anim, f32 delta, GameA9260Character *actor, s32 arg3) {
    f32 time;
    s32 flags;
    u8 changed;
    f32 scaled;
    s32 id;
    f32 result;
    f32 limit;
    s32 step;

    if (anim->id == 0) {
        return;
    }
    if (actor != NULL) {
        if (cutsceneState[0] == 0) {
            if (frameDelta < 2.0f) {
                delta = frameDelta * delta;
            } else {
                delta = delta + delta;
            }
        } else {
            delta = frameDelta;
        }
    }
    if (slowMotionDivisor != 0) {
        delta = 0.0f;
    }
    limit = anim->end;
    scaled = anim->speed * delta;
    if (limit < scaled) {
        time = limit;
        time += anim->time;
    } else {
        time = scaled;
        time += anim->time;
    }
    flags = anim->flags & 0x8000;
    if (actor != NULL) {
        flags |= actor->state & 0xE;
        actor->animFlags &= ~4;
        currentActorIndex = actor - actors;
        currentActor = actor;
    }
    changed = 0;
    if (actor != NULL && (cutsceneState[arg3] != 1 || cutsceneActorEventsRun[arg3] != 0)) {
        result = actorRunEventTimeline(currentActor, time, 0);
        if (result != 0.0f) {
            time = result;
        }
    }
    if (anim->speed >= 0.0f) {
        limit = anim->end - 1.0f;
        if (limit <= time && anim->time < limit && anim->callback != NULL) {
            id = anim->id;
            if (actor != NULL && (actor->state & 8)) {
                actor->unk10C = 0;
                actor->unk1C4 = 0;
                anim->speed = 0.0f;
            }
            if (cutsceneState[0] == 0) {
                anim->callback(time);
            }
            if (id != anim->id) {
                time = anim->time;
                changed = 1;
            }
        }
        if (actor != NULL && (step = actor->frameStep) != 0 && anim->end - 1.0f <= time) {
            actor->frame0 += step << 8;
            actor->frame1 = actor->frame0;
            actor->frame2 = actor->frame0;
            anim->time = anim->start;
            if (actor->state & 4) {
                actor->unk21C = 0;
            }
        } else if (flags == 0 && (limit = anim->end) <= time) {
            changed = 1;
            anim->time = (time - limit) + anim->start;
            if (actor != NULL) {
                actor->animFlags |= 4;
            }
        } else if (flags != 0 && (limit = anim->end - 1.0f) <= time) {
            if ((actor != NULL && (actor->state & 0xA)) || (anim->flags & 0x8000)) {
                anim->time = limit;
            } else if (anim->time < limit) {
                anim->time = limit;
                if (actor != NULL && (actor->state & 4)) {
                    actor->unk21C = 0;
                }
            } else {
                anim->time = anim->start;
                if (actor != NULL) {
                    actor->unk138 = 0;
                    actor->animFlags |= 2;
                }
            }
            if (actor != NULL && (actor->state & 8)) {
                actor->unk10C = 0;
                actor->unk1C4 = 0;
                anim->speed = 0.0f;
            }
            if (anim->time < 0.0f) {
                anim->time = 0.0f;
            }
        } else {
            anim->time = time;
        }
    } else {
        limit = anim->start;
        if (time < limit) {
            anim->time = (time - limit) + anim->end;
        } else {
            anim->time = time;
        }
    }
    if (anim->countdown > 0) {
        anim->countdown -= anim->step * frameTicks;
    }
    if (actor != NULL) {
        if (changed) {
            actorRunEventTimeline(currentActor, anim->time, 0);
        }
        actor->animTime = anim->time;
    }
}
s32 cutsceneActorHasTrack(void *);
extern u8 cutsceneTrackedActorsOnly;
extern u8 cutsceneRunsNormalActorUpdate;

void func_1507C22C(s32 arg0) {
    s32 i;
    GameA9260Character *actor;
    GameA9260Anim *anim;

    for (i = 0; i < 25; i++) {
        actor = &actors[i];
        if (actor->interactionState == 0) continue;
        if (actor->unk25C & 0x200) continue;
        if ((arg0 != 0) && (actor->unk5 != 4)) continue;
        if ((cutsceneTrackedActorsOnly != 0) && (cutsceneRunsNormalActorUpdate == 0) && (cutsceneActorHasTrack(actor) == 0)) continue;
        anim = actor->anim;
        if ((anim != NULL) && (actor->unk2FA != 0)) {
            func_1507BDB0(anim, actor->unk48, actor, arg0);
        }
    }
}
void func_1507C324(GameA9260Character *dst, GameA9260Character *src) {
    f32 limit;
    GameA9260Anim *dstAnim;
    GameA9260Anim *srcAnim;

    dstAnim = dst->anim;
    srcAnim = src->anim;
    if ((dstAnim != NULL) && (srcAnim != NULL)) {
        dstAnim->time = srcAnim->time;
        limit = dstAnim->end - 1.0f;
        if (limit <= dstAnim->time) {
            dstAnim->time = limit;
        }
    }
}
