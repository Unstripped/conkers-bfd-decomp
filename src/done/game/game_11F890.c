#include "types.h"

/*
 * Reviewed source unit: src/game/game_11F890.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_table_selected_collections.md
 */

/* Call context: func_15047D60: unique active project prototype */
f32 func_15047D60(f32);
f32 wrapAngle(f32);
extern f32 frameDelta;

typedef struct Game11F890Wave {
    f32 phase_x;
    f32 phase_z;
    f32 rate_x;
    f32 rate_z;
    f32 amplitude_x;
    f32 amplitude_z;
} Game11F890Wave;
typedef struct Game11F890Swing {
    Game11F890Wave wave;
    f32 position_x;
    f32 position_y;
    f32 position_z;
    f32 angle_x;
    f32 angle_z;
} Game11F890Swing;
typedef struct Game11F890Object {
    u8 pad0[0x14];
    u8 *point;
    struct Game11F890Object *link;
    u8 pad1C[0x4];
    f32 angle_x;
    f32 angle_y;
    f32 angle_z;
    u8 pad2C[0xC];
    f32 position_x;
    f32 position_y;
    f32 position_z;
    u8 pad44[0x170 - 0x44];
    Game11F890Wave wave;
} Game11F890Object;
s32 func_150F23E0(u8 *arg0) {
    Game11F890Object *object = (Game11F890Object *)arg0;
    Game11F890Wave *wave = &object->wave;

    object->angle_x = wave->amplitude_x * func_15047D60(wave->phase_x);
    object->angle_z = wave->amplitude_z * func_15047D60(wave->phase_z);
    wave->phase_x = wrapAngle(wave->phase_x + wave->rate_x * frameDelta);
    wave->phase_z = wrapAngle(wave->phase_z + wave->rate_z * frameDelta);
    return 1;
}
/* Call context: func_15047D60: unique active project prototype */
f32 func_15047D60(f32);
f32 wrapAngle(f32);                             /* extern */

s32 func_150F2480(u8 *arg0) {
    u8 *cursor;
    Game11F890Swing *swing;

    cursor = arg0;
    cursor += *(s32 *)(arg0 + 0x50);
    cursor += 0xF8;
    swing = (Game11F890Swing *)cursor;

    swing->angle_x = swing->wave.amplitude_x * func_15047D60(swing->wave.phase_x);
    swing->angle_z = swing->wave.amplitude_z * func_15047D60(swing->wave.phase_z);
    swing->wave.phase_x = wrapAngle(swing->wave.phase_x + swing->wave.rate_x * frameDelta);
    swing->wave.phase_z = wrapAngle(swing->wave.phase_z + swing->wave.rate_z * frameDelta);
    return 1;
}
void func_150A7790(void *, s32);
void func_150A8050(void *, f32, f32, f32);
extern u8 drawBufferIndex;

s32 func_150F2518(u8 *arg0, s32 arg1) {
    f32 matrix[4][4];
    u8 *cursor;
    Game11F890Swing *swing;

    cursor = arg0;
    cursor += *(s32 *)(arg0 + 0x50);
    cursor += 0xF8;
    swing = (Game11F890Swing *)cursor;
    func_150A8050(matrix, swing->angle_x, 0.0f, swing->angle_z);
    matrix[3][0] = swing->position_x;
    matrix[3][1] = swing->position_y;
    matrix[3][2] = swing->position_z;
    func_150A7790(matrix, (s32)(arg0 + 0x78 + (drawBufferIndex << 6)));
    return 1;
}
typedef struct Game11F890Work {
    u8 transform[0x30];
    f32 position_x;
    f32 position_y;
    f32 position_z;
} Game11F890Work;

void matrixTransformPoint(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void func_150A8050(void *, f32, f32, f32);

s32 func_150F25A0(u8 *arg0) {
    Game11F890Object *source;
    f32 output_z;
    f32 output_y;
    f32 output_x;
    Game11F890Object **link = (Game11F890Object **)(arg0 + 0x18);
    Game11F890Work work;

    source = *link;
    func_150A8050(&work, source->angle_x * 3.0f, 0.0f,
                  source->angle_z * 3.0f);
    work.position_x = (*link)->position_x;
    work.position_y = (*link)->position_y;
    work.position_z = (*link)->position_z;
    matrixTransformPoint(&work, 0.0f, -495.0f, 0.0f,
                  &output_x, &output_y, &output_z);
    *(s16 *)(*(u8 **)(arg0 + 0x14) + 0xE) = output_x;
    *(s16 *)(*(u8 **)(arg0 + 0x14) + 0x10) = output_y;
    *(s16 *)(*(u8 **)(arg0 + 0x14) + 0x12) = output_z;
    return 1;
}
