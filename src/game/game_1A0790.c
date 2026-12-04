#include "types.h"

/*
 * Reviewed source unit: src/game/game_1A0790.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_slot_view_controller_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_151733D8
 * - func_151733E4
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct Game1A0790Output {
    u8 color[4];
    s16 field4;
    s16 field6;
    s16 field8;
    s16 fieldA;
    s16 fieldC;
    s16 fieldE;
} Game1A0790Output;

void func_151733E4(s32, s32, s32, s32, s32);
extern s8 *levelSettings;
extern Game1A0790Output fogPresets[];
extern s8 D_800DD2E0;

void fogPresetsInit(s32 arg0) {
    s8 preset;

    if ((*(s16 *)(levelSettings + 0x40) == *(s16 *)(levelSettings + 0x3C)) && (*(s16 *)(levelSettings + 0x3C) == 0)) {
        *(s16 *)(levelSettings + 0x40) = 0x64;
    }
    fogPresets[0].color[0] = ((u8 *)levelSettings)[0x42];
    fogPresets[0].color[1] = ((u8 *)levelSettings)[0x43];
    fogPresets[0].color[2] = ((u8 *)levelSettings)[0x44];
    fogPresets[0].color[3] = ((u8 *)levelSettings)[0x45];
    fogPresets[0].field4 = *(s16 *)(levelSettings + 0x3A);
    fogPresets[0].field6 = *(s16 *)(levelSettings + 0x3C);
    fogPresets[0].field8 = *(s16 *)(levelSettings + 0x3E);
    fogPresets[0].fieldA = *(s16 *)(levelSettings + 0x40);
    fogPresets[0].fieldC = *(u16 *)(levelSettings + 2);
    fogPresets[0].fieldE = *(u16 *)levelSettings;
    if (levelSettings[0x46] != -1) {
        D_800DD2E0 = 1;
        preset = levelSettings[0x46];
        func_151733E4(preset, preset, arg0, 0, -1);
        return;
    }
    D_800DD2E0 = 0;
    func_151733E4(0, 0, arg0, 0, -1);
}

void *func_151733D8(void *gdl, s32 arg1) {
    if (1) { // FAKE: the target fills the jr delay slot with the return move (jr ra; move v0,a0 at 0x151733DC); under -g3 a plain `return gdl;` (also in a bare or scoped block) leaves it empty, and the TU needs -g3 (fogPresetsInit changes without it)
        return gdl;
    }
}
s8 levelFogPresetIndex(s32);
extern u8 fogColor[];
extern s16 D_800DD2E8;
extern s16 D_800DD2EA;
extern s16 D_800DD2EC;
extern s16 D_800DD2EE;
extern s16 D_800DD2F0;
extern s16 D_800DD2F2;
extern s16 D_800DD2F4;

void func_151733E4(s32 fromPreset, s32 toPreset, s32 arg2, s32 blend, s32 slot) {
    s32 i;
    s32 *index;
    u8 *out;
    s32 from;
    s32 to;
    s16 clipFrom;
    s16 clipTo;
    s16 *near;
    s16 *far;
    s16 *field8;
    s16 *fieldA;
    s16 *nearClip;
    s16 *farClip;

    D_800DD2F0 = blend;
    if (slot == -1) {
        out = fogColor;
        near = &D_800DD2EC;
        far = &D_800DD2EE;
        field8 = &D_800DD2E8;
        fieldA = &D_800DD2EA;
        nearClip = &D_800DD2F2;
        farClip = &D_800DD2F4;
    } else {
        out = fogPresets[slot].color;
        near = &fogPresets[slot].field4;
        far = &fogPresets[slot].field6;
        field8 = &fogPresets[slot].field8;
        fieldA = &fogPresets[slot].fieldA;
        nearClip = &fogPresets[slot].fieldC;
        farClip = &fogPresets[slot].fieldE;
    }
    for (i = 0; i < 2; i++) {
        if (i == 0) {
            index = &fromPreset;
        } else {
            index = &toPreset;
        }
        switch (*index) {
        case 0x7C:
            *index = 1;
            break;
        case 0x7D:
            *index = 2;
            break;
        case 0x7E:
            *index = levelFogPresetIndex(arg2);
            break;
        case 0x7F:
            *index = 2;
            break;
        }
    }
    for (i = 0; i < 4; i++) {
        from = fogPresets[fromPreset].color[i];
        to = fogPresets[toPreset].color[i];
        out[i] = (to - from) * blend / 4096 + from;
    }
    *near = ((u16)fogPresets[toPreset].field4 - (u16)fogPresets[fromPreset].field4) * blend / 4096 + (u16)fogPresets[fromPreset].field4;
    *far = ((u16)fogPresets[toPreset].field6 - (u16)fogPresets[fromPreset].field6) * blend / 4096 + (u16)fogPresets[fromPreset].field6;
    *field8 = ((u16)fogPresets[toPreset].field8 - (u16)fogPresets[fromPreset].field8) * blend / 4096 + (u16)fogPresets[fromPreset].field8;
    *fieldA = ((u16)fogPresets[toPreset].fieldA - (u16)fogPresets[fromPreset].fieldA) * blend / 4096 + (u16)fogPresets[fromPreset].fieldA;
    if (fogPresets[fromPreset].fieldC == -1) {
        clipFrom = *(s16 *)(levelSettings + 2);
    } else {
        clipFrom = fogPresets[fromPreset].fieldC;
    }
    if (fogPresets[toPreset].fieldC == -1) {
        clipTo = *(s16 *)(levelSettings + 2);
    } else {
        clipTo = fogPresets[toPreset].fieldC;
    }
    *nearClip = (clipTo - clipFrom) * blend / 4096 + clipFrom;
    if (fogPresets[fromPreset].fieldE == -1) {
        clipFrom = *(s16 *)levelSettings;
    } else {
        clipFrom = fogPresets[fromPreset].fieldE;
    }
    if (fogPresets[toPreset].fieldE == -1) {
        clipTo = *(s16 *)levelSettings;
    } else {
        clipTo = fogPresets[toPreset].fieldE;
    }
    *farClip = (clipTo - clipFrom) * blend / 4096 + clipFrom;
}
extern void *cameras;
extern u8 viewClearColor[];

void fogSelectPreset(s32 arg0) {
    if (levelSettings[0x46] == -1) {
        if (*(s32 *)((u8 *)cameras + 0x5F0) & 1) {
            func_151733E4(6, 6, arg0, 0, -1);
            viewClearColor[0] = fogColor[0];
            viewClearColor[1] = fogColor[1];
            viewClearColor[2] = fogColor[2];
            return;
        }
        func_151733E4(0, 0, arg0, 0, -1);
        viewClearColor[0] = ((u8 *)levelSettings)[5];
        viewClearColor[1] = ((u8 *)levelSettings)[6];
        viewClearColor[2] = ((u8 *)levelSettings)[7];
    }
}

s8 levelFogPresetIndex(s32 arg0) {
    return levelSettings[0x46];
}
