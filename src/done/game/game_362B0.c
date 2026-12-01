#include "types.h"

/*
 * Reviewed source unit: src/game/game_362B0.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_next_compact_units.md
 */

typedef struct Game362B0Sample {
    f32 component0;
    f32 component1;
    f32 component2;
} Game362B0Sample;

typedef struct Game362B0Preset {
    f32 force00;
    f32 damping04;
    f32 scale08;
    u8 unknown0C[0x8];
    s16 initial14;
    u8 unknown16;
    u8 state17;
} Game362B0Preset;

extern s32 func_10003C40(s32, s32, s32, s32);
extern u8 waveBankPreset[];
extern Game362B0Sample *waveSamples[];
extern Game362B0Preset wavePresets[];

extern s8 waveBankCount;

void func_15008E00(void) {
    waveBankCount = 0;
}
void func_15008E10(s32 preset) {
    s32 i;

    waveBankPreset[(u8)waveBankCount] = preset;
    waveSamples[(u8)waveBankCount] =
        (Game362B0Sample *)func_10003C40(0x1E0, 1, 0, 0);
    for (i = 0; i < 40; i++) {
        waveSamples[(u8)waveBankCount][i].component0 = 0.0f;
        waveSamples[(u8)waveBankCount][i].component2 =
            waveSamples[(u8)waveBankCount][i].component1 =
                waveSamples[(u8)waveBankCount][i].component0;
    }
    waveSamples[(u8)waveBankCount][39].component2 =
        (f32)wavePresets[preset].initial14;
    wavePresets[preset].state17 = 0;
    waveBankCount = (u8)waveBankCount + 1;
}
