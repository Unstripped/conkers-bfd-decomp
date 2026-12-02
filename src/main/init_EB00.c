#include "types.h"

/*
 * Reviewed source unit: src/main/init_EB00.c
 * Boundary evidence: docs/evidence/boundaries/main/main_sound_record_family_boundary.md
 *
 * TODO: Implement these source-unit functions:
 * - func_80010630
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct {
    s16 field0;
    u8 pad2[0x16];
    s32 timer;
    u8 pad1C[8];
    u16 handle;
} SoundRandomState;

u32 func_850ADA20(void);
extern u8 D_800CC37D;
extern s32 frameTicks;

s32 func_8000EB00(SoundRandomState *state, s32 unusedA, s32 *volume,
                 s32 *pan, s32 unusedB, s32 unusedC, s16 *sound) {
    if (state->handle != 0) {
        state->handle = 0;
    }
    *pan = 0x40;
    if ((D_800CC37D != 0) || (*volume == 0)) {
        *volume = 0;
        *sound = 0;
        return 0;
    }
    state->timer -= frameTicks;
    if (state->timer > 0) {
        *volume = 0;
        *sound = 0;
    } else {
        state->timer = (func_850ADA20() & 0x7F) + 0x80;
        state->field0 = (func_850ADA20() % 3U) + 0x6C;
    }
    return 0;
}
typedef struct {
    u8 pad0[0xC];
    s32 value;
    u8 pad10[8];
    s32 timer;
} SoundDecayState;


s32 soundRecordCallbackFadeOut(SoundDecayState *state, s32 unusedA, s32 unusedB, s32 unusedC) {
    s32 value;
    s32 timer;

    timer = state->timer;
    value = state->value;
    timer -= frameTicks;
    if (timer <= 0) {
        value -= frameTicks * 1000;
        if (value < 0) {
            return 1;
        }
        state->value = value;
    }
    state->timer = timer;
    return 0;
}
typedef struct {
    s16 field0;
    u8 pad2[0x16];
    union {
        s32 word;
        struct {
            s16 high;
            s16 low;
        } halves;
    } timer;
    s32 value;
} SoundDelayedState;

s32 soundStartNew(s32, int, int, int, int);

s32 soundRecordDelayedStart(SoundDelayedState *state, s32 unused, s32 *volume,
                 u8 *pan, s16 *cents, s32 *mix, u16 *sound) {
    s16 remaining = state->timer.halves.low;
    s32 handle;

    if (*sound != 0) {
        state->value = *sound;
        state->field0 = 0;
        *sound = 0;
    }
    remaining -= frameTicks;
    if (remaining <= 0) {
        handle = *volume;
        if (handle != 0) {
            soundStartNew(state->value, handle & 0xFFFF,
                         pan[3], cents[1], *mix);
        }
        return 1;
    }
    state->timer.word = remaining;
    return 0;
}
typedef struct {
    u32 field0;
    u8 field4;
    u8 pad5[0xF];
    f32 field14;
    f32 field18;
    f32 field1C;
    u8 pad20[0x1B];
    u8 field3B;
    u8 pad3C[0x48];
    u16 field84;
    u8 pad86[6];
    u16 handle8C;
    u16 handle8E;
    u8 pad90[0xAC];
    u8 field13C;
    u8 pad13D[0xF];
    f32 field14C;
    u8 pad150[0x34];
    u32 field184;
    u8 pad188[0x190];
    u32 field318;
    u8 *field31C;
} SoundOwnerState;

typedef struct {
    u16 field0;
    u8 pad2[6];
    u16 field8;
    s16 fieldA;
    s32 valueC;
    u8 pad10[8];
    s32 packed;
    void *owner;
} SoundQueuedState;

s32 soundOwnerSecondaryIsPlaying(SoundOwnerState *);
s32 soundOwnerPlaySecondary(u16, void *, u32, s16, u16);

s32 soundRecordCallbackDelayedSecondary(SoundQueuedState *state, s32 unusedA, s32 unusedB,
                 s32 unusedC, s32 unusedD, s32 unusedE, u16 *sound) {
    u16 value;
    s32 remaining;

    value = *sound;
    remaining = (s16)state->packed;

    if (value != 0) {
        state->packed = ((u32)value << 16) | (state->packed & 0xFFFF);
        state->field0 = 0;
        *sound = 0;
    }
    remaining = (s16)(remaining - frameTicks);
    if (remaining <= 0) {
        value = state->packed >> 16;
        state->field0 = *sound = value;
        if (soundOwnerSecondaryIsPlaying(state->owner) == 0) {
            soundOwnerPlaySecondary(*sound, state->owner, state->valueC,
                          state->fieldA, state->field8);
        }
        return 1;
    }
    state->packed = (state->packed & 0xFFFF0000) | remaining;
    return 0;
}

void func_80010630(u16, SoundOwnerState *, s32, s16, u16);

s32 func_8000EDA0(SoundQueuedState *state, s32 unusedA, s32 unusedB,
                 s32 unusedC, s32 unusedD, s32 unusedE, u16 *sound) {
    s32 remaining = (s16)state->packed;
    u16 value = *sound;

    if (value != 0) {
        state->packed = ((u32)value << 16) | (state->packed & 0xFFFF);
        state->field0 = 0;
        *sound = 0;
    }
    remaining = (s16)(remaining - frameTicks);
    if (remaining <= 0) {
        state->field0 = *sound = state->packed >> 16;
        func_80010630(*sound, state->owner, state->valueC,
                      state->fieldA, state->field8);
        return 1;
    }
    state->packed = (state->packed & 0xFFFF0000) | remaining;
    return 0;
}
typedef struct {
    u16 field0;
    s16 positionX;
    s16 positionY;
    s16 positionZ;
    u16 field8;
    s16 fieldA;
    s32 valueC;
    u32 flags;
    void *callback;
    void *owner;
    s32 key;
    s16 cents;
    u8 field22;
    u8 field23;
    u16 handle;
    s16 field26;
    s16 field28;
    u8 pad2A[2];
    f32 pitch;
} SoundArrayRecord;

s32 soundHandleIsSustained(u16);

s32 soundRecordCallbackFollowOwner(SoundArrayRecord *record, s32 unusedA, s32 *volume,
                 s32 unusedB, s32 unusedC, s32 *mix, s32 unusedD) {
    SoundOwnerState *owner = record->owner;

    if ((owner != 0) && (*volume != 0)) {
        u16 key = record->key & 0xFF;

        if ((owner->field0 != 0) && (key == owner->field3B)) {
            *mix = ((owner->field184 >> 3) & 0x30) * 2;
            record->positionX = (s16)(s32)owner->field14;
            record->positionY = (s16)(s32)owner->field18;
            record->positionZ = (s16)(s32)owner->field1C;
            return 0;
        }
        if (soundHandleIsSustained(record->handle) == 0) {
            return 0;
        }
    }
    return 1;
}
void soundHandleRelease(u16);

s32 soundRecordCallbackReleaseInaudible(SoundArrayRecord *record, s32 unusedA, s32 *volume,
                 s32 unusedB, s32 unusedC, s32 unusedD, s16 *sound) {
    if (record->flags & 0x80) {
        record->flags &= ~0x80;
    }
    if (*volume == 0) {
        if (record->handle != 0) {
            soundHandleRelease(record->handle);
            record->handle = 0;
        }
        *sound = 0;
    }
    return 0;
}
typedef struct {
    u16 field0;
    s16 x;
    s16 y;
    s16 z;
    u8 pad8[8];
    u32 flags;
    u8 pad14[4];
    SoundOwnerState *owner;
    u16 *ids;
} SoundListRecord;

s32 func_8000EFB4(SoundListRecord *record, s32 unusedA, s32 *volume,
                  u8 *pan, s32 unusedB, s32 *mix, u16 *sound) {
    SoundOwnerState *owner = record->owner;
    s32 value;
    u16 *id;
    s32 soundId;

    if (owner != 0) {
        value = *volume;
        if (value != 0) {
            if (owner->field0 != 0) {
                for (id = record->ids; *id != 0; id++) {
                    if ((owner->field84 == *id) || !(record->flags & 1)) {
                        *mix = ((owner->field184 >> 3) & 0x30) * 2;
                        record->x = (s32)owner->field14;
                        record->y = (s32)owner->field18;
                        record->z = (s32)owner->field1C;
                        return 0;
                    }
                }
            }
            soundId = *sound;
            if (soundId == 0xCA) {
                soundStartNew(0xCB, value & 0xFFFF, pan[3], 0, *mix);
            } else if (soundId == 0x2CF) {
                soundStartNew(0x2D7, value & 0xFFFF, pan[3], 0, *mix);
                soundStartNew((func_850ADA20() % 3U) + 0x2EB,
                             0x3E80, pan[3], 0, *mix);
            } else if (soundId == 0x2D2) {
                soundStartNew(0x2DA, value & 0xFFFF, pan[3], 0, *mix);
                soundStartNew((func_850ADA20() % 3U) + 0x2EB,
                             0x3E80, pan[3], 0, *mix);
            }
        }
    }
    return 1;
}
struct sndstate;

typedef struct {
    u16 id;
    u16 field2;
    u16 value;
    u8 pad6[2];
    struct sndstate *state;
} SoundHandleEntry;

extern SoundHandleEntry soundHandles[];
void func_800226F0(void *, s32);
void func_800176EC(void);
extern s32 soundRecordCount;
extern u8 defaultSoundBus;
extern s8 soundFxMixOffset;
extern s32 soundReleaseQueueCount;
extern u8 soundPausedApplied;
extern u8 soundPaused;

void soundReset(void) {
    s32 index;

    soundRecordCount = 0;
    defaultSoundBus = 1;
    soundFxMixOffset = 0;
    func_800226F0(soundHandles, 0x180);
    for (index = 0; index < 0x10; index++) {
        soundHandles[index].field2 = index + 0x10;
    }
    soundReleaseQueueCount = 0;
    func_800176EC();
    soundPausedApplied = soundPaused = 0;
}
s32 func_80003C40(s32, s32, s32, s32);
void func_80011E88(s32);
void func_80017780(u8, u16);
extern u8 *soundVariantState;
extern s32 soundBusVolume;
extern f32 soundBusVolumeEase;
extern s32 soundBusVolumeTarget;
extern f32 soundBusEaseSlow;
extern f32 soundBusEaseNormal;

void soundLevelSetup(s32 mode) {
    soundReset();
    if (mode == 4) {
        soundBusVolume = 0;
        soundBusVolumeEase = soundBusEaseSlow;
    } else {
        soundBusVolume = 0x59D8;
        soundBusVolumeEase = soundBusEaseNormal;
    }
    if (mode == 0x35) {
        defaultSoundBus = 0;
    } else if (mode == 0x36) {
        defaultSoundBus = 0;
    } else if (mode == 0x3C) {
        defaultSoundBus = 0;
        soundFxMixOffset = 0x3C;
    } else if (mode == 0x27) {
        defaultSoundBus = 0;
        soundFxMixOffset = 0x28;
    } else if ((mode == 0x3A) || (mode == 0x40)) {
        defaultSoundBus = 0;
        soundFxMixOffset = 0x3C;
    }
    soundVariantState = (u8 *)func_80003C40(0x6E2, 1, 0, 0);
    func_800226F0(soundVariantState, 0x6E2);
    if (mode == 0x31) {
        soundBusVolumeTarget = 0x36B0;
    } else {
        soundBusVolumeTarget = 0x59D8;
    }
    func_80011E88(mode);
    soundPausedApplied = soundPaused = 0;
    func_80017780(0, soundBusVolume);
    func_80017780(1, soundBusVolume);
    func_80017780(2, 0x59D8);
}
void func_80017594(struct sndstate *);

s32 func_800173C4(struct sndstate **);

s32 soundHandleIsActive(u16 handle) {
    SoundHandleEntry *entry;
    s32 index;

    index = handle & 0xF;
    entry = &soundHandles[index];
    if ((entry->state != 0) &&
        ((entry->id == handle) || (handle == index)) &&
        (func_800173C4(&entry->state) != 0)) {
        return 1;
    }
    return 0;
}
s32 func_80022DC0(void);
void func_80022DE0(s32);

s32 soundHandleIsSustained(u16 arg0) {
    s32 savedMask;
    SoundHandleEntry *entry;
    struct sndstate *state;
    s32 handle;

    savedMask = func_80022DC0();
    handle = arg0;
    entry = &soundHandles[handle & 0xF];
    state = entry->state;
    if ((state != 0) && (entry->id == handle) &&
        (*((u8 *)state + 0x53) & 2)) {
        func_80022DE0(savedMask);
        return 1;
    }
    func_80022DE0(savedMask);
    return 0;
}
extern u8 D_800426A0[];

s32 soundIsPlaying(u16 sound) {
    s32 index;

    sound &= 0x7FFF;
    index = 0;
    do {
        if (soundHandles[index].state != 0) {
            if ((soundHandles[index].value & 0x7FFF) == sound) {
                if (func_800173C4(&soundHandles[index].state) != 0) {
                    return 1;
                }
            }
        }
        index++;
    } while ((SoundHandleEntry *)D_800426A0 != &soundHandles[index]);
    return 0;
}

s32 soundPickVariant(s32 base, s32 count) {
    s32 mask;
    u32 initial;
    s32 choice;
    u8 *entry;
    u8 current;
    s32 available;
    u8 updated;

    initial = func_850ADA20() % (u32)count;
    choice = initial;
    if (base >= 0x6E2) {
        return 1;
    }
    if (count < 2) {
        return base;
    }
    if (soundVariantState != 0) {
        entry = soundVariantState + base;
        current = *entry;
        if (count < 8) {
            if (!(current & 0x80) ||
                (mask = (1 << count) - 1, !((s32)current & mask))) {
                mask = (1 << count) - 1;
                current = 0xFF;
            }
            if (!(current & (1 << initial))) {
                do {
                    choice = (choice + 1) % count;
                } while (!(current & (1 << choice)));
            }
            available = current;
            updated = current ^ (1 << choice);
            *entry = updated;
            if (!(updated & mask)) {
                soundVariantState[base] = available ^ mask;
            }
        } else {
            *entry = initial + 1;
        }
    }
    return (u32)base + (u32)choice;
}

typedef struct {
    s32 x0;
    s32 y4;
    s32 z8;
    s32 xC;
    s32 y10;
    s32 z14;
    f32 field18;
} SoundSpatialRecord;

extern SoundSpatialRecord soundSpatialRecords[];
extern s32 maxPlayerIndex;
s32 soundComputePanGain(s32, s32, s32, f32, s32, s32, s32, s32, s32,
                 s32 *, s32 *, s32 *);


s32 soundListenerPanScale(s32 unused, s16 x, s16 y, s16 z,
                   s32 *output, s32 nearDistance, s32 farDistance) {
    s32 result;
    SoundSpatialRecord *selected;
    s32 index;
    s32 dx;
    s32 dy;
    s32 bestX;
    s32 bestY;
    s32 bestZ;
    s32 dz;
    u32 distance;

    if (maxPlayerIndex != 0) {
        u32 closest;

        closest = 0xFFFFFFFF;
        for (index = 0; index <= maxPlayerIndex; index++) {
            dx = x - soundSpatialRecords[index].xC;
            dy = y - soundSpatialRecords[index].y10;
            dz = z - soundSpatialRecords[index].z14;
            distance = dx * dx + dy * dy + dz * dz;
            if (distance < closest) {
                closest = distance;
                selected = &soundSpatialRecords[index];
                bestX = dx;
                bestY = dy;
                bestZ = dz;
            }
        }
    } else {
        selected = soundSpatialRecords;
        bestX = x - selected->xC;
        bestY = y - selected->y10;
        bestZ = z - selected->z14;
    }
    soundComputePanGain(bestX, bestY, bestZ, selected->field18,
                 x - selected->x0, y - selected->y4, z - selected->z8,
                 (s16)farDistance, (s16)nearDistance, output, &result, 0);
    return result;
}
f32 func_80019AB0(s32);
void func_80017714(struct sndstate *, s16, s32);

void soundSetParam(u16 handle, s16 param, s32 arg2) {
    if ((handle >= 0x10) && (soundHandleIsActive(handle) != 0)) {
        if (param == 0x10) {
            f32 pitch;
            pitch = func_80019AB0(arg2);
            arg2 = *(s32 *)&pitch;
        } else if (param == 0x11) {
            param = 0x10;
        }
        func_80017714(soundHandles[handle & 0xF].state, param, arg2);
    }
}


void soundUpdateSpatial(u16 handle, s32 volume, s16 cents, s32 mix, s32 arg4,
                 s32 x, s32 y, s32 z, s32 nearDistance, s32 farDistance) {
    s32 value;
    u32 scale;

    scale = soundListenerPanScale(arg4, (s16)x, (s16)y,
                          (s16)z, &value, (s16)nearDistance, (s16)farDistance);
    soundSetParam(handle, 8, ((u32)(u16)volume * scale) >> 15);
    soundSetParam(handle, 4, value & 0x7F);
    soundSetParam(handle, 0x100, (value & 0x80) | (u8)mix);
    soundSetParam(handle, 0x10, cents);
}
void soundUpdatePan(s32 arg0, s16 x, s16 y, s16 z) {
    s32 value;

    soundListenerPanScale(-1, x, y, z,
                  &value, 0x7FF8, 0x7FFD);
    soundSetParam((u16)((u32 *)&arg0)[0], 4, value & 0x7F);
    soundSetParam((u16)((u32 *)&arg0)[0], 0x100, value & 0x80);
}
extern SoundArrayRecord soundRecords[];
void soundUpdateRecords(SoundArrayRecord *, s32 *, s32, s32);
s32 func_85083E0C(s32);

u16 soundRecordCreate(u16 sound, s16 x, volatile s16 y, s16 z, s32 volume,
                  u16 farDistance, s16 nearDistance, void *callback,
                  s32 owner, s32 key, s32 flags, s32 cents) {
    s32 count;
    s32 index;

    index = soundRecordCount;
    if (soundRecordCount < 0x20) {
        soundRecordCount++;
    } else {
        return 0;
    }
    if (callback != 0) {
        soundRecords[index].flags = flags | 0x12;
    } else {
        soundRecords[index].flags = (flags & 0x108) | 2;
    }
    if (flags & 0x40) {
        s16 height;

        height = (s16)func_85083E0C((u8)x);
        y = height;
        if (height == -1) {
            return 0;
        }
    }
    soundRecords[index].handle = 0;
    soundRecords[index].field23 = 0;
    soundRecords[index].field22 = 0;
    soundRecords[index].field0 = sound;
    soundRecords[index].positionX = x;
    soundRecords[index].positionY = y;
    soundRecords[index].positionZ = z;
    soundRecords[index].field8 = farDistance;
    soundRecords[index].fieldA = nearDistance;
    soundRecords[index].valueC = volume;
    soundRecords[index].callback = callback;
    soundRecords[index].owner = (void *)owner;
    soundRecords[index].key = key;
    soundRecords[index].pitch = func_80019AB0(cents);
    soundRecords[index].field26 = 0;
    soundRecords[index].field28 = 0;
    soundRecords[index].cents = cents;
    count = soundRecordCount;
    soundUpdateRecords(soundRecords, &soundRecordCount, index, index + 1);
    if (count == soundRecordCount) {
        soundRecords[index].flags |= 0x1000;
        return soundRecords[index].handle;
    }
    return 0;
}

void soundStopAtPosition(u16 sound, s16 x, s16 y, s16 z, u16 arg4) {
    s32 index;
    s32 soundId;

    soundId = sound;
    for (index = 0; index < soundRecordCount; index++) {
        if ((soundId == soundRecords[index].field0) &&
            (x == soundRecords[index].positionX) &&
            (y == soundRecords[index].positionY) &&
            (z == soundRecords[index].positionZ) &&
            ((soundRecords[index].field8 & 0x7FFF) == arg4)) {
            if (soundRecords[index].handle != 0) {
                soundHandleRelease(soundRecords[index].handle);
            }
            soundRecords[index].flags |= 0x80;
        }
    }
}

void soundStopByOwnerKey(void *callback, void *owner, s32 key) {
    s32 index;

    for (index = 0; index < soundRecordCount; index++) {
        if ((callback == soundRecords[index].callback) &&
            (owner == soundRecords[index].owner) && (key == soundRecords[index].key)) {
            if (soundRecords[index].handle != 0) {
                soundHandleRelease(soundRecords[index].handle);
            }
            soundRecords[index].flags |= 0x80;
        }
    }
}

void soundStopByHandle(u16 arg0) {
    s32 index;
    s32 handleId = arg0;

    for (index = 0; index < soundRecordCount; index++) {
        if ((u32)soundRecords[index].handle == (u32)handleId) {
            if (soundRecords[index].handle != 0) {
                soundHandleRelease(soundRecords[index].handle);
            }
            soundRecords[index].flags |= 0x80;
        }
    }
}
s32 soundRecordStop(SoundArrayRecord *records, s32 index, s32 *count) {
    if (index < *count) {
        index = (u32)index * sizeof(SoundArrayRecord);
        if (((SoundArrayRecord *)((u8 *)records + (u32)index))->handle != 0) {
            soundHandleRelease(((SoundArrayRecord *)((u8 *)records + (u32)index))->handle);
        }
        ((SoundArrayRecord *)((u8 *)records + (u32)index))->flags |= 0x80;
        return 0;
    }
    return 1;
}
s32 soundRecordFindByHandle(handle, owner, key)
u16 handle;
void *owner;
s32 key;
{
    s32 i;

    if (!handle) {
        return -1;
    }
    for (i = 0; i < soundRecordCount; i++) {
        if ((soundRecords[i].handle == handle) && (soundRecords[i].owner == owner) &&
            (soundRecords[i].key == key) && !(soundRecords[i].flags & 0x80)) {
            return i;
        }
    }
    return -1;
}
s32 soundRecordFindByCallback(void *callback, void *owner, s32 key) {
    s32 index;

    for (index = 0; index < soundRecordCount; index++) {
        if ((callback == soundRecords[index].callback) &&
            ((owner == soundRecords[index].owner) || (owner == (void *)-1)) &&
            ((key == soundRecords[index].key) || (key == -1)) &&
            !(soundRecords[index].flags & 0x80)) {
            return index;
        }
    }
    return -1;
}
void soundRecordSetVolumeAndPitch(void *callback, void *owner, s32 key, s32 value, s32 cents) {
    SoundArrayRecord *record = soundRecords;
    s32 index;

    for (index = 0; index < soundRecordCount; index++, record++) {
        if ((callback == record->callback) &&
            (owner == record->owner) && (key == record->key)) {
            record->pitch = func_80019AB0(cents);
            record->valueC = value;
        }
    }
}
void func_800100E0(void *callback, void *owner, s32 key,
                  void *newCallback, void *newOwner, s32 newKey) {
    s32 index;

    for (index = 0; index < soundRecordCount; index++) {
        if ((callback == soundRecords[index].callback) &&
            (owner == soundRecords[index].owner) &&
            (key == soundRecords[index].key)) {
            soundRecords[index].callback = newCallback;
            soundRecords[index].owner = newOwner;
            soundRecords[index].key = newKey;
        }
    }
}
u16 soundStart(u16, s32, u16, u8, s16, u8, u8);
s32 D_1000EE70(SoundArrayRecord *, s32, s32 *, s32, s32, s32 *, s32);

s32 soundOwnerPlayPrimary(u16 sound, SoundOwnerState *owner, s32 volume,
                   s16 nearDistance, u16 farDistance) {
    s32 result = 0;
    s32 flags = 0;

    if ((owner->field0 == 0) || (owner->field0 == 5)) {
        return 0;
    }
    if (owner->field318 != 0) {
        u32 mixFlags = owner->field184;

        result = soundStart(owner->handle8E, sound, (u16)volume,
                              0x40, 0, ((mixFlags >> 3) & 0x30) * 2,
                              defaultSoundBus);
    } else {
        if (owner->field4 == 0x16) {
            nearDistance *= 2;
            if (farDistance < nearDistance) {
                nearDistance = farDistance - 0xC8;
            }
        } else if ((owner->field4 == 5U) || /* 5U reuses the earlier field0 == 5 register. */
                   (owner->field4 == 0x4F) ||
                   (owner->field4 == 0x83)) {
            flags = 4;
        } else if ((owner->field13C != 0) &&
                   ((owner->field4 == 0x8A) || (owner->field4 == 0x23))) {
            flags = 0x100;
        }
        soundStopByOwnerKey(D_1000EE70, owner, owner->field3B | 0x10000);
        if (owner->field0 != 0) {
            result = soundRecordCreate(sound, (s16)(s32)owner->field14,
                                  (s16)(s32)owner->field18,
                                  (s16)(s32)owner->field1C, volume,
                                  farDistance, nearDistance,
                                  D_1000EE70, (s32)owner,
                                  owner->field3B | 0x10000, flags, 0);
        }
    }
    owner->handle8E = result;
    /* The original falls off the end here without returning result. */
}
s32 soundOwnerPlaySecondary(u16 sound, void *arg1, u32 volume,
                  s16 nearDistance, u16 farDistance) {
    SoundOwnerState *owner = arg1;
    s32 flags = 0;

    if ((owner->field0 == 0) || (owner->field0 == 5)) {
        return 0;
    }
    if ((s32)volume < 0) {
        volume = -(s32)volume;
        flags = 0x100;
    }
    if (owner->field318 != 0) {
        u8 enabled;
        s32 mix;

        enabled = defaultSoundBus;
        mix = ((owner->field184 >> 3) & 0x30) * 2;
        if ((owner->field31C != 0) && (owner->field31C[0x94] == 1)) {
            enabled = 1;
            volume = 0x7FFF;
        }
        flags = soundStart(owner->handle8C, (u16)sound, (u16)volume,
                              0x40, 0, mix, enabled);
    } else {
        if (owner->field4 == 0x16) {
            nearDistance *= 2;
            if (((u16 *)&farDistance)[0] < nearDistance) {
                nearDistance = ((u16 *)&farDistance)[0] - 0xC8;
            }
        } else if ((owner->field4 == 0x8A) && (owner->field13C != 0)) {
            flags |= 0x100;
        } else if ((owner->field4 == 0x4F) || (owner->field4 == 0x83)) {
            flags |= 4;
        }
        soundStopByOwnerKey(D_1000EE70, owner, owner->field3B | 0x20000);
        flags = soundRecordCreate((u16)sound, (s16)(s32)owner->field14,
                              (s16)(s32)owner->field18,
                              (s16)(s32)owner->field1C, volume,
                              ((u16 *)&farDistance)[0], nearDistance,
                              D_1000EE70, (s32)owner,
                              owner->field3B | 0x20000, flags, 0);
    }
    owner->handle8C = flags;
    return flags;
}
extern u8 D_1000ECCC[];

void func_80010558(u16 sound, SoundOwnerState *owner, s32 volume,
                  s16 nearDistance, u16 farDistance, s32 delay) {
    if (delay <= 0) {
        soundOwnerPlaySecondary(sound, owner, volume, nearDistance, farDistance);
        return;
    }
    soundRecordCreate(sound, (s16)(s32)owner->field14,
                  (s16)(s32)owner->field18, (s16)(s32)owner->field1C,
                  volume, farDistance, nearDistance, D_1000ECCC,
                  delay, (s32)owner, 0, 0);
}

#if 0 /* CONKER_DEFERRED_CANDIDATE func_80010630 CURRENT (1732) */
void func_80010630(u16 sound, SoundOwnerState *owner, s32 volume,
                  s16 arg3, u16 arg4) {
    u32 mixFlags;

    if (owner->field0 != 0) {
        if (owner->field318 != 0) {
            volume = (u16)volume;
            mixFlags = owner->field184;
            soundStartNew(sound, volume, 0x40, 0,
                          ((mixFlags >> 3) & 0x30) * 2);
            return;
        }
        soundRecordCreate(sound, (s16)(s32)owner->field14,
                      (s16)(s32)owner->field18, (s16)(s32)owner->field1C,
                      volume, arg4, arg3, D_1000EE70,
                      (s32)owner, owner->field3B, 0, 0);
    }
}
#endif /* CONKER_DEFERRED_CANDIDATE func_80010630 */
#pragma GLOBAL_ASM("asm/nonmatchings/main/init_EB00/func_80010630.s")
extern u8 D_1000EDA0[];

void func_80010720(u16 sound, SoundOwnerState *owner, s32 volume,
                  s16 nearDistance, u16 farDistance, s32 delay) {
    if (delay <= 0) {
        func_80010630(sound, owner, volume, nearDistance, farDistance);
        return;
    }
    soundRecordCreate(sound, (s16)(s32)owner->field14,
                  (s16)(s32)owner->field18, (s16)(s32)owner->field1C,
                  volume, farDistance, nearDistance, D_1000EDA0,
                  delay, (s32)owner, 0, 0);
}


s32 soundOwnerPrimaryIsPlaying(SoundOwnerState *owner) {
    if (owner->field0 == 0) {
        return 0;
    }
    if (owner->field318 != 0) {
        if ((owner->handle8E != 0) && (soundHandleIsActive(owner->handle8E) != 0)) {
            return 1;
        }
    } else if (soundRecordFindByCallback(D_1000EE70, owner, owner->field3B | 0x10000) != -1) {
        return 1;
    }
    owner->handle8E = 0;
    return 0;
}
s32 soundOwnerSecondaryIsPlaying(SoundOwnerState *owner) {
    if (owner->field318 != 0) {
        if ((owner->handle8C != 0) && (soundHandleIsActive(owner->handle8C) != 0)) {
            return 1;
        }
    } else if (soundRecordFindByCallback(D_1000EE70, owner, owner->field3B | 0x20000) != -1) {
        return 1;
    }
    owner->handle8C = 0;
    return 0;
}
typedef struct {
    s32 value;
    u8 pad4[0x2C];
} SoundRecordValueSlot;

extern SoundRecordValueSlot D_80041FEC[];

void soundOwnerSetPrimaryVolume(SoundOwnerState *owner, s32 value) {
    s32 index;

    if ((value != 0) && (owner->field0 != 0)) {
        if (owner->field318 != 0) {
            if (owner->handle8E != 0) {
                soundSetParam(owner->handle8E, 8, (s32)((u32 *)&value)[0]);
            }
        } else {
            index = soundRecordFindByCallback(D_1000EE70, owner, owner->field3B | 0x10000);
            if (index != -1) {
                D_80041FEC[index].value = value;
                return;
            }
            owner->handle8E = 0;
        }
    }
}
void soundOwnerStopPrimary(SoundOwnerState *owner) {
    if (owner->field318 != 0) {
        if (owner->handle8E != 0) {
            soundHandleRelease(owner->handle8E);
        }
    } else {
        soundStopByOwnerKey(D_1000EE70, owner, owner->field3B | 0x10000);
    }
    owner->handle8E = 0;
}
void soundOwnerStopSecondary(SoundOwnerState *owner) {
    if (owner->field318 != 0) {
        if (owner->handle8C != 0) {
            soundHandleRelease(owner->handle8C);
        }
    } else {
        soundStopByOwnerKey(D_1000EE70, owner, owner->field3B | 0x20000);
    }
    owner->handle8C = 0;
}
void soundOwnerReleaseSustained(SoundOwnerState *owner) {
    s32 index;
    SoundArrayRecord *record;

    if (owner->field318 != 0) {
        if ((owner->handle8C != 0) && (soundHandleIsSustained(owner->handle8C) != 0)) {
            soundHandleRelease(owner->handle8C);
        }
        if ((owner->handle8E != 0) && (soundHandleIsSustained(owner->handle8E) != 0)) {
            soundHandleRelease(owner->handle8E);
        }
    } else {
        index = soundRecordFindByHandle(owner->handle8C, owner, owner->field3B);
        if (index != -1) {
            if (soundHandleIsSustained(owner->handle8C) != 0) {
                soundHandleRelease(owner->handle8C);
            }
            record = &soundRecords[index];
            record->flags |= 0x80;
        }
        index = soundRecordFindByHandle(owner->handle8E, owner, owner->field3B);
        if (index != -1) {
            if (soundHandleIsSustained(owner->handle8E) != 0) {
                soundHandleRelease(owner->handle8E);
            }
            record = &soundRecords[index];
            record->flags |= 0x80;
        }
    }
    owner->handle8C = 0;
    owner->handle8E = 0;
}
extern void *instrumentBank;
struct sndstate *func_80017438(void *, s16, u16, u8, f32, u8, u8,
                               struct sndstate **);

u16 soundStart(u16 handle, s32 sound, u16 volume, u8 pan,
                  s16 cents, u8 mix, u8 bus) {
    u16 result;
    u16 next;
    u32 index;

    index = handle & 0xF;
    if ((handle == soundHandles[index].id) && (handle != 0)) {
        if ((soundHandles[index].state != 0) &&
            (func_800173C4(&soundHandles[index].state) != 0)) {
            func_80017594(soundHandles[index].state);
            soundHandles[index].state = 0;
        }
    } else if (((soundHandles[index].state != 0) &&
                (func_800173C4(&soundHandles[index].state) != 0)) ||
               (soundHandles[index].value & 0x8000)) {
        index = 0;
        while ((index < 0x10) &&
               (((soundHandles[index].state != 0) &&
                 (func_800173C4(&soundHandles[index].state) != 0)) ||
                (soundHandles[index].value & 0x8000))) {
            index++;
        }
    }
    if (volume < 0x64) {
        return 0;
    }
    if (index >= 0x10) {
        result = 0;
    } else {
        if (sound == 0) {
            return 0;
        }
        if ((sound & 0x7FFF) >= 0x6E3) {
            return 0;
        }
        result = soundHandles[index].field2;
        next = result + 0x10;
        soundHandles[index].id = result;
        if (next < 0x10) {
            next += 0x10;
        }
        soundHandles[index].field2 = next;
        soundHandles[index].value = sound;
        if (soundHandles[index].state != 0) {
            ((u8 *)soundHandles[index].state)[0x54] = 5;
        }
        if ((mix & 0x7F) + (u8)soundFxMixOffset < 0x80) {
            mix = (u8)(mix + (u8)soundFxMixOffset);
        } else {
            mix = (u8)(mix | 0x7F);
        }
        func_80017438(instrumentBank, (sound & 0x7FFF), volume, pan,
                     func_80019AB0(cents), mix, bus, &soundHandles[index].state);
    }
    return result;
}

u16 func_80010E78(u16 handle, s32 sound, u16 baseVolume, s32 arg3, s32 mix,
                 s32 arg5, s32 x, s32 y, s32 z, s32 nearDistance, s32 farDistance) {
    s32 value;
    u32 volume;

    volume = soundListenerPanScale(arg5, (s16)x, (s16)y,
                           (s16)z, &value, (s16)nearDistance, (s16)farDistance);
    volume = ((u32)baseVolume * volume) >> 15;
    if (volume != 0) {
        return soundStart(handle, sound, (u16)volume,
                             value & 0x7F, ((s16 *)&arg3)[1],
                             (value & 0x80) | (u8)mix, defaultSoundBus);
    }
    return 0;
}
s32 soundStartNew(sound, volume, pan, cents, mix)
s32 sound;
u16 volume;
u8 pan;
s16 cents;
u8 mix;
{
    return soundStart(0, sound, volume, pan,
                        cents, mix, defaultSoundBus);
}

s32 func_80010F88(s32 sound, u16 volume, s16 cents, u8 mix, s32 arg4,
                 s32 x, s32 y, s32 z, s32 nearDistance, s32 farDistance) {
    return func_80010E78(0, sound, volume, cents, mix, arg4,
                        (s16)x, (s16)y, (s16)z, (s16)nearDistance, (s16)farDistance);
}
typedef struct {
    u8 pad0[0xE];
    u16 fieldE;
} SoundOwnerScale;

extern SoundOwnerScale *modelInfoTable[];

s32 func_80010FFC(u16 handle, s32 sound, u16 volume, s16 cents,
                  u8 mix, SoundOwnerState *owner) {
    f32 scale;

    if ((owner == 0) || (owner->field0 == 0)) {
        return 0;
    }
    if (owner->field318 != 0) {
        handle = soundStart(handle, sound, volume, 0x40,
                              cents, mix, defaultSoundBus);
    } else {
        volume = (u16)((volume + volume + volume) >> 2);
        if (owner->field4 != 0xFF) {
            scale = (f32)(u32)modelInfoTable[owner->field4]->fieldE * owner->field14C;
        } else {
            scale = 0.0f;
        }
        if (scale > 256.0f) {
            scale = 1.0f;
        } else if (scale < 80.0f) {
            scale = 0.3125f;
        } else {
            scale *= 0.00390625f;
        }
        handle = func_80010E78(handle, sound, volume, cents,
                              mix, 0, (s32)owner->field14,
                              (s32)owner->field18, (s32)owner->field1C,
                              0x1F4, (s32)(2000.0f * scale) + 0x1F5);
    }
    return handle;
}
void soundHandleRelease(u16 handle) {
    SoundHandleEntry *entry;

    entry = &soundHandles[handle & 0xF];
    if ((entry->state != 0) && (entry->id == handle)) {
        entry->id = 0;
        entry->value = 0;
        func_80017594(entry->state);
        entry->state = 0;
    }
}
s32 soundQueueRelease(s32, s32);

void soundHandleReleaseDelayed(u16 handle) {
    SoundHandleEntry *entry;
    entry = &soundHandles[handle & 0xF];
    if ((entry->state != 0) && (entry->id == handle)) {
        if (soundQueueRelease(handle, 1) == 0) {
            func_80017594(entry->state);
            entry->state = 0;
        }
    }
}
typedef struct {
    u16 value;
    u8 operation;
    u8 index;
} SoundQueueEntry;

extern SoundQueueEntry soundReleaseQueue[16];

s32 soundQueueRelease(s32 handle, s32 delay) {
    SoundQueueEntry *entry;
    s32 count = soundReleaseQueueCount;

    if (count < 0x10) {
        entry = &soundReleaseQueue[count];
        entry->value = handle;
        entry->operation = delay;
        entry->index = handle & 0xF;
        soundReleaseQueueCount = count + 1;
        return 1;
    }
    return 0;
}
void soundProcessReleaseQueue(void) {
    s32 i;
    s32 j;
    s32 flag;
    s32 remaining;
    s32 idx;
    struct sndstate *state;

    flag = 0;
    j = 0;
    remaining = soundReleaseQueueCount;
    for (i = 0; i < soundReleaseQueueCount; i++) {
        if (soundReleaseQueue[i].operation > 0) {
            soundReleaseQueue[i].operation--;
        } else {
            idx = soundReleaseQueue[i].index;
            if (soundHandles[idx].id == soundReleaseQueue[i].value) {
                state = soundHandles[idx].state;
                soundHandles[idx].id = 0;
                soundHandles[idx].value = 0;
                if (state != NULL) {
                    func_80017594(state);
                }
                soundHandles[idx].state = NULL;
            }
            remaining--;
            flag = 1;
        }
        if (j != i) {
            soundReleaseQueue[j] = soundReleaseQueue[i];
        }
        if (flag) {
            j++;
        } else {
            flag = 0;
        }
    }
    soundReleaseQueueCount = remaining;
}
s32 soundHandleGetSound(u16 handle) {
    SoundHandleEntry *entry;

    if (handle != 0) {
        entry = &soundHandles[handle & 0xF];
        if (entry->id == handle) {
            return entry->value & 0x7FFF;
        }
    }
    return -1;
}

s32 soundListenerPanVolume(s32 x, s32 y, s32 z, s32 volume,
                  s32 farDistance, s32 nearDistance, s32 *panOut, s32 *volumeOut, s32 *distanceOut) {
    SoundSpatialRecord *best;
    s32 dx;
    s32 dy;
    s32 dz;
    u32 distance;
    s32 result;
    s32 output;
    u32 index;
    u32 bestDistance;

    best = soundSpatialRecords;
    if (maxPlayerIndex != 0) {
        bestDistance = 0xFFFFFFFF;
        for (index = 0; index <= (u32)maxPlayerIndex; index++) {
            dx = x - soundSpatialRecords[index].xC;
            dy = y - soundSpatialRecords[index].y10;
            dz = z - soundSpatialRecords[index].z14;
            distance = dx * dx + dy * dy + dz * dz;
            if (distance < bestDistance) {
                bestDistance = distance;
                best = &soundSpatialRecords[index];
            }
        }
    }
    result = soundComputePanGain(x - best->xC, y - best->y10, z - best->z14,
                 best->field18, x - best->x0, y - best->y4,
                 z - best->z8, farDistance, nearDistance, panOut, &output, distanceOut);
    *volumeOut = (u32)(output * volume) >> 15;
    return result;
}
s32 soundComputePanGainOnPath(s32, s32, s32, s32, f32, s32, s32, s32, s32, s32,
                  s32 *, s32 *, s32 *);
extern f32 dopplerSoundSpeed;
extern f32 dopplerPitchSmoothing;
extern u8 levelChangeState;

typedef s32 (*SoundRecordCallback)(void *, s32 *, s32 *, s32 *, s32 *,
                                    s32 *, u16 *);

void soundUpdateRecords(SoundArrayRecord *records, s32 *count, s32 start, s32 end) {
    SoundArrayRecord *record;
    u32 flags;
    s32 pan;
    s32 temporary;
    s32 volume;
    s32 active;
    s32 distance;
    s32 cents;
    u16 sound;
    u16 handle;
    s32 mix;
    union {
        f32 value;
        s32 bits;
    } pitch;
    s32 index;
    s32 pitchBits;
    s32 *panOut;
    s32 fxmix;
    f32 ratio;
    f32 unclampedRatio;
    f32 pitchDelta;

    for (index = start; (index < *count) && (index < end); index++) {
        record = (SoundArrayRecord *)((u8 *)records + index * sizeof(*records)); // FAKE: byte-pointer sum keeps the base-first addu s0,t7,s8 at 0x2B9C; &records[index] adds offset-first
        flags = record->flags;
        if (record->flags & 0x80) {
            continue;
        }
        if (record->flags & 0x1000) {
            record->flags &= ~0x1000;
            continue;
        }
        handle = record->handle;
        if ((flags & 1) && (handle != 0) && (soundHandleIsActive(handle) == 0)) {
            handle = 0;
            flags &= ~1;
            if (!(flags & 8)) {
                flags |= 0x80;
                record->field0 = 0;
            }
            record->field26 = 0;
            record->field22 = 0;
            record->handle = 0;
            record->flags = flags;
            record->pitch = 1.0f;
        }
        if ((flags & 2) || (handle == 0)) {
            if (flags & 0x100) {
                pan = 0x40;
                panOut = 0;
            } else {
                panOut = &pan;
            }
            if (flags & 0x40) {
                active = soundComputePanGainOnPath(record->positionY,
                         soundSpatialRecords->xC, soundSpatialRecords->y10, soundSpatialRecords->z14,
                         soundSpatialRecords->field18, soundSpatialRecords->x0,
                         soundSpatialRecords->y4, soundSpatialRecords->z8,
                         record->field8, record->fieldA, &pan,
                         &volume, &distance);
                volume = (u32)(record->valueC * volume) >> 15;
            } else {
                active = soundListenerPanVolume(record->positionX, record->positionY,
                         record->positionZ, record->valueC, record->field8,
                         record->fieldA, panOut, &volume, &distance);
            }
            if (levelChangeState != 0) {
                volume = 0;
            }
            cents = record->cents;
            mix = record->field23;
            sound = record->field0;
            if ((flags & 0x10) && (record->callback != 0)) {
                record->flags = flags;
                if (((SoundRecordCallback)record->callback)((void *)(index * sizeof(*records) + (u32)records), // FAKE: integer record address keeps its own induction variable s8 (addu a0,s8,t9 at 0x2D80); passing record reuses s0
                        &active, &volume, &pan, &cents, &mix, &sound) != 0) {
                    soundRecordStop(records, index, count);
                    continue;
                }
                handle = record->handle;
                flags = record->flags;
            }
            if (sound != 0) {
                if (volume != 0) {
                    f32 func_80019AB0(s32);

                    fxmix = (pan & 0x80) | mix;
                    pan &= 0x7F;
                    if (flags & 0x200) {
                        pan = 0x80 - pan;
                        if (pan == 0x80) {
                            pan = 0x7F;
                        }
                        fxmix ^= 0x80;
                    }
                    pitch.value = func_80019AB0(cents);
                    if (handle == 0) {
                        if (flags & 0xC00) {
                            if ((flags & 0xC00) == 0x400) {
                                temporary = 0;
                            } else {
                                temporary = 1;
                            }
                        } else {
                            temporary = defaultSoundBus;
                        }
                        handle = soundStart(0, sound, (u16)volume,
                                             (u8)pan, cents, fxmix, temporary);
                        if (handle != 0) {
                            flags |= 1;
                            record->field0 = sound;
                        }
                    } else {
                        if (volume != (u16)record->field26) {
                            soundSetParam(handle, 8, volume);
                        }
                        if (pan != (record->field22 & 0x7F)) {
                            soundSetParam(handle, 4, pan);
                        }
                        if (fxmix != (record->field23 | (record->field22 & 0x80))) {
                            soundSetParam(handle, 0x100, fxmix);
                        }
                        if (flags & 4) {
                            temporary = ((u16)record->field28 - distance) * frameTicks / 3;
                            if (temporary >= 0x16F) {
                                ratio = 2.0f;
                            } else {
                                unclampedRatio = dopplerSoundSpeed / (f32)(0x16F - temporary);
                                ratio = unclampedRatio;
                                if (unclampedRatio > 2.0f) {
                                    ratio = 2.0f;
                                } else if (unclampedRatio < 0.5f) {
                                    ratio = 0.5f;
                                }
                            }
                            pitch.value *= ratio;
                            pitchDelta = pitch.value - record->pitch;
                            pitch.value = record->pitch + pitchDelta * dopplerPitchSmoothing;
                        }
                        pitchBits = pitch.bits;
                        if (pitch.value != record->pitch) {
                            soundSetParam(handle, 0x11, pitchBits);
                        }
                    }
                    record->field28 = distance;
                    record->field26 = volume;
                    record->field22 = pan | fxmix;
                    record->field23 = mix;
                    record->pitch = pitch.value;
                } else if (flags & 8) {
                    if (handle != 0) {
                        soundHandleRelease(handle);
                    }
                    handle = 0;
                    flags &= ~1;
                } else {
                    soundRecordStop(records, index, count);
                    continue;
                }
            }
        }
        record->handle = handle;
        record->flags = flags;
    }
}

typedef struct {
    u8 pad0[0x2C];
    u32 flags;
    u8 pad30[0x274];
    f32 field2A4;
    f32 field2A8;
    f32 field2AC;
    u8 pad2B0[0x48];
    f32 field2F8;
    f32 field2FC;
    f32 field300;
    u8 pad304[0x7C];
    f32 field380;
    u8 pad384[0x61C];
} SoundListenerState;

extern SoundListenerState *cameras;

void soundFrameUpdate(void) {
    s32 index;
    s32 kept;
    s32 delta;

    if ((soundPausedApplied == 0) && (soundPaused == 0)) {
        for (index = 0; index <= maxPlayerIndex; index++) {
            SoundListenerState *current = &cameras[index];

            if ((maxPlayerIndex != 0) || (current->flags & 0x80000)) {
                soundSpatialRecords[index].x0 = (s32)current->field2F8;
                soundSpatialRecords[index].y4 = (s32)current->field2FC;
                soundSpatialRecords[index].z8 = (s32)current->field300;
            } else {
                soundSpatialRecords[index].x0 = (s32)current->field2A4;
                soundSpatialRecords[index].y4 = (s32)current->field2A8;
                soundSpatialRecords[index].z8 = (s32)current->field2AC;
            }
            soundSpatialRecords[index].xC = (s32)current->field2F8;
            soundSpatialRecords[index].y10 = (s32)current->field2FC;
            soundSpatialRecords[index].z14 = (s32)current->field300;
            soundSpatialRecords[index].field18 = current->field380;
        }
        soundProcessReleaseQueue();
        soundUpdateRecords(soundRecords, &soundRecordCount, 0, soundRecordCount);
        for (index = 0, kept = 0; index < soundRecordCount; index++) {
            soundRecords[kept] = soundRecords[index];
            if (!(soundRecords[kept].flags & 0x80)) {
                kept++;
            }
        }
        soundRecordCount = kept;
    }
    if ((soundBusVolume != soundBusVolumeTarget) || (soundPausedApplied != soundPaused)) {
        if (soundPaused == 1) {
            func_80017780(0, 0);
            func_80017780(1, 0);
        } else {
            func_80017780(0, soundBusVolume);
            func_80017780(1, soundBusVolume);
            delta = (s32)((f32)(soundBusVolumeTarget - soundBusVolume) * soundBusVolumeEase);
            if (delta != 0) {
                soundBusVolume += delta;
            } else {
                soundBusVolume = soundBusVolumeTarget;
            }
        }
        soundPausedApplied = soundPaused;
    }
}
void func_80011E88(s32 unused) {
}


void soundSetPaused(s32 arg0) {
    if (arg0 != 0) {
        soundPaused = 1;
        return;
    }
    soundPaused = 0;
}
typedef struct {
    u16 base;
    u16 count;
} SoundVariant;

extern SoundVariant soundSurfaceVariants[][5];
s32 func_8510F8CC(s32);

s32 soundPickBySurface(s32 arg0, s16 *volume, s32 variant) {
    s32 sound;

    arg0 = func_8510F8CC(arg0);
    if (volume != 0) {
        if (maxPlayerIndex != 0) {
            *volume = 0x7FFF / (maxPlayerIndex + 1);
        } else {
            *volume = 0x7FFF;
        }
    }
    sound = soundSurfaceVariants[arg0][variant].base;
    if (soundSurfaceVariants[arg0][variant].count >= 2) {
        sound = soundPickVariant(sound, soundSurfaceVariants[arg0][variant].count);
    }
    return sound & 0xFFFF;
}
