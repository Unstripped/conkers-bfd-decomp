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
 * - func_1510D8C0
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

extern u8 D_800D9ED0;
extern Game13ABD0Binding D_800D9ED8[];

/* Semantic role: placed_object_reset_texture_binding_count.
 * Clear only the binding count; stored records and texture payloads remain.
 * See docs/evidence/assets/naming/placed_object_helper_semantics.md.
 */
void func_1510D864(void) {
    D_800D9ED0 = 0;
}
void func_1510D874(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    if (D_800D9ED0 < 8) {
        D_800D9ED8[D_800D9ED0].object = arg0;
        D_800D9ED8[D_800D9ED0].pixelBase = arg1;
        D_800D9ED8[D_800D9ED0].paletteBase = arg2;
        D_800D9ED8[D_800D9ED0].pixelSegment = arg3;
        D_800D9ED8[D_800D9ED0++].paletteSegment = arg4;
    }
}
Gfx *func_1510D8C0(Gfx *gdl, s32 object) {
    s32 i;
    s32 count;
    u8 *countp = &D_800D9ED0;

    for (i = 0, count = *countp; i < count; i++) {
        if (D_800D9ED8[i].object == object) {
            gSPSegment(gdl++, D_800D9ED8[i].pixelSegment, D_800D9ED8[i].pixelBase);
            if (D_800D9ED8[i].paletteBase != 0) {
                gSPSegment(gdl++, D_800D9ED8[i].paletteSegment, D_800D9ED8[i].paletteBase);
            }
            count = *countp;
        }
    }
    return gdl;
}
