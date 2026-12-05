#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_803A0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_isolated_selectors_and_calls.md
 *
 * TODO: Implement these source-unit functions:
 * - func_15052F9C
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

/* Call context: actorStartAnimation: unique active project prototype */
void actorStartAnimation(u8 *, s32, f32, f32, f32, f32, s32);

void func_15052EF0(u8 *arg0) {
    *(s8 *)((u8 *)arg0 + 0x125) = 0x64;
    *(f32 *)((u8 *)arg0 + 0x40) = (f32) ((f32) (s16) (*(u16 *)((u8 *)arg0 + 0x7A) + 0x4000) * 0.005493164f);
    actorStartAnimation(arg0, 0, 1.0f, 0.0f, 0.0f, 0.0f, 0);
}
extern u8 actors[];

void func_15052F58(s32 arg0, s32 arg1) {
    u8 *temp_v0;

    temp_v0 = actors + (arg0 * 0x32C);
    temp_v0[0x13C] = 0;
    *(s32 *)(temp_v0 + 0x218) = 0;
    temp_v0[0x232] = arg1;
}
void *func_15033E84(void *);
void func_1506E5FC(void);
s32 actorStartActionList(s32, s32, f32, s32);
void actorDestroy(u8 *, s32);
void func_1506160C(u8 *, u8, u8, u8, u8);
extern s32 currentLevel;
extern u8 currentActorIndex;
extern s32 commandArg;

s32 func_15052F9C(u8 *arg0, f32 arg1, s32 arg2, s32 arg3, s32 arg4,
                   s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9) {
    u8 *actor;
    s32 subtype;
    s32 removeOwner;
    void *info;
    s32 pad;
    s32 mode;

    removeOwner = 0;
    subtype = -1;
    if (arg0[4] == 0x48) {
        info = func_15033E84(arg0);
        if (info != NULL) {
            subtype = ((u8 *)info)[6];
        }
    }
    actor = actors + arg0[0x124] * 0x32C;
    if (arg8 != 0 || (*(f32 *)(actor + 0x18) < arg1 * *(f32 *)(arg0 + 0x150) + *(f32 *)(arg0 + 0x18) && *(f32 *)(actor + 0x20) < 0.0f)) {
        arg0[0x13C] = arg0[0x124] + 100;
        if (arg9 != 0) {
            commandArg = arg9;
            func_1506E5FC();
        }
        *(f32 *)(actor + 0x1CC) = *(f32 *)(actor + 0x18);
        *(u16 *)(actor + 0x76) = *(u16 *)(arg0 + 0x7A);
        (*(u8 **)(actor + 0x31C))[0x30] = 0;
        if (*(s32 *)arg0 == 0x20) {
            u16 angle;

            *(f32 *)(actor + 0x20) = 0.0f;
            mode = 2;
            *(f32 *)(arg0 + 0x20) = 0.0f;
            if (arg0[4] == 0x48) {
                if (subtype == 0x7A) {
                    arg0[0x65] = arg0[0x124] + 1;
                    *(s32 *)(arg0 + 0x5C) = arg2;
                    arg0[0x101] |= arg3;
                    actorStartAnimation(actor, 5, 1.0f, 0.0f, 0.0f, 0.0f, 0);
                    actorStartActionList((s32)actor, 0x79, 1.0f, 0);
                    removeOwner = 1;
                }
            } else {
                *(f32 *)(arg0 + 0x150) = 0.75f;
                *(f32 *)(actor + 0x18) = *(f32 *)(arg0 + 0x18);
                mode = 1;
                if (currentLevel == 6) {
                    mode = 0x81;
                }
            }
            angle = *(u16 *)(arg0 + 0x7A);
            *(u16 *)(actor + 0x76) = angle;
            *(u16 *)(actor + 0x78) = angle;
            *(u16 *)(actor + 0x7A) = angle;
            *(f32 *)(actor + 0x40) = (f32)(s16)((angle + 0x4000) & 0xFFFF) * 0.0054931640625f; // FAKE: code-free mask burns one ugen ring temp (later $t names)
            (*(u8 **)(actor + 0x31C))[0x4E] = mode;
            actor[0x83] = 0;
            actor[0x89] = 0;
        } else {
            actor[0x65] = currentActorIndex + 1;
            *(s32 *)(actor + 0x5C) = arg2;
            actor[0x101] |= arg3;
            actor[0x89] = 0;
        }
        actor[0x125] = arg6;
        actor[0x239] = arg7;
        (*(u8 **)(actor + 0x31C))[0x27] = 0;
        arg0[0x232] = arg5;
        *(s32 *)(arg0 + 0x218) = 0;
        if (arg4 != 0) {
            func_1506160C(actor, 1, 0, 0, 0);
            actor[0x101] |= 0x40;
        }
    }
    if (removeOwner != 0) {
        actorDestroy(arg0, 0);
    }
    // ORIG: no return statement: the target never sets v0 at any exit (jr ra at 0x15053274; v0 holds the actorDestroy result after 0x15053260, else an earlier load such as lbu v0,0x124(s0) at 0x15052FE4), yet func_150D7928 tests this call result (beql v0,zero at 0x150D7CC0)
}

#define ACTOR_OBJECT(index) (*(u8 **)(actors + (index) * 0x32C + 0x31C))

void func_1505327C(u8 *arg0, f32 arg1, f32 arg2, s32 arg3, s32 arg4) {
    u8 *source;
    u8 *actor;
    Vec3f position;
    u8 *object;

    actor = &actors[arg0[0x124] * 0x32C];
    if (actor[0x89] != 0 || actor[0x104] != 0) {
        return;
    }
    object = *(u8 **)(actor + 0x31C);
    if (object == NULL || object[0x6B] == 0) {
        actor[0x125] = 0xFF;
        *(f32 *)(actor + 0x20) = arg1;
        *(f32 *)(actor + 0x24) = arg2;
        actor[0x83] = 0xFF;
        actor[0x89] = 0xFF;
        *(u16 *)(actor + 0x76) = *(u16 *)(arg0 + 0x7A);
        arg0[0x232] = arg3;
        *(s32 *)(arg0 + 0x218) = 0;
        actorStartAnimation(actor, 0x32, 1.3f, 4.0f, 0.0f, 0.0f, 0);
        ACTOR_OBJECT(arg0[0x124])[0x30] = 0x46;
        *(f32 *)(ACTOR_OBJECT(arg0[0x124]) + 0x28) = *(f32 *)(arg0 + 0x14);
        *(f32 *)(ACTOR_OBJECT(arg0[0x124]) + 0x2C) = *(f32 *)(arg0 + 0x1C);
        if (*(u8 **)(arg0 + 0x1D4) != NULL && arg4 != -1) {
            source = *(u8 **)(arg0 + 0x1D4) + (arg4 << 6);
            func_15043FF0(&position, (struct Game71240TransformSource *)source);
            *(f32 *)(ACTOR_OBJECT(arg0[0x124]) + 0x28) = position.x;
            *(f32 *)(ACTOR_OBJECT(arg0[0x124]) + 0x2C) = position.z;
        }
        ACTOR_OBJECT(arg0[0x124])[0x27] = 1;
    }
}
