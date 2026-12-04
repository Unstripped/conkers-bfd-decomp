#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1D2480.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_composite_emitter_timed_groups.md
 */

typedef struct Game1D2480Effect {
    u8 pad_0[0x10];
    s32 field_10;
    s8 field_14;
    s8 field_15;
    s8 field_16;
    s8 field_17;
    s8 field_18;
    u8 field_19;
    s8 field_1A;
} Game1D2480Effect;

Game1D2480Effect *func_151A4FD0(s32 kind, s32 lifetime, s32 intensity, s32 arg3,
                                s32 arg4, s32 arg5, u8 arg6, s32 arg7) {
    Game1D2480Effect *effect;

    effect = func_15167A68(0x5A, 0, arg7 + 0x20, 0, 0xFF, 1);
    if (effect == 0) {
        return 0;
    }
    effect->field_14 = (s8)kind;
    effect->field_10 = lifetime;
    effect->field_15 = (s8)intensity;
    effect->field_16 = (s8)arg3;
    effect->field_17 = arg4;
    effect->field_19 = arg6;
    effect->field_18 = 0;
    effect->field_1A = (s8)arg5;
    return effect;
}
void func_10011FA0(s32, void *);
extern s32 frameTicks;

void func_151A5070(u8 *effect) {
    s32 temp_v0;
    s32 temp_t8;
    s32 var_v0;

    temp_v0 = *(s32 *)((u8 *)effect + 0x10);
    if (temp_v0 != 0) {
        temp_v0 -= frameTicks;
        if (temp_v0 <= 0) {
            effectNodeDestroy(effect);
            return;
        }
        *(s32 *)((u8 *)effect + 0x10) = temp_v0;
    }
    if (*(u8 *)((u8 *)effect + 0x19) == 0) {
        func_10011FA0(2, effect);
    }
    var_v0 = *(u8 *)((u8 *)effect + 0x15);
    temp_t8 = frameTicks << 1;
    if (*(u8 *)((u8 *)effect + 0x18) == 0) {
        var_v0 -= temp_t8;
        if (var_v0 < 0x90) {
            var_v0 = 0x90;
            *(u8 *)((u8 *)effect + 0x18) = 1;
        }
    } else {
        var_v0 += temp_t8;
        if (var_v0 >= 0x100) {
            var_v0 = 0xFF;
            *(u8 *)((u8 *)effect + 0x18) = 0;
        }
    }
    *(u8 *)((u8 *)effect + 0x15) = (u8)var_v0;
}
typedef void (*Func151A5130Callback)(s32 arg0, void *arg1, s16 arg2, s32 arg3);
extern Func151A5130Callback D_8008F900[];

void func_151A5130(s32 arg0, void *effect, s16 arg2, s32 arg3) {
    D_8008F900[((u8 *) effect)[0x14]](arg0, effect, arg2, arg3);
}
#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))

typedef struct Game1D2480Command {
    u32 w0;
    u32 w1;
} Game1D2480Command;

typedef struct Game1D2480View {
    u8 pad0[4];
    f32 width;
    f32 height;
    u8 padC[0x18];
    f32 top;
    u8 pad28[4];
    f32 left;
    u8 pad30[0x150];
} Game1D2480View;

Game1D2480Command *viewScissorEmit(Game1D2480Command *, s16, s32, s32, s32, s32);
Game1D2480Command *effectGfxSetOtherMode(Game1D2480Command *, s32, s32, u8 *);
extern s32 framebuffers[];
extern s32 framebufferWidth;
extern Game1D2480View *renderViews;
extern u8 drawBufferIndex;

void func_151A5170(Game1D2480Command *arg0, Game1D2480Effect *arg1, s32 arg2) {
    s32 y;
    s32 pass;
    s32 left;
    s32 columns;
    s32 rows;
    s32 width;
    s32 height;
    u8 sync;

    { Game1D2480Command *command = arg0++; command->w0 = 0xE7000000; command->w1 = 0; }
    { Game1D2480Command *command = arg0++; command->w0 = 0xFC119623; command->w1 = 0xFF2FFFFF; }
    { Game1D2480Command *command = arg0++; command->w0 = _SHIFTL(0xFA, 24, 8) | _SHIFTL(1, 8, 8) | _SHIFTL(0, 0, 8); command->w1 = _SHIFTL((u8)arg1->field_15, 24, 8) | _SHIFTL((u8)arg1->field_16, 16, 8) | _SHIFTL((u8)arg1->field_17, 8, 8) | _SHIFTL(0xFF, 0, 8); }
    viewScissorEmit(arg0, arg2, 0, 0, 0, 3);
    sync = 0;
    arg0 = effectGfxSetOtherMode(arg0, 0xC00, 0x0F0A4004, &sync);
    width = renderViews[(u8)arg1->field_1A].width;
    height = renderViews[(u8)arg1->field_1A].height;
    for (pass = 0; pass < 2; pass++) {
        if (pass == 0) {
            left = renderViews[(u8)arg1->field_1A].left;
            rows = 8;
            columns = (width > 256) ? 256 : width;
        } else {
            if (width <= 256) {
                break;
            }
            columns = width - 256;
            rows = 0x36;
            left = renderViews[(u8)arg1->field_1A].left + 256.0f;
        }
        y = renderViews[(u8)arg1->field_1A].top;
        while (y < renderViews[(u8)arg1->field_1A].top + height) {
            if (renderViews[(u8)arg1->field_1A].top + height < y + rows) {
                rows = renderViews[(u8)arg1->field_1A].top + height - y;
            }
            { Game1D2480Command *command = arg0++; command->w0 = 0xE7000000; command->w1 = 0; }
            { Game1D2480Command *command = arg0++; command->w0 = _SHIFTL(0xFD, 24, 8) | _SHIFTL(0, 21, 3) | _SHIFTL(2, 19, 2) | _SHIFTL(framebufferWidth - 1, 0, 12); command->w1 = framebuffers[drawBufferIndex]; }
            { Game1D2480Command *command = arg0++; command->w0 = _SHIFTL(0xF5, 24, 8) | _SHIFTL(0, 21, 3) | _SHIFTL(2, 19, 2) | _SHIFTL(((columns * 2) + 7) >> 3, 9, 9) | _SHIFTL(0, 0, 9); command->w1 = _SHIFTL(7, 24, 3) | _SHIFTL(0, 20, 4) | _SHIFTL(2, 18, 2) | _SHIFTL(0, 14, 4) | _SHIFTL(0, 10, 4) | _SHIFTL(2, 8, 2) | _SHIFTL(0, 4, 4) | _SHIFTL(0, 0, 4); }
            { Game1D2480Command *command = arg0++; command->w0 = _SHIFTL(0xF4, 24, 8) | _SHIFTL(left << 2, 12, 12) | _SHIFTL(y << 2, 0, 12); command->w1 = _SHIFTL(7, 24, 3) | _SHIFTL((left + columns - 1) << 2, 12, 12) | _SHIFTL(((y + rows) - 1) << 2, 0, 12); }
            { Game1D2480Command *command = arg0++; command->w0 = _SHIFTL(0xF5, 24, 8) | _SHIFTL(0, 21, 3) | _SHIFTL(2, 19, 2) | _SHIFTL(((columns * 2) + 7) >> 3, 9, 9) | _SHIFTL(0, 0, 9); command->w1 = _SHIFTL(0, 24, 3) | _SHIFTL(0, 20, 4) | _SHIFTL(2, 18, 2) | _SHIFTL(0, 14, 4) | _SHIFTL(0, 10, 4) | _SHIFTL(2, 8, 2) | _SHIFTL(0, 4, 4) | _SHIFTL(0, 0, 4); }
            { Game1D2480Command *command = arg0++; command->w0 = _SHIFTL(0xF2, 24, 8) | _SHIFTL(0, 12, 12) | _SHIFTL(0, 0, 12); command->w1 = _SHIFTL(0, 24, 3) | _SHIFTL(columns << 2, 12, 12) | _SHIFTL(rows << 2, 0, 12); }
            { Game1D2480Command *command = arg0++; command->w0 = _SHIFTL(0xE4, 24, 8) | _SHIFTL((left + columns) << 2, 12, 12) | _SHIFTL((y + rows) << 2, 0, 12); command->w1 = _SHIFTL(0, 24, 3) | _SHIFTL(left << 2, 12, 12) | _SHIFTL(y << 2, 0, 12); }
            { Game1D2480Command *command = arg0++; command->w0 = _SHIFTL(0xE1, 24, 8); command->w1 = _SHIFTL(0, 16, 16) | _SHIFTL(0, 0, 16); }
            { Game1D2480Command *command = arg0++; command->w0 = _SHIFTL(0xF1, 24, 8); command->w1 = _SHIFTL(1 << 10, 16, 16) | _SHIFTL(1 << 10, 0, 16); }
            y += rows;
        }
    }
    { Game1D2480Command *command = arg0++; command->w0 = 0xE7000000; command->w1 = 0; }
    effectGfxSetOtherMode(arg0, 0x2C00, 0x0F0A4004, &sync);
}
extern void (*D_8008F904[])(void *, s32, u8);

void func_151A55D4(void *effect, s32 arg1, u8 arg2) {
    void (*temp_v0)(void *, s32, u8);

    temp_v0 = D_8008F904[*(u8 *)((u8 *)effect + 0x19)];
    if (temp_v0 != 0) {
        temp_v0(effect, arg1, arg2);
    }
}
extern void effectBroadcastMessage(s32 *arg0, s32 arg1, s32 arg2, u8 arg3);
typedef struct {
    s32 value;
} Game1D2480DispatchDescriptor;
extern Game1D2480DispatchDescriptor D_800A8D70;

void func_151A561C(s32 arg0, u8 arg1) {
    Game1D2480DispatchDescriptor sp1C;

    sp1C = D_800A8D70;
    effectBroadcastMessage(&sp1C.value, 1, arg0, arg1);
}
