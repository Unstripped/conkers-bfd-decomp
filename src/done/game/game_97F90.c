#include "types.h"
#include "game_vec.h"

/*
 * Reviewed source unit: src/game/game_97F90.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_segments_continued.md
 */

void func_15137610(void *, void *, void *, s32, u8, s32);
extern s32 D_800CC260;
extern u8 actors;
extern u8 moveStartPosition;
extern u8 moveEndPosition;

void func_1506AAE0(s32 arg0, s32 arg1) {
    u8 *temp_s1;
    s32 temp_t9;
    s32 var_s0;

    var_s0 = D_800CC260;
    temp_s1 = &actors;
    if (var_s0 != 0) {
        do {
            if (var_s0 & 1) {
                func_15137610(temp_s1, &moveStartPosition, &moveEndPosition, 0, 0xFF, 1);
            }
            temp_t9 = var_s0 >> 1;
            var_s0 = temp_t9;
            temp_s1 += 0x32C;
            if (var_s0 == 0) {
                break;
            }
        } while (1);
    }
}
void func_15103E40(s32, s32, Vec3f *, u8, s32, u8, s32);

typedef struct Game97F90Impact {
    s32 collisionState;
    Vec3f position;
    s32 effectArg;
} Game97F90Impact;

void func_1506AB7C(s32 arg0, Game97F90Impact *impact) {
    func_15103E40(arg0, impact->collisionState, &impact->position, 1, impact->effectArg, 0xFF, 1);
}
void func_1506ABC4(s32 arg0, Game97F90Impact *impact) {
    func_15103E40(arg0, impact->collisionState, &impact->position, 2, impact->effectArg, 0xFF, 1);
}
void *func_151B7328(void *, u8, u32, u8, s32);

typedef struct Game97F90ActorRef {
    struct127 *actor;
    u8 uniqueId;
} Game97F90ActorRef;

void func_1506AC0C(struct127 *actor, s32 arg1) {
    Game97F90ActorRef ref;

    ref.actor = actor;
    ref.uniqueId = actor->unique_id;
    func_151B7328(&ref, 0, 8, 0xFF, 1);
}
void *func_151CEAAC(s32 arg0, s32 arg1, u8 arg2, u8 arg3, s32 arg4);

void func_1506AC58(s32 arg0, s32 arg1) {
    func_151CEAAC(arg0, 0, 1, 0xFF, 1);
}
extern void (*D_80086110[])(void *, s32);
extern f32 currentActorX;
extern f32 currentActorY;
extern f32 currentActorZ;

void func_1506AC8C(void *arg0, s32 arg1, s32 arg2) {
    void (*callback)(void *, s32);

    if ((arg1 >= 0) && (arg1 < 0xF)) {
        *(f32 *)(void *)&moveStartPosition = *(f32 *)((u8 *)arg0 + 0x2C);
        *(f32 *)((u8 *)&moveStartPosition + 4) = *(f32 *)((u8 *)arg0 + 0x30);
        *(f32 *)((u8 *)&moveStartPosition + 8) = *(f32 *)((u8 *)arg0 + 0x34);
        *(f32 *)(void *)&moveEndPosition = currentActorX;
        *(f32 *)((u8 *)&moveEndPosition + 4) = currentActorY;
        *(f32 *)((u8 *)&moveEndPosition + 8) = currentActorZ;
        callback = D_80086110[arg1];
        if (callback != 0) {
            callback(arg0, arg2);
        }
    }
}
