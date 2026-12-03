#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_E3C90.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons.md
 */

typedef struct {
    u8 pad0[0x65];
    u8 camera;
} ScriptCameraOwner;

typedef struct {
    u8 pad0[0x2C];
    s32 mode;
    u8 pad30[0x54];
    s32 flags;
    u8 pad88[0xAC];
    s32 field134;
    u8 pad138[0x58];
    f32 angle;
    u8 pad194[0x20];
    s16 state;
    u8 pad1B6[0x86];
    s8 locked;
    u8 camera;
    u8 pad23E[0x10A];
    f32 heightA;
    f32 heightB;
    u8 pad350[0x1C];
    u16 *settings;
    u8 pad370[0x4];
    f32 scale;
    u8 pad378[0x58];
    ScriptCameraOwner *owner;
    u8 pad3D4[0x21C];
    s32 scriptFlags;
    u8 pad5F4[0x80];
    f32 field674;
} ScriptCameraActor;

s32 commandDispatchResult(s32 count, ...);
void commandDispatch(s32 count, ...);
void func_15124B18(void *);
void func_151254F4(void *, s32);
extern s32 D_80088710;
extern f32 D_8009FCF0;
extern f32 D_8009FCF4;

void func_150B67E0(ScriptCameraActor *arg0) {
    s32 active;
    s32 slot;
    s32 i;
    s32 *scriptId;

    scriptId = &D_80088710;
    if (commandDispatchResult(0, 0x503C, 0x1A) == 0) {
        if (cameraPushState(arg0, arg0->mode, 0, 0, 0) != 0) {
            arg0->flags |= 0x20000;
            arg0->flags &= ~4;
            arg0->state = 3;
            func_15124B18(arg0);
            arg0->locked = 1;
        }
        arg0->scale = D_8009FCF0;
        arg0->heightA = 450.0f;
        arg0->heightB = 450.0f;
    } else {
        commandDispatch(0, 0x4000, 0);
        if (arg0->mode == 1 && cameraPopState(arg0, 0) != 0) {
            arg0->state = 2;
            func_15124B18(arg0);
        }
        if (commandDispatchResult(1, 0x4024, 6, 0x2000) != 0) {
            *scriptId = 0x9003;
        } else if (commandDispatchResult(1, 0x4025, 6, 0x2000) != 0) {
            *scriptId = 0x9009;
        } else if (commandDispatchResult(1, 0x4026, 6, 0x2000) != 0) {
            *scriptId = 0x900A;
        } else if (commandDispatchResult(1, 0x4027, 6, 0x2000) != 0) {
            *scriptId = 0x900B;
        }
        if (*scriptId != 0x3E7) {
            commandDispatch(5, 0x4000, 4, 2, 0, *scriptId & 0xFFF, 0, 0);
        }
        i = 0;
        do {
            if (commandDispatchResult(1, i + 0x400C, 6, 0x2000) != 0 || commandDispatchResult(1, 0x4014, 6, 0x2000) != 0) {
                commandDispatch(1, 0x2000, 0x3B, 2);
            }
            i++;
        } while (i != 3);
        if (commandDispatchResult(1, 0x4000, 6, 0x2000) != 0) {
            commandDispatch(2, 0x9000, 6, 1, 0x80000);
            commandDispatch(1, 0x9000, 0x10, 0x55);
        } else {
            commandDispatch(2, 0x9000, 6, 0, 0x80000);
            commandDispatch(1, 0x9000, 0x10, 0);
        }
    }
    active = commandDispatchResult(0, commandDispatchResult(0, 0x200A, 0xB7) | 0x2000, 0xBC);
    slot = commandDispatchResult(0, 0x2000, 0xBB);
    if (active != 0 && slot != -1) {
        arg0->scriptFlags |= 0x100;
    } else {
        arg0->scriptFlags &= ~0x100;
    }
    if (active != 0 && slot != -1) {
        if (cameraPushState(arg0, arg0->mode, 0, 0, 3) != 0) {
            arg0->flags |= 0x100002;
            arg0->field674 = 0.0f;
            func_151254F4(arg0, arg0->owner->camera - 1);
            arg0->field134 = 0;
        }
        arg0->scale = D_8009FCF4;
        arg0->heightB = 450.0f;
        arg0->heightA = 450.0f;
        if (*arg0->settings & 4) {
            arg0->angle = 0.0f;
        } else {
            arg0->angle = 135.0f;
        }
    } else if (cameraPopState(arg0, 3) != 0) {
        func_151254F4(arg0, arg0->camera);
        arg0->field674 = 0.0f;
        arg0->angle = 0.0f;
    }
}
