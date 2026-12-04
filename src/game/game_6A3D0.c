#include "types.h"
#include <PR/gbi.h>

/*
 * Reviewed source unit: src/game/game_6A3D0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_resource_helper_groups.md
 */

typedef struct M6A3D0ModelHeader {
    void *unk0;
    u32 unk4;
    u32 *unk8;
    u32 unkC;
    s32 unk10;
    u32 unk14;
    u8 *unk18;
    u32 unk1C;
    s32 unk20;
    s32 unk24;
    u32 *unk28;
    u32 unk2C;
    u8 pad30[8];
} M6A3D0ModelHeader;

/* One 8-byte F3DEX2 display-list command: opcode byte, parameter bytes, address word. */
typedef struct Game6A3D0DlCommand {
    s8 opcode;
    u8 unk1[2];
    u8 index;
    u32 address;
} Game6A3D0DlCommand;

s32 *func_1502B6BC(u32 *, s32, s32, s32, s32, s32);
void assetRelocateUntaggedOffset(u32 *, s32);
void func_1503D368(s8 *, s32);
s32 modelLoadDescriptorFlatTextures(s32);
void textureResourceLoadDisplayList(s32, s32, s32, s32, void *);
void func_1503D984(s32);
s32 func_1503D804(s32);
s32 func_150028BC(s32);
s32 modelLoadCharacterDefaults(s32, void *);
s32 modelLoadAnimationData(s32, s32);
void func_1503DD1C(s32);
void func_10004074(void *);
extern s32 modelStreamBase[];
extern s32 *modelVertexGroupStarts[];
extern u32 *modelDisplayLists[];
extern u32 *modelAlternateDisplayLists[];
extern s32 D_800C4BE0[];
extern u8 *modelTextureEntries[];
extern s32 D_800C5048[];
extern u16 modelVertexGroupCounts[];
extern u16 modelVertexCounts[];
extern u16 modelDisplayListCounts[];
extern u16 modelTextureEntryCounts[];
extern u16 modelMatrixCounts[];
extern void *modelSavedTexCoords[];
extern s32 modelVertexSegments[];
extern s32 modelSupportTriangles[];

/* Semantic role: model_load_bank01_resources.
 * Install model-indexed geometry/draw/texture tables; this is a shared loader.
 * See docs/evidence/assets/naming/actor_representation_asset_semantics.md.
 */
s32 modelLoadBank01Resources(s32 modelIndex, s32 arg1, void *actor, s32 loadTextures, s32 arg4) {
    s32 result;
    s32 i;
    u32 size;
    u32 tmp;
    M6A3D0ModelHeader *hdr;

    if (modelIndex == 0xFF) {
        return 0;
    }
    if (modelIndex >= 0xBB) {
        return 0;
    }
    result = 0;
    if (modelStreamBase[modelIndex] != 0) {
        return 0;
    }
    hdr = (M6A3D0ModelHeader *)func_1502B6BC(&size, 7, 0, 2, 1, modelIndex);
    if (hdr == NULL) {
        return 1;
    }
    modelStreamBase[modelIndex] = (s32)hdr + 0x38;
    modelVertexGroupStarts[modelIndex] = hdr->unk0;
    modelDisplayLists[modelIndex] = hdr->unk8;
    modelAlternateDisplayLists[modelIndex] = hdr->unk28;
    D_800C4BE0[modelIndex] = hdr->unk10;
    modelTextureEntries[modelIndex] = hdr->unk18;
    D_800C5048[modelIndex] = hdr->unk20;
    modelVertexGroupCounts[modelIndex] = hdr->unk4 >> 2;
    tmp = (modelVertexGroupStarts[modelIndex] != NULL) ? (u32)modelVertexGroupStarts[modelIndex] : (u32)modelDisplayLists[modelIndex];
    modelVertexCounts[modelIndex] = (tmp - (u32)hdr - 0x38) >> 4;
    modelDisplayListCounts[modelIndex] = hdr->unkC >> 2;
    for (i = 0; i < modelDisplayListCounts[modelIndex]; i++) {
        assetRelocateUntaggedOffset(&modelDisplayLists[modelIndex][i], (s32)hdr);
        func_1503D368((s8 *)modelDisplayLists[modelIndex][i], (s32)hdr);
    }
    tmp = hdr->unk2C >> 2; // ORIG: tmp holds the vertex block end, then this loop bound: the target stores both to its home sp+0x68 (0x174/0x17C, 0x220)
    for (i = 0; i < tmp; i++) {
        assetRelocateUntaggedOffset(&modelAlternateDisplayLists[modelIndex][i], (s32)hdr);
        func_1503D368((s8 *)modelAlternateDisplayLists[modelIndex][i], (s32)hdr);
    }
    modelTextureEntryCounts[modelIndex] = hdr->unk1C / 12;
    modelMatrixCounts[modelIndex] = hdr->unk14 >> 4;
    if (loadTextures != 0) {
        result |= modelLoadDescriptorFlatTextures(modelIndex);
        if (result == 0) {
            for (i = 0; i < modelDisplayListCounts[modelIndex]; i++) {
                textureResourceLoadDisplayList((s32)modelDisplayLists[modelIndex][i], 0, 0, 0x3E, 0);
            }
        }
    }
    if (result == 0) {
        func_1503D984(modelIndex);
        result |= func_1503D804(modelIndex);
    }
    if (result == 0 && ((actor != NULL && (*(s32 *)((u8 *)actor + 0x18) & 0x4000)) || (arg4 & 1))) {
        if (func_150028BC(modelIndex) != 0) {
            result |= 8;
        }
    }
    if (result == 0) {
        result |= modelLoadCharacterDefaults(modelIndex, 0);
        if (result == 0) {
            result |= modelLoadAnimationData(modelIndex, 0);
        }
    }
    if (result != 0) {
        if (modelSavedTexCoords[modelIndex] != NULL) {
            func_10004074(modelSavedTexCoords[modelIndex]);
        }
        func_1503DD1C(modelIndex);
        if (modelVertexSegments[modelIndex] != 0) {
            func_10004074((void *)modelVertexSegments[modelIndex]);
            modelVertexSegments[modelIndex] = 0;
        }
        if (modelSupportTriangles[modelIndex] != 0) {
            func_10004074((void *)modelSupportTriangles[modelIndex]);
            modelSupportTriangles[modelIndex] = 0;
        }
        if (modelStreamBase[modelIndex] != 0) {
            func_10004074((void *)(modelStreamBase[modelIndex] - 0x38));
            modelStreamBase[modelIndex] = 0;
        }
    }
    return result;
}

void func_1503D368(s8 *displayList, s32 baseAddress) {
    s32 i;
    Game6A3D0DlCommand *entry;

    if (displayList != NULL) {
        for (i = 0; displayList[i << 3] != -0x21; i++) {
            entry = (Game6A3D0DlCommand *)&displayList[i << 3];
            switch (entry->opcode) {
            case 1:
                assetRelocateUntaggedOffset(&entry->address, baseAddress);
                break;
            case -0x24:
                if (entry->index == 0xE) {
                    assetRelocateUntaggedOffset(&entry->address, baseAddress);
                }
                break;
            }
        }
    }
}
/* Semantic role: asset_relocate_untagged_offset (shared with display lists).
 * Only nonzero values with (value & 0x0F000000) == 0 receive the base address.
 * See docs/evidence/assets/naming/actor_representation_asset_semantics.md.
 */
void assetRelocateUntaggedOffset(u32 *offsetSlot, s32 baseAddress) {
    s32 offset;

    offset = *offsetSlot;
    if ((offset != 0) && !(offset & 0x0F000000)) {
        *offsetSlot = offset + baseAddress;
    }
}
void func_1503D45C(s32 *entries, s32 baseAddress) {
    s32 value;

    value = *entries;
    if (value != 0) {
        do {
            *entries = value + baseAddress;
            value = *(s32 *)((u8 *)entries + 8);
            entries = (s32 *)((u8 *)entries + 8);
        } while (value != 0);
    }
}
extern u16 modelAnimationCounts[];

/* Semantic role: animation_routes_relocate_event_offsets.
 * Eight-byte routes end at descriptor 999; optional event offsets at +4 are
 * relative to the route-record base. Store the route count by model index.
 * See docs/evidence/assets/naming/actor_representation_asset_semantics.md.
 */
void animationRoutesRelocateEventOffsets(u8 *routeRecord, s32 modelIndex) {
    u16 *routeBase;

    routeBase = (u16 *)routeRecord;
    if (*(u16 *)routeRecord != 0x3E7) {
        do {
            if (*(s32 *)((u8 *)routeRecord + 4) != 0) {
                assetRelocateUntaggedOffset((u32 *)((u8 *)routeRecord + 4), (s32)routeBase);
            }
            routeRecord += 8;
        } while (*(u16 *)routeRecord != 0x3E7);
    }
    modelAnimationCounts[modelIndex] = (s16)(((s32)((u8 *)routeRecord - (u8 *)routeBase)) >> 3);
}
extern u8 *modelAnimationShareLists[];
extern u8 modelAnimationShareCounts[];
extern void *modelDataTable[];

void modelShareAnimationData(s32 modelIndex) {
    s32 i;
    s32 j;
    s32 k;

    for (i = 0; i < 5; i++) {
        for (j = 0; j < modelAnimationShareCounts[i]; j++) {
            if (modelIndex == modelAnimationShareLists[i][j]) {
                for (k = 0; k < modelAnimationShareCounts[i]; k++) {
                    modelDataTable[modelAnimationShareLists[i][k]] = modelDataTable[modelIndex];
                    modelAnimationCounts[modelAnimationShareLists[i][k]] = modelAnimationCounts[modelIndex];
                }
                return;
            }
        }
    }
}

s32 modelGetAnimationShareLeader(s32 modelIndex) {
    s32 i;
    s32 j;

    for (i = 0; i < 5; i++) {
        for (j = 0; j < modelAnimationShareCounts[i]; j++) {
            if (modelIndex == modelAnimationShareLists[i][j]) {
                return *modelAnimationShareLists[i];
            }
        }
    }
    return modelIndex;
}
/* Animation resource header; its offsets relocate against the header, and the
 * table keeps the address just past it (route records, animationRoutesRelocateEventOffsets). */
typedef struct Game6A3D0Resource {
    s32 *entries;
    u8 *field4;
    u8 *field8;
    u8 padC[4];
} Game6A3D0Resource;

Game6A3D0Resource *func_1502B5C8(u32 *, s32, ...);
void func_1503D45C(s32 *, s32);
void animationRoutesRelocateEventOffsets(u8 *, s32);
void modelShareAnimationData(s32);

/* The resource header held in modelDataTable[model] while it is relocated. */
#define GAME6A3D0_RESOURCE(model) ((Game6A3D0Resource *)modelDataTable[model])

s32 modelLoadAnimationData(s32 modelIndex, s32 arg1) {
    u32 size;
    Game6A3D0Resource *resource;

    if (modelDataTable[modelIndex] != NULL) {
        return 0;
    }
    resource = func_1502B5C8(&size, 2, 0xF, modelGetAnimationShareLeader(modelIndex));
    if (resource == NULL) {
        modelDataTable[modelIndex] = NULL;
        modelAnimationCounts[modelIndex] = 0;
        modelShareAnimationData(modelIndex);
        return 4;
    }
    modelDataTable[modelIndex] = resource;
    if (GAME6A3D0_RESOURCE(modelIndex)->entries != NULL) {
        GAME6A3D0_RESOURCE(modelIndex)->entries = (s32 *)((u8 *)modelDataTable[modelIndex] + (s32)GAME6A3D0_RESOURCE(modelIndex)->entries);
        func_1503D45C(GAME6A3D0_RESOURCE(modelIndex)->entries, (s32)(GAME6A3D0_RESOURCE(modelIndex) + 1));
    }
    if (GAME6A3D0_RESOURCE(modelIndex)->field4 != NULL) {
        GAME6A3D0_RESOURCE(modelIndex)->field4 = (u8 *)modelDataTable[modelIndex] + (s32)GAME6A3D0_RESOURCE(modelIndex)->field4;
    }
    if (GAME6A3D0_RESOURCE(modelIndex)->field8 != NULL) {
        GAME6A3D0_RESOURCE(modelIndex)->field8 = (u8 *)modelDataTable[modelIndex] + (s32)GAME6A3D0_RESOURCE(modelIndex)->field8;
    }
    modelDataTable[modelIndex] = GAME6A3D0_RESOURCE(modelIndex) + 1;
    animationRoutesRelocateEventOffsets(modelDataTable[modelIndex], modelIndex);
    modelShareAnimationData(modelIndex);
    return 0;
}
extern s32 modelInfoTable[];

/* Semantic role: model_load_bank11_defaults.
 * The first relocated descriptor pointer becomes modelInfoTable[modelIndex].
 * See docs/evidence/assets/naming/actor_representation_asset_semantics.md.
 */
s32 modelLoadCharacterDefaults(s32 modelIndex, void *arg1) {
    u32 sp2C;
    s32 *v;

    if (modelInfoTable[modelIndex] != 0) {
        return 0;
    }
    v = func_1502B6BC(&sp2C, 2, 0, 2, 0x11, modelIndex);
    if (v == 0) {
        modelInfoTable[modelIndex] = 0;
        return 2;
    } else {
        modelInfoTable[modelIndex] = (s32)v;
        modelInfoTable[modelIndex] = *v;
    }
    return 0;
}
void *func_10003C40(s32, s32, s32, s32);

/* One saved vertex texture coordinate pair. */
typedef struct Game6A3D0TexCoord {
    s16 s;
    s16 t;
} Game6A3D0TexCoord;

/* Copy a model's vertex texture coordinates into modelSavedTexCoords: only
 * model 0x24 has a saved set (0x5E vertices from vertex group 0). */
s32 func_1503D804(s32 modelIndex) {
    s32 count;
    s32 group = -1;
    Vtx *source;
    Game6A3D0TexCoord *destination;

    if (modelIndex == 0x24) {
        count = 0x5E;
        group = 0;
    } else {
        count = 0;
    }
    if (count == 0) {
        return 0;
    }
    if (modelSavedTexCoords[modelIndex] != NULL) {
        return 0;
    }
    source = (Vtx *)modelStreamBase[modelIndex];
    if (group != -1) {
        source += modelVertexGroupStarts[modelIndex][group];
    }
    if ((modelSavedTexCoords[modelIndex] = func_10003C40(count * sizeof(Game6A3D0TexCoord), 1, 0, 2)) == NULL) {
        return 1;
    }
    destination = modelSavedTexCoords[modelIndex];
    for (modelIndex = 0; modelIndex < count; modelIndex++) { // FAKE: the model index parameter is reused as the copy loop counter; a separate counter local grows the frame by 8 bytes (fdiff 1)
        destination[modelIndex].s = source[modelIndex].v.tc[0];
        destination[modelIndex].t = source[modelIndex].v.tc[1];
    }
    return 0;
}
extern s16 D_800C5918[];

/* Display-list layers per model; the binary keeps this loop (a1 steps by 4 to 4). */
#define GAME6A3D0_DL_LAYERS 1

void func_1503D984(s32 model) {
    s32 count;
    s32 i;
    s32 j;
    u32 *dl;
    s8 cmd;

    count = 0;
    for (i = 0; i < GAME6A3D0_DL_LAYERS; i++) {
        dl = (u32 *)modelDisplayLists[model][i];
        for (j = 0; (cmd = dl[j * 2] >> 24) != -0x21; j++) {
            if (cmd == 5) {
                count += 1;
            } else if (cmd == 6) {
                count += 2;
            } else if ((cmd >> 4) == 1) {
                count += 4;
            }
        }
    }
    D_800C5918[model] = count;
}

/* Partial header at stream address - 0x38; the preceding bytes are opaque. */
typedef struct Game6A3D0StreamHeader {
    u8 pad0[0x30];
    s32 data_address;
    u32 length;
} Game6A3D0StreamHeader;

s32 func_1503DA3C(s32 modelIndex, s32 index) {
    s32 streamAddress;
    s32 dataAddress;
    u8 value;
    u32 header;

    streamAddress = modelStreamBase[modelIndex];
    header = (u32)streamAddress - 0x38U;
    if (streamAddress == 0) {
        return 0xFF;
    }
    if (((Game6A3D0StreamHeader *)header)->length < ((u32)index + 1U)) {
        return 0xFF;
    }
    dataAddress = ((Game6A3D0StreamHeader *)header)->data_address;
    if (dataAddress != 0) {
        value = *((u8 *)dataAddress + index);
    } else {
        value = 0xFF;
    }
    return value;
}
s32 modelLoadBank01Resources(s32, s32, void *, s32, s32);
s32 func_15084044(void *, s32);

s32 func_1503DA9C(u8 *actor, s32 modelIndex, s32 arg2, s32 loadTextures) {
    u8 *node;
    s32 i;
    s32 result;
    u32 *dl;

    node = *(u8 **)(actor + 0x144);
    if (modelStreamBase[modelIndex] == 0) {
        result = modelLoadBank01Resources(modelIndex, 0, node, loadTextures, actor[0xAC]);
    } else {
        result = 0;
        if (((node != 0 && (*(s32 *)(node + 0x18) & 0x4000)) || (actor[0xAC] & 1)) && modelVertexSegments[modelIndex] == 0) {
            func_150028BC(modelIndex);
        }
        if (loadTextures != 0 && modelTextureEntryCounts[modelIndex] != 0 && *(u32 *)modelTextureEntries[modelIndex] < 0x10000000U) {
            result = modelLoadDescriptorFlatTextures(modelIndex);
            for (i = 0; i < modelDisplayListCounts[modelIndex]; i++) {
                dl = (u32 *)modelDisplayLists[modelIndex][i];
                textureResourceLoadDisplayList((s32)dl, 0, 0, 0x3E, 0);
            }
        }
    }
    if (result == 0) {
        result = func_15084044(actor, arg2);
    }
    return result;
}
extern s32 textureResourceLoad(s32, s32 *, s32, s32);
extern void func_1510D7AC(s32 arg0);

/* Semantic role: model_load_descriptor_flat_textures.
 * Twelve-byte descriptors supply flat IDs at +4 and receive loaded bases at +0.
 * See docs/evidence/assets/naming/actor_representation_asset_semantics.md.
 */
typedef struct Game6A3D0Entry {
    s32 value;
    s32 key;
    s32 extra;
} Game6A3D0Entry;

s32 modelLoadDescriptorFlatTextures(s32 modelIndex) {
    Game6A3D0Entry *entry;
    u16 *count;
    u8 **table;
    s32 flags;
    s32 i;

    count = &modelTextureEntryCounts[modelIndex];
    flags = 0;
    i = 0;
    if (*count > 0) {
        table = &modelTextureEntries[modelIndex];
        entry = (Game6A3D0Entry *)*table;
        do {
            ((Game6A3D0Entry *)*table)[i].value = textureResourceLoad(entry->key, 0, 0x3E, 1);
            entry = &((Game6A3D0Entry *)*table)[i];
            if (entry->value == (s32)0x80000000) {
                flags |= 0x10;
            }
            i++;
            entry++;
        } while (i < *count);
    }
    return flags;
}

void func_1503DD1C(s32 modelIndex) {
    Game6A3D0Entry *entry;
    s32 key;
    s32 i;

    for (i = 0; i < modelTextureEntryCounts[modelIndex]; i++) {
        entry = &((Game6A3D0Entry *)modelTextureEntries[modelIndex])[i];
        if (entry->value != (s32)0x80000000) {
            if (entry->key != entry->value) {
                key = entry->key;
                func_1510D7AC(key);
            }
        }
    }
}
