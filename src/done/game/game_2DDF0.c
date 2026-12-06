#include "types.h"

/*
 * Reviewed source unit: src/game/game_2DDF0.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_medium_single_function_units.md
 */

extern u8 D_800A2CD0[][3];
extern u8 D_800A2CE8[][3];
extern u8 D_800A2CEC[][3];
extern u8 D_800A2D04[][3];
extern u8 *levelSettings;
extern s16 viewColorPhase[4][3];
extern u8 viewColorPhaseStep[4][3];
extern u8 viewColorWaveAmplitude[4][3];
extern u8 viewColorLevel[4][3];
extern u8 viewColorDefaultTarget[3];
extern u8 viewColorOverrideTarget[4][3];

void func_15000940(s32 arg0) {
    s32 i;
    s32 j;
    s32 idx;

    idx = levelSettings[0x29];
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            viewColorPhase[i][j] = 0;
            viewColorPhaseStep[i][j] = D_800A2CE8[D_800A2CD0[idx][0]][j];
            viewColorWaveAmplitude[i][j] = D_800A2CEC[D_800A2CD0[idx][1]][j];
            viewColorDefaultTarget[j] = D_800A2D04[D_800A2CD0[idx][2]][j];
            viewColorLevel[i][j] = viewColorDefaultTarget[j];
            viewColorOverrideTarget[i][j] = 0;
        }
    }
}
