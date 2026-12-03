#include "types.h"

/*
 * Reviewed source unit: src/main/init_11FA0.c
 * Boundary evidence: docs/evidence/boundaries/main/main_allocator_transfer_controller_boundaries.md
 */

extern s32 soundFilterRequested;

void soundFilterRequest(s32 arg0) {
    soundFilterRequested = arg0;
}
extern s8 defaultSoundBus;
extern s32 soundFilterOverride;

void soundFilterSetOverride(s32 arg0) {
    s32 previous = soundFilterOverride;

    if (previous == 3) {
        defaultSoundBus = 1;
    }
    soundFilterOverride = arg0;
}
extern s32 soundFilterMode;

void soundFilterSetMode(s32 arg0) {
    soundFilterMode = arg0;
}
extern s32 soundFilterReleasing;

void soundFilterReset(void) {
    soundFilterRequested = soundFilterOverride = soundFilterMode = soundFilterReleasing = 0;
}
typedef struct {
    f32 values[2];
} MainSelectorPair;

extern MainSelectorPair soundFilterDefaultGains;
extern MainSelectorPair soundFilterDefaultFrequencies;
extern u8 *cameras;
extern u8 *levelSettings;
extern u8 levelJustLoaded;
extern f32 frameDelta;
extern f32 soundFilterFrequencies[2];
extern f32 soundFilterGains[2];
extern f32 soundFilterVolume;
extern f32 D_80042794;
extern f32 soundFilterPhase;
f32 func_85047D60(f32);
void sequencePlayerSetVolumeScale(u8, f32, f32);
void func_80008B60(u8, u8, u8, u8, s32);

void soundFilterUpdate(void) {
    extern f32 D_80042784;
    s32 i;
    f32 volume = 0.0f;
    s32 selector;
    MainSelectorPair gains = soundFilterDefaultGains;
    MainSelectorPair frequencies = soundFilterDefaultFrequencies;
    f32 scale;

    selector = soundFilterRequested;
    if ((*(u32 *)(cameras + 0x5F0) & 1) && !(levelSettings[0x2A] & 1)) {
        selector = 1;
    }
    if (soundFilterOverride != 0) {
        selector = soundFilterOverride;
    } else if (soundFilterMode != 0) {
        selector = soundFilterMode;
    }
    if (selector == 6) {
        selector = 0;
    }
    switch (selector) {
        case 1:
            volume = (13.0f - soundFilterVolume) + soundFilterVolume;
            soundFilterReleasing = 0;
            gains.values[0] = 127.0f;
            frequencies.values[0] = soundFilterFrequencies[0] + ((519.0f + func_85047D60(soundFilterPhase * 0.052359879f) * 200.0f) - soundFilterFrequencies[0]);
            break;
        case 2:
            soundFilterReleasing = 0;
            volume = 70.0f;
            gains.values[0] = 127.0f;
            frequencies.values[0] = func_85047D60(soundFilterPhase * 0.34906584f) * 200.0f + 450.0f;
            break;
        case 3:
            volume = (52.0f - soundFilterVolume) * 0.08f + soundFilterVolume;
            soundFilterReleasing = 0;
            gains.values[0] = soundFilterGains[0] + (127.0f - soundFilterGains[0]) * 0.08f;
            frequencies.values[0] = soundFilterFrequencies[0] + ((436.0f + func_85047D60(soundFilterPhase * 0.122173049f) * 282.0f) - soundFilterFrequencies[0]) * 0.08f;
            defaultSoundBus = 0;
            break;
        case 4:
            soundFilterReleasing = 4;
            gains.values[1] = 127.0f;
            if (levelJustLoaded != 0) {
                frequencies.values[1] = 400.0f;
            } else {
                frequencies.values[1] = D_80042784 + (400.0f - D_80042784);
            }
            defaultSoundBus = 0;
            break;
        case 5:
            gains.values[1] = 127.0f;
            frequencies.values[1] = 520.0f;
            defaultSoundBus = 0;
            break;
        default:
            if (soundFilterReleasing == 4) {
                frequencies.values[1] = D_80042784 + (11000.0f - D_80042784) * 0.05f;
                if (frequencies.values[1] < 9000.0f) {
                    soundFilterReleasing = 4;
                } else {
                    soundFilterReleasing = 0;
                    defaultSoundBus = 1;
                }
            }
            break;
    }
    soundFilterPhase += frameDelta;
    if (volume != soundFilterVolume || D_80042794 != 1.0f) {
        scale = volume / 127.0f;
        for (i = 0; i < 3; i++) {
            sequencePlayerSetVolumeScale((u8)i, scale, 1.0f);
        }
        soundFilterVolume = volume;
        D_80042794 = 1.0f;
    }
    for (i = 0; i < 2; i++) {
        if (frequencies.values[i] != soundFilterFrequencies[i]) {
            func_80008B60((u8)i, (u8)i, 9, 0, (s32)frequencies.values[i]);
            soundFilterFrequencies[i] = frequencies.values[i];
        }
        if (gains.values[i] != soundFilterGains[i]) {
            func_80008B60((u8)i, (u8)i, 8, 0, (s32)gains.values[i]);
            soundFilterGains[i] = gains.values[i];
        }
    }
    soundFilterRequested = 0;
}
