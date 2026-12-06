#include "types.h"
#include "game_functions.h"
#include <PR/gbi.h>
#include <PR/sptask.h>
#include <PR/os_message.h>

/*
 * Reviewed source unit: src/game/game_49D30.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_core_state_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_1501D348
 * - cutsceneEnd
 * - cutsceneRestoreAfterEnd
 * - func_1501EC38
 * - cutsceneTrackBuildLengths
 * - cutsceneTrackBuildKeySamples
 * - cutsceneApplyTrackToActor
 * - func_15022BA4
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct Game49D30Resource Game49D30Resource;

typedef struct Game49D30Record {
    s16 active;
    u8 pad2[0xA];
    u8 flagC;
    u8 padD[0x27];
    Game49D30Resource *resource34;
} Game49D30Record;

typedef struct {
    u16 kind;
    u8 actor, pad3[2];
    s8 index;
    s16 height;
} Game49D30Selection;

typedef struct {
    s16 x, y, z;
    u16 flags;
} Game1FFE8Key;

typedef struct {
    f32 duration;
    f32 *keyTimes;
    f32 coeff[4][3];
    f32 *sampleTimes;
    u8 cachedKey;
    u8 pad3D[3];
} Game49D30Spline;

typedef struct {
    s16 field_0;
    s16 field_2;
    s16 field_4;
} Game49D30Position;

typedef struct {
    u8 pad0[6];
    s16 unk6;
} Func1501CE54Pair;

/* The camera command record passed with cameraQueueCommand commands 7, 8 and 0xA. */
typedef struct Game49D30CameraCommand {
    s32 useAngles;      /* 0x00: 1: orientation[0..2] are angles; 0: a look-at point */
    s32 set;            /* 0x04 */
    f32 fov;            /* 0x08 */
    f32 fieldC;         /* 0x0C: commands 8 and 0xA */
    s32 field10;        /* 0x10: command 0xA */
    f32 position[3];    /* 0x14 */
    f32 orientation[6]; /* 0x20: angles or a look-at point, then the roll/zoom parameters */
} Game49D30CameraCommand;

/* The cutscene state: this unit's .bss (0x800C3510..0x800C3D50), in address order. */
u8 D_800C3510[2];
u8 cutsceneSpawnedActorIndices[2 * 25];
u8 D_800C354A[2];
u8 cutsceneSuspendedObjectIds[2][30];
Game49D30Position D_800C358C;
f32 D_800C3594;
s16 D_800C3598[3];
f32 D_800C35A0;
f32 cutsceneHeadingOffset;
u8 D_800C35A8;
u8 D_800C35A9;
u8 cutsceneKeepsPlayerState;
s32 cutsceneTime[2];
s32 cutscenePreviousTime[2];
u8 cutsceneEventsDispatched[2];
u8 followUpCutscene;
u8 followUpCutsceneLevel;
u8 pendingCutscene;
u8 pendingCutsceneFromIdle;
u16 *cutsceneTrackKeyCounts[2];
u16 *D_800C35D0[2];
u16 *cutsceneTrackEventCounts[2];
s32 D_800C35E0[2];
u8 cutsceneIndex[2];
u8 cutsceneState[2];
Game49D30Selection *cutsceneTrackTargets[2];
u8 cutsceneCameraTrack;
Game49D30CameraCommand D_800C3600;
u8 cutsceneTrackedActorsOnly;
u8 cutsceneTrackCount[2];
s32 cutsceneDuration[2];
f32 cutsceneFovOffset;
f32 cutsceneNearClip;
f32 cutsceneFarClip;
u8 cutsceneRunsNormalActorUpdate[2];
u8 cutsceneUntrackedActorsVisible[2];
u8 cutsceneUntrackedObjectsActive[2];
u8 cutsceneKeepsSpawnedActors[2];
u8 D_800C365C[2];
u8 cutsceneActorEventsRun[2];
u8 D_800C3660[2];
u8 cutsceneHidesLevel;
s8 cutsceneStartOverrideSet;
s32 cutsceneResource[2];
u8 cutsceneViewedOverride;
s8 D_800C3671;
s8 cutsceneWasSkipped;
f32 D_800C3674;
f32 D_800C3678;
s32 D_800C367C;
u8 cutsceneSkipsCameraRestore;
u8 cutsceneHidesSky;
u8 cutsceneSkyFill;
s8 cutscenePauseDisabled;
void *cutsceneTrackEvents[2][30];
Func1501CE54Pair *D_800C3778[2][30];
Game1FFE8Key *cutsceneTrackKeys[2][30];
u8 *D_800C3958[2];
u8 *D_800C3960[2][30];
Game49D30Spline *trackSplines[2];
u8 postCutsceneFrames;
u64 cutsceneViewedBits[69];
u8 cutsceneSkipState;
u8 cutsceneSkipTimer;
s8 cutsceneLastFadeToBlack;
u8 D_800C3C8B;
u8 cutsceneEndHoldState;
u8 D_800C3C8D;
u16 cutsceneStartTime;
u8 cutsceneStartMode;
s32 D_800C3C94;
u8 D_800C3C98;
u8 cutsceneHasFollowUp;
u16 D_800C3C9A;
u8 cutsceneSkipBlocked;
u8 D_800C3C9D;
s16 D_800C3C9E;
Game49D30Record cutsceneResourceSlots[3];

void func_1516D328(Game49D30Resource *);

typedef struct Game1C880Task {
    struct Game1C880Task *next;
    u8 pad4[8];
    u32 flags;
    void *framebuffer;
    u8 pad14[4];
    OSTask task;
    OSMesgQueue *queue;
    OSMesg message;
} Game1C880Task;
void func_10024F10(void);
void func_1501A39C(void);
s32 func_10023580(OSMesgQueue *, OSMesg, s32);
extern u8 D_100290D0[], D_100291A0[];
extern void *framebuffers[];
extern u64 *rdpFifoStart, *rdpFifoEnd;
extern u8 rspYieldData[];
extern OSMesgQueue gfxTaskQueue;
extern s32 maxPlayerIndex;
extern u8 gfxTaskViewCountPending, drawBufferIndex, D_800BEBA0;
extern Gfx *gfxListBuffers[], *gfxListBodyStart[];
extern Gfx *gfxListCursor;
extern OSMesgQueue renderMesgQueue;
extern u8 gfxDoneMessages[][0x20];
extern s16 gfxTasksPending;
extern Game1C880Task *gfxTask, gfxTasks[];
extern u8 rspDramStack[];
extern u8 *D_800BEB9C;
extern u8 *D_800BEAD0;
extern u8 D_800BEBB0[];
extern u8 D_800C1060[];

void levelRomRangesLoad(void);

void func_1501C880(s32 arg0, s32 swapBuffers) {
    s32 capacity;
    s32 used;
    s32 limit;
    Gfx *base;

    capacity = gfxListBuffers[1] - gfxListBuffers[0];
    gfxTask = gfxTasks + drawBufferIndex;
    gfxTask->next = NULL;
    base = *(gfxListBuffers + drawBufferIndex);
    used = gfxListCursor - base;
    if (used < 0 || capacity < used) {
        func_1501A39C();
        gfxListCursor = *(gfxListBodyStart + drawBufferIndex);
        { Gfx *packet = gfxListCursor++; packet->words.w0 = 0xE9000000; packet->words.w1 = 0; }
        { Gfx *packet = gfxListCursor++; packet->words.w0 = 0xDF000000; packet->words.w1 = 0; }
        base = *(gfxListBuffers + drawBufferIndex);
        used = gfxListCursor - base;
    }
    limit = capacity - 0x190;
    if (used < 0 || limit < used) {
        gfxListCursor = (Gfx *)((s32)base + (limit << 3));
        { Gfx *packet = gfxListCursor++; packet->words.w0 = 0xE9000000; packet->words.w1 = 0; }
        { Gfx *packet = gfxListCursor++; packet->words.w0 = 0xDF000000; packet->words.w1 = 0; }
        base = *(gfxListBuffers + drawBufferIndex);
    }
    gfxTask->task.t.data_ptr = (u64 *)base;
    gfxTask->task.t.data_size = (gfxListCursor - *(gfxListBuffers + drawBufferIndex)) * 8;
    levelRomRangesLoad();
    gfxTask->task.t.type = 1;
    gfxTask->task.t.flags = 4;
    gfxTask->task.t.ucode_boot = (u64 *)D_100290D0;
    gfxTask->task.t.ucode_boot_size = D_100291A0 - D_100290D0;
    if (D_800BEBA0 != 0) {
        gfxTask->task.t.ucode = (u64 *)D_800C1060;
        gfxTask->task.t.ucode_data = (u64 *)D_800BEB9C;
    } else {
        gfxTask->task.t.ucode = (u64 *)D_800BEBB0;
        gfxTask->task.t.ucode_data = (u64 *)D_800BEAD0;
    }
    gfxTask->task.t.ucode_data_size = 0x800;
    gfxTask->task.t.dram_stack = (u64 *)rspDramStack;
    gfxTask->task.t.dram_stack_size = 0x400;
    gfxTask->task.t.output_buff = rdpFifoStart;
    gfxTask->task.t.output_buff_size = rdpFifoEnd;
    gfxTask->task.t.yield_data_ptr = (u64 *)rspYieldData;
    gfxTask->task.t.yield_data_size = 0xC00;
    gfxTask->flags = 0x23;
    if (swapBuffers != 0) gfxTask->flags |= 0x40;
    if (gfxTaskViewCountPending != 0) {
        gfxTask->flags |= (maxPlayerIndex + 1) << 16;
        gfxTaskViewCountPending = 0;
    }
    gfxTask->queue = &renderMesgQueue;
    gfxTask->message = *(gfxDoneMessages + drawBufferIndex);
    gfxTask->framebuffer = *(framebuffers + drawBufferIndex);
    func_10024F10();
    func_10023580(&gfxTaskQueue, gfxTask, 1);
    if (swapBuffers != 0) drawBufferIndex ^= 1;
    gfxTasksPending++;
}
typedef struct Game1CC3CEntry {
    s32 start0;
    s32 end0;
    s32 start1;
    s32 end1;
} Game1CC3CEntry;

void func_10004514(s32, s32, s32, s32);
extern u8 D_2D4B0[];
extern s8 loadedRomRangeIndex;
extern s8 loadedRomRangeAdjustment;
extern Game1CC3CEntry levelRomRanges[];
extern u8 *levelSettings;
extern s32 D_800BEB98;

void levelRomRangesLoad(void) {
    s32 index = levelSettings[0x2B];
    s32 adjustment;
    s32 total;

    if (index >= 2) {
        index -= 2;
        adjustment = 0;
    } else {
        adjustment = 4;
    }
    if (D_800BEB98 == 1) {
        index += 2;
    }
    if (index == loadedRomRangeIndex && adjustment == loadedRomRangeAdjustment) {
        return;
    }
    func_10004514(levelRomRanges[index].start0 + (s32)D_2D4B0, (s32)D_800C1060, levelRomRanges[index].end0 - levelRomRanges[index].start0, 1);
    D_800BEB9C = (levelRomRanges[index].end0 - levelRomRanges[index].start0) + D_800C1060;
    func_10004514(levelRomRanges[index].start1 + (s32)D_2D4B0, (s32)D_800BEB9C, levelRomRanges[index].end1 - levelRomRanges[index].start1, 1);
    loadedRomRangeIndex = index;
    total = index + adjustment;
    loadedRomRangeAdjustment = adjustment;
    func_10004514(levelRomRanges[total].start0 + (s32)D_2D4B0, (s32)D_800BEBB0, levelRomRanges[total].end0 - levelRomRanges[total].start0, 1);
    D_800BEAD0 = (levelRomRanges[total].end0 - levelRomRanges[total].start0) + D_800BEBB0;
    func_10004514(levelRomRanges[total].start1 + (s32)D_2D4B0, (s32)D_800BEAD0, levelRomRanges[total].end1 - levelRomRanges[total].start1, 1);
}
void func_1501CDC0(s32 set) {
    s32 i;
    s32 j;
    u8 **rows;

    rows = D_800C3960[set];
    for (i = 0; i < cutsceneTrackCount[set]; i++) {
        for (j = 0; j < 16; j++) {
            rows[i][j] = 0xFF;
        }
    }
}

typedef struct {
    u8 pad0[0xA];
    s16 unkA;
    u8 padC[6];
    s16 unk12;
} Func1501CE54Entry;

void cutsceneComputeDuration(s32 set) {
    u16 *codes;
    s32 i;
    s32 found;
    s16 value;

    cutsceneDuration[set] = 0;
    if (cutsceneTrackCount[set] == 0) {
        return;
    }
    codes = cutsceneTrackEventCounts[set];
    if (codes[0] >= 4) {
        if (((Func1501CE54Entry *)cutsceneTrackEvents[set][0])->unk12 != -0x270F) {
            cutsceneDuration[set] = ((Func1501CE54Entry *)cutsceneTrackEvents[set][0])->unk12;
            return;
        }
    }
    found = 0;
    for (i = 0; i < cutsceneTrackCount[set]; i++) {
        if (cutsceneTrackKeyCounts[set][i] != 0 && codes[i] != 0) {
            s16 score = ((Func1501CE54Entry *)cutsceneTrackEvents[set][i])->unkA;
            if (cutsceneDuration[set] < score) {
                cutsceneDuration[set] = score;
                found = 1;
            }
        }
    }
    if (found != 0) {
        return;
    }
    for (i = 0; i < cutsceneTrackCount[set]; i++) {
        if (cutsceneTrackKeyCounts[set][i] != 0 && D_800C35D0[set][i] != 0) {
            value = D_800C3778[set][i][D_800C35D0[set][i] - 1].unk6;
            if (cutsceneDuration[set] < value) {
                cutsceneDuration[set] = value;
            }
        }
    }
}

s32 cutsceneCountEvents(s32 set) {
    s32 i;
    s32 sum;
    u16 *entry;

    sum = 0;
    i = 0;
    if (cutsceneTrackCount[set] > 0) {
        entry = cutsceneTrackEventCounts[set];
        do {
            sum += *entry;
            i++;
            entry++;
        } while (i < cutsceneTrackCount[set]);
    }
    return sum;
}
extern s32 cutsceneEventQueue;
extern s8 menuCutsceneSkipRequest;
void cutsceneResourceSlotsClear(void);

void cutsceneReset(s32 set) {
    f32 zero = 0.0f;
    f32 initial_value = 999.0f;

    cutscenePreviousTime[set] = -0x64;
    cutsceneTime[set] = 0;
    cutsceneEventsDispatched[set] = 0;
    cutsceneStartTime = 0;
    cutsceneTrackCount[set] = 0;
    cutsceneState[set] = 0;
    cutsceneEventQueue = 0;
    cutsceneCameraTrack = 0xFF;
    cutsceneFovOffset = zero;
    cutsceneNearClip = zero;
    cutsceneFarClip = zero;
    cutsceneRunsNormalActorUpdate[set] = 0;
    cutsceneUntrackedActorsVisible[set] = 0;
    cutsceneUntrackedObjectsActive[set] = 1;
    cutsceneKeepsSpawnedActors[set] = 0;
    D_800C365C[set] = 0;
    cutsceneActorEventsRun[set] = 0;
    D_800C3660[set] = 0;
    cutsceneTrackedActorsOnly = 0;
    cutsceneHidesLevel = 0;
    cutsceneEndHoldState = 0;
    D_800C3C8D = 0;
    followUpCutscene = 0;
    postCutsceneFrames = 0;
    cutsceneHeadingOffset = zero;
    cutsceneLastFadeToBlack = -1;
    D_800C3C8B = 0;
    D_800C3674 = initial_value;
    D_800C3678 = initial_value;
    D_800C367C = 0;
    cutsceneSkipsCameraRestore = 0;
    cutsceneWasSkipped = 0;
    D_800C3C9D = 0x64;
    D_800C3C9E = -1;
    cutsceneResourceSlotsClear();
    menuCutsceneSkipRequest = 0;
    cutsceneViewedOverride = 0;
}
s32 func_1502B6BC(u32 *, s32, s32 *, s32, s32, s32, s32);

s32 cutsceneLoadResource(s32 arg0, s32 arg1, s32 set) {
    s32 sp34;
    u32 sp30;
    s32 result;

    result = func_1502B6BC(&sp30, 0, &sp34, 3, 6, arg0, arg1);
    if (result != 0) {
        cutsceneResource[set] = result;
    } else {
        cutsceneResource[set] = 0;
    }
    return result;
}
u64 func_100268A4(u64, u64); /* __ll_lshift */

void cutsceneMarkViewed(s32 level, s32 bit) {
    if (cutsceneViewedOverride == 0) {
        cutsceneViewedBits[level] |= func_100268A4(1, bit);
    }
}

s32 cutsceneIsViewed(s32 level, s32 bit) {
    if (cutsceneViewedOverride != 0) {
        return 1;
    }
    if (cutsceneViewedBits[level] & func_100268A4(1, bit)) {
        return 1;
    }
    return 0;
}
extern s8 D_800DBFF4;
extern s32 currentLevel;
void func_150242F8(s32, s32);
void func_1501EC38(s32);
void func_15020EC4(s32);
void cutsceneEnd(s32, s32);
void func_100226F0(void *arg0, s32 arg1);
void func_1501D348(s32, s32, s32, s32, s32);
typedef struct D9AFResourceEntry {
    void *data;
    u32 size;
} D9AFResourceEntry;

void func_1501C730(s32, s32, s32, s32, s32);
void *func_10003C40(s32, s32, s32, s32);
void func_15022BA4(s32);
void cutsceneTrackBuildLengths(s32, s32);
void func_150238D0(void);
void cutsceneSpawnedActorsClear(s32);
void cutsceneSuspendedObjectsClear(s32);
void func_15022848(s32);
void cutsceneSuspendTrackObjects(s32);
void func_15022528(s32);
void func_1501DAAC(s32);
extern void (*D_800840FC[])(s32, s32, s32, s32);

void func_1501D348(s32 level, s32 index, s32 set, s32 mode, s32 arg4) {
    s32 i;
    D9AFResourceEntry *entries;
    u16 *header;
    s32 pos;
    s32 count;
    s32 size;

    if (cutsceneState[set] == 1 || pendingCutscene != 0) {
        return;
    }
    cutsceneStartMode = mode;
    D_800C3C94 = arg4;
    if (level != currentLevel) {
        pendingCutscene = index + 1;
        func_1501C730(1, level, 0, 0, 0);
        if (cutsceneState[set] != 0) {
            pendingCutsceneFromIdle = 0;
        } else {
            pendingCutsceneFromIdle = 1;
        }
        return;
    }
    cutsceneIndex[set] = index;
    if (cutsceneState[set] != 2) {
        D_800C35A8 = currentLevel;
        D_800C3C98 = index;
    }
    cutsceneReset(set);
    if (cutsceneLoadResource(level, index, set) == 0) {
        return;
    }
    entries = (D9AFResourceEntry *)cutsceneResource[set];
    header = entries[0].data;
    cutsceneTrackKeyCounts[set] = func_10003C40(header[0] * 2, 1, 0, 0);
    pos = 1;
    for (i = 0; i < header[0]; i++) {
        cutsceneTrackKeyCounts[set][i] = entries[pos].size >> 3;
        pos++;
    }
    count = header[1];
    if (count < header[0]) {
        count = header[0];
    }
    size = count * 2;
    D_800C35D0[set] = func_10003C40(size, 1, 0, 0);
    func_100226F0(D_800C35D0[set], size);
    count = header[2];
    if (count < header[0]) {
        count = header[0];
    }
    size = count * 2;
    cutsceneTrackEventCounts[set] = func_10003C40(size, 1, 0, 0);
    func_100226F0(cutsceneTrackEventCounts[set], size);
    D_800C35E0[set] = (s32)func_10003C40(header[3] * 4, 1, 0, 0);
    trackSplines[set] = func_10003C40(header[0] * sizeof(Game49D30Spline), 1, 0, 0);
    for (i = 0; i < header[0]; i++) {
        if (cutsceneTrackKeyCounts[set][i] != 0) {
            trackSplines[set][i].keyTimes = func_10003C40(cutsceneTrackKeyCounts[set][i] * 4, 1, 0, 0);
            trackSplines[set][i].sampleTimes = func_10003C40(0x194, 1, 0, 0);
        }
    }
    D_800C3958[set] = func_10003C40(header[0] * 0x44, 1, 0, 0);
    for (i = 0; i < header[0]; i++) {
        D_800C3960[set][i] = func_10003C40(0x10, 1, 0, 0);
    }
    for (i = 0; i < header[0]; i++) {
        cutsceneTrackEventCounts[set][i] = 0;
        D_800C35D0[set][i] = 0;
        cutsceneTrackKeyCounts[set][i] = 0;
    }
    cutsceneTrackCount[set] = header[0];
    pos = 1;
    for (i = 0; i < header[0]; i++) {
        cutsceneTrackKeyCounts[set][i] = entries[pos].size >> 3;
        cutsceneTrackKeys[set][i] = entries[pos].data;
        pos++;
    }
    cutsceneTrackTargets[set] = entries[pos].data;
    pos += header[0];
    for (i = 0; i < header[1]; i++) {
        D_800C35D0[set][i] = entries[pos].size >> 3;
        D_800C3778[set][i] = entries[pos].data;
        pos++;
    }
    for (i = 0; i < header[2]; i++) {
        cutsceneTrackEventCounts[set][i] = entries[pos].size >> 3;
        cutsceneTrackEvents[set][i] = entries[pos].data;
        pos++;
    }
    for (i = 0; i < header[3]; i++) {
        ((void **)D_800C35E0[set])[i] = entries[pos].data;
        pos++;
    }
    if (mode != 0) {
        D_800840FC[mode](level, index, set, arg4);
    }
    D_800C3C9A = cutsceneCountEvents(set);
    cutsceneEventQueue = (s32)func_10003C40(D_800C3C9A * 12, 1, 0, 0);
    cutsceneTime[set] = 0;
    func_1501CDC0(set);
    cutsceneComputeDuration(set);
    func_15022BA4(set);
    for (i = 0; i < cutsceneTrackCount[set]; i++) {
        cutsceneTrackBuildLengths(i, set);
    }
    func_150238D0();
    cutsceneState[set] = 1;
    cutsceneTrackedActorsOnly = 1;
    cutsceneSpawnedActorsClear(set);
    cutsceneSuspendedObjectsClear(set);
    if (cutsceneTrackCount[set] == 0) {
        cutsceneEnd(0, set);
    }
    func_150242F8(1, set);
    func_1501EC38(set);
    func_15022848(set);
    cutsceneSuspendTrackObjects(set);
    func_15022528(set);
    func_15020EC4(set);
    D_800DBFF4 = 4;
    func_1501DAAC(set);
}
typedef struct Game49D30ColorEvent {
    u8 pad0[5];
    s8 color;
    s16 mode;
} Game49D30ColorEvent;

s32 func_15023BB0(u32, s32, s32, void **, s32, s32, s32, s32, s32, s32, s32);
extern u8 cutsceneFadeColors[];

void func_1501DAAC(s32 set) {
    s32 i;
    s32 best;
    void *event;
    s32 result;
    u32 obj;

    cutsceneHasFollowUp = 0;
    D_800C35A9 = 0;
    cutsceneSkipBlocked = 0;
    cutsceneKeepsPlayerState = 0;
    cutsceneStartTime = 0;
    best = -1;
    for (i = 0; i < cutsceneTrackCount[set]; i++) {
        obj = (u32)cutsceneTrackEvents[set][i];
        if (obj != 0) {
            event = NULL;
            func_15023BB0(obj + 0x18, 5, i, &event, 1, 0x1E, 0, 0, 0, 0, set);
            if (event != NULL) {
                cutsceneHasFollowUp = 1;
            }
            event = NULL;
            func_15023BB0(obj + 0x18, 5, i, &event, 1, 0xE, 0, 0, 0, 0, set);
            if (event != NULL) {
                cutsceneSkipBlocked = 1;
            }
            event = NULL;
            func_15023BB0(obj + 0x18, 5, i, &event, 1, 0x68, 0, 0, 0, 0, set);
            if (event != NULL) {
                cutsceneKeepsPlayerState = 1;
            }
            event = NULL;
            func_15023BB0(obj + 0x18, 5, i, &event, 1, 0x44, 0, 0, 0, 0, set);
            if (event != NULL) {
                D_800C35A9 = 1;
            }
            event = NULL;
            result = func_15023BB0(obj + 0x18, 5, i, &event, 1, 0x77, 0, 0, 0, 0, set);
            if (event != NULL) {
                cutsceneStartTime = result;
            }
            event = NULL;
            result = func_15023BB0(obj + 0x18, 5, i, &event, 1, 1, 1, 0, 0, 0, set);
            if ((event != NULL) && ((best == -1) || (result < best))) {
                best = result;
                if (((Game49D30ColorEvent *)event)->mode == 1) {
                    screenFadeStart(cutsceneFadeColors[((Game49D30ColorEvent *)event)->color * 3], cutsceneFadeColors[((Game49D30ColorEvent *)event)->color * 3 + 1], cutsceneFadeColors[((Game49D30ColorEvent *)event)->color * 3 + 2], 0, 1, 0);
                } else {
                    screenFadeStart(cutsceneFadeColors[((Game49D30ColorEvent *)event)->color * 3], cutsceneFadeColors[((Game49D30ColorEvent *)event)->color * 3 + 1], cutsceneFadeColors[((Game49D30ColorEvent *)event)->color * 3 + 2], 0, 0, 0);
                }
            }
        }
    }
    cutsceneTime[set] = cutsceneStartTime;
}
s32 cutsceneActorHasTrack(void *);
void cutsceneApplyTrackToActor(void *, s32, s32);
extern s32 unscaledFrameTicks;
extern s8 currentActorIndex;
extern u8 actors[];

void cutsceneJumpToEnd(s32 set) {
    s32 i;

    cutsceneTime[set] = cutsceneDuration[set] + unscaledFrameTicks;
    func_150242F8(1, 0);
    func_1501EC38(0);
    func_150242F8(0, 0);
    func_15020EC4(0);
    for (i = 0; i < 25; i++) {
        if (((struct127 *)actors)[i].interaction_state == 0) {
            continue;
        }
        currentActorIndex = i;
        if (cutsceneActorHasTrack(((u8 (*)[0x32C])actors)[i]) != 0) {
            cutsceneApplyTrackToActor(((u8 (*)[0x32C])actors)[i], set, -1);
        }
    }
    cutsceneEnd(1, set);
}
void cutsceneJumpToEnd(s32);
s32 func_100127D0(void);
void func_151F2BA8(void);
void *findOwnedActor(void *, s32);
void actorDestroy(u8 *, s32);
void func_1000E17C(void);
extern u8 D_800D121C;

void cutsceneSkip(s32 set) {
    u8 *found;
    u8 *cursor;
    u8 *end;
    u8 retry;
    u8 retryAgain;

    if (func_100127D0() != 0) {
        func_151F2BA8();
    }
    found = findOwnedActor(actors, 0);
    if (found != 0) {
        actorDestroy(found, 0);
    }
    retry = cutsceneHasFollowUp;
    cutsceneJumpToEnd(set);
    if ((retry != 0) && (pendingCutscene == 0)) {
        do {
            retryAgain = cutsceneHasFollowUp;
            cutsceneJumpToEnd(set);
        } while ((retryAgain != 0) && (pendingCutscene == 0));
    }
    if ((D_800C35A9 == 0) && (cutsceneLastFadeToBlack != 1) && (D_800C3C8D == 0)) {
        screenFadeStart(0, 0, 0, 0x1E, 0, 0);
    }
    end = (cursor = actors, &D_800D121C);
    do {
        if (*(s32 *)cursor != 0) {
            *(s8 *)(cursor + 0xA4) = 0;
        }
        cursor += 0x32C;
    } while (cursor != end);
    cutsceneStartOverrideSet = 0;
    func_1000E17C();
    D_800DBFF4 = 4;
    cutsceneWasSkipped = 1;
}
extern s32 D_8000030C;
extern u16 playerButtonsPressed;
extern u8 D_800D2E40;
s32 cutsceneIsViewed(s32, s32);

s32 cutsceneSkipRequested(s32 set) {
    if (currentLevel == 0x1D) {
        if (menuCutsceneSkipRequest != 0) {
            menuCutsceneSkipRequest = 0;
            return 1;
        }
        if (cutsceneIndex[0] != 5) {
            return 0;
        }
    }
    if (currentLevel == 0x21) {
        if ((playerButtonsPressed & 0x1000) && (D_8000030C == 1) && (cutsceneTime[0] >= 0x12D)) {
            return 1;
        }
        return 0;
    }
    if ((playerButtonsPressed & 0x20) && (cutsceneSkipBlocked == 0)) {
        if (D_800D2E40 != 0) {
            return 1;
        }
        if ((cutsceneIsViewed(currentLevel, *(u8 *)((u32)&cutsceneIndex + (u32)set)) != 0) &&
            ((cutsceneHasFollowUp != 0) || ((s32)(*(u32 *)((u32)cutsceneTime + ((u32)set << 2)) + 0x1EU) < *(s32 *)((u32)cutsceneDuration + ((u32)set << 2))))) {
            return 1;
        }
    }
    return 0;
}
void func_1000E17C(void);
void cutsceneSkip(s32);
s32 cutsceneSkipRequested(s32);
void func_151F2D6C(s32, s32);

s32 func_151F2CDC(void);

void cutsceneUpdateSkip(s32 set) {
    if (cutsceneSkipState == 0) {
        if (cutsceneState[set] != 1) {
            return;
        }
        if (cutsceneSkipRequested(set) == 0) {
            return;
        }
        menuCutsceneSkipRequest = 0;
        if (cutsceneDuration[set] - cutsceneTime[set] < 0x5B) {
            return;
        }
        cutsceneSkipState = 1;
        cutsceneSkipTimer = 0x1E;
        screenFadeStart(0, 0, 0, 0x1E, 1, 0);
        func_1000E17C();
        if ((func_151F2CDC() == 1) || (func_151F2CDC() == 2)) {
            func_151F2D6C(0, 0x2B02);
        }
    } else if (cutsceneSkipState == 1) {
        if (unscaledFrameTicks < cutsceneSkipTimer) {
            cutsceneSkipTimer -= unscaledFrameTicks;
            return;
        }
        cutsceneSkipTimer = 0;
        cutsceneSkipState = 2;
        cutsceneSkip(set);
        cutsceneSkipState = 0;
    }
}
void cutsceneAdvanceTime(s32);

void cutsceneEndIfFinished(s32 set) {
    if ((cutsceneState[set] == 1) && (cutsceneTime[set] >= cutsceneDuration[set])) {
        if (cutsceneEndHoldState == 0) {
            cutsceneEnd(0, set);
            if (cutsceneState[set] == 1) {
                cutsceneAdvanceTime(0);
                func_150242F8(1, 0);
                func_1501EC38(0);
                func_150242F8(0, 0);
                func_15020EC4(0);
                cutsceneEndIfFinished(0);
            }
        } else {
            cutsceneEndHoldState = 2;
        }
    }
}
void func_15080228(void);
void cutsceneUpdateSkip(s32);
s32 func_151F2CDC(void);
extern u8 gamePaused;

void cutsceneAdvanceTime(s32 set) {
    if (postCutsceneFrames != 0) {
        postCutsceneFrames -= 1;
    }
    cutscenePreviousTime[set] = cutsceneTime[set];
    if (cutsceneState[set] == 1) {
        cutsceneUpdateSkip(set);
        if ((set != 0) || (gamePaused == 0)) {
            cutsceneTime[set] += unscaledFrameTicks;
        }
        if ((cutsceneEventsDispatched[set] == 0) &&
            (cutsceneStartTime == cutscenePreviousTime[set]) &&
            (cutsceneStartTime != cutsceneTime[set])) {
            cutscenePreviousTime[set] = -1;
        }
        if (func_151F2CDC() == 1) {
            func_15080228();
        }
        if (cutsceneTime[set] >= cutsceneDuration[set]) {
            cutsceneTime[set] = cutsceneDuration[set];
        }
    }
}
void func_10004074(s32);

void cutsceneFreeTracks(s32 set) {
    s32 index;
    u16 *count;

    if (cutsceneResource[set] != 0) {
        count = *(u16 **)cutsceneResource[set];
        index = 0;
        if ((s32)*count > 0) {
            do {
                if (cutsceneTrackKeyCounts[set][index] != 0) {
                    func_10004074((s32)trackSplines[set][index].keyTimes);
                    func_10004074((s32)trackSplines[set][index].sampleTimes);
                }
                index++;
            } while (index < (s32)*count);
            index = 0;
        }
        func_10004074((s32)trackSplines[set]);
        trackSplines[set] = 0;
        func_10004074((s32)D_800C3958[set]);
        D_800C3958[set] = 0;
        if ((s32)*count > 0) {
            s32 *cursor;

            cursor = (s32 *)D_800C3960[set];
            do {
                func_10004074(*cursor);
                *cursor = 0;
                index++;
                cursor++;
            } while (index < (s32)*count);
        }
        func_10004074((s32)cutsceneTrackKeyCounts[set]);
        func_10004074((s32)D_800C35D0[set]);
        func_10004074((s32)cutsceneTrackEventCounts[set]);
        func_10004074(D_800C35E0[set]);
        cutsceneTrackKeyCounts[set] = 0;
        D_800C35D0[set] = 0;
        cutsceneTrackEventCounts[set] = 0;
        D_800C35E0[set] = 0;
        func_10004074(cutsceneEventQueue);
        cutsceneEventQueue = 0;
        func_10004074(cutsceneResource[set]);
        cutsceneResource[set] = 0;
    }
}
void *findActorByUniqueId(u8);

void func_1501E73C(s32 set) {
    s32 i;
    u8 *entry;
    u8 *obj;

    for (i = 0; i < cutsceneTrackCount[set]; i++) {
        entry = (u8 *)cutsceneTrackTargets[set] + i * 8;
        if (*(u16 *)entry == 2) {
            obj = findActorByUniqueId(entry[2]);
            if (obj == NULL) {
                continue;
            }
            if (obj[0x6C] >= 0xA) {
                obj[0x6C] = 0;
                obj[0x6A] = 0;
            }
            if (obj[0x6D] >= 0xA) {
                obj[0x6D] = 0;
                obj[0x6B] = 0;
            }
            actorRestoreDefaultExpression((struct GameAB760State *)obj);
        }
    }
}
typedef struct Game49D30TransitionView {
    u8 pad0[0x19C];
    f32 field19C;
    f32 field1A0;
} Game49D30TransitionView;

void cutsceneRestoreAfterEnd(s32);
void cutsceneResourceSlotsFree(void);
void viewSetFovPending(s32, f32, f32, f32);
void effectBroadcastAll(s32, u8);
extern void *cameras;

void func_150235DC(s32);

void cutsceneEnd(s32 jumpedToEnd, s32 set) {
    Game49D30TransitionView *view;

    view = cameras;
    if (cutsceneState[set] != 0) {
        {
            u8 event[1];
            s32 code;

            event[0] = cutsceneIndex[set];
            code = jumpedToEnd != 0 ? 0xF : 0x10;
            effectBroadcastAll((s32)event, code);
        }
        cutscenePreviousTime[set] = -0x64;
        cutsceneTime[set] = cutsceneStartTime;
        cutsceneMarkViewed(currentLevel, cutsceneIndex[set]);
        cutsceneState[set] = 0;
        cutsceneTrackedActorsOnly = 0;
        func_1501E73C(set);
        cutsceneResourceSlotsFree();
        cutsceneHidesLevel = 0;
        cutscenePauseDisabled = 0;
        func_150235DC(set);
        cutsceneRestoreAfterEnd(set);
        cutsceneFreeTracks(set);
        cutsceneFovOffset = 0.0f;
        cutsceneNearClip = 0.0f;
        cutsceneFarClip = 0.0f;
        viewSetFovPending(0, view->field19C, view->field1A0, 1.0f);
        if (followUpCutscene != 0) {
            s32 previousMode;
            s32 mode;

            cutsceneState[set] = 2;
            mode = followUpCutsceneLevel;
            if (followUpCutsceneLevel == 0x25) {
                previousMode = currentLevel;
                currentLevel = 0x25;
                mode = 0x25;
            }
            D_800C3671 = 0;
            func_1501D348(mode, followUpCutscene - 1, set,
                         cutsceneStartMode, D_800C3C94);
            if (followUpCutsceneLevel == 0x25) {
                currentLevel = previousMode;
            }
            return;
        }
        if (D_800C3C8B != 0) {
            screenFadeStart(0, 0, 0, 0x1E, 0, 0);
        }
        menuCutsceneSkipRequest = 0;
        cutsceneViewedOverride = 0;
        D_800C3671 = 0;
    }
}
extern f32 D_800969C4, D_800969C8;
void cameraQueueCommand();
void cutsceneSpawnedActorsDestroy(s32);
void cutsceneRestoreSuspendedObjects(s32);

void cutsceneRestoreAfterEnd(s32 set) {
    u8 *cursor;
    u8 *owner;
    s32 i;

    owner = cameras;
    D_800C3600.useAngles = 1;
    D_800C3600.set = set;
    D_800C3600.position[0] = *(f32 *)(owner + 0x2F8);
    D_800C3600.position[1] = *(f32 *)(owner + 0x2FC);
    D_800C3600.position[2] = *(f32 *)(owner + 0x300);
    D_800C3600.orientation[0] = 0.0f;
    D_800C3600.orientation[1] = *(f32 *)(owner + 0x388);
    D_800C3600.orientation[2] = *(f32 *)(owner + 0x37C);
    if ((u8)D_800C3671 == 0) {
        cameraQueueCommand(owner, 7, &D_800C3600);
        if (D_800C3674 != D_800969C4) {
            D_800C3600.fieldC = D_800C3674;
            cameraQueueCommand(owner, 8, &D_800C3600);
        }
        if (D_800C3678 != D_800969C8) {
            D_800C3600.fieldC = D_800C3678;
            D_800C3600.field10 = D_800C367C;
            cameraQueueCommand(owner, 0xA, &D_800C3600);
        }
    }
    if ((followUpCutscene == 0) && ((u8)D_800C3671 == 0)) {
        if (cutsceneSkipsCameraRestore == 0) {
            cameraQueueCommand(owner, 6, set);
        } else {
            cutsceneSkipsCameraRestore = 0;
        }
    }
    if (cutsceneKeepsSpawnedActors[set] == 0) {
        cutsceneSpawnedActorsDestroy(set);
    }
    cutsceneRestoreSuspendedObjects(set);
    for (i = 0; i < 25; i++) {
        cursor = ((u8 (*)[0x32C])actors)[i];
        if ((*(s32 *)cursor != 0) && (cutsceneActorHasTrack(cursor) != 0)) {
            *(s8 *)(cursor + 0xA4) = 0;
            *(f32 *)(cursor + 0xB8) = 0.0f;
            *(f32 *)(cursor + 0xC4) = 0.0f;
        }
    }
    if (followUpCutscene == 0) {
        postCutsceneFrames = 2;
        cutsceneStartOverrideSet = 0;
        D_800C3594 = D_800C35A0;
        D_800C358C.field_0 = D_800C3598[0];
        D_800C358C.field_2 = D_800C3598[1];
        D_800C358C.field_4 = D_800C3598[2];
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/game_49D30/func_1501EC38.s")
void cutsceneTrackBuildKeySamples(s32, s32, s32);
void cutsceneTrackSegmentPoints(void *, void *, s32, s32);

s32 cutsceneTrackSampleAtTime(s32 track, f32 time, f32 *positions, s32 set, s32 *keyOut) {
    s32 key;
    s32 lo;
    s32 hi;
    s32 sample;
    Vec3f points[4];
    f32 *times;
    s32 i;
    u8 j;
    s32 interp;
    f32 t;

    lo = 0;
    hi = cutsceneTrackKeyCounts[set][track] - 1;
    if (hi >= 0) {
        times = trackSplines[set][track].keyTimes;
        do {
            key = (lo + hi) / 2;
            if (time < times[key]) {
                hi = key - 1;
            } else {
                lo = key + 1;
            }
            if (times[key] <= time && time <= times[key + 1]) {
                break;
            }
        } while (hi >= lo);
    }
    *keyOut = key;
    if (key != trackSplines[set][track].cachedKey) {
        cutsceneTrackBuildKeySamples(track, key, set);
    }
    interp = cutsceneTrackKeys[set][track][key].flags;
    cutsceneTrackSegmentPoints(points, cutsceneTrackKeys[set][track], key,
                  cutsceneTrackKeyCounts[set][track]);
    if (interp == 0) {
        hi = 100;
        lo = 0;
        times = trackSplines[set][track].sampleTimes;
        do {
            sample = (lo + hi) / 2;
            if (time < times[sample]) {
                hi = sample - 1;
            } else {
                lo = sample + 1;
            }
            if (times[sample] <= time && time <= times[sample + 1]) {
                break;
            }
        } while (hi >= lo);
        j = 0;
        for (i = 0; i < 2; i++) {
            t = (f32)(sample + i) * 0.01f;
            ((Vec3f *)positions)[j].x = ((trackSplines[set][track].coeff[3][0] * t + trackSplines[set][track].coeff[2][0]) * t + trackSplines[set][track].coeff[1][0]) * t + trackSplines[set][track].coeff[0][0];
            ((Vec3f *)positions)[j].y = ((trackSplines[set][track].coeff[3][1] * t + trackSplines[set][track].coeff[2][1]) * t + trackSplines[set][track].coeff[1][1]) * t + trackSplines[set][track].coeff[0][1];
            ((Vec3f *)positions)[j].z = ((trackSplines[set][track].coeff[3][2] * t + trackSplines[set][track].coeff[2][2]) * t + trackSplines[set][track].coeff[1][2]) * t + trackSplines[set][track].coeff[0][2];
            j ^= 1;
        }
    } else {
        t = trackSplines[set][track].keyTimes[key + 1] - trackSplines[set][track].keyTimes[key];
        time = time - trackSplines[set][track].keyTimes[key];
        if (t != 0) {
            time = time / t;
        } else {
            time = 0.0f;
        }
        j = 0;
        for (i = 0; i < 2; i++) {
            ((Vec3f *)positions)[j].x = (points[2].x - points[1].x) * time + points[1].x;
            ((Vec3f *)positions)[j].y = (points[2].y - points[1].y) * time + points[1].y;
            ((Vec3f *)positions)[j].z = (points[2].z - points[1].z) * time + points[1].z;
            j ^= 1;
        }
    }
    return sample;
}
s32 cutsceneTrackSampleAtTime(s32, f32, f32 *, s32, s32 *);
extern f32 D_800969D4;

void cutsceneTrackPosition(s32 track, f32 percent, f32 *outX, f32 *outY, f32 *outZ, s32 set) {
    f32 time;
    s32 key_index;
    s32 sample_index;
    f32 positions[6];
    f32 *times;
    f32 numerator;
    f32 ratio;

    if (cutsceneTrackKeyCounts[set][track] >= 2) {
        if (percent > 100.0f) {
            percent = 100.0f;
        }
        if (percent < 0.0f) {
            percent = 0.0f;
        }
        time = trackSplines[set][track].duration * percent * D_800969D4;
        sample_index = cutsceneTrackSampleAtTime(track, time, positions, set, &key_index);
        if (cutsceneTrackKeys[set][track][key_index].flags == 0) {
            times = trackSplines[set][track].sampleTimes + sample_index;
            percent = times[1] - times[0];
            numerator = time - times[0];
            if (percent != 0) {
                ratio = numerator / percent;
            } else {
                ratio = 0.0f;
            }
            *outX = positions[0] + (positions[3] - positions[0]) * ratio;
            *outY = positions[1] + (positions[4] - positions[1]) * ratio;
            *outZ = positions[2] + (positions[5] - positions[2]) * ratio;
            return;
        }
        *outX = positions[0];
        *outY = positions[1];
        *outZ = positions[2];
    }
}
f32 func_150484A0(f32, f32);
extern f32 D_800969D8;
extern f32 D_800969DC;

void cutsceneTrackHeading(s32 track, f32 percent, f32 *heading, s32 set) {
    f32 t;
    Vec3f pos[2];
    f32 dx;
    f32 dz;
    s32 key;
    Vec3f points[4];

    if (cutsceneTrackKeyCounts[set][track] < 2) {
        return;
    }
    if (percent > 100.0f) {
        percent = 100.0f;
    }
    if (percent < 0.0f) {
        percent = 0.0f;
    }
    t = trackSplines[set][track].duration * percent * D_800969D8;
    cutsceneTrackSampleAtTime(track, t, (f32 *)pos, set, &key);
    if (cutsceneTrackKeys[set][track][key].flags == 0) {
        dx = pos[0].x - pos[1].x;
        dz = pos[0].z - pos[1].z;
    } else {
        cutsceneTrackSegmentPoints(points, cutsceneTrackKeys[set][track], key,
                      cutsceneTrackKeyCounts[set][track]);
        dx = points[2].x - points[1].x;
        dz = points[2].z - points[1].z;
    }
    *heading = func_150484A0(dx, dz) * D_800969DC;
}

void cutsceneTrackSegmentPoints(void *points, void *keys, s32 key, s32 total) {
    s32 flags;
    s32 index;
    s32 first;
    s32 count;
    s32 output;

    flags = 6;
    if (key - 1 >= 0) {
        flags = 7;
        first = key - 1;
        count = 3;
        output = 0;
    } else {
        first = key;
        count = 2;
        output = 1;
    }
    if (key + 2 < total) {
        flags |= 8;
        count++;
    }
    for (index = first; index < first + count; index++) {
        ((Vec3f *)points)[output].x = ((Game1FFE8Key *)keys)[index].x;
        ((Vec3f *)points)[output].y = ((Game1FFE8Key *)keys)[index].y;
        ((Vec3f *)points)[output].z = ((Game1FFE8Key *)keys)[index].z;
        output++;
    }
    if (!(flags & 1)) {
        ((Vec3f *)points)[0].x = ((Vec3f *)points)[1].x;
        ((Vec3f *)points)[0].y = ((Vec3f *)points)[1].y;
        ((Vec3f *)points)[0].z = ((Vec3f *)points)[1].z;
    }
    if (!(flags & 8)) {
        ((Vec3f *)points)[3].x = ((Vec3f *)points)[2].x;
        ((Vec3f *)points)[3].y = ((Vec3f *)points)[2].y;
        ((Vec3f *)points)[3].z = ((Vec3f *)points)[2].z;
    }
}
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void cutsceneTrackBuildLengths(s32 track, s32 set) {
    s32 i;
    s32 k;
    Vec3f points[4];
    Vec3f pos[2];
    u8 j;
    f32 d[3];
    f32 c[3];
    f32 b[3];
    f32 a[3];
    f32 length;
    f32 t;
    f32 dx;
    f32 dy;
    f32 dz;
    s32 interp;

    if (cutsceneTrackKeyCounts[set][track] >= 2) {
        trackSplines[set][track].cachedKey = 0xFF;
        length = 0.0f;
        j = 0;
        for (i = 0; i < cutsceneTrackKeyCounts[set][track] - 1; i++) {
            interp = cutsceneTrackKeys[set][track][i].flags;
            cutsceneTrackSegmentPoints(points, cutsceneTrackKeys[set][track], i, cutsceneTrackKeyCounts[set][track]);
            trackSplines[set][track].keyTimes[i] = length;
            if (interp == 0) {
                for (k = 0; k < 3; k++) {
                    a[k] = -0.5f * (&points[0].x)[k] + 1.5f * (&points[1].x)[k] + -1.5f * (&points[2].x)[k] +
                              (&points[3].x)[k] * 0.5f;
                    b[k] = (&points[0].x)[k] + -2.5f * (&points[1].x)[k] + 2.0f * (&points[2].x)[k] +
                              (&points[3].x)[k] * -0.5f;
                    c[k] = -0.5f * (&points[0].x)[k] + (&points[2].x)[k] * 0.5f;
                    d[k] = (&points[1].x)[k];
                }
                for (k = 0; k < 3; k++) {
                    (&pos[!j].x)[k] = d[k];
                }
                for (t = 0.01f; t <= 1.0f; t += 0.01f) {
                    pos[j].x = ((a[0] * t + b[0]) * t + c[0]) * t + d[0];
                    pos[j].y = ((a[1] * t + b[1]) * t + c[1]) * t + d[1];
                    pos[j].z = ((a[2] * t + b[2]) * t + c[2]) * t + d[2];
                    dx = pos[j].x - pos[!j].x;
                    dy = pos[j].y - pos[!j].y;
                    dx = dx * dx;
                    dy = dy * dy;
                    dz = pos[j].z - pos[!j].z;
                    dz = dz * dz;
                    dx += dy + dz;
                    if (dx != 0.0f) {
                        length += sqrtf(dx);
                    }
                    j ^= 1;
                }
            } else {
                length += sqrtf((points[2].x - points[1].x) * (points[2].x - points[1].x) +
                                (points[2].y - points[1].y) * (points[2].y - points[1].y) +
                                (points[2].z - points[1].z) * (points[2].z - points[1].z));
            }
        }
        trackSplines[set][track].keyTimes[i] = length;
        trackSplines[set][track].duration = length;
        trackSplines[set][track].cachedKey = 0xFF;
    }
}

void cutsceneTrackBuildKeySamples(s32 track, s32 key, s32 set) {
    s32 i;
    s32 k;
    Vec3f points[4];
    Vec3f pair[2];
    u8 j;
    f32 d[3];
    f32 c[3];
    f32 b[3];
    f32 a[3];
    f32 length;
    f32 t;
    f32 dx;
    f32 dy;
    f32 dz;
    s32 interp;

    if (key >= cutsceneTrackKeyCounts[set][track] - 1) {
        return;
    }
    length = trackSplines[set][track].keyTimes[key];
    j = 0;
    interp = cutsceneTrackKeys[set][track][key].flags;
    cutsceneTrackSegmentPoints(points, cutsceneTrackKeys[set][track], key, cutsceneTrackKeyCounts[set][track]);
    if (interp == 0) {
        for (k = 0; k < 3; k++) {
            a[k] = -0.5f * (&points[0].x)[k] + 1.5f * (&points[1].x)[k] + -1.5f * (&points[2].x)[k] +
                      (&points[3].x)[k] * 0.5f;
            b[k] = (&points[0].x)[k] + -2.5f * (&points[1].x)[k] + 2.0f * (&points[2].x)[k] +
                      (&points[3].x)[k] * -0.5f;
            c[k] = -0.5f * (&points[0].x)[k] + (&points[2].x)[k] * 0.5f;
            d[k] = (&points[1].x)[k];
            trackSplines[set][track].coeff[0][k] = d[k];
            trackSplines[set][track].coeff[1][k] = c[k];
            trackSplines[set][track].coeff[2][k] = b[k];
            trackSplines[set][track].coeff[3][k] = a[k];
        }
        trackSplines[set][track].sampleTimes[0] = length;
        for (k = 0; k < 3; k++) {
            (&pair[!j].x)[k] = d[k];
        }
        i = 1;
        for (t = 0.01f; t <= 1.0f; t += 0.01f) {
            pair[j].x = ((a[0] * t + b[0]) * t + c[0]) * t + d[0];
            pair[j].y = ((a[1] * t + b[1]) * t + c[1]) * t + d[1];
            pair[j].z = ((a[2] * t + b[2]) * t + c[2]) * t + d[2];
            dx = pair[j].x - pair[!j].x;
            dy = pair[j].y - pair[!j].y;
            dx = dx * dx;
            dy = dy * dy;
            dz = pair[j].z - pair[!j].z;
            dz = dz * dz;
            dx += dy + dz;
            if (dx != 0.0f) {
                length += sqrtf(dx);
            }
            trackSplines[set][track].sampleTimes[i] = length;
            j ^= 1;
            i++;
        }
    } else {
        length = trackSplines[set][track].keyTimes[key + 1] - length;
        for (i = 0; i < 101; i++) {
            trackSplines[set][track].sampleTimes[i] = ((f32)i * length) / 101.0f;
        }
    }
    trackSplines[set][track].cachedKey = key;
}

typedef struct D10UTrackKey {
    f32 pos[3];
    f32 rot[3];
    f32 scale[3];
    u8 pad24[0x10];
    f32 alpha;
    f32 height;
    f32 roll;
    f32 zoom;
} D10UTrackKey;

typedef struct D10UCameraTarget {
    u16 kind;
    u8 mode;
    s8 index;
    s16 height;
} D10UCameraTarget;

typedef struct D10UPlacedObject {
    f32 rotation[3];
    u8 padC[4];
    s16 x, y, z;
    u8 pad16[0x16];
    f32 scale[3];
    u8 pad38[0x16];
    u8 field4E;
    u8 pad4F[0x20];
    u8 flags6F;
    u8 pad70[0x1A];
    u8 alpha;
} D10UPlacedObject;

typedef struct D10UActor {
    u8 pad0[0x14];
    f32 x, y, z;
} D10UActor;

#define D10U_KEY(set, i) ((D10UTrackKey *)(D_800C3958[set] + (i) * 0x44))
#define D10U_TARGET(set, i) ((D10UCameraTarget *)((u8 *)cutsceneTrackTargets[set] + (i) * 8))

s32 func_15023264(s32, s32);
void cameraProcessCommands(void *);
void billboardQueuePushForCamera(s16, s16, s16, s32, s32, s32);

void func_15020EC4(s32 set) {
    s32 i;
    s32 pass;
    u8 *camera;
    f32 roll;
    f32 zoom;
    s32 alpha;
    D10UActor *actor;
    D10UPlacedObject *object;

    if (cutsceneState[set] != 1) {
        return;
    }
    cutsceneTrackedActorsOnly = 0;
    if (cutsceneCameraTrack == 0xFF) {
        cutsceneCameraTrack = func_15023264(set, cutsceneTime[set]);
    }
    for (pass = 0; pass < 2; pass++) {
        for (i = 0; i < cutsceneTrackCount[set]; i++) {
            if (D_800C35D0[set][i] == 0 || cutsceneTrackKeyCounts[set][i] == 0) {
                continue;
            }
            if (pass == 0) {
                if (D10U_TARGET(set, i)->kind == 1) {
                    continue;
                }
            } else {
                if (D10U_TARGET(set, i)->kind != 1) {
                    continue;
                }
            }
            if (D10U_TARGET(set, i)->kind == 1) {
                camera = cameras;
                if (i != cutsceneCameraTrack) {
                    continue;
                }
                if (!(*(s32 *)(camera + 0x2C) & 0x40000)) {
                    if ((u8)D_800C3671 == 0) {
                        cameraQueueCommand(camera, 5, set);
                    }
                    cameraProcessCommands(camera);
                }
                if (D10U_KEY(set, i)->alpha == -9999.0f) {
                    D_800C3600.fov = 0.0f;
                } else {
                    D10U_KEY(set, i)->alpha = (D10U_KEY(set, i)->alpha < -20.0f) ? -20.0f
                                            : ((D10U_KEY(set, i)->alpha > 40.0f) ? 40.0f : D10U_KEY(set, i)->alpha);
                    D_800C3600.fov = D10U_KEY(set, i)->alpha;
                }
                if (D10U_KEY(set, i)->roll == -9999.0f) {
                    roll = 0.0f;
                } else {
                    D10U_KEY(set, i)->roll = (D10U_KEY(set, i)->roll < -20.0f) ? -20.0f
                                            : ((D10U_KEY(set, i)->roll > 40.0f) ? 40.0f : D10U_KEY(set, i)->roll);
                    roll = D10U_KEY(set, i)->roll;
                }
                if (D10U_KEY(set, i)->zoom == -9999.0f) {
                    zoom = 0.0f;
                    if ((u8 *)D10U_TARGET(set, i) != D_800C3958[set]) {} // FAKE: target-address occurrence before the set store (uopt PRE order); key-base use keeps its priority over the mode load
                    D_800C3600.set = set;
                } else {
                    D10U_KEY(set, i)->zoom = (D10U_KEY(set, i)->zoom < -20.0f) ? -20.0f
                                            : ((D10U_KEY(set, i)->zoom > 40.0f) ? 40.0f : D10U_KEY(set, i)->zoom);
                    zoom = D10U_KEY(set, i)->zoom;
                    if ((u8 *)D10U_TARGET(set, i) != D_800C3958[set]) {} // FAKE: as above (the clamp stores kill the address on every path into this arm)
                    D_800C3600.set = set;
                }
                D_800C3600.position[0] = D10U_KEY(set, i)->pos[0];
                D_800C3600.position[1] = D10U_KEY(set, i)->pos[1];
                D_800C3600.position[2] = D10U_KEY(set, i)->pos[2];
                if (D10U_TARGET(set, i)->mode == 1) {
                    D_800C3600.useAngles = 0;
                    D_800C3600.orientation[0] = ((D10UTrackKey *)D_800C3958[set])[D10U_TARGET(set, i)->index].pos[0];
                    D_800C3600.orientation[1] = (((D10UTrackKey *)D_800C3958[set])[D10U_TARGET(set, i)->index].pos[1] + D10U_TARGET(set, i)->height) + D10U_KEY(set, i)->height;
                    D_800C3600.orientation[2] = ((D10UTrackKey *)D_800C3958[set])[D10U_TARGET(set, i)->index].pos[2];
                    D_800C3600.orientation[3] = -D10U_KEY(set, i)->rot[2];
                    D_800C3600.orientation[4] = roll;
                    D_800C3600.orientation[5] = zoom;
                } else if (D10U_TARGET(set, i)->mode == 2) {
                    D10UActor *focus;

                    focus = findActorByUniqueId(D10U_TARGET(set, i)->index);
                    if (focus == NULL) {
                        continue;
                    }
                    D_800C3600.useAngles = 0;
                    D_800C3600.orientation[0] = focus->x;
                    D_800C3600.orientation[1] = (focus->y + D10U_TARGET(set, i)->height) + D10U_KEY(set, i)->height;
                    D_800C3600.orientation[2] = focus->z;
                    D_800C3600.orientation[3] = -D10U_KEY(set, i)->rot[2];
                    D_800C3600.orientation[4] = roll;
                    D_800C3600.orientation[5] = zoom;
                } else if (D10U_TARGET(set, i)->mode == 3) {
                    D10UPlacedObject *anchor;

                    anchor = placedObjectFindById(D10U_TARGET(set, i)->index);
                    if (anchor == NULL) {
                        continue;
                    }
                    D_800C3600.useAngles = 0;
                    D_800C3600.orientation[0] = anchor->x;
                    D_800C3600.orientation[1] = (anchor->y + D10U_TARGET(set, i)->height) + D10U_KEY(set, i)->height;
                    D_800C3600.orientation[2] = anchor->z;
                    D_800C3600.orientation[3] = -D10U_KEY(set, i)->rot[2];
                    D_800C3600.orientation[4] = roll;
                    D_800C3600.orientation[5] = zoom;
                } else if (D10U_TARGET(set, i)->mode == 0) {
                    D_800C3600.useAngles = 1;
                    D_800C3600.orientation[0] = -D10U_KEY(set, i)->rot[2];
                    D_800C3600.orientation[1] = D10U_KEY(set, i)->rot[0];
                    D_800C3600.orientation[2] = D10U_KEY(set, i)->rot[1];
                    D_800C3600.position[1] += D10U_KEY(set, i)->height;
                    D_800C3600.orientation[3] = roll;
                    D_800C3600.orientation[4] = zoom;
                }
                if ((u8)D_800C3671 == 0) {
                    cameraQueueCommand(camera, 7, &D_800C3600);
                }
            } else if (D10U_TARGET(set, i)->kind == 3) {
                object = placedObjectFindById(D10U_TARGET(set, i)->mode);
                if (object == NULL) {
                    continue;
                }
                object->field4E = 0;
                object->flags6F &= ~0x80;
                object->flags6F |= 0; // ORIG: second store of the cleared byte (sb t0,0x6F(v0) twice at 0x15021498)
                object->x = D10U_KEY(set, i)->pos[0];
                object->y = D10U_KEY(set, i)->pos[1] + D10U_KEY(set, i)->height;
                object->z = D10U_KEY(set, i)->pos[2];
                object->rotation[0] = D10U_KEY(set, i)->rot[0];
                object->rotation[1] = D10U_KEY(set, i)->rot[1];
                object->rotation[2] = D10U_KEY(set, i)->rot[2];
                if (D10U_KEY(set, i)->scale[0] != -9999.0f) {
                    object->scale[0] = D10U_KEY(set, i)->scale[0] * 0.01f;
                }
                if (D10U_KEY(set, i)->scale[1] != -9999.0f) {
                    object->scale[1] = D10U_KEY(set, i)->scale[1] * 0.01f;
                }
                if (D10U_KEY(set, i)->scale[2] != -9999.0f) {
                    object->scale[2] = D10U_KEY(set, i)->scale[2] * 0.01f;
                }
                alpha = D10U_KEY(set, i)->alpha;
                if (alpha > 0xFF) {
                    object->alpha = 0xFF;
                } else if (alpha < 0) {
                    object->alpha = 0;
                } else {
                    object->alpha = alpha;
                }
            } else if (D10U_TARGET(set, i)->kind == 2) {
                actor = findActorByUniqueId(D10U_TARGET(set, i)->mode);
                cutsceneApplyTrackToActor(actor, set, i);
            } else if (D10U_TARGET(set, i)->kind == 4) {
                s32 color[3];

                color[0] = D10U_TARGET(set, i)->mode;
                color[1] = D10U_TARGET(set, i)->mode;
                color[2] = D10U_TARGET(set, i)->mode;
            } else if (D10U_TARGET(set, i)->kind == 5) {
                if (D10U_KEY(set, i)->alpha >= 1.0f) {
                    billboardQueuePushForCamera(D10U_KEY(set, i)->pos[0], D10U_KEY(set, i)->pos[1],
                                                D10U_KEY(set, i)->pos[2], 0, D10U_KEY(set, i)->scale[0],
                                                D10U_KEY(set, i)->scale[1]);
                }
            }
        }
    }
    cutsceneTrackedActorsOnly = 1;
}

extern u8 D_800D35DC;
extern f32 D_80096A0C;
void func_1506160C(u8 *, u8, u8, u8, u8);
void func_1510E7A4(s32, s32, f32 *, s32, s32, s32, f32, f32, f32, f32, u16, s32, f32, f32);

void cutsceneApplyTrackToActor(void *trackedActor, s32 set, s32 index) {
    s32 i;
    f32 outValue;
    s32 start;
    s32 end;
    u8 *actor;
    f32 height;
    f32 old[3];
    f32 angle;
    s32 flag;
    f32 clamped;
    s16 yaw;

    if (cutsceneState[set] == 1) {
        cutsceneTrackedActorsOnly = 0;
        if (index != -1) {
            start = index;
            end = index + 1;
        } else {
            start = 0;
            end = cutsceneTrackCount[set];
        }
        for (i = start; i < end; i++) {
            if (cutsceneTrackKeyCounts[set][i] == 0) {
                continue;
            }
            if (cutsceneTrackTargets[set][i].kind != 2) {
                continue;
            }
            actor = findActorByUniqueId(cutsceneTrackTargets[set][i].actor);
            if (actor == NULL || actor != trackedActor) {
                continue;
            }
            old[0] = *(f32 *)(actor + 0x14);
            old[1] = *(f32 *)(actor + 0x18);
            old[2] = *(f32 *)(actor + 0x1C);
            *(f32 *)(actor + 0x14) = *(f32 *)(D_800C3958[set] + i * 0x44);
            *(f32 *)(actor + 0x18) = *(f32 *)(D_800C3958[set] + i * 0x44 + 4) + *(f32 *)(D_800C3958[set] + i * 0x44 + 0x38);
            *(f32 *)(actor + 0x1C) = *(f32 *)(D_800C3958[set] + i * 0x44 + 8);
            *(f32 *)(actor + 0x1CC) = *(f32 *)(actor + 0x18);
            if (cutsceneSkipState == 0) {
                *(f32 *)(actor + 0x3C) = (*(f32 *)(actor + 0x14) - old[0]) * (*(f32 *)(actor + 0x14) - old[0]) +
                                         (*(f32 *)(actor + 0x1C) - old[2]) * (*(f32 *)(actor + 0x1C) - old[2]);
                if (*(f32 *)(actor + 0x3C) != 0) {
                    *(f32 *)(actor + 0x3C) = 2.0f * sqrtf(*(f32 *)(actor + 0x3C));
                }
            } else {
                *(f32 *)(actor + 0x3C) = 0.0f;
            }
            if (*(f32 **)(actor + 0x31C) != NULL) {
                **(f32 **)(actor + 0x31C) = 2.0f * *(f32 *)(actor + 0x3C);
            }
            *(f32 *)(actor + 0x54) = 0.0f;
            *(u16 *)(actor + 0xCC) = 0;
            flag = 0;
            D_800D35DC = (((u8 *)trackedActor - actors) / 0x32C) + 1;
            func_1510E7A4((s32)(actor + 0x188), (s32)(actor + 0x18C), &outValue, (s32)(actor + 0x118),
                          (s32)(actor + 0x184), (s32)(actor + 0x1A2), *(f32 *)(actor + 0x14),
                          *(f32 *)(actor + 0x18), *(f32 *)(actor + 0x1C), *(f32 *)(actor + 0x18), 0, (s32)actor,
                          -10000.0f, *(f32 *)((u8 *)trackedActor + 0x18));
            D_800D35DC = flag; // FAKE: copy-propagated 0 gives a direct `sb zero` store, keeps &D_800D35DC uncoloured (Q1154)
            *(f32 *)(actor + 0x180) = outValue;
            actor[0xD0] = 0;
            *(f32 *)(actor + 0x28) = *(f32 *)(actor + 0x18) - *(f32 *)(actor + 0x180);
            if (*(s32 *)actor == 1) {
                if (-10000.0f != *(f32 *)(actor + 0x118) && *(f32 *)(actor + 0x18) < *(f32 *)(actor + 0x118)) {
                    actor[0xAD] = 1;
                } else {
                    actor[0xAD] = 0;
                    *(u16 *)(actor + 0xB2) = 0;
                }
            }
            if (-9999.0f != *(f32 *)(D_800C3958[set] + i * 0x44 + 0x18)) {
                flag = 1;
                *(f32 *)(actor + 0x14C) = *(f32 *)(D_800C3958[set] + i * 0x44 + 0x18) * 0.01f;
                *(f32 *)(actor + 0x154) = *(f32 *)(D_800C3958[set] + i * 0x44 + 0x18) * 0.01f;
            }
            if (-9999.0f != *(f32 *)(D_800C3958[set] + i * 0x44 + 0x1C)) {
                flag = 1;
                *(f32 *)(actor + 0x150) = *(f32 *)(D_800C3958[set] + i * 0x44 + 0x1C) * 0.01f;
                *(f32 *)(actor + 0x158) = *(f32 *)(D_800C3958[set] + i * 0x44 + 0x1C) * 0.01f;
            }
            if (flag != 0) {
                actorSetScale(actor, *(f32 *)(actor + 0x14C), *(f32 *)(actor + 0x150));
            }
            *(f32 *)(actor + 0xB8) = *(f32 *)(D_800C3958[set] + i * 0x44 + 0xC);
            angle = *(f32 *)(D_800C3958[set] + i * 0x44 + 0x10) + 180.0f;
            while (angle >= 360.0f) {
                angle -= 360.0f;
            }
            while (angle < 0.0f) {
                angle += 360.0f;
            }
            yaw = (u32)(angle * D_80096A0C) - 0x4000;
            *(s16 *)(actor + 0x78) = yaw;
            *(s16 *)(actor + 0x7A) = yaw;
            *(s16 *)(actor + 0x76) = yaw;
            *(f32 *)(actor + 0x40) = angle;
            *(f32 *)(actor + 0xC4) = *(f32 *)(D_800C3958[set] + i * 0x44 + 0x14);
            height = *(f32 *)(D_800C3958[set] + i * 0x44 + 0x34);
            if (height < 0.0f) {
                *(f32 *)(D_800C3958[set] + i * 0x44 + 0x34) = 0.0f;
            } else {
                clamped = (height > 255.0f) ? 255.0f : height;
                *(f32 *)(D_800C3958[set] + i * 0x44 + 0x34) = clamped;
            }
            func_1506160C(actor, 1, (u32)*(f32 *)(D_800C3958[set] + i * 0x44 + 0x34), 0, 0);
            *(f32 *)(actor + 0x2C) = *(f32 *)(actor + 0x14);
            *(f32 *)(actor + 0x30) = *(f32 *)(actor + 0x18);
            *(f32 *)(actor + 0x34) = *(f32 *)(actor + 0x1C);
        }
        cutsceneTrackedActorsOnly = 1;
    }
}
extern f32 D_80096A10;

s32 func_15021DB8(f32 *arg0, f32 *arg1, f32 *arg2, f32 *arg3, s32 actorIndex, s32 set) {
    s32 index;
    u8 *choices;
    s32 matrixOffset;
    u8 *camera;
    f32 sentinel;

    if (cutsceneState[set] != 1) {
        return 0;
    }
    for (index = 0; index < cutsceneTrackCount[set]; index++) {
        if (cutsceneTrackKeyCounts[set][index] == 0) {
            continue;
        }
        if (cutsceneTrackTargets[set][index].kind != 2 ||
            ((struct127 *)actors)[actorIndex].unique_id != cutsceneTrackTargets[set][index].actor) {
            continue;
        }
        choices = D_800C3960[set][index];
        if (choices[2] != 0xFF) {
            Game49D30Selection *selection;
            s32 slot;

            selection = (Game49D30Selection *)((u8 *)cutsceneTrackEvents[set][index] + choices[2] * 8);
            slot = selection->index;
            matrixOffset = slot * 0x44;
            arg3[0] = *(f32 *)(D_800C3958[set] + matrixOffset);
            arg3[1] = *(f32 *)(D_800C3958[set] + matrixOffset + 4) + (f32)selection->height;
            arg3[2] = *(f32 *)(D_800C3958[set] + matrixOffset + 8);
            return 0;
        }
        if (choices[1] != 0xFF) {
            Game49D30Selection *selection;

            selection = (Game49D30Selection *)((u8 *)cutsceneTrackEvents[set][index] + choices[1] * 8);
            if (selection->index == 0) {
                matrixOffset = index * 0x44;
                *arg0 = *(f32 *)(D_800C3958[set] + matrixOffset + 0x28);
                *arg1 = *(f32 *)(D_800C3958[set] + matrixOffset + 0x24);
                *arg2 = *(f32 *)(D_800C3958[set] + matrixOffset + 0x2C);
                return 1;
            }
            camera = cameras;
            arg3[0] = *(f32 *)(camera + 0x2F8);
            arg3[1] = *(f32 *)(camera + 0x2FC) + (f32)selection->height;
            arg3[2] = *(f32 *)(camera + 0x300);
            return 0;
        }
        sentinel = D_80096A10;
        arg3[0] = sentinel;
        arg3[1] = sentinel;
        arg3[2] = sentinel;
        return 0;
    }
    return 0;
}

s32 func_15022024(f32 *arg0, f32 *arg1, s32 actorIndex, s32 set) {
    s32 index;

    if (cutsceneState[set] != 1) {
        return 0;
    }
    for (index = 0; index < cutsceneTrackCount[set]; index++) {
        if (cutsceneTrackKeyCounts[set][index] == 0) {
            continue;
        }
        if (cutsceneTrackTargets[set][index].kind != 2 ||
            ((struct127 *)actors)[actorIndex].unique_id != cutsceneTrackTargets[set][index].actor) {
            continue;
        }
        arg0[1] = 0.0f;
        arg1[1] = 0.0f;
        arg0[0] = 0.0f;
        arg1[0] = 0.0f;
        if (*(f32 *)(D_800C3958[set] + index * 0x44 + 0x3C) != -9999.0f) {
            arg1[0] = *(f32 *)(D_800C3958[set] + index * 0x44 + 0x3C);
            arg1[1] = arg1[0];
        }
        if (*(f32 *)(D_800C3958[set] + index * 0x44 + 0x40) != -9999.0f) {
            arg0[0] = *(f32 *)(D_800C3958[set] + index * 0x44 + 0x40);
            arg0[1] = arg0[0];
        }
        return 1;
    }
    return 0;
}

void func_15022190(s16 x, s16 y, s16 z, f32 arg3) {
    D_800C3594 = arg3;
    D_800C358C.field_0 = x;
    D_800C358C.field_2 = y;
    D_800C358C.field_4 = z;
    cutsceneStartOverrideSet = 1;
}

void func_150221E8(s16 x, s16 y, s16 z, f32 arg3) {
    D_800C35A0 = arg3;
    D_800C3598[0] = x;
    D_800C3598[1] = y;
    D_800C3598[2] = z;
}

void cutsceneSpawnedActorsClear(s32 set) {
    D_800C3510[set] = 0;
}

void cutsceneSuspendedObjectsClear(s32 set) {
    D_800C354A[set] = 0;
}

void cutsceneSpawnedActorAdd(s32 actorIndex, s32 set) {
    s32 i;

    for (i = 0; i < D_800C3510[set]; i++) {
        if (actorIndex == *(set * 0x19 + cutsceneSpawnedActorIndices + i)) {
            return;
        }
    }
    *(set * 0x19 + cutsceneSpawnedActorIndices + D_800C3510[set]) = actorIndex;
    D_800C3510[set]++;
}
typedef struct Game49D30Object {
    u8 pad0[0x6A];
    u8 field_6A;
    u8 field_6B;
    u8 field_6C;
    u8 field_6D;
    u8 pad6E[2];
    u8 field_70;
    u8 field_71;
    u8 pad72[0x208];
    u16 field_27A;
    u16 field_27C;
    u16 field_27E;
    u16 field_280;
    u16 field_282;
} Game49D30Object;

void func_1507E7E4(void *, u8, u8, s32, s32);

void func_150222E0(s32 index, s32 set) {
    Game49D30Object *object;
    Game49D30Object *sp24;
    Game49D30Selection *selection;

    if (cutsceneTrackKeyCounts[set][index] != 0) {
        selection = &cutsceneTrackTargets[set][index];
        if (selection->kind == 2) {
            object = (Game49D30Object *)findActorByUniqueId(selection->actor);
            if (object != 0) {
                object->field_6C = 0;
                object->field_6D = 0;
                object->field_6A = 0;
                object->field_6B = 0;
                object->field_282 = 0;
                object->field_27A = 0;
                object->field_27C = 0;
                object->field_27E = 0;
                object->field_280 = 0;
                sp24 = object;
                func_1507E7E4(object, 0, 3, 0xFFFF, 0xA);
                sp24->field_71 = 0;
            }
        }
    }
}
void actorStartAnimation(u8 *, s32, f32, f32, f32, f32, s32);
u8 *findActorBySpawnIndex(s32);
void actorSpawnFromDescriptor(void *, s32, s32, s32, s32);
s32 findDescriptorIndexById(u8);
void cutsceneSpawnedActorAdd(s32, s32);
extern u8 *actorDescriptors;
extern u8 actorDescriptorCount;

void cutsceneSpawnTrackActor(s32 index, s32 set) {
    u8 *actor;
    s32 id;
    s32 kind;

    if (cutsceneTrackKeyCounts[set][index] != 0) {
        if (cutsceneTrackTargets[set][index].kind == 2) {
            kind = cutsceneTrackTargets[set][index].actor;
            id = findDescriptorIndexById(kind);
            if (id != -1) {
                actor = findActorBySpawnIndex(id);
                if (actor != NULL) {
                    if (actor[5] == 3) {
                        if (cutsceneTrackTargets != &cutsceneTrackTargets[set]) {
                            actor[5] = 4;
                        } else {
                            actor[5] = 0;
                        }
                    }
                    if (kind == 1) {
                        *(s32 *)(actor + 0xF4) &= ~0x2A;
                    }
                } else if (id < actorDescriptorCount) {
                    actorSpawnFromDescriptor(actorDescriptors + id * 0x30, id, 0, set, 0);
                    actor = findActorBySpawnIndex(id);
                    if (actor != NULL) {
                        actorStartAnimation(actor, 0, 0.0f, 0.0f, 0.0f, 0.0f, 1);
                        cutsceneSpawnedActorAdd((actor - actors) / 0x32C, set);
                    }
                }
            }
        }
    }
}

void func_15022528(s32 set) {
    s32 i;
    s32 count;
    u8 *countPtr;
    void *actor;

    countPtr = &cutsceneTrackCount[set];
    count = *countPtr;
    for (i = 0; i < count; i++) {
        if (D_800C35D0[set][i] == 0 || cutsceneTrackKeyCounts[set][i] == 0) {
            continue;
        }
        if (cutsceneTrackTargets[set][i].kind == 2) {
            actor = findActorByUniqueId(cutsceneTrackTargets[set][i].actor);
            if (actor != NULL) {
                cutsceneApplyTrackToActor(actor, set, i);
            }
        }
        count = *countPtr;
    }
}


void cutsceneSuspendedObjectAdd(s32 id, s32 set) {
    s32 i;

    for (i = 0; i < D_800C354A[set]; i++) {
        if (id == cutsceneSuspendedObjectIds[set][i]) {
            return;
        }
    }
    cutsceneSuspendedObjectIds[set][D_800C354A[set]] = id;
    D_800C354A[set]++;
}

void cutsceneSuspendedObjectAdd(s32, s32);

void cutsceneSuspendTrackObject(s32 index, s32 set) {
    void *object;
    void *sp1C;
    Game49D30Selection *selection;

    if (cutsceneTrackKeyCounts[set][index] != 0) {
        selection = &cutsceneTrackTargets[set][index];
        if (selection->kind == 3) {
            object = placedObjectFindById(selection->actor);
            if ((object != 0) && (*(u8 *)((u8 *)object + 0x6E) == 1)) {
                sp1C = object;
                cutsceneSuspendedObjectAdd(*(u8 *)((u8 *)object + 0x72), set);
                *(s8 *)((u8 *)sp1C + 0x6E) = 0;
            }
        }
    }
}
void cutsceneSuspendTrackObject(s32, s32);

void cutsceneSuspendTrackObjects(s32 set) {
    s32 index;
    u8 *count;

    count = &cutsceneTrackCount[set];
    index = 0;
    if (*count > 0) {
        do {
            cutsceneSuspendTrackObject(index, set);
            index++;
        } while (index < *count);
    }
}
void cutsceneRestoreSuspendedObjects(s32 set) {
    s32 i;
    u8 *count;

    count = &D_800C354A[set];
    for (i = 0; i < *count; i++) {
        *(s8 *)((u8 *)placedObjectFindById(cutsceneSuspendedObjectIds[set][i]) + 0x6E) = 1;
    }
}
void cutsceneSpawnTrackActor(s32, s32);

void func_15022848(s32 set) {
    s32 index;
    u8 *count;

    if (cutsceneState[set] == 1) {
        cutsceneTrackedActorsOnly = 0;
        count = &cutsceneTrackCount[set];
        index = 0;
        if ((s32)*count > 0) {
            do {
                cutsceneSpawnTrackActor(index, set);
                func_150222E0(index, set);
                index += 1;
            } while (index < (s32)*count);
        }
        cutsceneTrackedActorsOnly = 1;
    }
}

void cutsceneSpawnedActorsDestroy(s32 set) {
    s32 i;
    s32 count;
    u8 *actor;
    u8 *countp;

    countp = &D_800C3510[set];
    count = *countp;
    for (i = 0; i < count; i++) {
        actor = ((u8 (*)[0x32C])actors)[*(set * 0x19 + cutsceneSpawnedActorIndices + i)];
        if (*(s32 *)actor != 0) {
            actorDestroy(actor, 0);
            count = *countp;
        }
    }
}
extern void (*actorKindUpdateHandlers[])(void);

void func_15022998(s32 *actor) {
    void (*handler)(void);
    s32 kind;

    kind = *actor;
    if ((kind == 0x1B) || (kind == 4)) {
        handler = *(void (**)(void))((u8 *)actorKindUpdateHandlers + (kind * 4));
        if (handler != 0) {
            handler();
        }
    }
}
extern u8 D_800CBFDF;

s32 cutsceneActorHasTrack(void *actor) {
    s32 set;
    s32 i;
    s32 owner;
    u8 team;

    set = 0;
    if (actor == NULL) {
        return 0;
    }
    if (*(s32 *)actor == 0) {
        return 0;
    }
    if (cutsceneTrackKeyCounts[set] == NULL) {
        return 0;
    }
    if (((u8 *)actor)[5] == 4) {
        set = 1;
    }
    owner = ((u8 *)actor)[0x65];
    if (owner != 0) {
        team = *(u8 *)((u32)&D_800CBFDF + owner * 0x32C);
    } else {
        team = ((u8 *)actor)[0x3B];
    }
    for (i = 0; i < cutsceneTrackCount[set]; i++) {
        if ((cutsceneTrackKeyCounts[set][i] != 0) &&
            (cutsceneTrackTargets[set][i].kind == 2) &&
            (cutsceneTrackTargets[set][i].actor == team)) {
            if (owner == 0) {
                return 1;
            }
            return 2;
        }
    }
    return 0;
}
extern s32 placedObjects;

s32 cutsceneObjectHasTrack(s32 surfaceIndex, s32 set) {
    s32 i;

    for (i = 0; i < cutsceneTrackCount[set]; i++) {
        if ((cutsceneTrackKeyCounts[set][i] != 0) &&
            (cutsceneTrackTargets[set][i].actor == ((u8 *)placedObjects)[surfaceIndex * 0xA0 + 0x72])) {
            return 1;
        }
    }
    return 0;
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_49D30/func_15022BA4.s")
s32 func_15023BB0(u32, s32, s32, void **, s32, s32, s32, s32, s32, s32, s32);

s32 func_15023264(s32 set, s32 arg1) {
    s32 best;
    s32 bestDist;
    s32 i;
    void **entries;
    void *found;
    s32 dist;
    s32 count;
    void *entry;
    Game49D30Selection *kind;

    count = cutsceneTrackCount[set];
    best = -1;
    bestDist = 99999;
    i = 0;
    if (count > 0) {
        entries = cutsceneTrackEvents[set];
        do {
            entry = *entries;
            if (entry != 0) {
                found = 0;
                dist = func_15023BB0((u32)entry + 0x18, 3, i, &found, 0, 0, 0, 0, 0, 0, set);
                if (found != 0 && dist < bestDist) {
                    bestDist = dist;
                    best = *(s16 *)((u8 *)found + 2);
                }
            }
            count = cutsceneTrackCount[set];
            i++;
            entries++;
        } while (i < count);
    }
    if (best == -1) {
        best = 0;
        i = 0;
        if (count > 0) {
            kind = cutsceneTrackTargets[set];
            do {
                if (kind->kind == 1) {
                    best = i;
                } else {
                    i++;
                    kind++;
                    if (i < count) {
                        continue;
                    }
                }
                break;
            } while (1);
        }
    }
    return best;
}

void cutsceneResourceSlotsClear(void) {
    func_100226F0(&cutsceneResourceSlots, 0xA8);
}
extern u8 D_800C3D48;

void cutsceneResourceSlotsFree(void) {
    u8 *record;
    u8 *end;

    end = (record = (u8 *)cutsceneResourceSlots, &D_800C3D48);
    do {
        if (*(s16 *)record != 0) {
            func_1516D2E0(*(void **)(record + 0x34));
            *(void **)(record + 0x34) = 0;
            *(s16 *)record = 0;
        }
        record += 0x38;
    } while (record != end);
}
void cutsceneResourceSlotRelease(Game49D30Record *record, s32 arg1) {
    if (arg1 != 0) {
        func_1516D2E0(record->resource34);
        record->resource34 = 0;
    } else if (record->flagC != 0) {
        func_1516D328(record->resource34);
    } else {
        record->resource34 = 0;
    }
    record->active = 0;
}
Game49D30Record *cutsceneResourceSlotAcquire(s32 arg0, s32 arg1) {
    s32 i;
    Game49D30Record *found;
    Game49D30Record *slot;

    arg0++;
    found = NULL;
    slot = NULL;
    for (i = 0; i < 3; i++) {
        if ((((Game49D30Record *)&cutsceneResourceSlots) + i)->active == arg0) {
            if (arg1 != 0 && (((Game49D30Record *)&cutsceneResourceSlots) + i)->flagC != 0) {
                slot = (Game49D30Record *)&cutsceneResourceSlots;
                cutsceneResourceSlotRelease(slot, 1);
            } else {
                found = ((Game49D30Record *)&cutsceneResourceSlots) + i;
            }
            break;
        }
        if ((((Game49D30Record *)&cutsceneResourceSlots) + i)->active == 0) {
            slot = ((Game49D30Record *)&cutsceneResourceSlots) + i;
            if (arg1 != 0 && slot->flagC != 0) {
                cutsceneResourceSlotRelease(slot, 1);
            }
            break;
        }
    }
    if (i == 3) {
        slot = (Game49D30Record *)&cutsceneResourceSlots;
        cutsceneResourceSlotRelease(slot, 1);
    }
    if (found != NULL) {
        return found;
    }
    if (slot != NULL) {
        slot->active = arg0;
    }
    return slot;
}
typedef struct Game49D30Inner235DC {
    f32 field0;
    u8 pad4[0x1C];
    u8 field20;
    u8 pad21[2];
    u8 field23;
} Game49D30Inner235DC;

typedef struct Game49D30Actor235DC {
    u8 pad0[0x18];
    f32 field18;
    u8 pad1C[4];
    f32 field20;
    f32 field24;
    f32 field28;
    u8 pad2C[0x10];
    f32 field3C;
    u8 pad40[0x14];
    f32 field54;
    u8 pad58[0x29];
    s8 field81;
    u8 pad82[1];
    s8 field83;
    u8 pad84[5];
    s8 field89;
    s8 field8A;
    u8 pad8B[0x22];
    s8 fieldAD;
    u8 padAE[4];
    s16 fieldB2;
    u8 padB4[0x18];
    s16 fieldCC;
    u8 padCE[2];
    s8 fieldD0;
    u8 padD1[0x33];
    s8 field104;
    u8 pad105[0x13];
    f32 field118;
    u8 pad11C[0x64];
    f32 field180;
    u8 pad184[0x22];
    s16 field1A6;
    u8 pad1A8[0x24];
    f32 field1CC;
    u8 pad1D0[0xA6];
    s8 field276;
    u8 pad277[1];
    s16 field278;
    u8 pad27A[8];
    s16 field282;
    s8 field284;
    s8 field285;
    s8 field286;
    s8 field287;
    u8 pad288[0x94];
    Game49D30Inner235DC *field31C;
} Game49D30Actor235DC;

void idleUpdate(void);
void *screenParticlesReset(void *, u8 *);
extern f32 D_80096A1C;
extern void *currentActor;

void func_150235DC(s32 arg0) {
    Game49D30Actor235DC *actor;
    Game49D30Inner235DC *playerData;
    f32 baseY;
    s8 cleared;

    *(s32 *)((u8 *)actors + 0x25C) &= ~0x200;
    if (cutsceneKeepsPlayerState == 0) {
        actor = (Game49D30Actor235DC *)findActorByUniqueId(1);
        if (actor != 0) {
            currentActorIndex = (s8)(((u8 *)actor - actors) / 0x32C);
            playerData = actor->field31C;
            actor->field3C = 0.0f;
            if (playerData != 0) {
                playerData->field0 = 0.0f;
            }
            actor->field54 = 0.0f;
            actor->fieldCC = 0;
            actor->fieldD0 = 0;
            if ((D_80096A1C != actor->field118) && (actor->field18 < actor->field118)) {
                actor->fieldAD = 1;
                actor->field20 = 0.0f;
                actor->field24 = 0.0f;
                if (((actor->field118 - 50.0f) < (f32)actor->field1A6) || (actor->field31C->field20 & 1)) {
                    actor->fieldB2 = 0;
                    screenParticlesReset(playerData, actors);
                }
            } else {
                baseY = actor->field180;
                actor->fieldAD = 0;
                actor->fieldB2 = 0;
                actor->field20 = -4.0f;
                actor->field18 = baseY;
                actor->field1CC = baseY;
                actor->field24 = 5.0f;
            }
            actor->field81 = 0;
            actor->field83 = 0;
            actor->field89 = 0;
            actor->field8A = 0;
            actor->field104 = 0;
            actor->field28 = actor->field18 - actor->field180;
            currentActor = actor;
            idleUpdate();
            actor->field31C->field23 = 0;
            actor->field287 = 0;
            cleared = actor->field287;
            actor->field276 = 0;
            actor->field282 = 0;
            actor->field278 = 0;
            actor->field286 = cleared;
            actor->field285 = cleared;
            actor->field284 = cleared;
        }
    }
}
void func_1504A730(void);
void func_15061B4C(void);
void func_1507E73C(s32 *);
void idleTick(s32 *);
void func_150627D4(void *);

void func_1502378C(void) {
    u8 *actor = (u8 *)actors;
    s32 i;

    if (cutsceneRunsNormalActorUpdate[0] != 0) {
        func_1504A730();
        return;
    }
    for (i = 0; i < 25; i++, actor += 0x32C) {
        if (*(s32 *)actor == 0) {
            continue;
        }
        currentActorIndex = i;
        func_15022998((s32 *)actor);
        func_1507E73C((s32 *)actor);
        if (cutsceneActorHasTrack(actor) != 0) {
            cutsceneApplyTrackToActor(actor, 0, -1);
            func_150627D4(actor);
            idleTick((s32 *)actor);
            *(s8 *)(actor + 0x2FF) = 1;
        }
    }
    func_15061B4C();
}
