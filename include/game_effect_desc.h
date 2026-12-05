#ifndef CONKER_GAME_EFFECT_DESC_H
#define CONKER_GAME_EFFECT_DESC_H

#include "types.h"

/* Spawn record func_150B3F5C (game_E1280.c) copies into the first 0x40 bytes of its effect packet;
 * it adds field14 + field18 itself. Filled by func_150B2740 (effects/pipeexplode.c) and
 * func_150B648C (game_E3900.c). */
typedef struct GameE1280Spawn {
    Vec3f velocity;
    f32 fieldC;
    u8 field10;
    f32 field14;
    f32 field18;
    u8 field1C;
    f32 field20;
    u8 field24;
    s16 field26;
    f32 field28;
    f32 field2C;
    u8 field30;
    u8 field31;
    u8 field32;
    u8 field33;
    u8 field34;
    u8 field35;
    s16 field36;
    u8 field38;
    f32 field3C;
} GameE1280Spawn;

#endif
