#include "types.h"

/*
 * Reviewed source unit: src/game/game_1B5370.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_display_transition_groups.md
 */

void func_100226F0(void *, s32);
extern s32 lightWaveCount;

typedef union LightWaveParam {
    f32 f;
    s32 i;
    u32 u;
} LightWaveParam;

typedef struct LightWave {
    u8 from[3];
    u8 to[3];
    u8 current[3];
    u8 pad9[3];
    f32 t;
    u32 type;
    f32 rate;
    struct {
        s32 unk18;
        LightWaveParam a;
        LightWaveParam b;
    } state;
} LightWave;

extern LightWave lightWaves[5];

s32 lightWaveCreate(s32 type, f32 rate, u8 r0, u8 g0, u8 b0, u8 r1, u8 g1, u8 b1) {
    if (lightWaveCount < 5) {
        lightWaves[lightWaveCount].type = type;
        lightWaves[lightWaveCount].rate = rate;
        lightWaves[lightWaveCount].from[0] = lightWaves[lightWaveCount].current[0] = r0;
        lightWaves[lightWaveCount].from[1] = lightWaves[lightWaveCount].current[1] = g0;
        lightWaves[lightWaveCount].from[2] = lightWaves[lightWaveCount].current[2] = b0;
        lightWaves[lightWaveCount].to[0] = r1;
        lightWaves[lightWaveCount].to[1] = g1;
        lightWaves[lightWaveCount].to[2] = b1;
        func_100226F0(&lightWaves[lightWaveCount].state, sizeof(lightWaves[0].state));
        lightWaveCount++;
        return lightWaveCount - 1;
    }
    return -1;
}

void lightWavesReset(void) {
    func_100226F0(lightWaves, sizeof(lightWaves));
    lightWaveCount = 0;
}

void lightWaveGetColor(s32 index, s32 *rgb) {
    LightWave *wave;

    if ((index < lightWaveCount) && (index >= 0)) {
        wave = &lightWaves[index];
        rgb[0] = wave->current[0];
        rgb[1] = wave->current[1];
        rgb[2] = wave->current[2];
    }
}

void lightWaveGetBlend(s32 index, f32 *t) {
    if ((index < lightWaveCount) && (index >= 0)) {
        *t = lightWaves[index].t;
    }
}

void lightWaveSetBlend(s32 index, f32 t) {
    if ((index < lightWaveCount) && (index >= 0)) {
        if (t > 1.0f) {
            t = 1.0f;
        } else if (t < 0.0f) {
            t = 0.0f;
        }
        lightWaves[index].t = t;
    }
}
f32 func_15047D60(f32);
s32 func_151EF610(void);
extern u8 D_800A7390[];
extern f32 frameDelta;
extern s32 frameTicks;

void lightWavesUpdate(void) {
    s32 i;

    for (i = 0; i < lightWaveCount; i++) {
        switch (lightWaves[i].type) {
        case 0:
            break;
        case 1:
            lightWaves[i].t = (func_15047D60(lightWaves[i].state.a.f) + 1.0f) * 0.5f;
            lightWaves[i].state.a.f += lightWaves[i].rate * frameDelta;
            if (lightWaves[i].state.a.f >= 6.2831855f) {
                lightWaves[i].state.a.f -= 6.2831855f;
            }
            break;
        case 2:
            if (lightWaves[i].state.b.i == 0) {
                lightWaves[i].state.b.i = -8;
                lightWaves[i].t = 1.0f;
            } else if (lightWaves[i].state.b.i < 0) {
                lightWaves[i].state.b.i += frameTicks;
                if (lightWaves[i].state.b.i >= 0) {
                    lightWaves[i].t = 0.0f;
                    if (++lightWaves[i].state.a.u >= 8) {
                        lightWaves[i].state.a.u = 0;
                    }
                    lightWaves[i].state.b.i = D_800A7390[lightWaves[i].state.a.u];
                }
            } else {
                lightWaves[i].state.b.i -= frameTicks;
                if (lightWaves[i].state.b.i < 0) {
                    lightWaves[i].state.b.i = 0;
                }
            }
            break;
        case 3:
            switch (lightWaves[i].state.a.u) {
            case 0:
                lightWaves[i].t += lightWaves[i].rate * frameTicks;
                if (lightWaves[i].state.b.f <= lightWaves[i].t) {
                    lightWaves[i].t = lightWaves[i].state.b.f;
                    if (lightWaves[i].state.b.f == 1.0f) {
                        lightWaves[i].state.b.f = !(func_151EF610() & 1) ? 0.0f : 0.5f;
                        lightWaves[i].state.a.u = 2;
                    } else {
                        lightWaves[i].state.a.u = 1;
                        lightWaves[i].state.b.i = func_151EF610() % 30 + 30;
                    }
                }
                break;
            case 1:
                lightWaves[i].state.b.i -= frameTicks;
                if (lightWaves[i].state.b.i <= 0) {
                    lightWaves[i].state.a.u = (func_151EF610() % 2) * 2;
                    if (lightWaves[i].state.a.u == 0) {
                        lightWaves[i].state.b.f = 1.0f;
                    } else {
                        lightWaves[i].state.b.f = 0.0f;
                    }
                }
                break;
            case 2:
                lightWaves[i].t -= lightWaves[i].rate * frameTicks;
                if (lightWaves[i].t <= lightWaves[i].state.b.f) {
                    lightWaves[i].t = lightWaves[i].state.b.f;
                    if (lightWaves[i].state.b.f == 0.0f) {
                        lightWaves[i].state.a.u = 3;
                        lightWaves[i].state.b.i = func_151EF610() % 30 + 30;
                    } else {
                        lightWaves[i].state.a.u = 1;
                        lightWaves[i].state.b.i = func_151EF610() % 30 + 30;
                    }
                }
                break;
            case 3:
                lightWaves[i].state.b.i -= frameTicks;
                if (lightWaves[i].state.b.i <= 0) {
                    lightWaves[i].state.a.u = 0;
                    lightWaves[i].state.b.f = !(func_151EF610() & 1) ? 0.5f : 1.0f;
                }
                break;
            }
            break;
        }
        lightWaves[i].current[0] = (u32)((u32)lightWaves[i].from[0] + (lightWaves[i].to[0] - lightWaves[i].from[0]) * lightWaves[i].t);
        lightWaves[i].current[1] = (u32)((u32)lightWaves[i].from[1] + (lightWaves[i].to[1] - lightWaves[i].from[1]) * lightWaves[i].t);
        lightWaves[i].current[2] = (u32)((u32)lightWaves[i].from[2] + (lightWaves[i].to[2] - lightWaves[i].from[2]) * lightWaves[i].t);
    }
}
