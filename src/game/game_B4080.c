#include "types.h"
#include "game_functions.h"
#include "game_render_view.h"

/*
 * Reviewed source unit: src/game/game_B4080.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_reconciled_empty_stub_splits.md
 *
 * TODO: Implement these source-unit functions:
 * - func_15086D94
 * - pathProgressUpdate
 * - func_150883B0
 * - func_150888A8
 * - pathProgressControlPoints
 * - func_1508907C
 * - func_150891E8
 * - func_1508A1BC
 * - func_1508A6FC
 * - func_1508B2A8
 * - func_1508B3F8
 * - func_1508BC20
 * - func_1508BF14
 * - func_1508C5B8
 * - actorAimAtTarget
 * - func_1508D850
 * - func_1508DA1C
 * - func_1508DC24
 * - func_1508E89C
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

extern u8 *pathNodes;

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
f32 pathNodeDistance(s32 nodeA, s32 nodeB) {
    f32 dy;
    f32 dz;
    f32 dx;
    s16 (*base)[8];
    s16 *pointB;
    s16 *pointA;

    if ((nodeA == 0xFF) || (nodeB == 0xFF)) {
        return 0.0f;
    }
    base = (s16 (*)[8])pathNodes;
    pointA = base[nodeA];
    pointB = base[nodeB];
    dx = (f32) (pointA[0] - pointB[0]);
    dy = (f32) (pointA[1] - pointB[1]);
    dz = (f32) (pointA[2] - pointB[2]);
    return sqrtf((dx * dx) + (dy * dy) + (dz * dz));
}
void func_15086C68(void) {

}
s32 scenePointFindAtPoint(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

s32 func_15086C70(s32 node) {
    s32 offset;
    s32 z;
    u8 *entry;

    offset = node * 0x10;
    entry = pathNodes + offset;
    z = *(s16 *)(entry + 4);
    return scenePointFindAtPoint(3, 0xB, *(s16 *)entry, *(s16 *)(entry + 2), z);
}
extern s16 pathNodeCount;

s32 getPathNodePosition(s32 node, f32 *outX, f32 *outY, f32 *outZ) {
    s32 offset;

    if ((node < 0) || (node >= pathNodeCount)) {
        return 0;
    }
    offset = node * 0x10;
    *outX = (f32) *(s16 *)((u8 *)pathNodes + offset);
    *outY = (f32) *(s16 *)((u8 *)pathNodes + offset + 2);
    *outZ = (f32) *(s16 *)((u8 *)pathNodes + offset + 4);
    return 1;
}

s32 findPathNodeById(s32 id) {
    s32 i;

    for (i = 0; i < pathNodeCount; i++) {
        if (id == pathNodes[i * 0x10 + 7]) {
            return i;
        }
    }
    return 0xFF;
}
u8 pathGroupAtHeight(f32);

#if 0 /* CONKER_DEFERRED_CANDIDATE func_15086D94 CURRENT (7578) */
f32 func_15086D94(f32 arg0, f32 arg1, volatile f32 arg2, volatile f32 arg3, f32 arg4) {
    volatile f32 sp54;
    volatile f32 sp50;
    f32 temp_fa0;
    f32 temp_fa0_2;
    f32 temp_fa1;
    f32 temp_fs0;
    f32 temp_fs2;
    f32 temp_fs3;
    f32 temp_ft4;
    f32 temp_ft5;
    f32 temp_fv0;
    f32 temp_fv0_2;
    f32 temp_fv1;
    f32 temp_fv1_2;
    f32 var_fs0;
    f32 var_fs4;
    f32 var_ft4;
    s16 temp_a0;
    s16 temp_a2;
    s16 temp_a3;
    s16 temp_v1_2;
    s32 temp_v0;
    s32 var_t0;
    s32 var_t3;
    u8 temp_v1;
    u8 *temp_a1;
    u8 *temp_t2;
    u8 *var_t1;

    temp_v0 = pathGroupAtHeight(arg1);
    var_t3 = 0;
    sp50 = 100.0f;
    if (pathNodeCount > 0) {
        var_fs4 = sp54;
        do {
            temp_t2 = (void *)((var_t3 * 0x10) + pathNodes);
            if (*(u8 *)((u8 *)temp_t2 + 0xE) == 1) {
                var_t0 = 0;
                var_t1 = temp_t2;
                if (temp_v0 == *(u8 *)((u8 *)temp_t2 + 6)) {
                    do {
                        temp_v1 = *(u8 *)((u8 *)var_t1 + 9);
                        var_t0 += 1;
                        if ((temp_v1 != 0xFF) && (var_t3 < (s32) temp_v1)) {
                            temp_a1 = (void *)((temp_v1 * 0x10) + pathNodes);
                            if (*(u8 *)(temp_a1 + 0xE) == 1) {
                                temp_a2 = *(s16 *)(temp_a1 + 4);
                                temp_v1_2 = *(s16 *)(temp_t2 + 4);
                                temp_a0 = *(s16 *)(temp_t2 + 0);
                                temp_a3 = *(s16 *)(temp_a1 + 0);
                                temp_fa0 = (f32)(temp_a2 - temp_v1_2);
                                temp_fs2 = (f32)temp_a0;
                                temp_fs3 = (f32)temp_v1_2;
                                temp_fa1 = -(f32)(temp_a3 - temp_a0);
                                temp_fv0 = -((temp_fs2 * temp_fa0) + (temp_fa1 * temp_fs3));
                                temp_ft5 = (arg0 * temp_fa0) + (arg2 * temp_fa1) + temp_fv0;
                                var_ft4 = temp_ft5;
                                temp_fv1 = ((arg0 + arg3) * temp_fa0) + ((arg2 + arg4) * temp_fa1) + temp_fv0;
                                var_fs0 = temp_fv1;
                                if (((temp_fv1 < 0.0f) && (temp_ft5 >= 0.0f)) ||
                                    ((temp_ft5 < 0.0f) && (temp_fv1 >= 0.0f))) {
                                    if (temp_fv1 < 0.0f) {
                                        var_fs0 = -temp_fv1;
                                    }
                                    if (temp_ft5 < 0.0f) {
                                        var_ft4 = -temp_ft5;
                                    }
                                    temp_fa0_2 = -temp_fa1;
                                    temp_fv1_2 = var_ft4 / (var_ft4 + var_fs0);
                                    var_fs4 = temp_fv1_2;
                                    temp_fa1 = temp_fa0;
                                    temp_fa0 = temp_fa0_2;
                                    temp_fv0_2 = -((temp_fs2 * temp_fa0) + (temp_fa1 * temp_fs3));
                                    temp_ft4 = (((temp_fv1_2 * arg3) + arg0) * temp_fa0) + (((temp_fv1_2 * arg4) + arg2) * temp_fa1) + temp_fv0_2;
                                    temp_fs0 = ((f32) temp_a3 * temp_fa0) + (temp_fa1 * (f32) temp_a2) + temp_fv0_2;
                                    if ((((temp_fs0 > 0.0f) && (temp_ft4 > 0.0f) && (temp_ft4 <= temp_fs0)) || ((temp_fs0 < 0.0f) && (temp_ft4 < 0.0f) && (temp_fs0 <= temp_ft4))) && (var_fs4 < sp50)) {
                                        sp50 = var_fs4;
                                    }
                                }
                            }
                        }
                        var_t1 += 1;
                    } while (var_t0 != 5);
                }
            }
            var_t3 += 1;
        } while (var_t3 < pathNodeCount);
        sp54 = var_fs4;
    }
    if (sp50 <= 1.0f) {
        return sqrtf((arg3 * arg3) + (arg4 * arg4)) * sp54;
    }
    return -1.0f;
}
#endif /* CONKER_DEFERRED_CANDIDATE func_15086D94 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_B4080/func_15086D94.s")

u32 func_150888A8(u8, u8, s8);
void pathProgressEntryReset(void *);
s32 func_10003C40(s32, s32, s32, s32);
extern s32 pathProgressEntries, progressSlotMask;
extern s8 D_800D23A8, progressBoundCount, progressExtraCount, nextFinishPlace, humanPlayerCount;

/* One 0x84-byte entry of pathProgressEntries: a racer's position along the path nodes. */
typedef struct GameB4080ProgressEntry {
    u8 pad0[8];
    f32 phase;
    u8 padC[0xC];
    s32 previousTime;
    s32 elapsed;
    s32 lastTime;
    s16 steps;
    s8 length;
    s8 lap;
    s8 bestLap;
    u8 pad29[2];
    u8 previousNode, node, nextNode, followingNode;
    s8 group;
    s8 computer;
    s8 actor;
} GameB4080ProgressEntry;

void pathProgressCreate(s32 startNodeId, s32 arg1, s32 extraCount) {
    u8 *base;
    u8 *cursor;
    u8 *candidate;
    GameB4080ProgressEntry *object;
    s32 priority;
    u8 start;
    u8 chosen;
    u8 forward;
    u8 backward;
    u8 path[3];
    s32 index;
    s32 length;
    s32 node;
    s32 none;

    none = 255; // FAKE: sentinel kept in a local (value-named constant web; the literal compare changes later registers)
    pathProgressEntries = 0;
    start = findPathNodeById(startNodeId);
    if (start == 255) {
        return;
    }
    priority = D_800D23A8 * 255;
    base = pathNodes;
    chosen = 255;
    index = 0;
    cursor = base + start * 16;
    priority &= 255;
    do {
        node = cursor[9];
        index++;
        if (none != node) {
            candidate = base + node * 16;
            if (candidate[14] == 0 &&
                ((D_800D23A8 == 0 && candidate[15] >= priority) ||
                 (D_800D23A8 != 0 && priority >= candidate[15]))) {
                priority = candidate[15] & 255;
                chosen = node;
            }
        }
        cursor++;
    } while (index != 5);
    if (chosen != 255) {
        forward = func_150888A8(start, chosen, 0);
        backward = func_150888A8(chosen, start, 0);
    }
    if (chosen == 255 || backward == 255 || forward == 255) {
        return;
    }
    path[1] = chosen;
    path[2] = forward;
    length = 0;
    do {
        path[0] = path[1];
        path[1] = path[2];
        path[2] = func_150888A8(path[0], path[1], 0);
        length++;
    } while (path[0] != start);
    progressExtraCount = extraCount;
    progressBoundCount = arg1;
    arg1 += extraCount;
    progressSlotMask = 0;
    pathProgressEntries = func_10003C40(arg1 * 0x84, 1, 0, 0);
    index = 0;
    if (arg1 > 0) {
        do {
            object = (GameB4080ProgressEntry *)(index * 0x84 + pathProgressEntries);
            pathProgressEntryReset(object);
            object->previousNode = backward;
            object->node = start;
            object->nextNode = chosen;
            object->followingNode = forward;
            if (index < progressBoundCount) {
                object->actor = index;
            }
            object->computer = index >= humanPlayerCount;
            object->length = length;
            index++;
        } while (index != arg1);
    }
    nextFinishPlace = 1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/game_B4080/pathProgressUpdate.s")
void func_150891E8(void *, void *);
void pathCameraRailUpdate(void *, void *, s32);
extern s8 pathProgressUpdated;
extern u8 actors;

void pathCameraRailsUpdate(void) {
    s32 i;
    s32 offset;
    GameB4080ProgressEntry *entry;
    u8 *actor;

    pathProgressUpdated = 0;
    if (pathProgressEntries != 0) {
        for (i = 0, offset = 0; i < progressBoundCount; i++, offset += 0x84) {
            entry = (GameB4080ProgressEntry *)(offset + pathProgressEntries);
            actor = &actors;
            actor += entry->actor * 0x32C;
            if (*(s32 *)(actor + 0x318) != 0) {
                if (entry->computer >= 2) {
                    func_150891E8(entry, actor);
                } else if (*((u8 *)entry + 0x48) == 0) {
                    pathCameraRailUpdate(entry, actor, 0);
                } else if (*(s8 *)((u8 *)entry + 0x49) != 0) {
                    pathCameraRailUpdate(entry, actor, 1);
                }
            }
        }
    }
}

void pathProgressSetBranch(s32 index, s32 arg1) {
    u8 *entry;
    s8 nextNode;

    if (pathProgressEntries != 0) {
        entry = (void *)((index * 0x84) + pathProgressEntries);
        if (arg1 != *(s8 *)((u8 *)entry + 0x2F)) {
            if (arg1 != 0) {
                nextNode = func_150888A8((s32) *(u8 *)((u8 *)entry + 0x2B), *(u8 *)((u8 *)entry + 0x2C), 1);
                *(s8 *)((u8 *)entry + 0x2D) = nextNode;
                *(s8 *)((u8 *)entry + 0x2E) = func_150888A8((s32) *(u8 *)((u8 *)entry + 0x2C), nextNode & 0xFF, 1);
            }
            *(s8 *)((u8 *)entry + 0x2F) = (s8) arg1;
        }
    }
}
/* Call context: yawFromXZDelta: unique active project prototype */
s32 yawFromXZDelta(f32, f32, s32);

void pathProgressClampHeading(s32 index, u8 *actor) {
    s32 angle;
    u16 targetAngle;
    u16 delta;
    u8 *entry;

    if (pathProgressEntries != 0) {
        entry = (void *)((index * 0x84) + pathProgressEntries);
        angle = (yawFromXZDelta(*(f32 *)((u8 *)entry + 0x10), *(f32 *)((u8 *)entry + 0xC), 0) + 0x4000);
        targetAngle = angle;
        delta = targetAngle - *(u16 *)((u8 *)actor + 0x76);
        if (delta & 0x8000) {
            if (delta < 0xDBFF) {
                *(u16 *)((u8 *)actor + 0x76) = (u16) (targetAngle + 0x2400);
            }
        } else if (delta >= 0x2401) {
            *(u16 *)((u8 *)actor + 0x76) = (u16) (targetAngle - 0x2400);
        }
    }
}

void pathProgressSteerToCenter(s32 index, u8 *actor) {
    u8 *entry;
    s32 baseAngle;
    s32 angle;

    if (pathProgressEntries != 0) {
        entry = (u8 *)((index * 0x84) + pathProgressEntries);
        baseAngle = yawFromXZDelta(*(f32 *)(entry + 0x10), *(f32 *)(entry + 0xC), 0);
        if (D_800D23A8 == 0) {
            if (*(f32 *)entry < 0.5f) {
                angle = (baseAngle + 0x4A00) & 0xFFFF;
            } else {
                angle = (baseAngle + 0x3600) & 0xFFFF;
            }
        } else {
            if (*(f32 *)entry >= 0.5f) {
                angle = (baseAngle + 0x4A00) & 0xFFFF;
            } else {
                angle = (baseAngle + 0x3600) & 0xFFFF;
            }
        }
        *(s16 *)(actor + 0x76) = angle;
    }
}

void pathProgressSetActor(s32 index, s32 slot) {
    GameB4080ProgressEntry *entry;

    if (pathProgressEntries != 0) {
        entry = (GameB4080ProgressEntry *)((index * 0x84) + pathProgressEntries);
        entry->actor = slot;
    }
}

void pathProgressSetTargetLateral(s32 index, s32 arg1) {
    u8 *entry;

    if (pathProgressEntries != 0) {
        entry = (u8 *)((index * 0x84) + pathProgressEntries);
        *(f32 *)(entry + 4) = (f32) ((f32) arg1 * 0.00390625f);
    }
}
s32 actorFindScript(s32, s32);
extern s8 currentActorIndex;
extern void *currentActor;
extern u16 D_800D18A0;

s32 pathProgressStartScript(u8 *entry, u8 *actor, s32 scriptId) {
    void *object;

    object = *(void **)(actor + 0x31C);
    if (*(u8 *)((u8 *)object + 0x120) != 0) {
        return 1;
    }
    if (D_800D18A0 & (1 << ((actor - &actors) / 0x32C))) {
        return 1;
    }
    *(u8 *)((u8 *)object + 0x84) = 1;
    *(s32 *)actor = 0xC;
    *(s8 *)(actor + 0x232) = scriptId;
    currentActor = actor;
    currentActorIndex = *(s8 *)(entry + 0x31);
    *(s32 *)(actor + 0x218) = actorFindScript(0, scriptId);
    *(s16 *)(actor + 0x21C) = 0;
    *(u8 *)(actor + 0x125) = 0xFF;
    *(s8 *)(entry + 0x30) = 2;
    return 0;
}

s32 pathProgressFinish(s32 index, s32 scriptId) {
    u8 *entry;
    u8 *actor;
    s32 result;
    s8 state;

    result = 0;
    if (pathProgressEntries == 0) {
        return 0;
    }
    entry = (u8 *)(pathProgressEntries + (index * 0x84));
    state = *(s8 *)(entry + 0x30);
    actor = (u8 *)&actors + (*(s8 *)(entry + 0x31) * 0x32C);
    if (state == 0) {
        result = pathProgressStartScript(entry, actor, scriptId);
    } else if (state == 1) {
        *(s8 *)(entry + 0x30) = 2;
        *(u8 *)(actor + 0x125) = 0xFF;
    }
    *(s8 *)(entry + 0x2A) = nextFinishPlace;
    nextFinishPlace++;
    return result;
}

s32 pathProgressGetLateral(s32 index) {
    f32 *entry;

    if (pathProgressEntries == 0) {
        return 0;
    }
    entry = (f32 *)((index * 0x84) + pathProgressEntries);
    return (s32) (*entry * 256.0f);
}

s32 pathProgressGetDistance(s32 index) {
    GameB4080ProgressEntry *entry;
    s32 steps;
    s32 progress;

    if (pathProgressEntries == 0) {
        return 0;
    }
    entry = (GameB4080ProgressEntry *)((index * 0x84) + pathProgressEntries);
    steps = entry->steps;
    progress = steps * 0x10;
    progress += (s32) (entry->phase * 16.0f);
    return progress;
}
s32 func_15088270(s32 index) {
    u8 *entry;

    if (pathProgressEntries == 0) {
        return 0;
    }
    entry = (u8 *)((index * 0x84) + pathProgressEntries);
    return (s32) *(f32 *)(entry + 0x14);
}
s8 pathProgressGetLap(s32 index) {
    GameB4080ProgressEntry *entry;

    if (pathProgressEntries == 0) {
        return 0;
    }
    entry = (GameB4080ProgressEntry *)((index * 0x84) + pathProgressEntries);
    return entry->lap;
}

s32 pathProgressRankNeighbor(s32 index, s32 groupOffset) {
    s32 gap;
    s32 otherAddr;
    void *entry;
    s32 otherIndex;
    s32 group;

    if (pathProgressEntries == 0) {
        return 0x10;
    }
    entry = (void *)((index * 0x84) + pathProgressEntries);
    group = *(s8 *)((u8 *)entry + 0x29) + groupOffset;
    otherIndex = 0;
    if (progressBoundCount > 0) {
        otherAddr = pathProgressEntries;
        do {
        if ((group == *(s8 *)((u8 *)otherAddr + 0x29)) && (otherIndex != index)) {
            gap = (s32)(*(f32 *)((u8 *)entry + 8) * 16.0f) + *(s16 *)((u8 *)entry + 0x24) * 0x10;
            gap = (gap - *(s16 *)((u8 *)otherAddr + 0x24) * 0x10) - (s32)(*(f32 *)((u8 *)otherAddr + 8) * 16.0f);
            if (gap < 0) {
                gap = -gap;
            }
            return ((u32)gap << 8) | otherIndex;
        }
        otherIndex++;
        otherAddr += 0x84;
        } while (otherIndex < progressBoundCount);
    }
    return 0x10;
}
typedef struct GameB4080SearchEntry {
    f32 value0;
    f32 value4;
    f32 phase8;
    f32 directionC;
    f32 direction10;
    u8 pad14[0x18];
    u8 node2C;
    u8 pad2D[2];
    s8 group2F;
    u8 pad30;
    s8 actor31;
    u8 pad32[0x52];
} GameB4080SearchEntry;

typedef struct GameB4080SearchActor {
    u8 pad0[0x14];
    f32 field14;
    f32 field18;
    f32 field1C;
    u8 pad20[0x20];
    f32 angle40;
    u8 pad44[0x32];
    s16 rotation76;
    s16 rotation78;
    s16 rotation7A;
    u8 pad7C[0xA8];
    u8 field124;
} GameB4080SearchActor;

extern f32 D_8009DA00;

#define B4080_SEARCH_ACTOR(index) ((GameB4080SearchActor *) (&actors + (index) * 0x32C))

void *func_150883B0(s32 arg0, s32 arg1, f32 *arg2, s32 *arg3) {
    GameB4080SearchEntry *entry;
    GameB4080SearchActor *winner;
    f32 px;
    f32 pz;
    f32 best;
    f32 baseline;
    f32 dz;
    f32 dx;
    f32 sign;
    f32 distance;
    s32 index;
    s8 actorIndex;

    if (pathProgressEntries == 0) {
        return 0;
    }
    entry = (GameB4080SearchEntry *) (pathProgressEntries + (arg0 * 0x84));
    if (arg1 >= 0) {
        sign = -1.0f;
    } else {
        sign = 1.0f;
    }
    arg1 = entry->group2F;
    px = B4080_SEARCH_ACTOR(entry->actor31)->field14;
    pz = B4080_SEARCH_ACTOR(entry->actor31)->field1C;
    dx = entry->directionC * sign;
    dz = entry->direction10 * sign;
    actorIndex = B4080_SEARCH_ACTOR(entry->actor31)->field124 - 1;
    baseline = -((dx * px) + (dz * pz));
    winner = 0;
    best = D_8009DA00;
    for (index = 0; index < progressBoundCount; index++) {
        entry = (GameB4080SearchEntry *) (pathProgressEntries + (index * 0x84));
        if ((actorIndex != entry->actor31) && ((arg1 == 0) || (arg1 == entry->group2F))) {
            px = B4080_SEARCH_ACTOR(entry->actor31)->field14;
            pz = B4080_SEARCH_ACTOR(entry->actor31)->field1C;
            distance = ((dx * px) + (dz * pz)) + baseline;
            if ((distance > 0.0f) && (distance < best)) {
                best = distance;
                *arg2 = entry->value0;
                *arg3 = entry->group2F;
                winner = B4080_SEARCH_ACTOR(entry->actor31);
            }
        }
    }
    return winner;
}

s32 findProgressEntry(s32 actorAddr) {
    s32 index;
    s32 i;

    index = (actorAddr - (s32)&actors) / 0x32C;
    if (pathProgressEntries == 0) {
        return -1;
    }
    if (index == 0) {
        return 0;
    }
    for (i = 1; i < progressBoundCount + progressExtraCount; i++) {
        if (index == ((GameB4080ProgressEntry *)(pathProgressEntries + i * 0x84))->actor) {
            return i;
        }
    }
    return -1;
}
void func_10023A10(void *, void *, s32);

void pathProgressCopyEntry(s32 srcIndex, s32 dstIndex) {
    s32 savedSlot;
    s32 savedState;

    if (pathProgressEntries != 0) {
        savedSlot = ((s8 *)pathProgressEntries + dstIndex * 0x84)[0x31];
        savedState = ((s8 *)pathProgressEntries + dstIndex * 0x84)[0x30];
        func_10023A10((void *)((srcIndex * 0x84) + pathProgressEntries),
                      (void *)((dstIndex * 0x84) + pathProgressEntries), 0x84);
        *(s8 *)(pathProgressEntries + dstIndex * 0x84 + 0x31) = savedSlot;
        *(s8 *)(pathProgressEntries + dstIndex * 0x84 + 0x30) = savedState;
    }
}

/* Keep slot addresses inline: a named offset local changes IDO stack layout. */
s32 pathProgressAllocExtra(u8 *actor) {
    s32 index;
    s32 bit;

    if (pathProgressEntries == 0) {
        return -1;
    }
    bit = 1;
    index = 0;
    if (progressExtraCount > 0) {
        do {
            if (!(progressSlotMask & bit)) {
                progressSlotMask |= bit;
                index += progressBoundCount;
                pathProgressEntryReset((void *)((index * 0x84) + pathProgressEntries));
                ((GameB4080ProgressEntry *)(pathProgressEntries + (index * 0x84)))->computer = 1;
                ((GameB4080ProgressEntry *)(pathProgressEntries + (index * 0x84)))->actor =
                    (s8)(((s32)actor - (s32)&actors) / 812);
                return index;
            }
            index++;
            bit *= 2;
        } while (index < progressExtraCount);
    }
    return -1;
}

void pathProgressFreeExtra(s32 actorAddr) {
    s32 index;

    if (pathProgressEntries != 0) {
        index = findProgressEntry(actorAddr);
        ((GameB4080ProgressEntry *)(pathProgressEntries + (index * 0x84)))->actor = 0;
        progressSlotMask &= ~(1 << (index - progressBoundCount));
    }
}
s32 func_150887F8(void) {
    if (pathProgressEntries == 0) {
        return 0;
    }
    return *(u8 *)((u8 *)pathProgressEntries + 0x46) == 0xFF;
}
void pathProgressEntryReset(void *entry) {
    *(s8 *)((u8 *)entry + 0x2B) = 0;
    *(s8 *)((u8 *)entry + 0x2C) = 0;
    *(s8 *)((u8 *)entry + 0x2D) = 0;
    *(s8 *)((u8 *)entry + 0x2E) = 0;
    *(s8 *)((u8 *)entry + 0x28) = 0;
    *(s32 *)((u8 *)entry + 0x1C) = 0;
    *(s32 *)((u8 *)entry + 0x18) = 0;
    *(s32 *)((u8 *)entry + 0x20) = -1;
    *(s8 *)((u8 *)entry + 0x2F) = 0;
    *(f32 *)((u8 *)entry + 8) = 0.0f;
    *(f32 *)entry = 0.5f;
    *(f32 *)((u8 *)entry + 4) = 0.5f;
    *(s16 *)((u8 *)entry + 0x24) = 0;
    *(s8 *)((u8 *)entry + 0x26) = 0;
    *(s8 *)((u8 *)entry + 0x27) = 0;
    *(s8 *)((u8 *)entry + 0x31) = 0;
    *(f32 *)((u8 *)entry + 0xC) = 0.0f;
    *(f32 *)((u8 *)entry + 0x14) = 0.0f;
    *(s8 *)((u8 *)entry + 0x33) = 2;
    *(s8 *)((u8 *)entry + 0x30) = 0;
    *(s8 *)((u8 *)entry + 0x2A) = 0x7F;
    *(s8 *)((u8 *)entry + 0x49) = 0;
    *(f32 *)((u8 *)entry + 0x10) = 1.0f;
}

#pragma GLOBAL_ASM("asm/nonmatchings/game_B4080/func_150888A8.s")

extern u8 multiplayerActive;
extern s8 pathNodeLaunchKind, D_800E0BE7;
extern s16 bestLapTimes[];
extern s32 raceTotalTimes[];

s32 advanceProgressEntry(void *rawEntry, f32 advance) {
    GameB4080ProgressEntry *entry = rawEntry;
    f32 phase;
    s16 *best;
    s32 duration;
    s32 elapsed;
    s32 oldBest;
    s32 laps;
    s32 actor;
    s32 currentLap;
    s32 changed;
    s32 total;
    s32 kind;
    s32 alternateKind;

    changed = 0;
    entry->phase += advance;
    phase = entry->phase;
    if (phase < 0.0f) {
        entry->phase = phase + 1.0f;
        entry->followingNode = entry->nextNode;
        entry->nextNode = entry->node;
        entry->node = entry->previousNode;
        entry->previousNode = func_150888A8(entry->nextNode, entry->node, entry->group);
        changed = -1;
    } else if (phase >= 1.0f) {
        entry->phase = phase - 1.0f;
        entry->previousNode = entry->node;
        entry->node = entry->nextNode;
        entry->nextNode = entry->followingNode;
        entry->followingNode = func_150888A8(entry->node, entry->nextNode, entry->group);
        changed = 1;
        if (D_800D23A8 == 0) {
            kind = ((u8 (*)[0x10])pathNodes)[entry->node][0xF];
            if (kind == 5) {
                pathNodeLaunchKind = 1;
                kind = ((u8 (*)[0x10])pathNodes)[entry->node][0xF];
            }
            if (kind == 6) {
                pathNodeLaunchKind = 2;
            }
        } else {
            alternateKind = ((u8 (*)[0x10])pathNodes)[entry->node][0xF];
            if (alternateKind == 7) {
                pathNodeLaunchKind = 1;
                alternateKind = ((u8 (*)[0x10])pathNodes)[entry->node][0xF];
            }
            if (alternateKind == 8) {
                pathNodeLaunchKind = 2;
                alternateKind = ((u8 (*)[0x10])pathNodes)[entry->node][0xF];
            }
            if (alternateKind == 9) {
                pathNodeLaunchKind = 3;
            }
        }
    }
    if (changed != 0) {
        laps = D_800E0BE7;
        entry->steps += changed;
        actor = entry->actor;
        entry->lap = entry->steps / entry->length;
        if ((multiplayerActive != 0) && (laps < entry->lap)) {
            entry->lap = laps + 1;
        }
        currentLap = entry->lap;
        if (entry->bestLap < currentLap) {
            entry->bestLap = currentLap;
            if ((actor < humanPlayerCount) && (entry->computer == 0)) {
                elapsed = entry->elapsed;
                if (elapsed > 0) {
                    currentLap = entry->bestLap;
                    if (laps >= currentLap) {
                        best = &bestLapTimes[actor];
                        duration = elapsed - entry->previousTime;
                        if (duration >= 0x7D01) {
                            duration = 0x7D00;
                        }
                        oldBest = *best;
                        if ((oldBest <= 0) || (duration < oldBest)) {
                            *best = duration;
                        }
                        entry->lastTime = duration;
                    }
                    currentLap = entry->bestLap;
                    if (laps == currentLap) {
                        total = entry->elapsed;
                        if (total >= 0x57E41) {
                            total = 0x57E40;
                        }
                        raceTotalTimes[actor] = total;
                    }
                }
            }
            currentLap = entry->bestLap;
            if (laps == currentLap) {
                entry->previousTime = -entry->elapsed;
            } else if (currentLap < laps) {
                entry->previousTime = entry->elapsed;
            }
        }
    }
    return changed;
}

void pathProgressControlPoints(f32 *, f32 *, f32 *, f32 *);
f32 catmullRomEvaluate(f32 *, s32, f32);
f32 catmullRomEvaluateWithSlope(f32 *, s32, f32, f32 *);
f32 wrapDegrees(f32);
extern f32 D_8009DA04;

void pathProgressPlaceActor(GameB4080SearchActor *actor) {
    GameB4080SearchEntry *entry;
    f32 angle;
    f32 x_derivative;
    f32 z_derivative;
    f32 xs[4];
    f32 ys[4];
    f32 zs[4];
    s32 rotation;
    s32 index;
    s32 i;
    s32 link;
    s32 again;
    u8 *target;
    u8 *cursor;
    int tmp1;
    tmp1 = 0xFF; // FAKE: sentinel kept in a local (value-named constant web; the literal compare changes later registers)

    index = findProgressEntry((s32)actor);
    if (index >= 0) {
        entry = (GameB4080SearchEntry *)(pathProgressEntries + index * 0x84);
        entry->value0 = 0.5f;
        entry->value4 = 0.5f;
        entry->phase8 = 0.5f;
        do {
            again = 0;
            i = 0;
            cursor = pathNodes + entry->node2C * 0x10;
            do {
                link = cursor[9];
                i++;
                if (tmp1 != link) {
                    target = pathNodes + link * 0x10;
                    if (target[0xE] == 4) {
                        again = target[0xF];
                    }
                }
                cursor++;
            } while (i != 5);
            if (again != 0) {
                advanceProgressEntry(entry, 1.0f);
            }
        } while (again != 0);
        entry->phase8 = 0.0f;
        pathProgressControlPoints((f32 *)entry, xs, ys, zs);
        actor->field14 = catmullRomEvaluateWithSlope(xs, 0, entry->phase8, &x_derivative);
        actor->field18 = catmullRomEvaluate(ys, 0, entry->phase8);
        actor->field1C = catmullRomEvaluateWithSlope(zs, 0, entry->phase8, &z_derivative);
        angle = wrapDegrees((f32)(yawFromXZDelta(entry->direction10, entry->directionC, 0) + 0x8000) * 0.005493164f);
        actor->angle40 = angle;
        rotation = (s32)(short)(s32)(angle * D_8009DA04) - 0x4000;
        actor->rotation7A = rotation;
        actor->rotation78 = rotation;
        actor->rotation76 = rotation;
    }
}
void pathProgressControlPoints(f32 *entry, f32 *xs, f32 *ys, f32 *zs) {
    f32 x_delta;
    f32 z_delta;
    u8 *cursor;
    s32 j;
    s32 i;
    s32 link;
    u8 *node;
    u8 *target;
    s32 none;

    none = 0xFF; // FAKE: sentinel kept in a local (register-first compare)
    for (i = 0, cursor = (u8 *)entry; i != 4; i++) {
        link = cursor[0x2B];
        cursor++;
        if (none != link) {
            node = (link * 0x10) + pathNodes;
            target = node;
            for (j = 0; j < 5; j++) {
                link = (node + j)[9];
                if ((none != link) && (*(u8 *)((s32)pathNodes + (link << 4) + 0xE) == 4)) { // FAKE: shift spelling keeps the three node-address computations apart; the (s32) global-first sum keeps the target addu order
                    target = (link * 0x10) + pathNodes;
                    j = 5;
                }
            }
            x_delta = (f32) (*(s16 *)target - *(s16 *)node);
            z_delta = (f32) (*(s16 *)(target + 4) - *(s16 *)(node + 4));
            xs[i] = (x_delta * *entry) + (f32) *(s16 *)node;
            ys[i] = (f32) *(s16 *)(node + 2);
            zs[i] = (z_delta * *entry) + (f32) *(s16 *)(node + 4);
        } else {
            xs[i] = (f32) (i << 6);
            ys[i] = 0.0f;
            zs[i] = 0.0f;
        }
    }
}
#ifdef NON_MATCHING
u8 func_1508907C(u8 arg0, u8 arg1, u8 arg2, u8 arg3) {
    u8 *entry;
    u8 candidate;
    u8 fallback;
    s32 i;

    fallback = 0xFF;
    if (arg0 >= pathNodeCount) {
        return 0xFF;
    }
    entry = ((u8 (*)[16])pathNodes)[arg0];
    for (i = 0; i < 5; i++) {
        candidate = entry[9 + i];
        if (candidate != 0xFF && candidate != arg2) {
            if (arg1 == (pathNodes + candidate * 0x10)[0xE] || arg1 == 0xFF) {
                fallback = candidate;
                if (arg3 == (pathNodes + candidate * 0x10)[0xF]) {
                    return candidate;
                }
            }
        }
    }
    return fallback;
}
#else

#pragma GLOBAL_ASM("asm/nonmatchings/game_B4080/func_1508907C.s")
#endif
#pragma GLOBAL_ASM("asm/nonmatchings/game_B4080/func_150891E8.s")
typedef struct {
    s32 field0;
    s32 field4;
    u8 pad8[4];
    f32 fieldC;
    s32 field10;
    f32 x0;
    f32 y0;
    f32 z0;
    f32 x1;
    f32 y1;
    f32 z1;
    f32 field2C;
    f32 field30;
    f32 field34;
} GameB4080RailPacket;

typedef struct {
    u8 pad0[0x34];
    f32 phase;
    f32 x;
    f32 y;
    f32 z;
    u8 nodes[4];
    u8 field48;
    s8 active;
    u8 pad4A[2];
    GameB4080RailPacket packet;
} GameB4080RailEntry;

typedef struct {
    u8 pad0[0x14];
    f32 x;
    f32 y;
    f32 z;
    u8 pad20[0x20];
    f32 angle;
    u8 pad44[0x2D4];
    u8 *field_318;
} GameB4080RailActor;

u8 func_1508907C(u8, u8, u8, u8);
f32 func_15047C00(f32);
f32 func_15047D60(f32);
void cameraQueueCommand(void *, s32, s32);
extern f32 D_8009DA0C;
extern f32 D_8009DA10;
extern s32 frameTicks;

void pathCameraRailUpdate(void *entry, void *actor, s32 deactivate) {
    u8 *model;
    s32 i;
    s32 valid;
    f32 angle;
    u8 next;
    u8 *p;
    GameB4080RailPacket *packet = &((GameB4080RailEntry *)entry)->packet;
    f32 xs[4];
    f32 ys[4];
    f32 zs[4];
    f32 xs2[4];
    f32 ys2[4];
    f32 zs2[4];

    if (((GameB4080RailActor *)actor)->field_318 == NULL) {
        return;
    }
    model = ((GameB4080RailActor *)actor)->field_318;
    if (deactivate != 0) {
        packet->field10 = 0x78;
        packet->fieldC = D_8009DA0C;
        cameraQueueCommand(((GameB4080RailActor *)actor)->field_318, 0xA, (s32)packet);
        cameraQueueCommand(((GameB4080RailActor *)actor)->field_318, 6, model[0x23D]);
        ((GameB4080RailEntry *)entry)->active = 0;
        return;
    }
    if (((GameB4080RailEntry *)entry)->active == 0) {
        next = D_800D23A8 + 1;
        for (i = 0; i < pathNodeCount; i++) {
            p = pathNodes + i * 0x10;
            if (p[0xE] == 6 && next == p[0xF]) {
                ((GameB4080RailEntry *)entry)->nodes[0] = i;
                i = pathNodeCount;
            }
        }
        ((GameB4080RailEntry *)entry)->nodes[1] = func_1508907C(((GameB4080RailEntry *)entry)->nodes[0], 6, 0xFF, 0);
        ((GameB4080RailEntry *)entry)->nodes[2] = func_1508907C(((GameB4080RailEntry *)entry)->nodes[1], 6, ((GameB4080RailEntry *)entry)->nodes[0], 0);
        ((GameB4080RailEntry *)entry)->nodes[3] = func_1508907C(((GameB4080RailEntry *)entry)->nodes[2], 6, ((GameB4080RailEntry *)entry)->nodes[1], 0);
        ((GameB4080RailEntry *)entry)->x = ((GameB4080RailActor *)actor)->x;
        ((GameB4080RailEntry *)entry)->y = ((GameB4080RailActor *)actor)->y;
        ((GameB4080RailEntry *)entry)->z = ((GameB4080RailActor *)actor)->z;
        ((GameB4080RailEntry *)entry)->phase = 0.0f;
        cameraQueueCommand(((GameB4080RailActor *)actor)->field_318, 5, model[0x23D]);
        ((GameB4080RailEntry *)entry)->active = 1;
    }
    ((GameB4080RailEntry *)entry)->phase += D_8009DA10 * frameTicks;
    if (((GameB4080RailEntry *)entry)->phase >= 1.0f) {
        if (((GameB4080RailEntry *)entry)->nodes[2] == 0xFF) {
            ((GameB4080RailEntry *)entry)->phase = 1.0f;
        } else {
            ((GameB4080RailEntry *)entry)->phase -= 1.0f;
            ((GameB4080RailEntry *)entry)->nodes[0] = ((GameB4080RailEntry *)entry)->nodes[1];
            ((GameB4080RailEntry *)entry)->nodes[1] = ((GameB4080RailEntry *)entry)->nodes[2];
            ((GameB4080RailEntry *)entry)->nodes[2] = ((GameB4080RailEntry *)entry)->nodes[3];
            ((GameB4080RailEntry *)entry)->nodes[3] = func_1508907C(((GameB4080RailEntry *)entry)->nodes[2], 6, ((GameB4080RailEntry *)entry)->nodes[1], 0);
        }
    }
    valid = 0;
    for (i = 0; i < 4; i++) {
        if (((GameB4080RailEntry *)entry)->nodes[i] != 0xFF) {
            getPathNodePosition(((GameB4080RailEntry *)entry)->nodes[i], &xs[i], &ys[i], &zs[i]);
            valid = 1;
            getPathNodePosition(func_1508907C(((GameB4080RailEntry *)entry)->nodes[i], 4, 0xFF, 0), &xs2[i], &ys2[i], &zs2[i]);
        } else if (valid == 1) {
            valid = 0;
            angle = ((GameB4080RailActor *)actor)->angle * 0.01745;
            xs[i] = ((GameB4080RailEntry *)entry)->x - func_15047D60(angle) * 500.0f;
            ys[i] = ((GameB4080RailEntry *)entry)->y + 180.0f;
            zs[i] = ((GameB4080RailEntry *)entry)->z - func_15047C00(angle) * 500.0f;
            xs2[i] = ((GameB4080RailEntry *)entry)->x;
            ys2[i] = ((GameB4080RailEntry *)entry)->y + 120.0f;
            zs2[i] = ((GameB4080RailEntry *)entry)->z;
        } else {
            xs[i] = xs[i - 1] + (xs[i - 1] - xs[i - 2]);
            ys[i] = ys[i - 1] + (ys[i - 1] - ys[i - 2]);
            zs[i] = zs[i - 1] + (zs[i - 1] - zs[i - 2]);
            xs2[i] = xs2[i - 1] + (xs2[i - 1] - xs2[i - 2]);
            ys2[i] = ys2[i - 1] + (ys2[i - 1] - ys2[i - 2]);
            zs2[i] = zs2[i - 1] + (zs2[i - 1] - zs2[i - 2]);
        }
    }
    angle = ((GameB4080RailEntry *)entry)->phase;
    packet->x0 = catmullRomEvaluate(xs, 0, angle);
    packet->y0 = catmullRomEvaluate(ys, 0, angle);
    packet->z0 = catmullRomEvaluate(zs, 0, angle);
    packet->x1 = catmullRomEvaluate(xs2, 0, angle);
    packet->y1 = catmullRomEvaluate(ys2, 0, angle);
    packet->z1 = catmullRomEvaluate(zs2, 0, angle);
    packet->field0 = 0;
    packet->field4 = 0;
    packet->field30 = 30.0f;
    packet->field34 = 30.0f;
    packet->field2C = 0.0f;
    cameraQueueCommand(((GameB4080RailActor *)actor)->field_318, 7, (s32)packet);
}
typedef struct {
    f32 radiusSq;
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} GameB4080Entry;

typedef struct {
    u8 pad0[0x1745];
    s8 count;
    u8 pad1746[2];
    GameB4080Entry entries[8];
} GameB4080Table;

extern GameB4080Table *D_800D23B0;

void func_15089BB0(void) {
    D_800D23B0 = 0;
}
void *flagNodeData(s32);
void func_1508BC20(void);
extern f32 D_800872B0[], D_800872F8[];
extern s8 D_800872F0[], D_800E0BD0;
extern s32 D_800D2E48;

s32 func_15089BC0(void) {
    f32 *scales;
    s32 i;
    s32 id;
    void *resource;

    id = D_800D2E48;
    resource = flagNodeData(id);
    if (resource == NULL) return 0;
    switch (id) {
    case 0xB9:
        D_800D23B0 = resource;
        break;
    case 0xB8:
        D_800D23B0 = resource;
        break;
    case 0xBB:
        D_800D23B0 = resource;
        break;
    case 0xBA:
        D_800D23B0 = resource;
        break;
    case 0xB7:
        D_800D23B0 = resource;
        break;
    case 0xBD:
        D_800D23B0 = resource;
        break;
    case 0xBE:
        D_800D23B0 = resource;
        break;
    default:
        D_800D23B0 = 0;
        return 0;
    }
    func_1508BC20();
    *(s8 *)((u8 *)D_800D23B0 + 0x1700) = 0;
    *(s8 *)((u8 *)D_800D23B0 + 0x1701) = 0;
    *(s8 *)((u8 *)D_800D23B0 + 0x1703) = 0;
    *(s8 *)((u8 *)D_800D23B0 + 0x1702) = 0;
    *(s8 *)((u8 *)D_800D23B0 + 0x1704) = 0;
    *(s16 *)((u8 *)D_800D23B0 + 0x16BC) = id;
    *(f32 *)((u8 *)D_800D23B0 + 0x16B8) = D_800872B0[D_800E0BD0];
    *(s8 *)((u8 *)D_800D23B0 + 0x1745) = 0;
    scales = D_800872F8;
    for (i = 0; i < 16; i++) {
        *(s32 *)((u8 *)D_800D23B0 + i * 4 + 0x16C0) = 0;
        *(f32 *)((u8 *)D_800D23B0 + i * 4 + 0x1868) = scales[D_800E0BD0];
        *(f32 *)((u8 *)D_800D23B0 + i * 4 + 0x17A8) = 0.0f;
        *(f32 *)((u8 *)D_800D23B0 + i * 4 + 0x17E8) = 0.0f;
        *(f32 *)((u8 *)D_800D23B0 + i * 4 + 0x1828) = 0.0f;
    }
    *(s32 *)((u8 *)D_800D23B0 + 0xC) = D_800872F0[D_800E0BD0];
    return 0;
}


s32 func_15089F9C(s32 slot) {
    s32 *cursor;
    s32 mask;
    s32 count;
    s32 index;
    s32 result;
    s32 bit;
    f32 minimum;
    f32 maximum;
    f32 best;
    f32 distance;
    f32 value;
    GameB4080SearchActor *other;
    GameB4080SearchActor *actor;
    f32 dx;
    f32 dz;

    cursor = (s32 *)((u8 *)D_800D23B0 + 0xE64);
    mask = *(s32 *)((u8 *)D_800D23B0 + 0x14);
    count = *(s32 *)((u8 *)D_800D23B0 + 0x10);
    if (*(s32 *)((u8 *)D_800D23B0 + slot * 4 + 0x15C) == 0) {
        minimum = 750.0f;
        maximum = 3500.0f;
    } else {
        minimum = 1500.0f;
        maximum = 8000.0f;
    }
    best = -1000000.0f;
    result = -1;
    for (index = 0; index < count; index++) {
        bit = 1 << index;
        if (cursor[index] != 3 && (mask & bit) &&
            (*(s32 *)((u8 *)D_800D23B0 + slot * 4 + 0x16C0) & (bit << 16))) {
            other = (GameB4080SearchActor *)(&actors + index * 0x32C);
            if (other != NULL) {
                actor = (GameB4080SearchActor *)(&actors + slot * 0x32C);
                dx = actor->field14 - other->field14;
                dz = actor->field1C - other->field1C;
                distance = sqrtf(dx * dx + dz * dz);
            } else {
                distance = 32000.0f;
            }
            if (maximum < distance) {
                distance = maximum;
            }
            if (distance < minimum) {
                distance = minimum;
            }
            value = func_15047D60((distance - minimum) * (6.2831855f / (maximum - minimum)) + -1.5707964f) + 1.0f;
            if (best < value) {
                best = value;
                result = index;
            }
        }
    }
    return result;
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_B4080/func_1508A1BC.s")
#pragma GLOBAL_ASM("asm/nonmatchings/game_B4080/func_1508A6FC.s")
extern s32 D_8008FDD4;

s16 func_1508B194(s32 index) {
    s32 offset;

    if (index >= humanPlayerCount) {
        return 0;
    }
    offset = index * 0xC;
    return *(s16 *)((u8 *)(D_8008FDD4 + offset) + 0x70);
}

void func_1508B1D4(s32 index) {
    if (index < humanPlayerCount) {
        *(s16 *)((u8 *)(D_8008FDD4 + (index * 0xC)) + 0x70) = 0;
    }
}
void func_1508B20C(f32 x, f32 y, f32 z, f32 radius) {
    s32 i;

    if (D_800D23B0 != NULL) {
        if (D_800D23B0->count < 8) {
            i = D_800D23B0->count++;
            D_800D23B0->entries[i].x = x;
            D_800D23B0->entries[i].y = y;
            D_800D23B0->entries[i].z = z;
            D_800D23B0->entries[i].radiusSq = radius * radius;
        }
    }
}
void func_1508B2A8(u8 arg0, u8 *state) {
    u8 *entry;
    s32 i;
    s32 neighborIndex;
    u8 *mark;
    f32 dx;
    f32 dz;

    mark = (u8 *)state + (arg0 >> 3);
    mark[0x36] |= 1 << (arg0 & 3);
    entry = pathNodes + arg0 * 0x10;
    dx = (f32)*(s16 *)entry - *(f32 *)state;
    dz = (f32)*(s16 *)(entry + 4) - *(f32 *)(state + 4);
    dz = dx * dx + dz * dz;
    if (*(f32 *)(state + 8) < dz) {
        if (*(s16 *)(state + 0x2C) < 8) {
            state[0x2E + *(s16 *)(state + 0x2C)] = arg0;
            *(f32 *)(state + 0xC + *(s16 *)(state + 0x2C) * 4) = dz;
            *(s16 *)(state + 0x2C) += 1;
        }
    } else {
        for (i = 0; i < 5; i++) {
            if (entry[9 + i] != 0xFF) {
                neighborIndex = entry[9 + i] & 0xFF;
                if (i && i) {} // FAKE: deadsweep dead statement (steers uopt; replace with natural C)
                if (!(((u8 *)state + (neighborIndex >> 3))[0x36] & (1 << (neighborIndex & 3)))) {
                    func_1508B2A8(entry[9 + i], state);
                }
            }
        }
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/game_B4080/func_1508B3F8.s")
s32 func_1508C5B8(s32, s32);
void func_1508A1BC(void);

s32 func_1508B9BC(void) {
    s32 mode;
    s32 count;
    s32 *targets;
    u8 *weights;
    s32 winner;
    s32 minimum;
    s32 index;
    s32 cost;
    f32 distance;
    s32 current;
    s32 end;
    s32 *active;
    s32 *neighbors;
    s32 *costs;
    s32 cursor;
    f32 value;

    mode = 1;
    count = *(s32 *)((u8 *)D_800D23B0 + 0x10);
    current = *(s32 *)((u8 *)D_800D23B0 + 4);
    active = (s32 *)((u8 *)D_800D23B0 + 0x39C);
    neighbors = (s32 *)((u8 *)D_800D23B0 + 0x5DC);
    costs = (s32 *)((u8 *)D_800D23B0 + 0x9DC);
    targets = (s32 *)((u8 *)D_800D23B0 + 0x11C);
    if (count >= 9) {
        mode = 4;
    }
    func_1508C5B8(0, mode);
    func_1508A1BC();
    weights = (u8 *)D_800D23B0 + current * 16 + 0x15B4;
    winner = -1;
    minimum = 10000000;
    index = 0;
    if (count > 0) {
        do {
            if (active[index] > 0) {
                cost = -1;
                if (index != current) {
                    cursor = index * 16;
                    end = cursor + 16;
                    while (cursor < end && neighbors[cursor] != -1) {
                        if (neighbors[cursor] == current) {
                            cost = costs[cursor];
                            cursor = end;
                        } else {
                            cursor++;
                        }
                    }
                    if (cost != -1) {
                        value = (f32)(u32)weights[index] * 0.003921569f;
                        if (index == targets[current]) {
                            value *= 0.8f;
                        }
                        cost = (s32)((f32)cost * value);
                        if (cost < minimum) {
                            minimum = cost;
                            winner = index;
                        }
                    }
                }
            }
            index++;
        } while (index != count);
    }
    *(s32 *)((u8 *)D_800D23B0 + current * 4 + 0x49C) = winner;
    if (winner != -1) {
        f32 dx;
        f32 dz;
        GameB4080SearchActor *actor;
        GameB4080SearchActor *other;

        actor = (GameB4080SearchActor *)((u8 *)&actors + current * 0x32C);
        other = (GameB4080SearchActor *)((u8 *)&actors + winner * 0x32C);
        dx = actor->field14 - other->field14;
        dz = actor->field1C - other->field1C;
        distance = sqrtf(dx * dx + dz * dz);
        *(s32 *)((u8 *)D_800D23B0 + current * 4 + 0x45C) = (s32)distance;
    } else {
        *(s32 *)((u8 *)D_800D23B0 + current * 4 + 0x45C) = minimum;
    }
    return 0;
}

f32 randomUnitFloat(void);
extern s8 playerActorCount;

void func_1508BC20(void) {
    s32 row;
    s32 count;
    f32 roll;
    s32 index;
    s32 direction;
    s32 brightness;
    s32 baseStep;
    s32 step;
    s32 i;
    u8 *output;
    s8 used[16];

    count = playerActorCount;
    output = (u8 *)D_800D23B0 + 0x15B4;
    i = count >> 1;
    if (i < 2) i = 2;
    baseStep = 0xAA / i;
    row = 0;
    if (count > 0) {
        do {
            roll = count;
            for (i = 0; i < 16; i++) used[i] = 0;
            direction = -1;
            brightness = 0x55;
            step = baseStep;
            index = (s32)(randomUnitFloat() * roll);
            roll = randomUnitFloat();
            row++;
            if (roll > 0.5f) direction = 1;
            while (used[index] != 0) {
                index += direction;
                if (index < 0) index = count - 1;
                if (index >= count) index = 0;
            }
            used[index] = 1;
            for (i = 0; i < count; i++) {
                if (brightness < 0x100) output[index] = brightness;
                else output[index] = 0xFF;
                index++;
                if (index >= count) index = 0;
                brightness += step;
                if (brightness >= 0x100) step = -step;
            }
            output += 0x10;
        } while (row != count);
    }
}

#if 0 /* CONKER_DEFERRED_CANDIDATE func_1508BF14 CURRENT (4799) */
s32 func_1508BF14(void) {
    s32 spA4;
    s8 counters[16];
    s32 *sp6C;
    s32 *sp68;
    u8 *sp64;
    u8 *sp60;
    s32 *var_s7;
    s32 *var_t5;
    s32 temp_a1;
    s32 temp_a2;
    s32 temp_s3;
    s32 temp_s5;
    s32 temp_t6;
    s32 temp_t8;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_a2;
    s32 var_a3;
    s32 var_s0;
    s32 var_s1;
    s32 var_s6;
    s32 var_t1;
    s32 var_t1_2;
    s32 var_t4;
    s32 var_v0_3;
    s32 var_v1;
    s8 *temp_v0_3;
    u8 *temp_s4;
    u8 *temp_t2;
    u8 *weights;

    var_t1 = 0;
    temp_s3 = *(s32 *)((u8 *)D_800D23B0 + 0x10);
    sp6C = (void *)((u8 *)D_800D23B0 + 0x15C);
    sp68 = (void *)((u8 *)D_800D23B0 + 0x39C);
    temp_s4 = (void *)((u8 *)D_800D23B0 + 0xE64);
    sp64 = (void *)((u8 *)D_800D23B0 + 0x45C);
    sp60 = (void *)((u8 *)D_800D23B0 + 0x49C);
    temp_s5 = *(s32 *)(temp_s4 + (*(s32 *)((u8 *)D_800D23B0 + 4) * 4));
    temp_t2 = (void *)((u8 *)D_800D23B0 + 0x5DC);
    weights = (u8 *)((u8 *)D_800D23B0 + 0x9DC);
    for (var_t1 = 0; var_t1 < temp_s3; var_t1++) {
        counters[var_t1] = 0;
    }
    spA4 = 0;
    do {
        var_t1_2 = 0;
        if (temp_s3 > 0) {
            var_s6 = 0;
            var_s7 = sp6C;
            do {
                temp_v0 = *var_s7;
                var_s7 += 1;
                var_a0 = 0;
                if ((temp_v0 == 2) || (temp_v0 == 3)) {
                    var_a0 = 1;
                }
                if (((var_a0 != 0) && (spA4 == 0)) || ((var_a0 == 0) && (spA4 != 0))) {
                    var_s1 = -1;
                    var_s0 = 0x989680;
                    if (temp_s5 == *(s32 *)(temp_s4 + var_s6)) {
                        var_a3 = 0;
                        if (temp_s3 > 0) {
                            var_t4 = 0;
                            var_t5 = sp68;
                            do {
                                temp_t8 = *var_t5;
                                var_t5 += 1;
                                if (temp_t8 > 0) {
                                    temp_v0_2 = var_a3 * 0x10;
                                    var_a2 = -1;
                                    temp_a1 = temp_v0_2 + 0x10;
                                    if (temp_s5 != *(s32 *)(temp_s4 + var_t4)) {
                                        var_a0_2 = temp_v0_2;
                                        if (temp_v0_2 < temp_a1) {
                                            var_v0_3 = temp_v0_2 * 4;
                                            if (*(s32 *)(temp_t2 + (temp_v0_2 * 4)) != -1) {
                                                var_v1 = *(s32 *)(temp_t2 + var_v0_3);
loop_25:
                                                var_a0_2 += 1;
                                                if (var_t1_2 == var_v1) {
                                                    var_a2 = *(s32 *)(weights + var_v0_3);
                                                    var_a0_2 = temp_a1;
                                                }
                                                var_v0_3 = var_a0_2 * 4;
                                                if (var_a0_2 < temp_a1) {
                                                    var_v1 = *(s32 *)(temp_t2 + var_v0_3);
                                                    if (var_v1 != -1) {
                                                        goto loop_25;
                                                    }
                                                }
                                            }
                                        }
                                        if (var_a2 != -1) {
                                            temp_a2 = var_a2 << counters[var_a3];
                                            if (temp_a2 < var_s0) {
                                                var_s0 = temp_a2;
                                                var_s1 = var_a3;
                                            }
                                        }
                                    }
                                }
                                var_a3 += 1;
                                var_t4 += 4;
                            } while (var_a3 != temp_s3);
                        }
                        temp_v0_3 = &counters[var_s1];
                        *temp_v0_3 += 1;
                        *(s32 *)(sp64 + var_s6) = var_s0;
                        *(s32 *)(sp60 + var_s6) = var_s1;
                    }
                }
                var_t1_2 += 1;
                var_s6 += 4;
            } while (var_t1_2 != temp_s3);
        }
        temp_t6 = spA4 + 1;
        spA4 = temp_t6;
    } while (temp_t6 != 2);
    return 0;
}
#endif /* CONKER_DEFERRED_CANDIDATE func_1508BF14 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_B4080/func_1508BF14.s")
s32 func_1508C194(s32 unused) {
    return 0;
}
typedef struct GameB4080SightInner {
    u8 pad0[0x75];
    u8 kind75;
    u8 pad76[0xE];
    u8 flag84;
    u8 pad85[0x8F];
    s16 height114;
} GameB4080SightInner;

typedef struct GameB4080SightActor {
    s32 type;
    u8 pad4[0x10];
    f32 x;
    f32 y;
    f32 z;
    u8 pad20[0x184];
    s16 pointX;
    s16 pointY;
    s16 pointZ;
    u8 pad1AA[0x172];
    GameB4080SightInner *inner;
} GameB4080SightActor;

void *findActorBySpawnIndex(s32);
s32 func_150AC9C0(f32, f32, f32, f32, f32, f32, void *, s16 *,
                  f32 *, f32 *, f32 *, f32 *, s32 *, void *, f32);
f32 func_15086D94(f32, f32, f32, f32, f32);
extern s16 D_800872C4[];

void func_1508C1A4(s32 fromIndex, s32 toIndex) {
    s32 blocked;
    s32 seen;
    GameB4080SightActor *from;
    GameB4080SightActor *to;
    s32 fromFlag;
    s32 toFlag;
    GameB4080SightInner *fromInner;
    f32 distance;
    f32 hitX;
    f32 hitY;
    f32 hitZ;
    f32 hitDistance;
    f32 x0;
    f32 x1;
    f32 y0;
    f32 y1;
    f32 z0;
    f32 z1;

    seen = 0;
    blocked = 0;
    from = findActorBySpawnIndex(fromIndex & 0xFFFF0FFF);
    to = findActorBySpawnIndex(toIndex & 0xFFFF0FFF);
    if (from != NULL && to != NULL) {
        x0 = from->x;
        z0 = from->z;
        fromInner = from->inner;
        fromFlag = fromInner->flag84;
        if (fromFlag) {
            y0 = from->y + fromInner->height114 * 0.75f;
            if ((fromInner->kind75 & 0x7F) == 9) {
                y0 -= 50.0f;
            }
        } else if (from->type == 0x1F) {
            y0 = from->y + 80.0f;
        } else if (to->inner->flag84 && D_800872C4[D_800E0BD0] != -1) {
            x0 = from->pointX;
            y0 = from->pointY;
            z0 = from->pointZ;
        } else {
            y0 = from->y + 40.0f;
        }
        x1 = to->x;
        z1 = to->z;
        toFlag = to->inner->flag84;
        if (toFlag) {
            y1 = to->y + to->inner->height114 * 0.75f;
            if ((to->inner->kind75 & 0x7F) == 9) {
                y1 -= 50.0f;
            }
        } else if (to->type == 0x1F) {
            y1 = to->y + 80.0f;
        } else if (fromFlag && D_800872C4[D_800E0BD0] != -1) {
            x1 = to->pointX;
            y1 = to->pointY;
            z1 = to->pointZ;
        } else {
            y1 = to->y + 40.0f;
        }
        distance = sqrtf((x1 - x0) * (x1 - x0) + (y1 - y0) * (y1 - y0) +
                         (z1 - z0) * (z1 - z0));
        if (func_150AC9C0(x0, y0, z0, x1 - x0, y1 - y0, z1 - z0, NULL, NULL, &hitX,
                          &hitY, &hitZ, &hitDistance, NULL, NULL, 0.0f) == 0) {
            blocked = 1;
        } else if (distance < hitDistance) {
            blocked = 1;
        }
        seen = blocked;
        if (blocked && func_15086D94(x0, y0, z0, x1 - x0, z1 - z0) > 0.0f) {
            blocked = 0;
        }
    }
    if (blocked) {
        *(s32 *)((u8 *)D_800D23B0 + fromIndex * 4 + 0x16C0) |= 1 << toIndex;
        *(s32 *)((u8 *)D_800D23B0 + toIndex * 4 + 0x16C0) |= 1 << fromIndex;
    }
    if (seen) {
        *(s32 *)((u8 *)D_800D23B0 + fromIndex * 4 + 0x16C0) |= 0x10000 << toIndex;
        *(s32 *)((u8 *)D_800D23B0 + toIndex * 4 + 0x16C0) |= 0x10000 << fromIndex;
    }
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_B4080/func_1508C5B8.s")

s32 func_1508C9CC(void) {
    s8 current;
    s32 found;
    s32 scanned;
    void *actor;
    void *object;

    scanned = 0;
    found = -1;
    current = *(s8 *)((u8 *)D_800D23B0 + 0x1702);
    do {
        current += 1;
        if (current >= playerActorCount) {
            current = 0;
        }
        actor = (u8 *)&actors + current * 0x32C;
        if (*(s32 *)actor != 0) {
            object = *(void **)((u8 *)actor + 0x31C);
            if (object != 0 && *(u8 *)((u8 *)object + 0x84) != 0 &&
                !(D_800D18A0 & (1 << current))) {
                scanned = playerActorCount;
                found = current;
            }
        }
        scanned += 1;
    } while (scanned < playerActorCount);
    *(s8 *)((u8 *)D_800D23B0 + 0x1702) = current;
    return found;
}

s8 func_1508CA88(void) {
    (*(s8 *)((u8 *)D_800D23B0 + 0x1703))++;
    if (*(s8 *)((u8 *)D_800D23B0 + 0x1703) >= humanPlayerCount) {
        *(s8 *)((u8 *)D_800D23B0 + 0x1703) = 0;
    }
    return *(s8 *)((u8 *)D_800D23B0 + 0x1703);
}

typedef struct D11BLinkInput {
    u16 flags;
    s8 yawInput;
    s8 pitchInput;
} D11BLinkInput;

typedef struct D11BLink {
    u8 pad0[0x1A4];
    f32 height1A4;
    f32 height1A8;
    u8 pad1AC[0x1C0];
    D11BLinkInput *input36C;
} D11BLink;

typedef struct D11BAimState {
    u8 pad0[0x78];
    u8 kind78;
    u8 pad79[0xC];
    s8 yawInput85;
    s8 pitchInput86;
    u8 pad87[3];
    u16 flags8A;
    s16 field8C;
    s8 field8E;
    u8 field8F;
    f32 height90;
    u8 pad94[0xAC];
    f32 field140;
    u8 pad144[0x28];
    f32 yaw16C;
    f32 pitch170;
    f32 yaw174;
    f32 pitch178;
} D11BAimState;

typedef struct D11BActor {
    s32 type;
    u8 pad4[0x10];
    f32 x;
    f32 y;
    f32 z;
    u8 pad20[0xC];
    f32 prevX;
    u8 pad30[4];
    f32 prevZ;
    u8 pad38[8];
    f32 yaw40;
    u8 pad44[0x32];
    u16 angle76;
    u8 pad78[2];
    u16 angle7A;
    u8 pad7C[0x128];
    s16 pointX;
    s16 pointY;
    s16 pointZ;
    u8 pad1AA[0x16E];
    D11BLink *link;
    D11BAimState *state;
} D11BActor;

void wrapDegreesInPlace(f32 *);
void func_150DA5EC(void *, f32);
extern s32 elapsedFrameTicks;
extern s8 D_800872D8[];
extern f32 D_8009DA6C;
extern f32 D_8009DA70;
extern f32 D_8009DA74;
extern f32 D_8009DA78;
extern f32 D_8009DA7C;
extern f32 D_8009DA80;
extern f32 D_8009DA84;
extern f32 D_8009DA88;

#define D11B_TABLE_F32(offset, field) (*(f32 *)((u8 *)D_800D23B0 + (offset) + (field)))
#define D11B_TABLE_S32(offset, field) (*(s32 *)((u8 *)D_800D23B0 + (offset) + (field)))

s32 actorAimAtTarget(s32 actorIndex, s32 targetIndex, s32 arg2, s32 arg3, s32 speed, s32 arg5) {
    D11BActor *target;
    D11BActor *actor;
    f32 dx;
    f32 dy;
    f32 strafe;
    f32 blend;
    f32 angle;
    f32 current;
    f32 delta;
    f32 pitchDelta;
    f32 dz;
    f32 dist;
    f32 pitchRate;
    f32 yawRate;
    f32 *heightPtr;
    f32 aspect;
    f32 yOffset;
    s32 lock;
    s32 rotate;
    s32 mode;
    s32 offset;
    f32 amount;
    s32 kind;
    s32 hasLink;
    s32 result;
    D11BLink *link;
    f32 lead;

    rotate = 1;
    result = 0;
    actor = (D11BActor *)(&actors + actorIndex * 0x32C);
    aspect = renderViews->scale_y / renderViews->scale_x;
    if (targetIndex != -1) {
        link = actor->link;
        if (link != NULL) {
            hasLink = 1;
        } else {
            hasLink = 0;
        }
        kind = actor->state->kind78;
        if (kind == 9 || kind == 0x38 || kind == 0x15) {
            hasLink = 0;
        }
        target = findActorBySpawnIndex(targetIndex & 0xFFFF0FFF);
        if (target == NULL) {
            return 1;
        }
        lock = 0;
        mode = 0;
        if (kind == 0x24 || kind == 0x18 || kind == 0x23 || kind == 0x41) {
            lock = 1;
        } else if (kind == 9) {
            mode = 1;
        } else if (kind == 0x15 || kind == 0x1B || kind == 3) {
            mode = 1;
            if (kind != 0x1B) {
                mode = 3;
            }
            rotate = 0;
        } else if (kind == 0x38) {
            mode = 2;
        }
        if (kind == 3) {
            arg3 = 0;
        }
        yOffset = 40.0f;
        if (target->type == 0x1F) {
            arg3 = 0;
            yOffset = 80.0f;
        }
        dx = 0.0f;
        dz = 0.0f;
        if (*(s16 *)((u8 *)D_800D23B0 + 0x16BC) == 0xB9 || D_800E0BD0 >= 3) {
            switch (actor->state->kind78) {
            default:
                lead = 0.0f;
                break;
            case 0x18:
            case 0x41:
                lead = D_8009DA6C;
                break;
            case 0x14:
            case 0x3F:
                lead = D_8009DA70;
                break;
            case 0x1B:
                lead = D_8009DA74;
                break;
            case 0x16:
                lead = D_8009DA78;
                break;
            }
            if (lead != 0.0f) {
                dx = target->x - actor->x;
                dz = target->z - actor->z;
                dy = target->y - actor->y;
                dist = sqrtf(dx * dx + dy * dy + dz * dz);
                lead = dist * lead / *(f32 *)((u8 *)D_800D23B0 + 0x16B4);
                dx = (target->x - target->prevX) * lead;
                dz = (target->z - target->prevZ) * lead;
            }
        }
        offset = actorIndex * 4;
        if (arg3 == 0) {
            dx = (target->x + dx) - D11B_TABLE_F32(offset, 0x17A8);
            dz = (target->z + dz) - D11B_TABLE_F32(offset, 0x1828);
        } else {
            dx = ((f32)target->pointX + dx) - D11B_TABLE_F32(offset, 0x17A8);
            dz = ((f32)target->pointZ + dz) - D11B_TABLE_F32(offset, 0x1828);
        }
        blend = D11B_TABLE_F32(offset, 0x1868) * frameTicks;
        if (kind == 3) {
            blend = 1.0f;
            arg5 = 0;
            speed = 0;
        }
        if (blend > 1.0f) {
            blend = 1.0f;
        }
        D11B_TABLE_F32(offset, 0x17A8) += dx * blend;
        D11B_TABLE_F32(offset, 0x1828) += dz * blend;
        dx = D11B_TABLE_F32(offset, 0x17A8) - actor->x;
        dz = D11B_TABLE_F32(offset, 0x1828) - actor->z;
        dist = sqrtf(dx * dx + dz * dz);
        if (dist < 1.0f) {
            dist = 1.0f;
        } else {
            f32 oldDx;

            if ((dist < 100.0f || kind == 3) && arg5 != 0) {
                arg5 = 0;
                if (speed == 0) {
                    speed = 50;
                }
            }
            strafe = speed;
            if (kind == 9) {
                strafe *= 1.25f;
            }
            strafe /= dist;
            oldDx = dx;
            dx = dx - dz * strafe;
            dz += oldDx * strafe;
        }
        angle = (f32)(u32)yawFromXZDelta(dx, -dz, 0) * 0.005493164f;
        if (kind != 3) {
            current = actor->state->yaw16C;
        } else {
            current = actor->yaw40 - 90.0f;
        }
        angle = wrapDegrees(angle);
        current = wrapDegrees(current);
        delta = wrapDegrees(current - angle);
        if (delta > 180.0f) {
            delta = -360.0f + delta;
        }
        if (delta > 45.0f || delta < -45.0f) {
            result = 1;
        }
        if (arg3 == 0) {
            amount = ((target->y + yOffset) - arg5) - D11B_TABLE_F32(offset, 0x17E8);
        } else {
            amount = ((f32)target->pointY - arg5) - D11B_TABLE_F32(offset, 0x17E8);
        }
        D11B_TABLE_F32(offset, 0x17E8) += amount * blend;
        amount = actor->state->field140 - D11B_TABLE_F32(offset, 0x17E8);
        angle = (f32)(u32)yawFromXZDelta(dist, amount, 0) * 0.005493164f;
        current = actor->state->pitch170;
        while (angle > 180.0f) {
            angle -= 360.0f;
        }
        while (current > 180.0f) {
            current -= 360.0f;
        }
        pitchDelta = wrapDegrees(current - angle);
        while (pitchDelta > 180.0f) {
            pitchDelta -= 360.0f;
        }
        yawRate = delta * 8.0f;
        pitchRate = pitchDelta * 8.0f;
        if (yawRate < -90.0f) {
            yawRate = -90.0f;
        }
        if (yawRate > 90.0f) {
            yawRate = 90.0f;
        }
        if (pitchRate < -30.0f) {
            pitchRate = -30.0f;
        }
        if (pitchRate > 30.0f) {
            pitchRate = 30.0f;
        }
        amount = sqrtf(yawRate * yawRate + pitchRate * pitchRate);
        amount *= 1.5f;
        dz = amount - 20.0f;
        if (amount < 20.0f) {
            dz = 0.0f;
        }
        dz = -80.0f + dz;
        if (kind == 3) {
            dz = 35.0f;
            pitchRate = 0.0f;
        }
        if (rotate != 0) {
            heightPtr = &actor->state->height90;
            actor->state->yaw16C -= delta;
            actor->state->pitch170 = angle;
            wrapDegreesInPlace(&actor->state->yaw16C);
            actor->state->yaw174 = actor->state->yaw16C;
            actor->state->pitch178 = actor->state->pitch170;
            actor->state->yawInput85 = 0;
            actor->state->pitchInput86 = 0;
        } else if (hasLink != 0) {
            heightPtr = &link->height1A4;
            link->input36C->yawInput = yawRate;
            link->input36C->pitchInput = -pitchRate;
        } else {
            heightPtr = &actor->state->height90;
            actor->state->yawInput85 = yawRate;
            actor->state->pitchInput86 = -pitchRate;
        }
        if (mode != 0) {
            if (kind == 0x1B) {
                if (dz < -50.0f && (D11B_TABLE_S32(offset, 0x16C0) & (0x10001 << targetIndex))) {
                    actor->state->flags8A |= 0x2000;
                    actor->state->field8E = 2;
                }
            } else if (kind == 3) {
                f32 weight;

                weight = (dist - 136.0f) / 664.0f;
                if (weight < 0.0f) {
                    weight = 0.0f;
                }
                weight = func_15047D60((elapsedFrameTicks & 0x3F) * D_8009DA7C) * D_8009DA80 + weight;
                if (weight > 1.0f) {
                    weight = 1.0f;
                }
                weight = weight * D_8009DA84 + D_8009DA88;
                actor->state->pitchInput86 = 0;
                actor->state->yawInput85 = 0;
                actor->angle7A = actor->angle76 -= (s32)(yawRate * 16.0f);
                actor->yaw40 = (s16)(actor->angle7A + 0x4000) * 0.005493164f;
                func_150DA5EC(actor, weight);
            } else if (D11B_TABLE_S32(offset, 0x29C) >= 0) {
                actor->state->flags8A = 0x2000;
                if (mode == 1) {
                    actor->state->field8E = 2;
                    if (D_800872D8[D_800E0BD0] < D11B_TABLE_S32(offset, 0x29C)) {
                        actor->state->flags8A &= ~0x2000;
                        actor->state->field8E = 0;
                    }
                } else if (mode == 2) {
                    if (arg2 != 0) {
                        actor->state->field8E = 10;
                    } else {
                        actor->state->flags8A &= ~0x2000;
                    }
                } else {
                    actor->state->field8E = 2;
                }
            }
        } else if (arg2 != 0) {
            if (lock != 0) {
                actor->state->field8C = 0;
                actor->state->flags8A = 0;
            } else {
                actor->state->field8C = 0x2000;
                actor->state->field8F = 1;
            }
        } else if (lock != 0) {
            if (link != NULL) {
                link->input36C->flags |= 0x2000;
            }
            actor->state->flags8A = 0x2000;
            actor->state->field8E = 2;
        }
        actor->state->flags8A |= 0x10;
        actor->state->field8E = 1;
        *heightPtr += (dz - *heightPtr) * 0.125f;
        if (hasLink != 0) {
            link->height1A8 = link->height1A4 * aspect;
        }
        if (link != NULL) {
            link->input36C->flags |= 0x10;
        }
    }
    return result;
}
typedef struct GameB4080TargetState {
    u8 pad0[0x129];
    s8 target129;
    s8 active12A;
} GameB4080TargetState;

typedef struct GameB4080TargetActor {
    u8 pad0[0x14];
    f32 x14;
    u8 pad18[4];
    f32 z1C;
    u8 pad20[0x2FC];
    GameB4080TargetState *state31C;
} GameB4080TargetActor;

void func_1508EB90(s32, s32, s32);
extern s8 D_800872E8[];
extern s16 D_80087320[];

extern f32 D_8009DA8C;

#define D8BG_ACTOR(i) ((GameB4080TargetActor *)(&actors + (i) * 0x32C))

s32 func_1508D850(s32 arg0) {
    s32 *targets;
    s32 *timers;
    f32 dist;
    s32 *timer;
    s32 *target;
    s32 targetIndex;
    s32 offset;
    s32 limit;
    s32 band;
    GameB4080TargetActor *actor;

    actor = D8BG_ACTOR(arg0);
    targets = (s32 *)((u8 *)D_800D23B0 + 0x11C);
    timers = (s32 *)((u8 *)D_800D23B0 + 0x29C);
    offset = arg0 * 4;
    target = (s32 *)((u8 *)targets + offset);
    actor->state31C->target129 = *target;
    targetIndex = *target;
    if (targetIndex < 0) {
        return 0;
    }
    dist = sqrtf((D8BG_ACTOR(targetIndex)->x14 - actor->x14) * (D8BG_ACTOR(targetIndex)->x14 - actor->x14)
               + (D8BG_ACTOR(targetIndex)->z1C - actor->z1C) * (D8BG_ACTOR(targetIndex)->z1C - actor->z1C));
    if (D_8009DA8C < dist) {
        band = 0;
    } else if (dist > 2000.0f) {
        band = 1;
    } else {
        band = 2;
    }
    limit = D_80087320[D_800E0BD0 * 3 + band];
    timer = (s32 *)((u8 *)timers + offset);
    if (limit < *timer) {
        *timer = 0;
        if (*(s32 *)((u8 *)D_800D23B0 + offset + 0x16C0) & (0x10000 << *target)) {
            func_1508EB90(arg0, 0x61, 0x2000);
        }
    }
    if (*timer == 0) {
        actor->state31C->active12A = 0;
        if (D_800872E8[D_800E0BD0] < (s32)(randomUnitFloat() * 100.0f)) {
            actor->state31C->active12A = 1;
        }
    }
}

s32 func_1508DA1C(void) {
    s32 *p0;
    s32 *p1;
    s32 *p2;
    s32 *p3;
    s32 *p4;
    s32 *p5;
    s32 i;

    p0 = (s32 *)((u8 *)D_800D23B0 + 0xEB0);
    p1 = (s32 *)((u8 *)D_800D23B0 + 0xF70);
    p2 = (s32 *)((u8 *)D_800D23B0 + 0xFF0);
    p3 = (s32 *)((u8 *)D_800D23B0 + 0x1070);
    p4 = (s32 *)((u8 *)D_800D23B0 + 0x10F0);
    p5 = (s32 *)((u8 *)D_800D23B0 + 0x12F4);
    for (i = 0; i < *(s32 *)((u8 *)D_800D23B0 + 0x10); i++) {
        p0[i] = -1;
    }
    for (i = 0; i < *(s32 *)((u8 *)D_800D23B0 + 0xEA4); i++) {
        p1[i] = -1;
        p2[i] = 0;
        p4[i] = -1;
        p3[i] = 1;
        p5[i] = 0;
    }
    /* No return value: game_CB3D0.c returns this s32 result; the live v0 at exit sets the walker-copy order. */
}
s32 func_1508DAEC(s32 slot, s32 arg1) {
    s32 *base;
    u8 *entry;
    u8 *actor;
    s32 current;
    s32 offset;
    s32 value;

    base = (s32 *)D_800D23B0;
    if (base == 0) {
        return 0;
    }
    current = (base + slot)[0x3AC];
    if (current >= 0) {
        if (arg1 < 0) {
            return 1;
        }
        (base + slot)[0x3AC] = -1;
        offset = current * 4;
        entry = (u8 *)D_800D23B0 + offset;
        if (!(*(s32 *)(entry + 0x11F4) & 2)) {
            *(s32 *)(entry + 0xF70) = -1;
            *(s32 *)((u8 *)D_800D23B0 + offset + 0x10F0) = -1;
            actor = &actors + (slot * 0x32C);
            value = *(s32 *)((u8 *)D_800D23B0 + 0xEAC);
            if (arg1 == 1) {
                *(s32 *)((u8 *)D_800D23B0 + offset + 0x12F4) = 0x12C;
                *(s32 *)((u8 *)D_800D23B0 + offset + 0x1374) =
                    (s32)*(f32 *)(actor + 0x14);
                *(s32 *)((u8 *)D_800D23B0 + offset + 0x13F4) =
                    (s32)(*(f32 *)(actor + 0x18) + 50.0f);
                *(s32 *)((u8 *)D_800D23B0 + offset + 0x1474) =
                    (s32)*(f32 *)(actor + 0x1C);
                value = 4;
            }
            *(s32 *)((u8 *)D_800D23B0 + offset + 0x1070) = value;
        }
    }
    return 0;
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_B4080/func_1508DC24.s")
void func_1508E6C8(void) {

}
s32 func_1508E6D0(s32 arg0) {
    switch (arg0) {
    case 0x3F:
        return 0x708;
    case 0x14:
        return 0xC80;
    case 0x22:
        return 0x1F4;
    case 0x23:
        return 0x2710;
    case 0x16:
        return 0x186A0;
    case 0x15:
        return 0x1F4;
    case 0x21:
        return 0x1F4;
    case 0x24:
        return 0x186A0;
    case 0x19:
    case 0x40:
        return 0x1F4;
    case 0x9:
        return 0x1388;
    case 0x38:
        return 0x1388;
    case 0x18:
    case 0x41:
        return 0x186A0;
    case 0x3:
        return 0x2EE;
    case 0x37:
        return 0x5DC;
    default:
        return 0x186A0;
    }
}
s32 func_1508E780(s32 arg0) {
    if (*(s16 *)((u8 *)D_800D23B0 + 0x16BC) != 0xB8) {
        switch (arg0) {                             /* switch 1 */
        case 0x14:                                  /* switch 1 */
            return 0x28;
        case 0x3F:                                  /* switch 1 */
            return 0x2F;
        case 0x22:                                  /* switch 1 */
            return 0x56;
        case 0x23:                                  /* switch 1 */
            return 0x16;
        case 0x16:                                  /* switch 1 */
            return 0x24;
        case 0x15:                                  /* switch 1 */
            return 0x4B;
        case 0x21:                                  /* switch 1 */
            return 0x58;
        case 0x24:                                  /* switch 1 */
            return 0x63;
        case 0x19:                                  /* switch 1 */
            return 0x57;
        case 0x40:                                  /* switch 1 */
            return 0x21;
        case 0x9:                                   /* switch 1 */
            return 0x1D;
        case 0x38:                                  /* switch 1 */
            return 0x7B;
        case 0x39:                                  /* switch 1 */
            return 0x82;
        case 0x37:                                  /* switch 1 */
            return 0x85;
        case 0x18:                                  /* switch 1 */
            return 0x55;
        case 0x41:                                  /* switch 1 */
            return 0x2E;
        case 0x25:                                  /* switch 1 */
            return 0x1060;
        default:                                    /* switch 1 */
            return -1;
        }
    } else {
        switch (arg0) {                             /* switch 2; irregular */
        case 8:                                     /* switch 2 */
            return -1;
        case 1:                                     /* switch 2 */
            return 0x105C;
        case 16:                                    /* switch 2 */
            return 0x1019;
        case 2:                                     /* switch 2 */
            return 0x1059;
        default:                                    /* switch 2 */
            return -1;
        }
    }
}

typedef struct D8ARPlayerTables {
    u8 pad0[0x18];
    s32 f18;
    u8 pad1C[0x9C - 0x1C];
    s32 a9C[0xC0];
    s32 a39C[0x10];
    s32 a3DC[0x2B5];
    s32 aEB0[0x30];
    s32 aF70[0x1D4];
    s32 a16C0[0x10];
} D8ARPlayerTables;

typedef struct D8ARActorInner {
    u8 pad0[0x84];
    u8 f84;
    u8 pad85[0x1AA - 0x85];
    s16 s1AA;
    u8 pad1AC[3];
    u8 f1AF;
} D8ARActorInner;

typedef struct D8ARActor {
    u8 pad0[0x3B];
    u8 f3B;
    u8 pad3C[0x125 - 0x3C];
    u8 f125;
    u8 pad126[0x13C - 0x126];
    u8 f13C;
    u8 pad13D[0x318 - 0x13D];
    struct CameraCameraTargetState *f318;
    D8ARActorInner *inner;
    u8 pad320[0x32C - 0x320];
} D8ARActor;

#define D8AR_TABLES ((D8ARPlayerTables *)D_800D23B0)
#define D8AR_ACTORS ((D8ARActor *)&actors)

s32 func_150859AC(s16, s16);
void func_15085710(s16, s16, s32);
void func_15062800(void *, void *);
extern u8 viewWipeSize[];
extern u16 viewWipeClosingMask;
extern s32 currentLevel;
extern s8 D_8008FD94;

s32 func_1508E89C(s32 arg0, s32 arg1) {
    s32 actorIndex;
    s32 savedS1AA;
    void *flagData;
    u8 *slot;
    u8 otherActor;
    D8ARActor *actor;

    actor = &D8AR_ACTORS[arg0];
    if (viewWipeSize[arg0] >= 0x33) {
        if (!(viewWipeClosingMask & (1 << arg0))) {
            viewWipeClosingMask |= 1 << arg0;
            D_800D18A0 &= ~(1 << arg0);
            D_800D18A0 |= 1 << arg1;
            func_15085710(arg0, 2, func_150859AC(arg1, 3));
            func_15085710(arg1, 2, 0);
            if (D8AR_TABLES->f18 != 0) {
                D8AR_TABLES->f18 &= ~(1 << arg0);
                D8AR_TABLES->f18 |= 1 << arg1;
            }
            if (D8AR_TABLES->a9C) {
                D8AR_TABLES->a9C[arg0] = D8AR_TABLES->a9C[arg1];
            }
            if (D8AR_TABLES->a39C) {
                D8AR_TABLES->a39C[arg0] = D8AR_TABLES->a39C[arg1];
            }
            if (D8AR_TABLES->a3DC) {
                D8AR_TABLES->a3DC[arg0] = D8AR_TABLES->a3DC[arg1];
            }
            if (D8AR_TABLES->aEB0) {
                D8AR_TABLES->aEB0[arg0] = D8AR_TABLES->aEB0[arg1];
                if (D8AR_TABLES->aEB0[arg0] >= 0) {
                    D8AR_TABLES->aF70[D8AR_TABLES->aEB0[arg0]] = arg0;
                }
            }
            D8AR_TABLES->a16C0[arg0] = D8AR_TABLES->a16C0[arg1];
            savedS1AA = actor->inner->s1AA;
            func_15062800(&D8AR_ACTORS[arg1], actor);
            if (currentLevel == 0x3F) {
                if (actor->f13C >= 0x64) {
                    otherActor = actor->f13C - 0x64;
                    flagData = flagNodeData(D_800D2E48);
                    if (flagData != 0) {
                        s32 entry;

                        actorIndex = actor - D8AR_ACTORS;
                        entry = D8AR_ACTORS[otherActor].f3B - 0x14;
                        slot = (u8 *)flagData + entry * 4;
                        *(s32 *)(slot + 0x24B8) = actorIndex | 0x2000;
                        *(s32 *)(slot + 0x24DC) = actorIndex;
                    }
                }
            }
            actor->inner->f84 = 0;
            actor->f125 = 0x5A;
            actor->inner->s1AA = savedS1AA;
            actor->inner->f1AF = 0x40;
            func_15128774(actor->f318, (struct CameraCameraTarget *)actor);
            D_8008FD94 += 1;
        }
    }
    return 0;
}
typedef struct {
    u8 field_0;
    u8 pad_1[0x32B];
} GameB4080EntityIdRecord;

extern GameB4080EntityIdRecord D_800CC40F[];
void commandDispatch(s32, s32, s32, s32);

void func_1508EB90(s32 actorIndex, s32 commandType, s32 arg2) {
    u8 spawnIndex;

    spawnIndex = D_800CC40F[actorIndex].field_0;
    commandDispatch(1, spawnIndex | 0x2000, commandType, arg2);
}
void func_1508EBF8(s32 actorIndex, s32 arg1) {
    u8 spawnIndex;

    spawnIndex = D_800CC40F[actorIndex].field_0;
    commandDispatch(1, spawnIndex | 0x2000, 0x14, arg1);
}
void func_1508EC5C(s32 actorIndex, s32 arg1) {
    u8 spawnIndex;

    spawnIndex = D_800CC40F[actorIndex].field_0;
    commandDispatch(1, spawnIndex | 0x2000, 0x61, arg1);
}
extern u32 descriptorGroupCount;
extern void *descriptorGroups;

typedef struct GameB4080Group {
    u16 unk0;
    u16 count;
    s32 unk4;
    u16 entries[8];
} GameB4080Group;

s32 descriptorGroupFindLinked(u16 type, u16 id, u16 wantedType) {
    u32 i;
    u32 j;
    u32 k;
    u16 key;

    key = (type << 12) + id;
    for (i = 0; i < descriptorGroupCount; i++) {
        for (j = 0; j < ((GameB4080Group *)descriptorGroups)[i].count; j++) {
            if (key == ((GameB4080Group *)descriptorGroups)[i].entries[j]) {
                for (k = 0; k < ((GameB4080Group *)descriptorGroups)[i].count; k++) {
                    if (wantedType == (((GameB4080Group *)descriptorGroups)[i].entries[k] >> 12) && k != j) {
                        return ((GameB4080Group *)descriptorGroups)[i].entries[k] & 0xFFF;
                    }
                }
                return -1;
            }
        }
    }
    return -1;
}

void descriptorGroupClear(u32 index) {
    s32 offset;

    if (index < (u32) descriptorGroupCount) {
        offset = index * 0x18;
        *(s16 *)((u8 *)descriptorGroups + offset + 2) = 0;
        *(s32 *)((u8 *)descriptorGroups + offset + 4) = 0;
        *(s16 *)((u8 *)descriptorGroups + offset) = 0;
    }
}
void proximitySphereRemove(s32);
void placedObjectDelete(u32);


void descriptorGroupRemoveByKey(u16 type, u16 id) {
    u32 i;
    u32 j;
    s32 operand;
    u16 key;

    key = (type << 12) + id;
    for (i = 0; i < descriptorGroupCount; i++) {
        for (j = 0; j < ((GameB4080Group *)descriptorGroups)[i].count; j++) {
            if (((GameB4080Group *)descriptorGroups)[i].entries[j] == key) {
                for (j = 0; j < ((GameB4080Group *)descriptorGroups)[i].count; j++) {
                    operand = ((GameB4080Group *)descriptorGroups)[i].entries[j] & 0xFFF;
                    switch (((GameB4080Group *)descriptorGroups)[i].entries[j] >> 12) {
                    case 2:
                        placedObjectDelete(operand);
                        break;
                    case 3:
                        proximitySphereRemove(operand);
                        break;
                    }
                }
                descriptorGroupClear(i);
                return;
            }
        }
    }
}
