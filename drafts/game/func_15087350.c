// func_15087350 (src/game/game_B4080.c): stage 3: full=355 text=339 reloc=6 shape=169 (D10N lever pass, base 663c2514; C unchanged from D10A): 600 vs 604 insns, frame 0x1D8 vs 0x1C8. Frame accounted (D10F spill.py on -l4/-l6 + target homes): every home from z0 (0x1C0, 8 below the frame top in both) down to scores (0x70; ours 0x80) has identical offsets relative to the frame top, and both frames hold 9 temp words (72..104), so the 16 bytes are 4 DECLARED words too many, all BELOW scores: the target has exactly one word (0x6C) where the draft declares moving, e, i, j, sorted (5 words); the target's 9 unreferenced named slots are 0x1C4, 0x1A4, 0x198, 0x194, 0x160, 0x15B, 0x159, 0xB0, 0x6C (draft: mag, z, temp, gain, entry, count, tmpOrder, x + the 5). Merging tried: e->entry, sorted->moving, j->inline i+1 each fix the frame size but change codegen (586-594 insns, full 401-430): the target reuses variables in a way not yet found. Temp ORDER: spill.py slot 0 = bit 3 uilod(pathProgressEntries) (region nodes 0,2: the NULL test and the entry sum), slot 1 = index*0x84; the target has index*0x84 at the top slot (0x68). Writing 'entry = index*0x84 + pathProgressEntries;' BEFORE the NULL test fixes the slot (umpy bit first) but hoists the multiply above the load (359). Still open from D10A: dist call-crossing piece in f18, z0 memory in the else arm, progressBoundCount-1 hoist, D_8009D9FC address not coloured.
#include "game_path.h"

typedef struct D10NProgressEntry {
    f32 lateral;
    f32 targetLateral;
    f32 phase;
    f32 dirX;
    f32 dirZ;
    f32 speed;
    s32 previousTime;
    s32 elapsed;
    s32 lastTime;
    s16 steps;
    s8 length;
    s8 lap;
    s8 bestLap;
    s8 place;
    s8 finishPlace;
    u8 previousNode, node, nextNode, followingNode;
    s8 group;
    s8 computer;
    s8 actor;
    s8 ticks;
    s8 nextTicks;
    u8 pad34[0x14];
    u8 active;
    u8 pad49[0x3B];
} D10NProgressEntry;

typedef struct D10NProgressActor {
    u8 pad0[0x14];
    f32 x, y, z;
    f32 speed;
    u8 pad24[8];
    f32 nextX, nextY, nextZ;
    u8 pad38[0xC];
    f32 boost;
    u8 pad48[0xF7];
    u8 pointIndex;
    u8 pad140[0xDE];
    u8 flag21E;
    u8 pad21F[0xFD];
    u8 *script;
} D10NProgressActor;

extern s8 pathProgressUpdated;
extern u8 actors;
extern s8 pathNodeLaunchKind;
extern u16 D_800D18A0;
extern s32 frameTicks;
extern f32 D_800CC310;
extern f32 D_800D239C, D_800D23A0, D_800D23A4;
extern f32 D_8009D9E0, D_8009D9E4, D_8009D9E8, D_8009D9FC;
extern f64 D_8009D9F0;
void pathProgressControlPoints(f32 *, f32 *, f32 *, f32 *);
f32 catmullRomEvaluate(f32 *, s32, f32);
f32 catmullRomEvaluateWithSlope(f32 *, s32, f32, f32 *);
s32 advanceProgressEntry(void *rawEntry, f32 advance);
s32 pathProgressStartScript(u8 *entry, u8 *actor, s32 scriptId);
void func_10023A10(void *, void *, s32);
f32 func_15047C00(f32);
f32 func_15047D60(f32);
void hudLayoutSetFlags(u8);

void func_15087350(s32 index, s32 arg1, f32 arg2) {
    f32 mag;
    f32 z0;
    f32 actorX;
    f32 actorZ;
    f32 dx;
    f32 dz;
    f32 d;
    f32 dist;
    f32 z;
    f32 lastDist;
    f32 segLen;
    f32 temp;
    f32 gain;
    f32 xs[4];
    f32 ys[4];
    f32 zs[4];
    D10NProgressEntry *entry;
    D10NProgressActor *actor;
    s8 count;
    s8 again;
    s8 tmpOrder;
    D10NProgressEntry copy;
    s8 order[32];
    f32 x;
    f32 scores[16];
    s32 moving;
    D10NProgressEntry *e;
    s32 i;
    s32 j;
    s32 sorted;

    count = 0;
    if (pathProgressEntries == 0) {
        return;
    }
    entry = (D10NProgressEntry *)(index * 0x84 + pathProgressEntries);
    actor = (D10NProgressActor *)(entry->actor * 0x32C + &actors);
    actorX = actor->x;
    pathNodeLaunchKind = 0;
    actorZ = actor->z;
    if (entry->computer == 0) {
        entry->lateral = 0.5f;
    } else {
        x = (entry->targetLateral - entry->lateral) * 0.125f;
        if (D_8009D9E0 < x) {
            x = D_8009D9E0;
        }
        if (x < D_8009D9E4) {
            x = D_8009D9E4;
        }
        entry->lateral += x;
    }
    gain = 0.75f;
    again = 1;
    lastDist = D_8009D9E8;
    do {
        moving = 0;
        if (again) {
            pathProgressControlPoints((f32 *)entry, xs, ys, zs);
            dx = xs[2] - xs[1];
            dz = zs[2] - zs[1];
            segLen = sqrtf(dx * dx + dz * dz);
        }
        x = catmullRomEvaluateWithSlope(xs, 0, entry->phase, &dx);
        z = catmullRomEvaluateWithSlope(zs, 0, entry->phase, &dz);
        temp = -1.0f / sqrtf(dx * dx + dz * dz);
        dx *= temp;
        dz *= temp;
        entry->dirX = dx;
        entry->dirZ = dz;
        d = -(x * dx + z * dz);
        dist = dx * actorX + dz * actorZ + d;
        if (dist < -50.0f || dist > 50.0f) {
            mag = dist;
            if (dist < 0.0f) {
                mag = -dist;
            }
            if (lastDist < mag) {
                gain *= 0.5f;
            }
            lastDist = mag;
            moving = 1;
            temp = dist * gain / segLen;
            if (temp < -0.5f) {
                temp = -0.5f;
            }
            if (temp > 0.5f) {
                temp = 0.5f;
            }
            again = advanceProgressEntry(entry, -temp);
        }
        count++;
        if (count >= 11) {
            moving = 0;
        }
    } while (moving);
    hudLayoutSetFlags(0x80);
    entry->ticks = entry->nextTicks;
    entry->nextTicks = frameTicks;
    entry->speed = (actor->nextX * dx + dz * actor->nextZ + d - dist) * 4.0f / entry->ticks;
    if (entry->computer != 0) {
        func_10023A10(entry, &copy, 0x84);
        advanceProgressEntry(&copy, arg2 + arg2);
        pathProgressControlPoints((f32 *)&copy, xs, ys, zs);
        D_800D239C = catmullRomEvaluate(xs, 0, copy.phase);
        D_800D23A0 = catmullRomEvaluate(ys, 0, copy.phase);
        D_800D23A4 = catmullRomEvaluate(zs, 0, copy.phase);
        if (index < progressBoundCount) {
            if (arg1 == 0) {
                x = D_800CC310 * D_8009D9F0;
                D_800D239C = func_15047D60(x) * 300.0f + actor->x;
                D_800D23A0 = actor->y;
                D_800D23A4 = func_15047C00(x) * 300.0f + actor->z;
            }
            pathPointTables[actor->pointIndex][1].x = D_800D239C;
            pathPointTables[actor->pointIndex][1].y = D_800D23A0;
            pathPointTables[actor->pointIndex][1].z = D_800D23A4;
            actor->boost = arg1;
            if (pathNodeLaunchKind == 1) {
                actor->speed = 75.0f;
            } else if (pathNodeLaunchKind == 2) {
                actor->speed = 55.0f;
            } else if (pathNodeLaunchKind == 3) {
                actor->speed = 65.0f;
            }
            actor->flag21E = 0;
        }
    } else {
        entry->lateral = 0.0f;
        pathProgressControlPoints((f32 *)entry, xs, ys, zs);
        x = catmullRomEvaluate(xs, 0, entry->phase);
        z0 = catmullRomEvaluate(zs, 0, entry->phase);
        entry->lateral = 1.0f;
        pathProgressControlPoints((f32 *)entry, xs, ys, zs);
        dx = catmullRomEvaluate(xs, 0, entry->phase) - x;
        dz = catmullRomEvaluate(zs, 0, entry->phase) - z0;
        mag = sqrtf(dx * dx + dz * dz);
        if (mag > 1.0f) {
            temp = 1.0f / mag;
            dx *= temp;
            dz *= temp;
            entry->lateral = ((dx * actorX + dz * actorZ) - (dx * x + dz * z0)) * temp;
        } else {
            entry->lateral = 0.0f;
        }
    }
    entry->active = arg1;
    pathProgressUpdated = 1;
    if (entry->computer == 0 && entry->active > 0 && !(D_800D18A0 & (1 << entry->actor))) {
        entry->elapsed += frameTicks;
    }
    if (entry->computer >= 2 && actor->script[0x84] == 0) {
        pathProgressStartScript((u8 *)entry, (u8 *)actor, 0xD);
    }
    if (index == 0) {
        e = (D10NProgressEntry *)pathProgressEntries;
        for (i = 0; i < progressBoundCount; i++) {
            order[i] = i;
            scores[i] = e->phase + e->steps;
            if (e->finishPlace != 0x7F) {
                scores[i] += 30000.0f - e->finishPlace * 1000.0f;
            }
            if (D_800D18A0 & (1 << e->actor)) {
                scores[i] -= D_8009D9FC;
            }
            e++;
        }
        do {
            sorted = 1;
            for (i = 0; i < progressBoundCount - 1; i++) {
                j = i + 1;
                if (scores[i] < scores[j]) {
                    tmpOrder = order[i];
                    order[i] = order[j];
                    temp = scores[i];
                    scores[i] = scores[j];
                    sorted = 0;
                    scores[j] = temp;
                    order[j] = tmpOrder;
                }
            }
        } while (!sorted);
        for (i = 0; i < progressBoundCount; i++) {
            ((D10NProgressEntry *)(order[i] * 0x84 + pathProgressEntries))->place = i + 1;
        }
    }
}
