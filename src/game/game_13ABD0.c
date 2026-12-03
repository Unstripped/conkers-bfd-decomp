#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>

/*
 * Reviewed source unit: src/game/game_13ABD0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_directly_called_families.md
 *
 * TODO: Implement these source-unit functions:
 * - placedObjectEmitTextureBindings
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

void func_1510D608(s32, s32);
extern s8 textureResourceStates[];
extern s32 textureResourceFirstUsed;
extern s32 textureResourceLastUsed;
extern u8 D_800D9F68[];

void func_1510D720(s32 arg0) {
    u8 *temp_v0;

    temp_v0 = &D_800D9F68[arg0];
    if (textureResourceStates[arg0] != 0) {
        if (*temp_v0 != 0) {
            *temp_v0 -= 1;
            if (*temp_v0 == 0) {
                if (arg0 < textureResourceFirstUsed) {
                    textureResourceFirstUsed = (s32) arg0;
                }
                if (textureResourceLastUsed < arg0) {
                    textureResourceLastUsed = (s32) arg0;
                }
                func_1510D608((s32) arg0, 2);
            }
        }
    }
}
void func_10004074(s32);
extern u32 textureResourceAddresses[];

void func_1510D7AC(s32 arg0) {
    s8 value;

    value = textureResourceStates[arg0];
    if (value != 0 && D_800D9F68[arg0] != 0) {
        if (--D_800D9F68[arg0] == 0) {
            if (value & 0x40) {
                func_10004074(*(s32 *)textureResourceAddresses[arg0]);
            }
            func_10004074(textureResourceAddresses[arg0]);
            textureResourceAddresses[arg0] = -1;
            textureResourceStates[arg0] = 0;
        }
    }
}
typedef struct {
    s32 object;
    s32 pixelBase;
    s32 paletteBase;
    u8 pixelSegment;
    u8 paletteSegment;
    u8 pad[2];
} Game13ABD0Binding;

extern u8 textureBindingCount;
extern Game13ABD0Binding textureBindings[];

/* Semantic role: placed_object_reset_texture_binding_count.
 * Clear only the binding count; stored records and texture payloads remain.
 * See docs/evidence/assets/naming/placed_object_helper_semantics.md.
 */
void placedObjectResetTextureBindingCount(void) {
    textureBindingCount = 0;
}
void placedObjectAddTextureBinding(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    if (textureBindingCount < 8) {
        textureBindings[textureBindingCount].object = arg0;
        textureBindings[textureBindingCount].pixelBase = arg1;
        textureBindings[textureBindingCount].paletteBase = arg2;
        textureBindings[textureBindingCount].pixelSegment = arg3;
        textureBindings[textureBindingCount++].paletteSegment = arg4;
    }
}
Gfx *placedObjectEmitTextureBindings(Gfx *gdl, s32 object) {
    s32 i;
    s32 count;
    u8 *countp = &textureBindingCount;

    for (i = 0, count = *countp; i < count; i++) {
        if (textureBindings[i].object == object) {
            gSPSegment(gdl++, textureBindings[i].pixelSegment, textureBindings[i].pixelBase);
            if (textureBindings[i].paletteBase != 0) {
                gSPSegment(gdl++, textureBindings[i].paletteSegment, textureBindings[i].paletteBase);
            }
            count = *countp;
        }
    }
    return gdl;
}
