#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_EBD00.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_continued.md
 */

typedef struct GameEBD00Actor {
    u8 pad0[0x2C];
    s32 field2C;
    u8 pad30[0x54];
    volatile s32 field84;
    u8 pad88[0xAC];
    s32 field134;
    u8 pad138[0x58];
    f32 field190;
    u8 pad194[0x1B4];
    f32 field348;
    f32 field34C;
    u8 pad350[0x24];
    f32 field374;
    u8 pad378[0x2FC];
    f32 field674;
    u8 pad678[0xC4];
    s16 field73C;
} GameEBD00Actor;

void func_151254F4(void *, s32);
s32 commandDispatchResult(s32, s32, s32);
void commandDispatch(s32, s32, s32);
extern f32 D_800A00B0;
extern f32 D_800A00B4;
extern u8 D_800CC335;

void func_150BE850(GameEBD00Actor *arg0) {
    struct {
        s32 sp28;
        s32 pad;
    } state;
    s32 temp_v0;
    f32 value;
    s32 group;

    group = commandDispatchResult(0, 0x2006, 0xB7);
    state.sp28 = commandDispatchResult(0, group | 0x2000, 0xBC);
    temp_v0 = commandDispatchResult(0, 0x2000, 0xBB);
    if (state.sp28 != 0 && temp_v0 != -1) {
        commandDispatch(0, 0x400E, 1);
        if (arg0->field2C != 8) {
            func_1512868C((u8 *)arg0);
        }
        if (cameraPushState(arg0, 8, 0, arg0->field134, 3) != 0) {
            func_151254F4(arg0, D_800CC335 - 1);
            *(s32 *)((u8 *)arg0 + 0x84) |= 0x01000200;
            arg0->field73C = 0;
            arg0->field84 = *(s32 *)((u8 *)arg0 + 0x84) & ~4;
            arg0->field674 = 0.0f;
        }
        value = D_800A00B0;
        arg0->field374 = D_800A00B4;
        arg0->field348 = value;
        arg0->field34C = value;
        arg0->field190 = 0.0f;
        cameraUpdateTargetYawDelta((struct108 *)arg0);
        return;
    }
    if (cameraPopState(arg0, 3) != 0) {
        func_151254F4(arg0, 0);
        arg0->field674 = 0.0f;
        commandDispatch(0, 0x400E, 0);
    }
}
