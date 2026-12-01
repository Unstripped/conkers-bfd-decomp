#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_139FC0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_call_connected_segments_continued.md
 *
 * TODO: Implement these source-unit functions:
 * - func_1510CE60
 * - textureResourceLoad
 * - func_1510D404
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct Game139FC0LevelEntry {
    u8 pad0[0x5F0];
    s32 flags5F0;
    u8 pad5F4[0x3AC];
} Game139FC0LevelEntry;
extern Game139FC0LevelEntry *cameras;
extern s32 frameTicks;
extern u16 viewColorPhase[][3];
extern u8 viewColorPhaseStep[][3], viewColorWaveAmplitude[][3], viewColorLevel[][3], viewColorDefaultTarget[], D_800D9EB8[][3];
extern u8 viewPrimColor[][3], viewEnvColor[][3];

void func_1510CB10(s32 arg0) {
    s32 index;
    s32 step;
    s32 value;
    s32 target;
    s32 enabled;
    s32 magnitude;
    f32 wave;
    s32 adjustment;

    if (cameras[arg0].flags5F0 & 1) {
        enabled = D_800D9EB8[arg0][0];
        step = frameTicks * 2;
        for (index = 0; index < 3; index++) {
            value = viewColorLevel[arg0][index];
            if (enabled != 0) {
                target = D_800D9EB8[arg0][index];
            } else {
                target = viewColorDefaultTarget[index];
            }
            if (target - value != 0) {
                if (target - value < 0) {
                    magnitude = -(target - value);
                } else {
                    magnitude = target - value;
                }
                if (magnitude < step) {
                    value = target;
                } else if (target - value < 0) {
                    value -= step;
                } else {
                    value += step;
                }
                viewColorLevel[arg0][index] = value;
            }
            wave = viewColorWaveAmplitude[arg0][index] * func_150489B0(viewColorPhase[arg0][index] >> 4);
            adjustment = (s32)wave + value - 127;
            if (adjustment >= 0) {
                viewPrimColor[arg0][index] += adjustment;
            } else {
                viewEnvColor[arg0][index] -= adjustment;
            }
            if (viewPrimColor[arg0][index] >= 128) {
                viewPrimColor[arg0][index] = 127;
            }
            if (viewEnvColor[arg0][index] >= 128) {
                viewEnvColor[arg0][index] = 127;
            }
            viewColorPhase[arg0][index] += viewColorPhaseStep[arg0][index];
            viewColorPhase[arg0][index] &= 0xFFF;
        }
        D_800D9EB8[arg0][0] = 0;
    }
}



typedef struct Game139FC0Command {
    u32 w0;
    u32 w1;
} Game139FC0Command;

#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
Game139FC0Command *func_1510CDB8(Game139FC0Command *arg0, s32 arg1, s32 arg2, s32 arg3) {
    { Game139FC0Command *command = arg0++; command->w0 = _SHIFTL(0xFA, 24, 8) | _SHIFTL(0xF2, 8, 8) | _SHIFTL(0, 0, 8); command->w1 = _SHIFTL(viewPrimColor[arg3][0], 24, 8) | _SHIFTL(viewPrimColor[arg3][1], 16, 8) | _SHIFTL(viewPrimColor[arg3][2], 8, 8) | _SHIFTL(arg1, 0, 8); }
    { Game139FC0Command *command = arg0++; command->w0 = _SHIFTL(0xFB, 24, 8); command->w1 = _SHIFTL(viewEnvColor[arg3][0], 24, 8) | _SHIFTL(viewEnvColor[arg3][1], 16, 8) | _SHIFTL(viewEnvColor[arg3][2], 8, 8) | _SHIFTL(arg2, 0, 8); }
    return arg0;
}
void *func_10003C40(s32, s32, s32, s32);
s32 textureResourceLoad(s32, s32 *, s32, s32);

#pragma GLOBAL_ASM("asm/nonmatchings/game_139FC0/func_1510CE60.s")
void func_10004074(s32);
void func_10004514(s32, s32, s32, s32);
void func_10006240(s32, void *, s32);
u8 *func_1510D374(s32);
u8 *func_10003C6C(s32, s32, s32, s32, s32);
extern u8 D_80091D20;
extern u16 D_800B87A0[];
extern u8 D_800D9F68[];
extern s32 D_800B0E58[];
extern s8 D_800BC448[];
extern s32 D_800D9F58, D_800D9F5C, D_8003809C;
extern u8 D_800DBDBA;

#pragma GLOBAL_ASM("asm/nonmatchings/game_139FC0/textureResourceLoad.s")
extern u8 D_1A37E0;
extern u8 D_80091D20;

/* Descriptive role: flat_asset_rom_address.
 * Evidence: docs/evidence/assets/naming/model_resource_role_names.md.
 */
u8 *func_1510D374(s32 resourceIndex) {
    u8 *romAddress;
    s32 sizeIndex;

    romAddress = &D_1A37E0;
    sizeIndex = 0;
    while (sizeIndex < resourceIndex) {
        romAddress += ((u16 *)&D_80091D20)[sizeIndex];
        sizeIndex++;
    }
    return romAddress;
}
void func_10004074(s32);
void func_10006240(s32, void *, s32);
void func_150AD770(void);
extern s32 D_8003809C, activityCode;
extern s32 D_800B0E58[];
extern s8 D_800BC448[];
extern s32 D_800D9F58, D_800D9F5C, D_800DBDBC;
extern u8 D_800D9F60, D_800DBDBA;

#pragma GLOBAL_ASM("asm/nonmatchings/game_139FC0/func_1510D404.s")
extern s8 D_800BC448[];

/* Descriptive role: flat_asset_update_nonzero_state.
 * Evidence: docs/evidence/assets/naming/model_resource_role_names.md.
 */
void func_1510D608(s32 resourceIndex, s32 stateBits) {
    s8 *resourceState;
    s8 previousState;

    resourceState = &D_800BC448[resourceIndex];
    previousState = *resourceState;
    if (previousState != 0) {
        *resourceState = (previousState & 0x40) | stateBits;
    }
}
