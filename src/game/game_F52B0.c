#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_F52B0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons.md
 */

typedef struct {
    u8 pad00[0x14];
    f32 x, y, z;
    u8 pad20[0x45];
    u8 active;
} GameF52B0Actor;
typedef struct {
    u8 pad00[0x2C]; s32 mode;
    u8 pad30[0x54]; s32 flags;
    u8 pad88[0xAC]; s32 player;
    u8 pad138[0x58]; f32 distance;
    u8 pad194[0x20]; s16 state;
    u8 pad1B6[0x192]; f32 rangeA, rangeB;
    u8 pad350[0x1C]; u16 *buttons;
    u8 pad370[4]; f32 height;
    u8 pad378[0x58]; GameF52B0Actor *actor;
    u8 *stateData;
    u8 pad3D8[0x218]; s32 flags5F0;
    u8 pad5F4[0x7C]; f32 current, target;
    u8 pad678[0x50]; s32 locked;
    u8 pad6CC[0x70]; s16 state73C;
} GameF52B0Camera;
void func_151254F4(void *, s32);
void func_15124B18(void *);
void *findActorByUniqueId(u8);
s32 commandDispatchResult(s32, s32, s32, ...);
void commandDispatch(s32, s32, s32, ...);
extern s32 D_80088800;
extern f32 D_800A04E0, D_800A04E4;
extern u8 D_800CC335;

void func_150C7E00(GameF52B0Camera *arg0) {
    s32 sp34;
    s32 sp30;
    s32 sp2C;
    f32 range;
    GameF52B0Actor *source;

    sp34 = commandDispatchResult(0, commandDispatchResult(0, 0x2010, 0xB7) | 0x2000, 0xBC);
    sp30 = commandDispatchResult(0, 0x2000, 0xBB);
    sp2C = commandDispatchResult(0, commandDispatchResult(0, 0x2010, 0xB7) | 0x2000, 0xBB);
    if (!commandDispatchResult(0, 0x5071, 0x1A)) {
        if (sp30) {} // FAKE: extra sp30 use lifts its reload piece above the -1 constant web (sp30 v0, -1 v1)
        if (sp30 != -1 && sp34 == 0) {
            if (cameraPushState(arg0, arg0->mode, 0, arg0->player, 3)) {
                arg0->flags |= 0x01000000;
                func_151254F4(arg0, D_800CC335 - 1);
                arg0->target = 0.0f;
            }
        } else if (sp30 != -1 && sp34 != 0) {
            cameraPopState(arg0, 2);
            if (cameraPushState(arg0, 8, 0, arg0->player, 3)) {
                func_151254F4(arg0, D_800CC335 - 1);
                arg0->flags &= ~4;
                arg0->target = 0.0f;
                cameraUpdateTargetYawDelta((struct108 *)arg0);
            }
            arg0->flags5F0 |= 0x200;
            arg0->rangeA = 500.0f;
            arg0->rangeB = 500.0f;
            arg0->height = 800.0f;
        } else {
            if (cameraPopState(arg0, 3)) {
                func_151254F4(arg0, 0);
                arg0->flags &= ~0x01000000;
                arg0->stateData[0x198] = 0;
                arg0->state73C = 0;
                if (!arg0->locked) {
                    arg0->target = 0.0f;
                }
            }
            arg0->flags5F0 &= ~0x200;
        }
    } else {
        if (!commandDispatchResult(0, 0x5072, 0x1A)) {
            f32 t;

            if (*arg0->buttons & 4) {
                arg0->distance = 20.0f;
            }
            if (!commandDispatchResult(0, 0x2000, 0x93)) {
                arg0->distance = 0.0f;
                return;
            }
            commandDispatch(1, 0x9000, 0x17, commandDispatchResult(1, commandDispatchResult(0, 0x2011, 0xB7) | 0x2000, 0x9C, 0x2000));
            t = (commandDispatchResult(1, commandDispatchResult(0, 0x2011, 0xB7) | 0x2000, 0x9A, 0x2000) - 300.0f) / 900.0f;
            t = (t < 0.0f) ? 0.0f : ((t > 1.0f) ? 1.0f : t);
            if (sp34 == 0) {
                arg0->rangeB = 200.0f;
                arg0->rangeA = 200.0f;
                arg0->distance = 100.0f;
            } else {
                arg0->distance = 103.0f * t + D_800A04E0;
                range = 231.0f * t;
                arg0->height = 224.0f * t + D_800A04E4;
                arg0->rangeB = range;
                arg0->rangeA = range;
            }
            commandDispatch(2, 0x9000, 6, 1, 0x20000);
            commandDispatch(2, 0x9000, 6, 0, 4);
            if (sp2C != -1) {
                arg0->current = 0.0f;
            }
            D_80088800 = 0;
            if (arg0->flags5F0 & 4) {
                source = findActorByUniqueId(0x10);
                if (source != NULL && arg0->actor->active) {
                    arg0->actor->x = source->x;
                    arg0->actor->y = source->y;
                    arg0->actor->z = source->z;
                }
            }
            if (cameraPopState(arg0, 3)) {
                arg0->flags5F0 &= ~0x200;
                func_151254F4(arg0, 0);
                arg0->flags &= ~0x01000000;
                arg0->stateData[0x198] = 0;
                arg0->state73C = 0;
                if (!arg0->locked) {
                    arg0->target = 0.0f;
                }
            }
        } else if (cameraPopState(arg0, 3) || D_80088800 == 0) {
            arg0->flags |= 4;
            D_80088800 = 1;
            func_151254F4(arg0, 0);
            arg0->stateData[0x198] = 0;
            arg0->state73C = 0;
            arg0->state = 3;
            func_15124B18(arg0);
            arg0->distance = 0.0f;
            if (!arg0->locked) {
                arg0->target = 0.0f;
            }
        }
        if (*arg0->buttons & 4) {
            arg0->distance = 0.0f;
        }
    }
}
