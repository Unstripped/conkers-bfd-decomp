#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1A1B40.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_compact_display_resource_pairs.md
 *
 * TODO: Implement these source-unit functions:
 * - func_15174690
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct Game1A1B40Effect {
    s32 resource, value, parameter;
    s16 fieldC, fieldE, x, y, z, field16, field18, field1A;
    u8 pad1C[3];
    u8 kind;
    s16 field20, field22, scaleX, scaleY, field28;
    u8 field2A, field2B, red, green, blue, alpha;
    u8 pad30[4];
    s16 field34;
} Game1A1B40Effect;

f32 func_15047D60(f32);
f32 func_15047C00(f32);
extern s32 D_8008CA4C;
extern f32 D_800A7160, D_800A7164;
extern u8 actors[];

#pragma GLOBAL_ASM("asm/nonmatchings/game_1A1B40/func_15174690.s")
extern s32 frameTicks;

void func_15174920(void *arg0) {
    s32 temp_v1;
    s32 value;

    value = *(u8 *)((u8 *)arg0 + 0x3F);
    if (value >= 0xC9) {
        value = 0xC8;
    }
    value -= frameTicks * *(s32 *)((u8 *)arg0 + 0x18);
    if (value < 0) {
        *(s16 *)((u8 *)arg0 + 0x38) = 0;
        return;
    }
    temp_v1 = *(s32 *)((u8 *)arg0 + 0x14);
    *(u8 *)((u8 *)arg0 + 0x3F) = (u8) value;
    *(s16 *)((u8 *)arg0 + 0x34) = (s16) (*(s16 *)((u8 *)arg0 + 0x34) + temp_v1);
    *(s16 *)((u8 *)arg0 + 0x36) = (s16) (*(s16 *)((u8 *)arg0 + 0x36) + ((s32) (temp_v1 * 8) / 7));
}
