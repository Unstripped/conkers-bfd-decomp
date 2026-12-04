#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_305D0.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_early_callback_state_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - levelAssetsLoad
 * - textureResourceSizesLoad
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

extern s32 vertexBlendGroups;
extern s32 vertexBlendGroupCounts;
extern s32 levelAssetCommands[];
extern s32 groundHits[];
void func_15001460(void *);
void func_15001970(void);
void func_15002754(void);
void collisionSelectSet(s32);

typedef struct {
    s32 start;
    s32 end;
    s32 unk8;
} Game305D0Reloc;

void vertexBlendGroupsRelocate(s32 index, s32 base, s32 groups) {
    s32 i;

    ((s32 *)vertexBlendGroups)[index] = groups;
    ((u8 *)vertexBlendGroupCounts)[index] = 0;
    if (groups != 0) {
        ((Game305D0Reloc **)vertexBlendGroups)[index] = (Game305D0Reloc *)((u8 *)((Game305D0Reloc **)vertexBlendGroups)[index] + base);
        for (i = 0; ((Game305D0Reloc **)vertexBlendGroups)[index][i].start != 0; i++) {
            ((Game305D0Reloc **)vertexBlendGroups)[index][i].start += base;
            ((Game305D0Reloc **)vertexBlendGroups)[index][i].end += base;
        }
        ((u8 *)vertexBlendGroupCounts)[index] = i;
    }
}
typedef struct {
    u32 commands;
    u8 pad4[4];
    u32 field8;
    u8 padC[4];
    u32 resource;
    u8 pad14[0xC];
    s32 field20;
    u8 pad24[4];
} Game305D0Asset;

typedef struct {
    Game305D0Asset *asset;
    s32 present;
} Game305D0AssetEntry;

typedef struct {
    u8 pad0[0x4B];
    u8 assetList;
} Game305D0Scene;

extern s32 levelAssetVertices[4];
extern s32 D_800B0E20[4];
extern u32 levelAssetVertexCounts[4];
extern s8 levelAssetEntryCount;
extern Game305D0AssetEntry *levelAssetEntries;
extern Game305D0Scene *levelSettings;
extern s32 *D_80082B20[];
void *func_10003C40(s32, s32, s32, s32);
void func_100226F0(void *, s32);
void vertexBlendGroupsRelocate(s32, s32, s32);
void textureResourceCacheReset(void);
void triangleAttributesSet(s32);
void displayListRelocateVerticesAndMatrices(void *, s32, s32);
void *func_1502B6BC(u32 *, s32, s32 *, s32, s32, s32);
s32 textureResourceLoadDisplayList(s32, s32, s32, s32, void *);
s32 textureResourceLoad(s32, s32 *, s32, s32);

void levelAssetsLoad(s32 level) {
    Game305D0AssetEntry *entries;
    Game305D0AssetEntry *entry;
    s32 count;
    s32 success;
    Game305D0Asset *asset;
    u32 index;
    s32 value;
    s32 ignored;
    s32 i;
    u32 commands;

    if (level >= 0x45) {
        level = 0;
    }
    entries = func_1502B6BC((u32 *)&success, 0, &count, 2, 4, level);
    levelAssetEntries = entries;
    for (i = 1; i != 4; i++) {
        levelAssetCommands[i] = 0;
        levelAssetVertices[i] = 0;
        levelAssetVertexCounts[i] = 0;
    }
    textureResourceCacheReset();
    if (success != 0) {
        vertexBlendGroups = (s32)func_10003C40(count * 4, 1, 0, 0);
        vertexBlendGroupCounts = (s32)func_10003C40(count, 1, 0, 0);
        func_100226F0((void *)vertexBlendGroupCounts, count);
        func_100226F0((void *)vertexBlendGroups, count);
        levelAssetEntryCount = count;
        for (index = 0; index < count; index++) {
            asset = entries[index].asset;
            if (asset != NULL && entries[index].present != 0) {
                if (asset->commands != 0) {
                    asset->commands += (u32)asset;
                }
                if (asset->field8 != 0) {
                    asset->field8 += (u32)asset;
                }
                if (asset->resource != 0) {
                    asset->resource += (u32)asset;
                }
                vertexBlendGroupsRelocate(index, (s32)asset, asset->field20);
                if (index < 4) {
                    levelAssetCommands[index] = asset->commands;
                    commands = levelAssetCommands[index];
                    levelAssetVertices[index] = (s32)(asset + 1);
                    levelAssetVertexCounts[index] = (commands - (u32)(asset + 1)) >> 4;
                    D_800B0E20[index] = asset->field8;
                    if (index == 0) {
                        triangleAttributesSet(asset->resource);
                        commands = levelAssetCommands[index];
                    }
                    displayListRelocateVerticesAndMatrices((void *)commands, levelAssetVertices[index] + 0xFF000000, (s32)asset);
                    textureResourceLoadDisplayList(levelAssetCommands[index], 0, 1, 0x3F, 0);
                } else {
                    displayListRelocateVerticesAndMatrices((void *)asset->commands, 0, (s32)asset);
                }
            }
        }
    }
    if (levelSettings->assetList != 0) {
        value = D_80082B20[levelSettings->assetList][0];
        i = 1;
        while (value != 0) {
            textureResourceLoad(value, &ignored, 0x3E, 0);
            value = D_80082B20[levelSettings->assetList][i];
            i++;
        }
    }
}
extern s32 textureResourceAddresses[];
extern s8 textureResourceStates[];
extern s32 currentLevel;
extern s32 textureResourceFirstUsed;
extern s32 textureResourceLastUsed;
extern u8 textureResourceAgeOnlyAfterLoad;

void textureResourceCacheReset(void) {
    s32 i;

    for (i = 0; i < 0x1E52; i++) {
        textureResourceAddresses[i] = -1;
        textureResourceStates[i] = 0;
    }
    textureResourceFirstUsed = 0xFFFF;
    textureResourceLastUsed = -1;
    if ((currentLevel != 1) && (currentLevel != 0x32)) {
        textureResourceAgeOnlyAfterLoad = 0;
        return;
    }
    textureResourceAgeOnlyAfterLoad = 1;
}
void func_10004074(s32);
void *func_10003C40(s32, s32, s32, s32);
void func_10004514(s32, s32, s32, s32);
extern u8 D_1A37E0;
extern u16 textureResourceStoredSizes;
extern s16 textureResourceDecompressedSizes;
extern s16 D_800BC444;

void textureResourceSizesLoad(void) {
    u8 *buf;
    u32 rom;
    s32 i;
    s32 odd;
    u8 *p;
    s32 val;
    s16 *dst;

    buf = func_10003C40(0x10, 1, 2, 0);
    rom = (u32)&D_1A37E0;
    dst = &textureResourceDecompressedSizes;
    for (i = 0; i < 0x1E52; i++) {
        if ((&textureResourceStoredSizes)[i]) {} // FAKE: extra size-IV reference ties its priority with the store IV (lower bit wins: size IV s2, store IV s3)
        if (rom & 1) {
            rom--;
            odd = 1;
        } else {
            odd = 0;
        }
        func_10004514(rom, (s32)buf, 0x10, 1);
        p = odd + buf;
        val = (p[0] << 24) + (p[1] << 16) + (p[2] << 8) + p[3];
        dst[i] = val;
        rom += (&textureResourceStoredSizes)[i] + odd;
    }
    func_10004074((s32)buf);
}
typedef struct {
    u8 pad0[0x1C];
    s32 resource;
    u8 pad20[0x2F];
    u8 flags;
    u8 pad50[6];
    s16 length;
    s16 start;
    u8 pad5A[0x46];
} Game305D0Record;

void collisionSetCommit(s32);
s32 func_15002878(void);
extern s32 scratchBuffer;
extern s32 D_800D2C2C;
extern s8 objectCollisionPass;
extern s32 D_800D3668[1];
extern s32 D_800D366C;
extern s32 pendingTriangleCount;
extern s32 collisionTriangles;
extern s8 levelGeometryReady;
extern s32 placedObjectCount;
extern Game305D0Record *placedObjects;

void collisionSetsBuild(s32 unused) {
    s32 size;
    s32 offset;
    s32 secondOffset;
    s32 index;
    s32 start;
    Game305D0Record *record;

    levelGeometryReady = 0;
    func_15001970();
    objectCollisionPass = 0;
    collisionSetBegin(0);
    collisionSetAddCommands(levelAssetCommands[0]);
    func_15002754();
    func_15001460((void *)levelAssetCommands[0]);
    collisionSetCommit(0);
    collisionSetBegin(1);
    collisionSetAddCommands(levelAssetCommands[3]);
    func_15002754();
    func_15001460((void *)levelAssetCommands[3]);
    collisionSetCommit(1);
    collisionSetBegin(2);
    for (index = 0, offset = 0; index < placedObjectCount; index++, offset += 0xA0) {
        record = (Game305D0Record *)((u32)placedObjects + offset);
        if ((record->flags & 0x60) != 0x20) {
            collisionSetAddCommands(record->resource);
        }
    }
    func_15002754();
    objectCollisionPass = 1;
    D_800D2C2C = 0;
    index = 0;
    for (secondOffset = 0; index < placedObjectCount; index++, secondOffset += 0xA0) {
        record = (Game305D0Record *)((u32)placedObjects + secondOffset);
        if ((record->flags & 0x60) != 0x20) {
            start = pendingTriangleCount;
            record->start = pendingTriangleCount;
            func_15001460((void *)((Game305D0Record *)((u32)placedObjects + secondOffset))->resource);
            ((Game305D0Record *)((u32)placedObjects + secondOffset))->length = pendingTriangleCount - start;
        } else {
            record->start = 0;
            ((Game305D0Record *)((u32)placedObjects + secondOffset))->length = 0;
        }
    }
    collisionSetCommit(2);
    objectCollisionPass = 0;
    groundHits[0] = 0;
    groundHits[1] = collisionTriangles << 8;
    collisionSelectSet(0);
    size = (func_15002878() + 7) & ~7;
    D_800D3668[0] = scratchBuffer;
    D_800D366C = D_800D3668[0] + size;
    collisionSelectSet(2);
}
void func_15001A08(void);
void func_15001BC8(s32, s16 *, s16 *);
void func_15001CEC(s32);
void func_150025FC(void);
extern s16 levelCollisionNodeCount;
extern s16 levelCollisionLeafCount;

void collisionTreesBuild(void) {
    func_15001A08();
    func_15001BC8(0, &levelCollisionNodeCount, &levelCollisionLeafCount);
    func_15001BC8(1, 0, 0);
    func_15001CEC(2);
    collisionSelectSet(0);
    func_150025FC();
    levelGeometryReady = 1;
}
/* Descriptive role: flat_asset_find_cached_index.
 * Evidence: docs/evidence/assets/naming/model_resource_role_names.md.
 */
s32 textureResourceFindByAddress(s32 cachedAddress) {
    s32 resourceIndex;

    for (resourceIndex = 0; resourceIndex < 0x1E52; resourceIndex++) {
        if (cachedAddress == textureResourceAddresses[resourceIndex]) {
            return resourceIndex;
        }
    }
    return -1;
}
void func_150039B0(s32 unused) {

}
extern s32 triangleAttributes;

void triangleAttributesSet(s32 attributes) {
    s32 v;

    v = attributes;
    triangleAttributes = v;
    if (v != 0) {
        v = (s32)(((u32)v + 8U) & 0xFFFFFFFFFFFFFFFFu);
        triangleAttributes = v;
    }
}
