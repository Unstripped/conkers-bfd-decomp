#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_FF0E0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_child_chain_render_lists.md
 */

extern s32 D_800A5480;

typedef struct {
    u8 pad_0[0x18];
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    u8 pad_24[0x18];
    f32 field_3C;
    void *field_40;
    u8 field_44;
} GameFF0E0State;

typedef struct {
    f32 position[3];
    f32 rotation[3];
    f32 velocity[3];
    void *children[6];
    f32 intensity;
} GameFF0E0Motion;

typedef struct GameFF0E0Beam {
    u8 pad_0[9];
    u8 noHit;
    u8 pad_A[4];
    s16 x;
    s16 y;
    s16 z;
    u8 pad_14[0x1B];
    u8 intensity;
} GameFF0E0Beam;

typedef struct GameFF0E0Child {
    u8 pad_0[0x14];
    GameFF0E0Beam *beam;
} GameFF0E0Child;

void func_150A8050(void *, f32, f32, f32);
void matrixTransformPoint(void *, f32, f32, f32, f32 *, f32 *, f32 *);
s32 func_150AC9C0(f32, f32, f32, f32, f32, f32, void *, s16 *, f32 *, f32 *, f32 *, f32 *, s32 *, void *, f32);
extern f32 D_800A08F0[][3];
extern f32 frameDelta;

void func_150D1C30(u8 *effect) {
    GameFF0E0Motion *state;
    GameFF0E0Child *child;
    f32 matrix[4][4];
    s32 index;

    state = (GameFF0E0Motion *)(effect + 0x28);
    if (effect[0x6C] & 1) {
        state->rotation[0] += state->velocity[0] * frameDelta;
        state->rotation[1] += state->velocity[1] * frameDelta;
        state->rotation[2] += state->velocity[2] * frameDelta;
        func_150A8050(matrix, state->rotation[0], state->rotation[1], state->rotation[2]);
        for (index = 0; index != 6; index++) {
            child = state->children[index];
            if (child != NULL) {
                f32 targetZ, targetY, targetX;
                f32 pointZ, pointY, pointX;
                f32 fraction;

                matrixTransformPoint(matrix, D_800A08F0[index][0], D_800A08F0[index][1],
                              D_800A08F0[index][2], &targetX, &targetY, &targetZ);
                if (func_150AC9C0(state->position[0], state->position[1], state->position[2],
                                  targetX, targetY, targetZ, NULL, NULL,
                                  &pointX, &pointY, &pointZ, &fraction, NULL, NULL, 0.0f)) {
                    child->beam->noHit = 0;
                    child->beam->x = (s32)pointX;
                    child->beam->y = (s32)pointY;
                    child->beam->z = (s32)pointZ;
                    child->beam->intensity = (u32)(state->intensity * fraction);
                } else {
                    child->beam->noHit = 1;
                }
            }
        }
    } else {
        for (index = 0; index < 6; index++) {
            GameFF0E0Child *disabledChild = state->children[index];
            if (disabledChild != NULL) {
                disabledChild->beam->noHit = 1;
            }
        }
    }
}

typedef struct {
    Vec3f position;
    f32 scale;
} GameFF0E0Placement;

void func_150D1F6C(u8 *effect, u8 *eventData, u8 event) {
    GameFF0E0State *state = (GameFF0E0State *)(effect + 0x28);

    if (event == 0x32) {
        GameFF0E0Placement *placement = (GameFF0E0Placement *)eventData;

        *(Vec3f *)&state->field_18 = placement->position;
        state->field_3C = placement->scale;
    } else if ((event == 0x30) || (event == 0x31)) {
        if (eventData == state->field_40) {
            if (event == 0x30) {
                state->field_44 |= 1;
            } else {
                u8 *flags = &state->field_44;

                *flags &= 0xFFFE;
            }
        }
    } else if (event == 0x4E) {
        *(Vec3f *)(effect + 0x40) = *(Vec3f *)&D_800A5480;
    } else if (event == 0x4F) {
        effectNodeDestroy(effect);
    }
}
void func_150D2054(u8 *arg0);

void func_150D2054(u8 *effect) {
    u8 index;
    void *child;
    GameFF0E0Motion *state;

    index = 0;
    state = (GameFF0E0Motion *)(effect + 0x28);
    do {
        child = state->children[index];
        if (child != 0) {
            effectNodeDestroy(child);
        }
        index++;
    } while (index < 6);
}

void func_150D20B0(void *effect) {
    func_150D2054(effect);
    effectNodeFreeWithViewBuffers(effect);
}

void func_150D20DC(void *effect) {
    func_150D2054(effect);
    effectNodeDestroyWithViewBuffers(effect);
}
