#include "types.h"
#include "libultra_os.h"

/*
 * Reviewed source unit: src/main/init_B1B0.c
 * Boundary evidence: docs/evidence/boundaries/main/main_audio_driver_sequence_boundaries.md
 *
 * TODO: Implement these source-unit functions:
 * - func_8000CEAC
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct SequenceRecordState {
    s32 index;
    s32 id;
    void *field8;
    void *fieldC;
    struct SequenceRecordState *owner;
    u8 ownerSync;
    u8 pauseMode;
    u8 pad16[2];
    s32 startMask;
    s32 fadeMask;
    s32 field20;
    s32 field24;
    s32 volumeOverride;
    s32 target;
    s32 current;
    s32 callbackState;
    s32 zeroVolumeMask;
    u8 trackVolume[0x10];
    u16 current4C;
    u16 value;
    s16 duration;
    u16 current52;
    u16 target54;
    s16 duration56;
    u16 current58;
    u16 target5A;
    s16 duration5C;
    u8 pad5E[2];
    struct SequenceRecordState *queued;
} SequenceRecordState;

extern SequenceRecordState *channelSequenceRecords[];
extern SequenceRecordState *D_800417BC[];

SequenceRecordState *sequenceChannelRecordById(s32 id) {
    s32 index;

    index = 0;
    for (;;) {
        if (channelSequenceRecords[index] != 0 && id == channelSequenceRecords[index]->id) {
            return channelSequenceRecords[index];
        }
        index++;
        if (D_800417BC == &channelSequenceRecords[index]) {
            return 0;
        }
    }
}
SequenceRecordState *sequenceRecordById(s32 id) {
    s32 index;
    SequenceRecordState *child;

    index = 0;
    do {
        if (channelSequenceRecords[index] != 0 && id == channelSequenceRecords[index]->id) {
            return channelSequenceRecords[index];
        }
        index++;
    } while (index < 3);
    index = 0;
    for (;;) {
        if (channelSequenceRecords[index] != 0) {
            child = channelSequenceRecords[index]->queued;
            if (child != 0 && id == child->id) {
                return child;
            }
        }
        index++;
        if (D_800417BC == &channelSequenceRecords[index]) {
            return 0;
        }
    }
}
void sequenceClearOwnerRefs(SequenceRecordState *finished) {
    s32 index;
    SequenceRecordState *child;

    index = 0;
    for (;;) {
        if (channelSequenceRecords[index] != 0) {
            if (finished == channelSequenceRecords[index]->owner) {
                channelSequenceRecords[index]->owner = channelSequenceRecords[index];
            }
            child = channelSequenceRecords[index]->queued;
            if (child != 0 && finished == child->owner) {
                child->owner = child;
            }
        }
        index++;
        if (D_800417BC == &channelSequenceRecords[index]) {
            return;
        }
    }
}
typedef s32 (*SequenceCallback)(s32, s32, f32, f32, f32);

typedef struct {
    u16 volume;
    u8 pad2[2];
    s32 flags;
    SequenceCallback callback;
    u8 markerCount;
    u8 padD[3];
} SequenceVolumeEntry;

extern SequenceVolumeEntry sequenceVolumeEntries[];
extern u8 __osRdbWriteOK[];
extern u8 D_8002B9F4[];
extern SequenceRecordState sequenceRecordPool[];
extern u8 sequenceEventQueues[];
void func_800226F0(void *, s32);

SequenceRecordState *sequenceRecordAlloc(s32 id) {
    s32 index;

    index = 0;
    for (;;) {
        if (sequenceRecordPool[index].id == -1) {
            func_800226F0(&sequenceRecordPool[index], 0x64);
            sequenceRecordPool[index].index = -1;
            if (id < 0x96) {
                sequenceRecordPool[index].target = sequenceVolumeEntries[id].volume;
            } else {
                sequenceRecordPool[index].target = 0x6590;
            }
            sequenceRecordPool[index].current = sequenceRecordPool[index].target;
            sequenceRecordPool[index].value = sequenceRecordPool[index].current4C = sequenceRecordPool[index].current52 =
                sequenceRecordPool[index].target54 = sequenceRecordPool[index].current58 = sequenceRecordPool[index].target5A = 0x8000;
            sequenceRecordPool[index].id = id;
            sequenceRecordPool[index].field8 = __osRdbWriteOK;
            sequenceRecordPool[index].fieldC = D_8002B9F4;
            sequenceRecordPool[index].owner = &sequenceRecordPool[index];
            return &sequenceRecordPool[index];
        }
        index++;
        if ((SequenceRecordState *)sequenceEventQueues == &sequenceRecordPool[index]) {
            return 0;
        }
    }
}
SequenceRecordState *sequenceRecordAlloc(s32);
void sequenceClearOwnerRefs(SequenceRecordState *);

void sequenceRecordEnqueue(SequenceRecordState *incoming, SequenceRecordState *outgoing) {
    SequenceRecordState *found;
    SequenceRecordState **slot;
    SequenceRecordState *record;
    s32 i;

    found = 0;
    i = 0;
    if (outgoing != 0) {
        slot = &outgoing;
        record = (*slot)->queued;
        if (record != 0 && incoming != record) {
            if (record->id == incoming->id) {
                incoming->id = -1;
                return;
            }
            record->id = -1;
        }
        (*slot)->queued = incoming;
        return;
    }
    do {
        if (found == 0 && ((record = channelSequenceRecords[i]) == 0 ||
                          (record->id <= 0 && record->queued == 0))) {
            found = sequenceRecordAlloc(0);
            if (found != 0) {
                found->index = i;
                found->queued = incoming;
                channelSequenceRecords[i] = found;
            } else {
                incoming->id = -1;
                return;
            }
        } else if (found == 0) {
            slot = &channelSequenceRecords[i];
            record = *slot;
            if (record != 0 && record->queued != 0 && record->queued->id == 0) {
                found = (SequenceRecordState *)-1;
                sequenceClearOwnerRefs(record->queued);
                (*slot)->queued->id = -1;
                (*slot)->queued->index = -1;
                (*slot)->queued = incoming;
            }
        }
        i++;
    } while (i != 3);
}
s32 sequenceGetPlayingIds(s32 *outIds) {
    s32 count;
    s32 index;

    count = 0;
    for (index = 0; index < 12; index++) {
        if (sequenceRecordPool[index].id != -1 && sequenceRecordPool[index].index != -1 && count < 3) {
            *outIds = sequenceRecordPool[index].id;
            outIds++;
            count++;
        }
    }
    return count;
}
extern s32 sequenceEventFlags;
extern s32 currentLevel;
void func_800085B8(u8, s32, u8);
void func_800088F0(u8, s32, s32);
void sequenceChannelsFadeVolume(u8, s32, u8, s32);
void soundFilterRequest(s32);
s32 func_8000E704(s32, s32, s32);

s32 func_8000B638(s32 callbackState, s32 channel, s32 unusedX, s32 unusedY) {
    s32 bit2;
    SequenceRecordState *record;

    bit2 = callbackState & 2;
    callbackState &= 1;
    record = channelSequenceRecords[(u8)channel];
    if (record == 0 || record->current < 0x1F4) {
        sequenceEventFlags &= ~1;
    }
    if (sequenceEventFlags & 1) {
        if (callbackState == 0) {
            func_800088F0(((u8 *)&channel)[3], 0x8000, 1);
            if (currentLevel == 1 || currentLevel == 0xC) {
                sequenceChannelsFadeVolume(channel, 0x7000, 0, 0);
            } else if (currentLevel != 7) {
                sequenceChannelsFadeVolume(channel, 0xCA, 0, 0);
            }
            func_800085B8(channel, 0xF, 1);
        }
        callbackState = 1;
    } else if (callbackState != 0) {
        func_800088F0(channel, 0x8000, 0);
        if (currentLevel == 1 || currentLevel == 0xC) {
            sequenceChannelsFadeVolume(channel, 0x7000, 0xFF, 0);
        } else if (currentLevel != 7) {
            sequenceChannelsFadeVolume(channel, 0xCA, 0xFF, 0);
        }
        func_800085B8(channel, 0xF, 0);
        callbackState = 0;
    }
    if (currentLevel == 0x27) {
        soundFilterRequest(4);
        if (bit2 == 0) {
            bit2 = 2;
            func_8000E704(1, 1, 0xFFFF);
        }
    } else if (bit2 != 0) {
        func_8000E704(1, 0, 0xFFFF);
        bit2 = 0;
    }
    return bit2 | callbackState;
}
void sequenceSetTargetVolume(s32, s32);
extern struct108 *cameras;

s32 func_8000B830(s32 callbackState, s32 channel, s32 unusedX, s32 unusedY) {
    s32 flag;

    flag = cameras->unk5F0 & 1;
    if (flag != 0 && callbackState == 0) {
        callbackState = 1;
        sequenceSetTargetVolume(0x10, 0x3E8);
    } else if (flag == 0 && callbackState != 0) {
        callbackState = 0;
        sequenceSetTargetVolume(0x10, 0x4650);
    }
    return callbackState;
}
extern s32 D_80041F08;
extern s32 D_80041F0C;
s32 sequenceCallbackEventTracks(s32, u8, f32, f32, f32);
s32 sequenceSetTrackVolumePercent(s32, s32, s32, s32);
s32 sequenceSetTrackVolumeNow(s32, s32, s32);
void sequenceSetVolumeScale(s32, s32, s32);

s32 func_8000B8B8(s32 callbackState, u8 channel, f32 x, f32 y, f32 z) {
    s32 volume;

    if (currentLevel == 4) {
        if ((callbackState & 1) && D_80041F0C == 0) {
            sequenceSetTrackVolumePercent(0x13, 0, 0x1000, 0);
            callbackState &= ~1;
        } else if (D_80041F0C != 0) {
            volume = D_80041F08 / D_80041F0C / 80;
            if (volume >= 0x65) {
                volume = 0x64;
            }
            sequenceSetTrackVolumeNow(0x13, volume, 0x1000);
            callbackState |= 1;
        }
        D_80041F08 = 0;
        D_80041F0C = 0;
        if (!(callbackState & 2)) {
            sequenceSetVolumeScale(0x13, 0, 1);
            sequenceSetVolumeScale(0x13, 0x8000, 0);
            callbackState |= 2;
        }
        return callbackState;
    }
    return sequenceCallbackEventTracks(callbackState, channel, x, y, z);
}
s32 soundListenerPanVolume(s32, s32, s32, s32, s32, s32, s32 *, s32 *, s32 *);

s32 sequenceCallbackTracksFadeInNearPoint(s32 callbackState, s32 channel, f32 x, f32 y, f32 z) {
    s32 volume;
    s32 pan;
    s32 state;

    state = callbackState & 0xFFFFFF;
    callbackState &= 0xFF000000;
    volume = 0;
    soundListenerPanVolume(0, -0x179, 0x2023, 0x7FFF, 0xFA0, 0xBB8,
                  &pan, &volume, 0);
    volume = (volume << 16) & 0xFF000000;
    if (callbackState != volume) {
        callbackState = volume;
        sequenceSetTrackVolumeNow(0x4D, (u32)volume >> 24, 0x6000);
    }
    state = sequenceCallbackEventTracks(state, (u8)channel, x, y, z);
    state &= 0xFFFFFF;
    callbackState |= state;
    return callbackState;
}
s32 sequenceCallbackTracksFadeOutNearPoint(s32 callbackState, s32 channel, f32 x, f32 y, f32 z) {
    s32 volume;
    s32 pan;
    s32 state;

    state = callbackState & 0xFFFFFF;
    callbackState &= 0xFF000000;
    volume = 0;
    soundListenerPanVolume(0, 0, 0, 0x7FF8, 0xE74, 0xA28, &pan, &volume, 0);
    volume = ((0x7FFF - volume) << 16) & 0xFF000000;
    if (callbackState != volume) {
        callbackState = volume;
        sequenceSetTrackVolumeNow(0x93, (u32)volume >> 24, 0x6000);
    }
    state = sequenceCallbackEventTracks(state, (u8)channel, x, y, z);
    state &= 0xFFFFFF;
    callbackState |= state;
    return callbackState;
}
s32 func_8000E704(s32, s32, s32);

s32 func_8000BBE8(s32 callbackState, s32 channel, s32 unusedX, s32 unusedY) {
    if (callbackState == 0) {
        func_8000E704(0x14, 1, 0xFFFF);
        callbackState = 1;
    }
    return callbackState;
}
u8 sequenceGetChannelFadeVolume(u8, u8);
void func_850C851C(s32);

s32 func_8000BC28(s32 callbackState, u8 channel, s32 unusedX, s32 unusedY) {
    s32 value;
    u8 first;

    first = sequenceGetChannelFadeVolume(channel, 0);
    value = sequenceGetChannelFadeVolume(channel, 6) + first + 1;
    if (value >= 0x100) {
        value = 0xFF;
    } else if (value < 0x10) {
        value = 1;
    }
    if (value != callbackState) {
        func_850C851C(value - 1);
        callbackState = value;
    }
    return callbackState;
}
extern f32 D_8002C220;
extern f32 D_8002C224;
extern f32 D_8002C228;
extern f32 D_8002C22C;
extern f32 D_8002C230;
extern f32 D_8002C234;
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
s32 func_850A29C8(s32, s32);
void func_8000886C(u8, s32, u8);

s32 func_8000BCBC(s32 callbackState, s32 channel, f32 x, f32 y, f32 z) {
    f32 distance;
    u8 volume;

    if (callbackState == 0) {
        sequenceChannelsFadeVolume(((u8 *)&channel)[3], 3, 0x10, 0);
        func_8000886C(channel, 4, 0);
        callbackState = 1;
    } else if (currentLevel == 0x13) {
        x -= 24.0f;
        z -= 3015.0f;
        distance = x * x + z * z;
        if (36000000.0f < distance) {
            volume = 4;
        } else {
            volume = (u8)((6000.0f - sqrtf(distance)) * 0.041833334f) + 4;
        }
        if (callbackState != volume) {
            func_8000886C(channel, 3, volume);
        }
        if (func_850A29C8(0, 0x4041) == 0) {
            distance = 1290.0f - y;
            if (1290.0f < y) {
                volume = 0x20;
            } else {
                distance *= 0.37166667f;
                if (distance >= 223.0f) {
                    volume = 0xFF;
                } else {
                    volume = (u8)distance + 0x20;
                }
            }
        } else {
            volume = 0;
        }
        if (volume != sequenceGetChannelFadeVolume(channel, 2)) {
            func_8000886C(channel, 4, volume);
        }
    }
    return callbackState;
}
extern u8 D_800C35EA;
extern s32 frameTicks;
void func_800086FC(u8, u8, u8);
void func_80008744(u8, u8, u8);
void func_8000886C(u8, s32, u8);
void func_80008F24(u8);

s32 func_8000BF60(u32 callbackState, s32 channel, s32 unusedX, s32 unusedY) {
    s32 mode;
    s32 countdown;
    u32 packed;
    s32 initialized;
    s32 volume;
    s32 pan;
    u32 level;
    s32 volumeChanged;
    s32 panChanged;

    initialized = 0;
    mode = callbackState & 3;
    packed = callbackState >> 8;
    if (!(callbackState & 0x80)) {
        sequenceSetTargetVolume(0x22, 0x5DC0);
        if (D_800C35EA == 1) {
            sequenceSetVolumeScale(0x22, 0x14, 1);
        }
        callbackState = 0x80;
        initialized = 1;
    }
    if (currentLevel != 0x1D) {
        func_80008F24(((u8 *)&channel)[3]);
        return callbackState;
    }
    volumeChanged = 0;
    panChanged = 0;
    soundListenerPanVolume(-0x15F, 0, 0x197, 0x7FFF, 0xBB8, 0x12C, &pan, &volume, 0);
    if ((u32)volume < 0x4000) {
        volume = 0x40;
    } else {
        volume = (u32)volume >> 8;
    }
    level = packed >> 8;
    if (volume != level) {
        volumeChanged = 1;
        func_8000886C(channel, 6, volume);
    }
    if (pan != (packed & 0xFF)) {
        panChanged = 1;
        func_80008744(channel, 1, pan & 0x7F);
        func_80008744(channel, 2, pan & 0x7F);
        func_800086FC(channel, 1, (u32)pan >> 7);
        func_800086FC(channel, 2, (u32)pan >> 7);
    }
    packed = (pan << 8) | (volume << 16);
    soundListenerPanVolume(-0x40, 0, 0x21F, 0x7FFF, 0xBB8, 0x12C, &pan, &volume, 0);
    if (volumeChanged != 0) {
        if ((u32)volume < 0x4000) {
            volume = 0x4000;
        }
        func_8000886C(channel, 1, (u8)((u32)volume >> 8));
    }
    if (panChanged != 0) {
        func_80008744(channel, 0, 0x40);
        func_800086FC(channel, 0, 0);
    }
    soundListenerPanVolume(-0x126, 0, 0x290, 0x7FFF, 0xBB8, 0x12C, &pan, &volume, 0);
    if (volumeChanged != 0) {
        if ((u32)volume < 0x4000) {
            volume = 0x4000;
        }
        func_8000886C(channel, 0x18, (u8)((u32)volume >> 8));
    }
    if (panChanged != 0) {
        func_80008744(channel, 3, pan & 0x7F);
        func_80008744(channel, 4, pan & 0x7F);
        func_800086FC(channel, 3, (u32)pan >> 7);
        func_800086FC(channel, 4, (u32)pan >> 7);
    }
    if (mode != D_80041F08) {
        switch (D_80041F08) {
        case 1:
            countdown = callbackState & 0x7C;
            if (countdown != 0) {
                countdown -= (frameTicks >> 1) * 4;
                if (countdown <= 0) {
                    func_8000E704(0x22, 0, 0xFFFF);
                    callbackState = 0x81;
                } else {
                    callbackState = countdown | 0x80;
                }
            }
            sequenceSetTrackVolumePercent(0x22, 0x64, 0xFE0, 0);
            break;
        case 2:
            callbackState = 0xF8;
            soundFilterRequest(4);
            func_8000E704(0x22, 1, 0xFFFF);
            sequenceSetTrackVolumePercent(0x22, 0, 0xFE0, initialized);
            break;
        }
    }
    return callbackState | packed;
}
extern u8 D_800C35E8;
extern u8 D_800C35EA;
void func_85178EFC(s32);
void func_8000886C(u8, s32, u8);
void func_80008F24(u8);

s32 func_8000C350(s32 callbackState, u8 channel, s32 unusedX, s32 unusedY) {
    s32 id;

    if (!(callbackState & 0x80)) {
        callbackState |= 0x80;
        if (D_800C35EA != 1) {
            func_8000886C(channel, 0x1E, 1);
            func_8000886C(channel, 1, 1);
            sequenceSetTargetVolume(0x23, 0x61A8);
        } else if (D_800C35E8 == 3) {
            sequenceSetTargetVolume(0x23, 0xFA);
            func_85178EFC(2);
        } else if (D_800C35E8 == 6) {
            func_8000886C(channel, 0x1E, 1);
            func_8000886C(channel, 1, 0x40);
            func_85178EFC(2);
        } else {
            sequenceSetTargetVolume(0x23, 0x61A8);
        }
        return callbackState;
    }
    id = callbackState & 0x7F;
    if (currentLevel != 0x1D) {
        func_80008F24(channel);
    } else if (id != D_80041F08) {
        switch (D_80041F08) {
        case 1:
            sequenceChannelsFadeVolume(channel, 0x1E, 0, 0);
            sequenceChannelsFadeVolume(channel, 1, 0x40, 0);
            break;
        case 2:
            sequenceChannelsFadeVolume(channel, 0x18, 0xFF, 0);
            sequenceChannelsFadeVolume(channel, 6, 0, 0);
            sequenceChannelsFadeVolume(channel, 1, 1, 0);
            break;
        }
        callbackState = D_80041F08 | 0x80;
    }
    return callbackState;
}
void func_800085F8(u8, s32);
void func_800086FC(u8, u8, u8);
void func_80008744(u8, u8, u8);
void func_80008824(u8, u8, u8);

s32 sequenceCallbackEventTracks(s32 callbackState, u8 channel, f32 x, f32 y, f32 z) {
    s32 oldMode;
    s32 mode;
    s32 countdown;
    u32 upper;
    s32 oldLow;
    u32 fade;
    s32 low;
    s32 high;
    s32 oldHigh;

    upper = (u32)callbackState >> 8;
    mode = oldMode = callbackState & 3;
    countdown = ((u32)callbackState >> 2) & 0x3F;
    oldLow = upper & 0xFF;
    oldHigh = ((u32)callbackState >> 16) & 0xFF;
    fade = callbackState & 0xFF000000;
    low = oldLow; high = oldHigh;
    if (D_80041F08 != 0 &&
        (oldMode != 2 || countdown == 0 || D_80041F08 == 2)) {
        mode = D_80041F08;
        low = D_80041F0C & 0xFF;
        high = D_80041F0C >> 8;
        countdown = 0x1E;
    }
    if (countdown != 0) {
        countdown -= frameTicks;
        if (countdown <= 0) {
            countdown = 0;
            mode = 0;
        }
    }
    if (mode != oldMode) {
        if (oldMode != 0) {
            func_800085F8(((u8 *)&channel)[0], oldMode + 9);
        }
        if (mode != 0) {
            func_80008824(((u8 *)&channel)[0], (u8)(mode + 9), (u8)low);
            func_800086FC(((u8 *)&channel)[0], (u8)(mode + 9), (u8)(high >> 7));
            func_80008744(((u8 *)&channel)[0], (u8)(mode + 9), high & 0x7F);
        }
    } else if (oldMode != 0 && D_80041F08 != 0 && upper != D_80041F0C) {
        if (low != oldLow) {
            func_80008824(((u8 *)&channel)[0], (u8)(oldMode + 9), (u8)low);
        }
        if (high != oldHigh) {
            if ((high ^ oldHigh) & 0x80) {
                func_800086FC(((u8 *)&channel)[0], (u8)(mode + 9), (u8)(high >> 7));
            }
            func_80008744(((u8 *)&channel)[0], (u8)(mode + 9), high & 0x7F);
        }
    }
    if (sequenceEventFlags & 0x10) {
        sequenceEventFlags &= ~0x10;
        if (fade == 0) {
            func_8000886C(((u8 *)&channel)[0], 0xC0, 0x80);
        }
        fade = 0xFF000000;
    }
    if (fade != 0) {
        upper = ((u32)frameTicks << 23) & 0xFF000000;
        if (upper < fade) {
            fade -= upper;
        } else {
            sequenceChannelsFadeVolume(((u8 *)&channel)[0], 0xC0, 0, 0x5A);
            fade = 0;
        }
    }
    D_80041F08 = 0;
    return (countdown * 4) | mode | (low << 8) | (high << 16) | fade;
}
extern s32 D_8002B070;
extern f32 D_8002C238;
f32 sqrtf(f32);
void sequenceTransition(s32, s32, s32);

s32 func_8000C7E8(s32 callbackState, s32 channel, f32 x, s32 unusedY, f32 z) {
    f32 distance;
    f32 value;

    if (currentLevel == 0x31) {
        if (callbackState != 2) {
            if (sequenceChannelRecordById(9) == 0) {
                func_8000E704(0x3E, 0, 0xFFFF);
                sequenceSetTargetVolume(0x3E, 0x7FFF);
                sequenceTransition(0x3D, 0x3E, 4);
            }
            return 2;
        }
        return 0;
    }
    if (D_8002B070 == 0) {
        D_8002B070 = 1;
    }
    if (callbackState != D_8002B070) {
        callbackState = D_8002B070;
    }
    x -= -4000.0f;
    value = 24000.0f - sqrtf(x * x + z * z) * 10.0f;
    distance = value;
    if (distance < 100.0f) {
        value = 100.0f;
    } else if (24000.0f < distance) {
        value = 24000.0f;
    }
    sequenceSetTargetVolume(0x3E, (s32)value);
    return callbackState;
}

s32 sequenceCallbackFadeOutNearPoint(s32 callbackState, s32 channel, s32 unusedX, s32 unusedY) {
    union {
        s32 output[1];
        s32 value;
    } result; // FAKE: one-element array union gives the out value a memory home; plain s32 changes the code
    s32 maximum;
    s32 flag;

    result.output[0] = 0;
    flag = cameras->unk5F0 & 1;
    if (flag != 0) {
        maximum = 0x7FFF;
    } else {
        maximum = 0x2EE0;
    }
    if (currentLevel == 0x37 && flag == 0) {
        soundListenerPanVolume(0x898, 0x42A, -0x640, maximum,
                      0xBB8, 0x5DC, 0, result.output, 0);
        result.value = result.output[0];
        result.value = maximum - (result.value & 0xFF00);
        result.output[0] = result.value;
    }
    result.value = result.output[0];
    if ((u16)(result.value != callbackState)) {
        sequenceSetTargetVolume(0x54, result.value);
    }
    return result.value | 0x80000000;
}

s32 sequenceCallbackFadeInNearPoint(s32 callbackState, s32 channel, s32 unusedX, s32 unusedY) {
    s32 value;

    if (currentLevel == 0x37) {
        if (cameras->unk5F0 & 1) {
            value = 0;
        } else {
            soundListenerPanVolume(0x898, 0x42A, -0x640, 0x5DC0,
                          0xBB8, 0x5DC, 0, &value, 0);
            value &= 0xFF00;
        }
    }
    else {
        value = 0x5DC0;
    }
    if ((u16)(value != callbackState)) {
        sequenceSetTargetVolume(0x54, value);
    }
    return value | 0x80000000;
}

s32 func_8000CAE4(s32 callbackState, s32 channel, s32 unusedX, s32 unusedY) {
    s32 bit2;

    bit2 = callbackState & 2;
    callbackState &= 1;
    if (currentLevel == 0x42) {
        soundFilterRequest(4);
        if (callbackState == 0) {
            callbackState = 1;
            func_8000E704(0x58, 1, 0xFFFF);
        }
    } else if (callbackState != 0) {
        func_8000E704(0x58, 0, 0xFFFF);
        sequenceSetTargetVolume(0x58, 0x3E80);
        callbackState = 0;
    }
    if (bit2 == 0) {
        sequenceChannelsFadeVolume((u8)channel, 0x1000, 0, 1);
        bit2 = 2;
    }
    return bit2 | callbackState;
}
void func_8000CBA8(s32 arg0) {
    if (channelSequenceRecords[0] != 0) {
        channelSequenceRecords[0]->value = arg0;
        channelSequenceRecords[0]->duration = 0x500;
    }
    if (channelSequenceRecords[1] != 0) {
        channelSequenceRecords[1]->value = arg0;
        channelSequenceRecords[1]->duration = 0x500;
    }
}
void sequenceSetDuckScale(s32 target, s32 duration, s32 channelMask) {
    SequenceRecordState **slot;
    SequenceRecordState *record;
    s32 i;

    for (i = 0; i != 3; i++) {
        if ((1 << i) & channelMask) {
            slot = &channelSequenceRecords[i];
            record = *slot;
            if (record != 0) {
                record->target5A = target;
                (*slot)->duration5C = duration;
                if (duration == 0) {
                    (*slot)->current58 = target;
                }
            }
        }
    }
}
void sequenceUpdateChannelMask(u8, s32, s32);
void func_80008EE0(u8, s32);

void sequenceChannelApplyVolume(s32 channel) {
    u32 value;
    SequenceRecordState *record;

    record = channelSequenceRecords[channel];
    if (record != 0) {
        value = (record->current58
                 * ((u32)(record->current4C * record->current52) >> 15) >> 15)
                 * record->target >> 15;
        if (value != record->current) {
            if (record->current == 0) {
                sequenceUpdateChannelMask((u8)channel, record->zeroVolumeMask ^ 0xFFFF, 1);
            } else if (value == 0) {
                sequenceUpdateChannelMask((u8)channel, record->zeroVolumeMask ^ 0xFFFF, 0);
            }
            record->current = value;
            func_80008EE0((u8)channel, value);
        }
    }
}

s32 approachValue(s32 current, s32 target, s32 step) {
    if (target != current) {
        step *= frameTicks;
        if (current < target) {
            current += step;
            if (target < current) {
                current = target;
            }
        } else {
            current -= step;
            if (current < target || current < 0) {
                current = target;
            }
        }
    }
    return current;
}
typedef struct {
    s32 flags;
    u8 pad4[0xC];
} SequenceModeEntry;

extern SequenceModeEntry D_8002B078[];

extern u8 D_800418AC[];
s32 func_8000853C(u8);

s32 sequenceCueBitsReached(u8 mask, SequenceRecordState *record) {
    if (mask == 0) {
        return 1;
    }
    if (record != 0) {
        if (record->index >= 0) {
            if (channelSequenceRecords[record->index] == 0 || record->id <= 0) {
                return 1;
            }
            if (func_8000853C(record->index) == 3) {
                return 1;
            }
            if (!(D_8002B078[record->id].flags & 0x20)) {
                D_800418AC[record->index] |= 3;
            }
            mask &= ~D_800418AC[record->index];
        } else {
            return 1;
        }
    } else {
        return 1;
    }
    return mask == 0;
}
extern s32 D_800417C0[][16];
extern s32 D_800418B0[][16];
extern s32 D_80041880[];
extern s32 D_80041890[];
extern s32 D_800418A0[];
extern u8 D_80041970[][16];
extern u8 D_800419A0;
extern u8 actors[];
void func_8507E7E4(void *, u8, u8, s32, s32);
void func_800084D8(u8);
void func_80008F58(u8);

#if 0 /* CONKER_DEFERRED_CANDIDATE func_8000CEAC CURRENT (1408) */
void func_8000CEAC(s32 arg0) {
    void *message;
    s32 *modes;
    s32 step;
    SequenceRecordState *record;
    SequenceRecordState **slot;
    u16 *masks;
    u32 remaining;
    s32 bit;

    slot = &channelSequenceRecords[arg0];
    record = *slot;
    if (record != 0) {
        modes = record->field8;
        masks = record->fieldC;
        D_800418AC[arg0] = 0;
        while (func_80023440((OSMesgQueue *)(sequenceEventQueues + arg0 * 0x18),
                            &message, 0) == 0) {
            bit = (s32)message & 7;
            if ((s32)message & 0x10) {
                if ((u32)bit < 2) {
                    step = 0x514;
                    message = (void *)((s32)message >> 5);
                    if (D_80041890[arg0] != 0) {
                        D_800418A0[arg0] = (s32)message - D_80041890[arg0];
                    }
                    D_80041890[arg0] = (s32)message;
                    D_80041880[arg0] = (s32)message;
                }
                if (masks[bit] != 0) {
                    remaining = masks[bit] & 0xFFFF;
                    bit = 0;
                    D_800418AC[arg0] |= remaining & 0x7F;
                    while (bit < 16 && remaining != 0) {
                        if (remaining & 1) {
                            /* The record snapshot is dead until the queue is drained. */
                            record = (SequenceRecordState *)&D_800417C0[arg0][bit];

                            switch (modes[bit]) {
                            default:
                                D_80041970[arg0][bit] |= 1;
                                D_800418B0[arg0][bit] = step * frameTicks;
                                *(s32 *)record = step;
                                break;
                            case 0:
                                D_80041970[arg0][bit] ^= 1;
                                D_800418B0[arg0][bit] = 0x8000;
                                *(s32 *)record = step;
                                break;
                            case 1:
                                step >>= 1;
                                D_80041970[arg0][bit] ^= 1;
                                if (D_80041970[arg0][bit] == 0) {
                                    D_800418B0[arg0][bit] = step * frameTicks + 0x8000;
                                }
                                *(s32 *)record = step;
                                break;
                            case 2:
                                D_80041970[arg0][bit & 7] ^= 1;
                                D_80041970[arg0][bit | 8] = D_80041970[arg0][bit & 7] ^ 1;
                                D_800418B0[arg0][bit & 7] = 0x8000;
                                D_800418B0[arg0][bit | 8] = 0x8000;
                                *(s32 *)record = 0;
                                break;
                            }
                        }
                        bit++;
                        remaining = (remaining >> 1) & 0xFFFF;
                    }
                }
                D_800419A0 = arg0;
            } else if (sequenceEventFlags & 1) {
                func_8507E7E4(actors, 0x44, 1, 0x12, 5);
            }
        }
        record = *slot;
        if (record->current == 0) {
            D_800418AC[arg0] |= 0x80;
            if (record->pauseMode == 0) {
                func_80008F58(arg0);
                (*slot)->pauseMode = 1;
            }
        } else if (record->pauseMode == 1) {
            func_800084D8(arg0);
            (*slot)->pauseMode = 0;
        }
        for (bit = 0; bit != 16; bit++) {
            if (D_800418B0[arg0][bit] != 0) {
                D_800418B0[arg0][bit] -= D_800417C0[arg0][bit] * frameTicks;
                if (D_800418B0[arg0][bit] < 0) {
                    D_800418B0[arg0][bit] = 0;
                }
            }
        }
    }
}
#endif /* CONKER_DEFERRED_CANDIDATE func_8000CEAC */
#pragma GLOBAL_ASM("asm/nonmatchings/main/init_B1B0/func_8000CEAC.s")
s32 sequenceCueBitsReached(u8, SequenceRecordState *);
void sequenceRecordEnqueue(SequenceRecordState *, SequenceRecordState *);
void func_80008C6C(u8, u8);
void sequenceChannelFadeVolume(u8, u8, u8, s32);
void func_80008C04(u8, u8, s32);
s32 sequenceStart(u8, s32);

void sequenceChannelUpdate(s32 channelId, f32 x, f32 y, f32 z) {
    s32 status;
    SequenceRecordState **slot;
    SequenceRecordState *record;
    s32 channel;
    s32 offset;
    SequenceRecordState *child;
    SequenceRecordState *owner;
    SequenceCallback callback;
    s32 i;
    typedef struct {
        SequenceCallback callback;
        u8 pad4[12];
    } CallbackEntry;
    typedef struct {
        u8 markerCount;
        u8 pad1[15];
    } MarkerEntry;
    extern CallbackEntry D_8002B07C[];
    extern MarkerEntry D_8002B080[];

    channel = (u8)((u32 *)&channelId)[0];
    status = func_8000853C((u8)((u32 *)&channelId)[0]);
    offset = (s32)((u32 *)&channelId)[0] * sizeof(*slot);
    slot = (SequenceRecordState **)&(*(u8 (*)[])channelSequenceRecords)[offset];
    record = *slot;
    if (record != 0) {
        if (record->field24 != 0 &&
            sequenceCueBitsReached(((u8 *)record)[0x23], record->owner)) {
            func_80008C6C(channel, (u8)((*slot)->field24 - 1));
            record = *slot;
            if (((u32)record->volumeOverride) != 0) {
                record->current = ((u32)record->volumeOverride);
                (*slot)->target = ((u32)record->volumeOverride);
                record = *slot;
            }
            record->current4C = 0x7FFF;
            (*slot)->value = 0x7FFF;
            sequenceChannelApplyVolume((s32)((u32 *)&channelId)[0]);
            (*slot)->field24 = 0;
            (*slot)->field20 = 0;
        }
        record = *slot;
        if (status == 0) {
            record->id = 0;
            record = *slot;
        }
        child = record->queued;
        if (child != 0) {
            if (record->id == 0) {
                if (sequenceCueBitsReached(((u8 *)child)[0x1B], child->owner)) {
                    (*slot)->id = -1;
                    sequenceClearOwnerRefs(*slot);
                    child = (*slot)->queued;
                    if (child->id > 0) {
                        if (sequenceStart(channel, child->id) == -1) {
                            (*slot)->queued->owner = 0;
                            (*slot)->queued->startMask = 0;
                            sequenceRecordEnqueue((*slot)->queued, 0);
                            (*slot)->queued = 0;
                            *slot = 0;
                        } else {
                            *slot = (*slot)->queued;
                            (*slot)->index = (s32)((u32 *)&channelId)[0];
                            (*slot)->startMask = 0;
                            *(s32 *)((u8 *)D_800418A0 + offset) = 0;
                            *(s32 *)((u8 *)D_80041890 + offset) = 0;
                            *(s32 *)((u8 *)D_80041880 + offset) = 0;
                            record = *slot;
                            if (D_8002B080[record->id].markerCount != 0) {
                                func_80008C04(channel, D_8002B080[record->id].markerCount, 0x64);
                                record = *slot;
                            }
                            if (record->field24 != 0) {
                                func_80008C6C(channel, (u8)(record->field24 - 1));
                                (*slot)->field24 = 0;
                                record = *slot;
                            }
                            record->current = 0;
                            sequenceChannelApplyVolume((s32)((u32 *)&channelId)[0]);
                            func_800084D8(channel);
                            if ((*slot)->zeroVolumeMask != 0) {
                                func_800088F0(channel, (*slot)->zeroVolumeMask, 0);
                            }
                            i = 0;
                            do {
                                if ((*slot)->trackVolume[i] != 0) {
                                    sequenceChannelFadeVolume(channel, (u8)i, (*slot)->trackVolume[i], 1);
                                    (*slot)->trackVolume[i] = 0;
                                }
                                i++;
                            } while (i != 16);
                        }
                    } else {
                        child->id = -1;
                        (*slot)->queued->owner = 0;
                        (*slot)->queued->startMask = 0;
                        (*slot)->index = -1;
                        *slot = 0;
                    }
                }
            } else if (sequenceCueBitsReached(((u8 *)child)[0x1B], child->owner)) {
                (*slot)->pauseMode = 0;
                func_80008F24(channel);
            }
            record = *slot;
        } else if (record->id == 0) {
            sequenceClearOwnerRefs(record);
            record = 0;
            (*slot)->id = -1;
            (*slot)->index = -1;
            *slot = 0;
        }
        if (record != 0) {
            if (record->id > 0) {
                callback = D_8002B07C[record->id].callback;
                if (callback != 0) {
                    (*slot)->callbackState = callback(record->callbackState, ((u8 *)&channel)[3], x, y, z);
                    record = *slot;
                }
            }
            if (sequenceCueBitsReached(((u8 *)record)[0x1F], record->owner)) {
                record = *slot;
                (*slot)->current4C = approachValue(record->current4C, record->value, (u16)record->duration);
                record = *slot;
                (*slot)->current52 = approachValue(record->current52, record->target54, (u16)record->duration56);
                record = *slot;
                (*slot)->current58 = approachValue(record->current58, record->target5A, (u16)record->duration5C);
                (*slot)->fadeMask = 0;
            }
            sequenceChannelApplyVolume((s32)((u32 *)&channelId)[0]);
            record = *slot;
            if (record->ownerSync != 0 &&
                ((owner = record->owner) == 0 || owner == record || owner->id <= 0 ||
                 record->id <= 0 || owner->index < 0)) {
                record->ownerSync = 0;
                record = *slot;
                record->owner = record;
            }
        }
    }
}
extern s8 sequenceAllPaused;
extern u16 mp3ClipId;
s32 func_851F2CDC(void);
void func_8000CEAC(s32);
void sequenceChannelUpdate(s32, f32, f32, f32);

void sequenceFrameUpdate(f32 x, f32 y, f32 z) {
    SequenceVolumeEntry *entries;
    s32 mask5;
    s32 mask40;
    s32 mask34;
    s32 mask12;
    s32 i;
    s32 id;
    s32 flags;
    s32 mode;
    SequenceRecordState *record;

    mask5 = 0;
    mask40 = 0;
    mask34 = 0;
    mask12 = 0;
    if ((u8)sequenceAllPaused == 0) {
        entries = sequenceVolumeEntries;
        for (i = 0; i < 3; i++) {
            record = channelSequenceRecords[i];
            if (record != 0) {
                id = record->id;
                if (id > 0) {
                    flags = entries[id].flags;
                    mode = flags & ~0xF0;
                    if (flags & 0x40) {
                        mask40 |= 1 << i;
                    }
                    if (mode == 5) {
                        mask5 |= 1 << i;
                    } else if (mode == 4 || mode == 3) {
                        mask34 |= 1 << i;
                    } else if (mode == 1 || mode == 2) {
                        mask12 |= 1 << i;
                    }
                }
            }
        }
        if (mask5 != 0) {
            sequenceSetDuckScale(0x1770, 0x400, mask5 ^ 0xFF ^ mask40);
            sequenceSetDuckScale(0x8000, 0x6400, mask5);
        } else if (mask34 != 0) {
            sequenceSetDuckScale(0x1F4, 0x400, mask34 ^ 0xFF);
            sequenceSetDuckScale(0x8000, 0x800, mask34);
        } else if (func_851F2CDC() == 1 &&
                   (mp3ClipId < 0x7D || mp3ClipId >= 0x81) &&
                   mp3ClipId < 0x1C9 && mp3ClipId != 0x170 &&
                   mp3ClipId != 0x171) {
            sequenceSetDuckScale(0x36B0, 0x200, mask12 ^ 0xFF);
        } else {
            sequenceSetDuckScale(0x8000, 0x800, 0xFF);
        }
        i = 0;
        do {
            func_8000CEAC(i);
            i++;
        } while (i < 3);
        i = 0;
        do {
            sequenceChannelUpdate(i, x, y, z);
            i++;
        } while (i != 3);
    }
}

void sequenceTransition(s32 incomingId, s32 outgoingId, s32 transition) {
    SequenceRecordState *outgoing;
    SequenceRecordState *incoming;
    s32 sync;

    outgoing = 0;
    incoming = 0;
    sync = 0;
    incomingId &= 0xFFF;
    outgoingId &= 0xFFF;
    if (incomingId != 0 && sequenceRecordById(incomingId) != 0) {
        SequenceRecordState *record;
        SequenceRecordState *child;

        record = sequenceChannelRecordById(incomingId);
        if (record == 0) {
            return;
        }
        child = record->queued;
        if (child != 0) {
            if (child->index == -1) {
                record->target54 = 0x8000;
                record->duration56 = 0x400;
                child->id = -1;
                record->queued->index = -1;
                record->queued = 0;
            }
            incomingId = 0;
            if (outgoingId == 0) {
                return;
            }
            goto lookup_outgoing;
        } else if (record->pauseMode != 0 || record->target54 == 0) {
            record->target54 = 0x8000;
            record->current52 = 0;
            record->duration56 = 0x400;
            incomingId = 0;
            if (outgoingId == 0) {
                return;
            }
lookup_outgoing:
            ;
        } else {
            return;
        }
    }
    if (outgoingId != 0) {
        outgoing = sequenceChannelRecordById(outgoingId);
    }
    if (outgoing != 0) {
        if (outgoing != 0 && outgoing->queued != 0) {
            if (incomingId != 0) {
                return;
            }
        } else if (transition == 4 || transition == 6) {
            if (incomingId != 0) {
                incoming = sequenceRecordAlloc(incomingId);
            }
            if (incoming != 0 || incomingId == 0) {
                if (incomingId != 0) {
                    SequenceVolumeEntry *entry;

                    entry = &sequenceVolumeEntries[incomingId];
                    if ((entry->flags & 0x20) && (sequenceVolumeEntries[outgoingId].flags & 0x20)) {
                        sync = 1;
                    }
                    incoming->ownerSync = sync;
                    if (entry->flags & 8) {
                        incoming->target54 = 0x8000;
                        incoming->current52 = 0;
                        incoming->duration56 = 0x3C;
                    } else if (sync != 0) {
                        incoming->target54 = 0x8000;
                        incoming->current52 = 0;
                        incoming->duration56 = 0x100;
                    }
                    incoming->owner = outgoing;
                    incoming->startMask = 2;
                    sequenceRecordEnqueue(incoming, 0);
                }
                if (transition == 6) {
                    if (incomingId != 0) {
                        outgoing->fadeMask = 2;
                    }
                    outgoing->ownerSync = 0;
                    outgoing->owner = outgoing;
                    outgoing->target54 = 0;
                    if (sequenceVolumeEntries[outgoingId].flags & 8) {
                        outgoing->duration56 = 0x28;
                        return;
                    }
                    outgoing->duration56 = 0xA0;
                    return;
                }
                incoming = sequenceRecordAlloc(0);
                if (incoming != 0) {
                    if (incomingId != 0) {
                        outgoing->fadeMask = 2;
                    }
                    outgoing->ownerSync = 0;
                    outgoing->owner = outgoing;
                    outgoing->target54 = 0;
                    if (sync != 0) {
                        outgoing->duration56 = 0x80;
                    } else {
                        outgoing->duration56 = 0x200;
                    }
                    incoming->startMask = 0x80;
                    incoming->owner = outgoing;
                    sequenceRecordEnqueue(incoming, outgoing);
                }
            }
        } else {
            goto simple_transition;
        }
        return;
    }
    if (outgoingId != 0) {
        outgoing = sequenceRecordById(outgoingId);
        if (outgoing != 0) {
            if (incomingId != 0) {
                func_800226F0(outgoing, 0x64);
                outgoing->index = -1;
                if (incomingId < 0x96) {
                    outgoing->target = sequenceVolumeEntries[incomingId].volume;
                } else {
                    outgoing->target = 0x6590;
                }
                outgoing->current = outgoing->target;
                outgoing->value = outgoing->current4C = outgoing->current52 =
                    outgoing->target54 = outgoing->current58 =
                    outgoing->target5A = 0x8000;
                outgoing->field8 = __osRdbWriteOK;
                outgoing->fieldC = D_8002B9F4;
                outgoing->owner = outgoing;
            } else {
                outgoing->startMask = 0x80;
            }
            outgoing->id = incomingId;
            return;
        }
    }
simple_transition:
    if (incomingId != 0 || outgoing != 0) {
        incoming = sequenceRecordAlloc(incomingId);
    }
    if (incoming != 0) {
        if (transition == 3) {
            incoming->target54 = 0x8000;
            incoming->current52 = 0;
            incoming->duration56 = 0x400;
        } else if (transition == 2) {
            incoming->startMask = 1;
            incoming->owner = outgoing;
        } else if (transition == 1) {
            incoming->startMask = 2;
            incoming->owner = outgoing;
        } else if (transition == 5) {
            incoming->startMask = 0x80;
            incoming->owner = outgoing;
            if (outgoing != 0) {
                outgoing->target54 = 0;
                outgoing->duration56 = 0x200;
            }
        }
        sequenceRecordEnqueue(incoming, outgoing);
    }
}
void sequenceClearQueued(void);

void sequenceStop(s32 id, s32 transition) {
    s32 count;
    s32 i;
    s32 ids[3];
    s32 value;

    id &= 0xFFF;
    if (id == 0) {
        sequenceClearQueued();
        count = sequenceGetPlayingIds(ids);
        for (i = 0; i < count; i++) {
            value = ids[i];
            if (value > 0) {
                sequenceTransition(0, value, transition);
            }
        }
    } else {
        sequenceTransition(0, id, transition);
    }
}
s32 func_8000853C(u8);

void sequenceClearQueued(void) {
    s32 index;

    for (index = 0; index < 12; index++) {
        if (sequenceRecordPool[index].index == -1) {
            if (sequenceRecordPool[index].id != -1) {
                sequenceRecordPool[index].id = -1;
            }
        } else if (func_8000853C(sequenceRecordPool[index].index) == 0) {
            channelSequenceRecords[sequenceRecordPool[index].index] = 0;
            sequenceRecordPool[index].index = -1;
            sequenceRecordPool[index].id = -1;
        }
        sequenceRecordPool[index].queued = 0;
    }
}

void sequenceSetVolumeScale(s32 id, s32 volume, s32 fadeTicks) {
    SequenceRecordState *record;

    record = sequenceRecordById(id);
    if (record != 0) {
        record->value = volume;
        if (fadeTicks == 1) {
            record->current4C = volume;
            if (record->index >= 0) {
                sequenceChannelApplyVolume(record->index);
            }
        }
        if (fadeTicks >= 2) {
            s32 step;

            step = record->current4C - volume;
            if (step < 0) {
                step = -step;
            }
            step /= fadeTicks;
            if (step <= 0) {
                step = 2;
            } else if (step >= 0x8000) {
                step = 0x7FFF;
            }
            record->duration = step;
        } else {
            record->duration = 0x200;
        }
    }
}
void func_800084D8(u8);
void func_80008F58(u8);
void sequenceChannelApplyVolume(s32);

void sequenceSetPausedById(s32 id, s32 pause) {
    SequenceRecordState *record;

    record = sequenceChannelRecordById(id);
    if (record != 0) {
        if (record->pauseMode == 2 && pause == 0) {
            func_800084D8(((u8 *)record)[3]);
            record->pauseMode = 0;
            record->current = -1;
            sequenceChannelApplyVolume(record->index);
            return;
        }
        if (record->pauseMode != 2 && pause != 0) {
            if (record->pauseMode != 1) {
                func_80008F58(((u8 *)record)[3]);
            }
            record->pauseMode = 2;
        }
    }
}

s32 func_8000E0F8(s32 id) {
    SequenceRecordState *record;

    id &= 0xFFF;
    record = sequenceRecordById(id);
    if (record != 0 && record->queued == 0) {
        return 1;
    }
    return 0;
}

s32 func_8000E134(s32 id) {
    s32 mode;

    if (id < 0x96) {
        mode = D_8002B078[id].flags & ~0xF0;
        if (mode == 1 || mode == 3) {
            return 1;
        }
    }
    return 0;
}
void func_8000E17C(void) {
    s32 index;
    SequenceRecordState *related;
    s32 id;

    index = 0;
    do {
        id = sequenceRecordPool[index].id;
        if (id > 0) {
            if (((sequenceVolumeEntries[id].flags & ~0xF0) == 1 || (sequenceVolumeEntries[id].flags & ~0xF0) == 3) && sequenceRecordPool[index].index == -1) {
                sequenceRecordPool[index].id = -1;
            }
        }
        index++;
    } while (index < 12);
    index = 0;
    do {
        if (sequenceRecordPool[index].id > 0) {
            related = sequenceRecordPool[index].queued;
            if (related != 0 && related->id == -1) {
                sequenceRecordPool[index].queued = 0;
            }
            related = sequenceRecordPool[index].owner;
            if (related != 0 && related->id == -1) {
                sequenceRecordPool[index].owner = 0;
            }
        }
        index++;
    } while (index < 12);
    index = 0;
    do {
        id = sequenceRecordPool[index].id;
        if (id > 0) {
            if (((sequenceVolumeEntries[id].flags & ~0xF0) == 1 || (sequenceVolumeEntries[id].flags & ~0xF0) == 3) && sequenceRecordPool[index].index != -1) {
                sequenceStop(id, 4);
            }
        }
        index++;
    } while ((SequenceRecordState *)sequenceEventQueues != &sequenceRecordPool[index]);
}

void sequenceSetAllPaused(s32 pause) {
    s32 i;
    u8 channel;

    for (i = 0; i < 3; i++) {
        if (channelSequenceRecords[i] != 0 && channelSequenceRecords[i]->id > 0 && channelSequenceRecords[i]->pauseMode == 0) {
            if (pause != 0) {
                channel = i;
                func_80008EE0(channel, 0);
                if (!(sequenceVolumeEntries[channelSequenceRecords[i]->id].flags & 0x10)) {
                    func_80008F58(channel);
                }
            } else {
                if (!(sequenceVolumeEntries[channelSequenceRecords[i]->id].flags & 0x10)) {
                    func_800084D8((u8)i);
                }
                channelSequenceRecords[i]->current = -1;
                sequenceChannelApplyVolume(i);
            }
        }
    }
    sequenceAllPaused = pause;
}
void sequenceSetTargetVolume(s32 id, s32 volume) {
    SequenceRecordState *record;

    if (volume >= 0x8000) {
        volume = 0x7FFF;
    } else if (volume < 0) {
        volume = 0;
    }
    record = sequenceRecordById(id);
    if (record != 0) {
        if (record->index < 0) {
            record->current = volume;
        }
        record->target = volume;
    }
}
void func_8000886C(u8, s32, u8);

s32 sequenceSetTrackVolumePercent(s32 id, s32 percent, s32 trackMask, s32 fade) {
    SequenceRecordState *record;
    s32 i;

    record = sequenceRecordById(id);
    percent = percent * 0xFF / 100;
    if (percent >= 0x100) {
        percent = 0xFF;
    } else if (percent < 0) {
        percent = 0;
    }
    if (record != 0) {
        if (record->index >= 0) {
            if (fade < 0) {
                func_8000886C(((u8 *)record)[3], trackMask, percent);
                return 1;
            }
            sequenceChannelsFadeVolume(((u8 *)record)[3], trackMask, percent, fade);
            return 1;
        }
        if (percent == 0) {
            record->zeroVolumeMask |= trackMask;
        } else if (percent > 0) {
            record->zeroVolumeMask &= ~trackMask;
        }
        i = 0;
        while (trackMask != 0) {
            if (trackMask & 1) {
                record->trackVolume[i] = percent;
            }
            i++;
            trackMask >>= 1;
        }
        return 1;
    }
    return 0;
}
void func_8000886C(u8, s32, u8);

s32 sequenceSetTrackVolumeNow(s32 id, s32 percent, s32 trackMask) {
    SequenceRecordState *record;

    record = sequenceRecordById(id);
    if (record != 0) {
        if (record->index >= 0) {
            if (percent >= 0x65) {
                percent = 0x64;
            } else if (percent < 0) {
                percent = 0;
            }
            func_8000886C(((u8 *)record)[3], trackMask, percent * 0xFF / 100);
            return 1;
        }
        if (percent <= 0) {
            record->zeroVolumeMask |= trackMask;
            return 1;
        }
        if (percent > 0) {
            record->zeroVolumeMask &= ~trackMask;
            return 1;
        }
    }
    return 0;
}
void func_80008C6C(u8, u8);

s32 sequenceJumpToMarker(s32 id, s32 arg1, s32 arg2, s32 ownerId) {
    SequenceRecordState *record;
    SequenceRecordState *owner;

    record = sequenceRecordById(id);
    owner = 0;
    if (ownerId >= 0) {
        owner = sequenceRecordById(ownerId);
    }
    if (record != 0) {
        if (arg2 == 0 && record->index >= 0) {
            func_80008C6C(record->index, arg1 - 1);
            return 1;
        }
        record->field24 = arg1;
        record->field20 = arg2;
        if (owner != 0) {
            record->owner = owner;
        }
        return 1;
    }
    return 0;
}
void func_80008A94(u8, s32, s32);

s32 func_8000E704(s32 id, s32 arg1, s32 arg2) {
    SequenceRecordState *record;

    record = sequenceChannelRecordById(id);
    if (record != 0 && record->index >= 0) {
        func_80008A94(((u8 *)record)[3], arg2, arg1);
        return 1;
    }
    return 0;
}
extern s32 D_8002B070;

void func_8000E75C(s32 arg0) {
    D_8002B070 = arg0 >> 1;
}
extern s32 D_80041F08;
extern s32 D_80041F0C;

s32 sequenceEventGet(s32 *arg0, s32 *arg1) {
    if (arg0 != 0) {
        *arg0 = D_80041F08;
    }
    if (arg1 != 0) {
        *arg1 = D_80041F0C;
    }
    return sequenceEventFlags;
}
void sequenceEventPost(s32 event, s32 eventData) {
    if (((u32)event & 1U) == 1U) {
        sequenceEventFlags |= 1;
    } else if (event & 2) {
        D_80041F08 += eventData;
        D_80041F0C++;
    } else if (event & 4) {
        D_80041F08 = eventData + 1;
        sequenceEventFlags |= 4;
    } else if (event & 8) {
        D_80041F0C = eventData >> 8;
        eventData &= 0xFF;
        if (eventData == 0 || eventData == 4 || eventData == 5) {
            D_80041F08 = 2;
        } else if (eventData == 0xA) {
            D_80041F08 = 1;
        } else {
            D_80041F08 = 3;
        }
    } else if (event & 0x10) {
        sequenceEventFlags |= 0x10;
    }
}
void sequenceEventClear(s32 event) {
    if ((event & 1) == 1) {
        sequenceEventFlags &= ~1;
    }
}
extern u8 D_800418AC[];

s32 sequenceGetCueBits(s32 id) {
    SequenceRecordState *record;

    record = sequenceChannelRecordById(id);
    if (record != 0 && record->index >= 0) {
        return D_800418AC[record->index];
    }
    return 0;
}
extern s32 D_800417C0[][16];
extern s32 D_800418B0[][16];
extern s32 D_80041880[];
extern s32 D_80041890[];
extern s32 D_800418A0[];
extern u8 D_800419A0;
void func_80008F24(u8);

void sequenceReset(void) {
    u32 i;
    s32 j;
    s32 index;

    for (i = 0; i < 3; i++) {
        for (j = 0; j != 16; j++) {
            D_800418B0[i][j] = 0x8000;
            D_800417C0[i][j] = 0x100;
        }
        func_80008F24(i);
        channelSequenceRecords[i] = 0;
        D_800418A0[i] = 0;
        D_80041890[i] = 0;
        D_80041880[i] = 0;
    }
    func_800226F0(sequenceRecordPool, 0x4B0);
    D_800419A0 = 0;
    for (index = 0; index < 12; index++) {
        sequenceRecordPool[index].id = -1;
    }
}

u16 sequenceStartForSoundMode(s32 arg0) {
    u16 selection;

    if (arg0 == 0) {
        selection = 0x52;
    } else if (arg0 == 2) {
        selection = 0x51;
    } else if (arg0 == 1) {
        selection = 0x53;
    }
    sequenceTransition(selection, 0, 0);
    return selection;
}
