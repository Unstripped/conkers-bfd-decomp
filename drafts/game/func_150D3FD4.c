// func_150D3FD4 (src/game/game_100810.c): stage 3: full=57 text=57 reloc=0 shape=16 (212 vs 211 lines); frame 0x90 and fs0-fs3 match (implicit if (segment)/if (total) zero tests keep 0.0 uncoloured; x1/y1/z1 + dx/dy/dz with direct from-> loads give dy/dz callee-saved); remaining: ratio colours f0 before x1..z1 (target f14), previous/from v1/a1 swapped, total stored in both inverse arms (+1 insn) instead of at the join, loop-2 as1 delay-slot choice (bnel rotation)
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
    f32 segment;
    s32 index;
    s32 previous;
    D8HTrailSample *from;
    D8HTrailSample *to;
    f32 x1, y1, z1;
    f32 dx, dy, dz;
    f32 remaining;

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
            segment = from->length;
            total += segment;
            if (limit < total) {
                if (segment) {
                    ratio = (total - limit) / segment;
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
    }
    if (arg0->count >= 2) {
        remaining = total;
        distance = track->field14 * inverse;
        index = arg0->tail;
        do {
            index--;
            if (index < 0) {
                index = arg0->capacity - 1;
            }
            from = &samples[index];
            from->weight = remaining * distance;
            remaining -= from->length;
        } while (index != arg0->head);
    }
    return 1;
}
