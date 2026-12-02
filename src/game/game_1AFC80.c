#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1AFC80.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_scene_setup_emission_controller.md
 *
 * TODO: Implement these source-unit functions:
 * - func_15182C5C
 * - func_15182FDC
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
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
    s16 minZ0C;
    s16 maxX0E;
    s16 yaw10;
    s16 placement12;
    s16 initial14;
    u8 unknown16;
    u8 state17;
} Game362B0Preset;

typedef struct Game1AFC80Actor {
    s32 active00;
    u8 unknown04[0x10];
    f32 x14;
    f32 y18;
    f32 z1C;
    u8 unknown20[0x64];
    u16 kind84;
    u8 unknown86[0x2A6];
} Game1AFC80Actor;

extern s8 waveBankCount;
extern u8 waveBankPreset[];
extern Game362B0Sample *waveSamples[];
extern Game362B0Preset wavePresets[];
extern Game1AFC80Actor actors[];
extern s32 frameTicks;
s32 func_15182FDC(void *, s32, s32);
s32 func_10010F88(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
f32 fabsf(f32);
#pragma intrinsic(fabsf)

void func_151827D0(void) {
    s32 bank;
    s32 sample;
    s32 actorIndex;
    s32 contribution;
    s32 lastActor;
    s32 moving;
    s32 pass;
    s32 left;
    s32 right;
    s32 contributions[39];
    f32 force;
    f32 damping;

    for (bank = 0; bank < (u8)waveBankCount; bank++) {
        lastActor = 0;
        moving = 0;
        force = wavePresets[waveBankPreset[bank]].force00;
        damping = wavePresets[waveBankPreset[bank]].damping04;
        for (sample = 1; sample < 39; sample++) {
            contributions[sample] = 0;
            for (actorIndex = 0; actorIndex < 4; actorIndex++) {
                if (actors[actorIndex].active00 != 0) {
                    contribution = func_15182FDC(&actors[actorIndex], sample, bank);
                    if (actors[actorIndex].kind84 == 75) {
                        contribution *= 2;
                    }
                    contributions[sample] += contribution;
                    if (contribution != 0) {
                        lastActor = actorIndex + 1;
                    }
                }
            }
        }
        for (pass = 0; pass < 3; pass++) {
            for (sample = 1; sample < 39; sample++) {
                left = (s32)(waveSamples[bank][sample - 1].component2 -
                             waveSamples[bank][sample].component2);
                right = (s32)(waveSamples[bank][sample + 1].component2 -
                              waveSamples[bank][sample].component2);
                waveSamples[bank][sample].component0 = (f32)(left + right) + force;
                waveSamples[bank][sample].component0 += (f32)contributions[sample];
                waveSamples[bank][sample].component1 += waveSamples[bank][sample].component0;
                waveSamples[bank][sample].component1 *= damping;
                if (fabsf(waveSamples[bank][sample].component1) < 1.0f) {
                    waveSamples[bank][sample].component1 = 0.0f;
                }
            }
            for (sample = 1; sample < 39; sample++) {
                waveSamples[bank][sample].component2 += waveSamples[bank][sample].component1;
                if (lastActor != 0 && waveSamples[bank][sample].component1 < -30.0f) {
                    moving = 1;
                }
            }
            if (lastActor == 0) {
                wavePresets[waveBankPreset[bank]].state17 = 0;
            }
            if (moving != 0 && wavePresets[waveBankPreset[bank]].state17 == 0) {
                wavePresets[waveBankPreset[bank]].state17 = (randomU32() & 0x3F) + 180;
                if (waveBankPreset[bank] == 2 || waveBankPreset[bank] == 3) {
                    func_10010F88((randomU32() & 8) + 0x507, 0x5DC0U, 0, 0, 0,
                                  actors[lastActor - 1].x14, actors[lastActor - 1].y18, actors[lastActor - 1].z1C, 300, 800);
                } else {
                    func_10010F88(15, 0x5DC0U, 0, 0, 0,
                                  actors[lastActor - 1].x14, actors[lastActor - 1].y18, actors[lastActor - 1].z1C, 300, 800);
                }
            } else if (moving == 0) {
                if (wavePresets[waveBankPreset[bank]].state17 != 0) {
                    if (wavePresets[waveBankPreset[bank]].state17 != 0) {
                        wavePresets[waveBankPreset[bank]].state17 -= frameTicks;
                    }
                }
            }
        }
    }
}
typedef struct D8HWaveVertex {
    s16 x;
    s16 y;
    s16 z;
    u8 pad06[0xA];
} D8HWaveVertex;

typedef struct D8HWaveObject {
    u8 pad00[0x10];
    s16 x10;
    s16 y12;
    s16 z14;
    u8 pad16[0xA];
    D8HWaveVertex *vertices20[2];
    D8HWaveVertex *template28;
    u8 pad2C[0x10];
    s32 bank3C;
} D8HWaveObject;

typedef struct D8HPlacedObject {
    u8 pad00[0x16];
    u16 vertexCount16;
    u8 pad18[0x88];
} D8HPlacedObject;

typedef struct D8HPresetHalf {
    s16 value;
    u8 pad02[0x16];
} D8HPresetHalf;

void func_150A8050(void *, f32, f32, f32);
void matrixTransformPoint(void *, f32, f32, f32, f32 *, f32 *, f32 *);
f32 func_15182F58(s32, s32);
extern D8HPresetHalf D_8008D060[];
extern D8HPresetHalf D_8008D062[];
extern u8 drawBufferIndex;
extern s32 placedObjects;

void func_15182C5C(D8HWaveObject *object) {
    s32 i;
    D8HWaveVertex *dest;
    s32 index;
    f32 position;
    f32 weighted[2];
    f32 fraction;
    s32 sample;
    f32 matrix[4][4];
    f32 outX, outY, outZ;
    s32 next;
    s32 height;

    index = object->bank3C;
    dest = object->vertices20[drawBufferIndex];
    func_150A8050(matrix, 0.0f, -D_8008D060[waveBankPreset[index]].value, 0.0f);
    for (i = 0; i < ((D8HPlacedObject *)placedObjects)[D_8008D062[waveBankPreset[index]].value].vertexCount16; i++) {
        position = func_15182F58(object->template28[i].z, index);
        sample = position;
        next = sample + 1;
        if (next >= 40) {
            next = 39;
        }
        fraction = position - sample;
        weighted[0] = waveSamples[index][sample].component2 * (1.0f - fraction);
        weighted[1] = waveSamples[index][next].component2 * fraction;
        height = weighted[0] + weighted[1];
        height >>= 4;
        matrixTransformPoint(matrix, object->template28[i].x, object->template28[i].y + height,
                             object->template28[i].z, &outX, &outY, &outZ);
        dest[i].x = object->x10 + outX;
        dest[i].y = object->y12 + outY;
        dest[i].z = object->z14 + outZ;
    }
}

f32 func_15182F58(s32 arg0, s32 arg1) {
    f32 var_fv1;

    var_fv1 = wavePresets[waveBankPreset[arg1]].scale08 * (f32)(arg0 * 0x28);
    if (var_fv1 < 0.0f) {
        var_fv1 = 0.0f;
    } else if (var_fv1 > 39.0f) {
        var_fv1 = 39.0f;
    }
    return var_fv1;
}
typedef struct {
    u8 pad00[0x10];
    s16 x, y, z;
    u8 pad16[0x8A];
} Game1AFC80Placement;

typedef struct {
    s8 value;
    u8 pad01[0x17];
} Game1AFC80Contribution;

extern Game1AFC80Contribution D_8008D066[];
void func_150A8050(void *, f32, f32, f32);

s32 func_15182FDC(void *arg0, s32 arg1, s32 arg2) {
    f32 deltaX;
    f32 deltaY;
    f32 deltaZ;
    f32 localX, localY, localZ;
    f32 originX, originY, originZ;
    f32 matrix[4][4];
    s32 index;
    s32 sample;
    s32 contribution;

    if (*(f32 *)((u8 *)arg0 + 0x28) > 3.0f) {
        return 0;
    }
    index = wavePresets[waveBankPreset[arg2]].placement12;
    originX = ((Game1AFC80Placement *)placedObjects)[index].x;
    originY = ((Game1AFC80Placement *)placedObjects)[index].y;
    originZ = ((Game1AFC80Placement *)placedObjects)[index].z;
    if (((Game1AFC80Actor *)arg0)->y18 < waveSamples[arg2][arg1].component2 * 0.0625f + originY - 300.0f ||
        waveSamples[arg2][arg1].component2 * 0.0625f + originY + 300.0f < ((Game1AFC80Actor *)arg0)->y18) {
        return 0;
    }
    deltaX = ((Game1AFC80Actor *)arg0)->x14 - originX;
    deltaY = 0.0f;
    deltaZ = ((Game1AFC80Actor *)arg0)->z1C - originZ;
    func_150A8050(matrix, 0.0f, wavePresets[waveBankPreset[arg2]].yaw10, 0.0f);
    matrixTransformPoint(matrix, deltaX, deltaY, deltaZ, &localX, &localY, &localZ);
    if (localZ > 0.0f || localZ < wavePresets[waveBankPreset[arg2]].minZ0C || localX < 0.0f ||
        wavePresets[waveBankPreset[arg2]].maxX0E < localX) {
        return 0;
    }
    sample = func_15182F58(localZ, arg2);
    contribution = D_8008D066[waveBankPreset[arg2]].value;
    if (arg1 == sample) {
        return contribution;
    }
    if (arg1 == sample + 1U || arg1 + 1 == sample) { // FAKE: unsigned compare puts arg1 first in the beq
        return contribution * 4 / 7;
    }
    return 0;
}
