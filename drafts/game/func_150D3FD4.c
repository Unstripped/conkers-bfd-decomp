// func_150D3FD4 (src/game/game_100810.c): stage 6 (D8M, base 3e32e17f): full=6 text=6 reloc=0 shape=6 (210 vs 211), frame 0x90, every register matches; only the loop-2 latch schedule differs (target: lwc1 length before swc1 weight, lb head + bnel/addiu likely slot; ours: sub.s in a bne delay slot). 2 FAKEs. Derived rules: (1) the total/inverse home stores sit in a join block after the inverse if/else (empty {} or any block there; else uopt sinks them into both arms, +1 insn); (2) segment is the from->length ilod item, not a local (a local makes to/head interfere in the segment block: to v1 instead of v0, ratio f0); (3) loop 2 uses its own index local i (v0) and pointer (v1), loop 1 index/previous a0/a1; remaining reuses x1 (only f0 var of loop 1) to keep 19 named words + 3 spilltemp slots = Mmt 88; (4) from (v1) outranks index (a0) only with an extra block in the index range (deadsweep dead read after index = tail - 1); (5) loop-2 latch: as1probe scan finds a label before the head reload (full 0): a real block boundary before the do-while test (no-code label test:; or a block-scoped loop-2 pointer local fix it) but a label adds a uopt block that drops x1 (reused) below ratio, and a block-scoped pointer costs a frame word (0x98). Next: find the 20th-word saving (a named word the original did not have) so remaining can be its own local and the loop-2 body a scope with its own sample pointer.
#include "types.h"
#include "game_functions.h"

extern f32 D_800A0A10;
extern u8 D_800C35EA;
extern void *cameras;
typedef struct D8HTrailSample {
    Vec3f position;
    f32 length;
    f32 weight;
} D8HTrailSample;

typedef struct D8HTrailTrack {
    u8 *id;
    u8 pad04[0x10];
    f32 field14;
} D8HTrailTrack;

typedef struct D8HTrail {
    u8 pad00[0x25];
    u8 capacity;
    u8 pad26[6];
    s8 count;
    s8 head;
    s8 tail;
    u8 pad2F[0x65];
    D8HTrailSample *samples;
    D8HTrailTrack *track;
} D8HTrail;

s32 func_150D3FD4(D8HTrail *arg0) {
    D8HTrailTrack *track;
    D8HTrailSample *samples;
    f32 total;
    f32 inverse;
    u8 *velocity;
    f32 distance;
    f32 limit;
    f32 ratio;
    s32 index;
    s32 previous;
    s32 i;
    D8HTrailSample *from;
    D8HTrailSample *to;
    f32 x1, y1, z1;
    f32 dx, dy, dz;

    track = arg0->track;
    samples = arg0->samples;
    if (D_800C35EA != 1) {
        if (func_1515C0F8((struct Game1890A0State *)track->id, &velocity) != 0) {
            distance = vec3Length(velocity);
        } else {
            distance = 0.0f;
        }
    } else if (*(s32 *)((u8 *)cameras + 0x5F0) & 4) {
        distance = 0.0f;
    } else {
        distance = 128.0f;
    }
    if (distance < 10.0f) {
        limit = 0.0f;
    } else if (distance > 70.0f) {
        limit = 600.0f;
    } else {
        limit = (distance - 10.0f) * D_800A0A10 * 600.0f;
    }
    if (arg0->count >= 2) {
        total = 0.0f;
        index = arg0->tail - 1;
        if (D_800C35EA && D_800C35EA) {}  // FAKE: dead read adds blocks to the live range of index so the from address (v1) outranks index (a0)
        if (index < 0) {
            index = arg0->capacity - 1;
        }
        while (index != arg0->head) {
            previous = index;
            index--;
            if (index < 0) {
                index = arg0->capacity - 1;
            }
            from = &samples[previous];
            total += from->length;
            if (limit < total) {
                if (from->length) {
                    ratio = (total - limit) / from->length;
                    to = &samples[index];
                    x1 = to->position.x;
                    y1 = to->position.y;
                    z1 = to->position.z;
                    dx = x1 - from->position.x;
                    dy = y1 - from->position.y;
                    dz = z1 - from->position.z;
                    to->position.x = x1 - dx * ratio;
                    to->position.y = y1 - dy * ratio;
                    to->position.z = z1 - dz * ratio;
                    from->length *= 1.0f - ratio;
                }
                total = limit;
                while (index != arg0->head) {
                    arg0->head++;
                    if (arg0->head == arg0->capacity) {
                        arg0->head = 0;
                    }
                    arg0->count--;
                }
            }
        }
        if (total) {
            inverse = 1.0f / total;
        } else {
            inverse = 0.0f;
        }
        {
        } // FAKE: empty block gives the then-arm a join block for the total/inverse home stores
    }
    if (arg0->count >= 2) {
        i = arg0->tail;
        x1 = total;
        distance = track->field14 * inverse;
        do {
            i--;
            if (i < 0) {
                i = arg0->capacity - 1;
            }
            from = &samples[i];
            from->weight = x1 * distance;
            x1 -= from->length;
        } while (i != arg0->head);
    }
    return 1;
}
