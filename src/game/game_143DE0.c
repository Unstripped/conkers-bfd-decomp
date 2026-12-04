#include "types.h"
#include <PR/gbi.h>

/*
 * Reviewed source unit: src/game/game_143DE0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_segments_extended.md
 *
 * TODO: Implement these source-unit functions:
 * - vertexAnimUpdate
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

void func_15116930(void *object, void *actor) {
    u8 flags;

    if (*(u8 *)((u8 *)object + 0x4F) & 4) {
        flags = *(u8 *)((u8 *)object + 0x73);
        if (!(flags & 3) && !(flags & 4)) {
            if (*(u8 *)((u8 *)*(void **)((u8 *)actor + 0x31C) + 0x57) == 1) {
                *(u8 *)((u8 *)object + 0x73) = flags & 0xFFFC;
                *(u8 *)((u8 *)object + 0x73) |= 2;
            }
        }
    }
}

void moverPositionStep(void *);

void func_15116984(void *object) {
    if (*(u8 *)((u8 *)object + 0x73) & 2) {
        moverPositionStep(object);
    }
}
typedef struct Game143DE0Sound {
    s16 sound;
    u8 pad2[6];
    s16 endSound;
    s16 threshold;
} Game143DE0Sound;

extern s32 frameTicks;
extern Game143DE0Sound moverSounds[];
void func_15114D24(s32, s32, s32, s16, s32, s32);

void moverPositionStepWithEndSound(u8 *);
extern s16 D_80089264[][6];
extern s16 D_80089268[][6];

void moverPositionStep(void *object) {
    s32 step;
    s32 index;
    s32 i;
    s16 *current;
    s16 *previous;
    s32 *target;
    s16 sound;

    index = *(s32 *)((u8 *)object + 0x3C) >> 10;
    if (*(s32 *)((u8 *)object + 0x7C) != *(s16 *)((u8 *)object + 0x10) ||
        *(s32 *)((u8 *)object + 0x80) != *(s16 *)((u8 *)object + 0x12) ||
        *(s32 *)((u8 *)object + 0x84) != *(s16 *)((u8 *)object + 0x14)) {
        if (index != 0 && D_80089268[index][0] != 0) {
            moverPositionStepWithEndSound(object);
            return;
        }
        step = *(s32 *)((u8 *)object + 0x3C) & 0xFFFF03FF;
        if (index != 0 && *(u16 *)((u8 *)object + 0x74) == 0) {
            sound = moverSounds[index].sound;
            if (sound != 0) {
                func_15114D24((s32)object, sound, 0x5DC0, 0x7D0, 0xFA0, 0);
            }
        }
        current = (s16 *)((u8 *)object + 0x10);
        target = (s32 *)((u8 *)object + 0x7C);
        previous = (s16 *)((u8 *)object + 0x5A);
        step = (step * frameTicks) >> 1;
        for (i = 0; i < 3; i++) {
            previous[i] = current[i];
            if (current[i] != target[i]) {
                if (target[i] < current[i]) {
                    current[i] -= step;
                    if (current[i] < target[i]) {
                        current[i] = target[i];
                    }
                } else {
                    current[i] += step;
                    if (target[i] < current[i]) {
                        current[i] = target[i];
                    }
                }
            }
            previous[i] = current[i] - previous[i];
        }
        return;
    }
    *(s16 *)((u8 *)object + 0x5A) = *(s16 *)((u8 *)object + 0x5C) = *(s16 *)((u8 *)object + 0x5E) = 0;
    if (*(u16 *)((u8 *)object + 0x74) != 0) {
        if (index != 0) {
            sound = D_80089264[index][0];
            if (sound != 0) {
                func_15114D24((s32)object, sound, 0x5DC0, 0x7D0, 0xFA0, 4);
            }
        }
        *(u16 *)((u8 *)object + 0x74) = 0;
    }
}

void moverPositionStepWithEndSound(u8 *object) {
    s32 rate;
    s32 step;
    s32 soundIndex;
    s16 *current;
    s32 *target;
    s16 *delta;
    s32 i;
    s32 played;
    s32 distance;
    s32 maximum;

    soundIndex = *(s32 *)(object + 0x3C) >> 10;
    played = 0;
    maximum = 0;
    rate = *(s32 *)(object + 0x3C) & 0xFFFF03FF;
    if (soundIndex != 0 && *(u16 *)(object + 0x74) == 0 && moverSounds[soundIndex].sound != 0) {
        func_15114D24((s32)object, moverSounds[soundIndex].sound, 0x5DC0, 0x7D0, 0xFA0, 0);
        played = 1;
    }
    current = (s16 *)(object + 0x10);
    target = (s32 *)(object + 0x7C);
    delta = (s16 *)(object + 0x5A);
    step = (rate * frameTicks) >> 1;
    for (i = 0; i < 3; i++) {
        delta[i] = current[i];
        if (current[i] != target[i]) {
            if (target[i] < current[i]) {
                current[i] -= step;
                distance = current[i] - target[i];
                if (distance < 0) {
                    current[i] = target[i];
                }
            } else {
                current[i] += step;
                distance = target[i] - current[i];
                if (distance < 0) {
                    current[i] = target[i];
                }
            }
            if (maximum < distance) {
                maximum = distance;
            }
        }
        delta[i] = current[i] - delta[i];
    }
    if (soundIndex != 0 && moverSounds[soundIndex].endSound != 0) {
        maximum -= (moverSounds[soundIndex].threshold * rate) >> 1;
        if (maximum <= 0 && (-step < maximum || played != 0)) {
            func_15114D24((s32)object, moverSounds[soundIndex].endSound, 0x5DC0, 0x7D0, 0xFA0, 0);
        }
    }
}

void moverRotationVelocityStep(f32 *arg0) {
    f32 step = *(s32 *)((u8 *)arg0 + 0x3C) * 0.00390625f;
    f32 rate = frameTicks;
    f32 *vel = (f32 *)((u8 *)arg0 + 0x60);
    f32 *target = (f32 *)((u8 *)arg0 + 0x7C);
    f32 *rot = arg0;
    s32 i;

    for (i = 0; i < 3; i++) {
        if (vel[i] != target[i]) {
            if (target[i] < vel[i]) {
                vel[i] -= step;
                if (vel[i] < target[i]) {
                    vel[i] = target[i];
                }
            } else {
                vel[i] += step;
                if (target[i] < vel[i]) {
                    vel[i] = target[i];
                }
            }
        }
        rot[i] += vel[i] * rate;
        if (rot[i] < 0.0f) {
            rot[i] += 360.0f;
        } else if (rot[i] >= 360.0f) {
            rot[i] -= 360.0f;
        }
    }
}
void *func_10003C40(s32, s32, s32, s32);
void func_10004514(s32, s32, s32, s32);
typedef struct Game143DE0RomRange {
    s32 start;
    s32 end;
} Game143DE0RomRange;

typedef struct Game143DE0AnimEntry {
    u8 romIndex;
    u8 frameCount;
} Game143DE0AnimEntry;

extern Game143DE0RomRange D_8002AAD0[];
extern Game143DE0AnimEntry D_80089320[];
extern f32 D_800A2FD4;
extern u8 drawBufferIndex;

void vertexAnimUpdate(u8 *object) {
    s32 size;
    f32 position;
    s32 frame;
    f32 fraction;
    u32 frameSize;
    s32 count;
    s16 *from;
    s16 *to;
    s32 current;
    s32 i;
    s32 frames;
    s32 step;
    u16 index;
    u8 romIndex;

    index = *(s32 *)(object + 0x3C);
    romIndex = D_80089320[index].romIndex;
    current = *(s32 *)(object + 0x84);
    frames = D_80089320[index].frameCount;
    size = D_8002AAD0[romIndex].end - D_8002AAD0[romIndex].start;
    step = *(s32 *)(object + 0x3C) >> 16;
    if (*(u8 **)(object + 0x80) == NULL) {
        *(u8 **)(object + 0x80) = func_10003C40(size, 1, 2, 0);
        func_10004514(D_8002AAD0[romIndex].start, (s32)*(u8 **)(object + 0x80), size, 1);
    }
    position = frames * (current * D_800A2FD4);
    frame = position;
    fraction = position - frame;
    if (frames == frame) {
        fraction = 1.0f;
        frame--;
    }
    frameSize = (size / frames) & ~1;
    count = frameSize / 6;
    i = frame + 1; // FAKE: loop counter i holds frame + 1 for the compare only, so uopt keeps frames != frame + 1 (shared addiu a1 at 0x6c0) instead of frame != frames - 1; a separate local grows the frame to 0x60
    from = (s16 *)(*(u8 **)(object + 0x80) + frame * frameSize);
    if (frames != i) {
        to = (s16 *)(*(u8 **)(object + 0x80) + (frame + 1) * frameSize);
    } else {
        to = from;
    }
    for (i = 0; i < count; i++) {
        ((Vtx **)(object + 0x20))[drawBufferIndex][i].v.ob[0] = *(s16 *)(object + 0x10) + ((f32)from[i * 3] + ((f32)to[i * 3] - (f32)from[i * 3]) * fraction);
        ((Vtx **)(object + 0x20))[drawBufferIndex][i].v.ob[2] = *(s16 *)(object + 0x12) + ((f32)from[i * 3 + 2] + ((f32)to[i * 3 + 2] - (f32)from[i * 3 + 2]) * fraction);
        ((Vtx **)(object + 0x20))[drawBufferIndex][i].v.ob[1] = *(s16 *)(object + 0x14) + ((f32)from[i * 3 + 1] + ((f32)to[i * 3 + 1] - (f32)from[i * 3 + 1]) * fraction);
    }
    if (*(s32 *)(object + 0x7C) < current) {
        current -= step;
        if (current < *(s32 *)(object + 0x7C)) {
            current = *(s32 *)(object + 0x7C);
        }
    } else if (current < *(s32 *)(object + 0x7C)) {
        current += step;
        if (*(s32 *)(object + 0x7C) < current) {
            current = *(s32 *)(object + 0x7C);
        }
    }
    *(s32 *)(object + 0x84) = current;
}
typedef struct Game143DE0Motion {
    u8 pad0[0x3C];
    s32 packedTarget;
    u8 pad40[0x3C];
    f32 damping;
    f32 acceleration;
    f32 velocity;
} Game143DE0Motion;



extern f32 D_800A2FD8;
f32 angleDeltaDegrees(f32, f32);
void func_15114D24(s32, s32, s32, s16, s32, s32);
f32 fabsf(f32);
#pragma intrinsic(fabsf)

f32 moverAngleSpringStep(Game143DE0Motion *object, f32 angle) {
    f32 velocity;
    f32 delta;
    f32 target;
    f32 magnitude;
    f32 damping;
    f32 acceleration;

    damping = object->damping;
    acceleration = object->acceleration;
    velocity = object->velocity;
    target = (f32)((object->packedTarget << 22) >> 22);
    if (angle != target || velocity != 0.0f) {
        if (velocity == 0.0f && (object->packedTarget >> 10) != 0) {
            if (moverSounds[object->packedTarget >> 10].sound != 0) {
                func_15114D24((s32)object, moverSounds[object->packedTarget >> 10].sound, 0x5DC0, 0xC8, 0x9C4, 0);
            }
        }
        angle += velocity * (f32)frameTicks;
        delta = angleDeltaDegrees(angle, target);
        magnitude = fabsf(delta);
        if (delta > 0.0f) {
            velocity += magnitude * acceleration;
        } else {
            velocity -= magnitude * acceleration;
        }
        velocity *= damping;
        if (fabsf(delta) < D_800A2FD8 && fabsf(velocity) < D_800A2FD8) {
            angle = target;
            velocity = 0.0f;
        } else if (angle < 0.0f) {
            angle += 360.0f;
        } else if (angle >= 360.0f) {
            angle -= 360.0f;
        }
        object->velocity = velocity;
    }
    return angle;
}
