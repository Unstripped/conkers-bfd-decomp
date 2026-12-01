#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_305D0.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_early_callback_state_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_150031EC
 * - func_15003570
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

extern s32 D_800B0E30;
extern s32 D_800B0E34;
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

void func_15003120(s32 arg0, s32 arg1, s32 arg2) {
    s32 i;

    ((s32 *)D_800B0E30)[arg0] = arg2;
    ((u8 *)D_800B0E34)[arg0] = 0;
    if (arg2 != 0) {
        ((Game305D0Reloc **)D_800B0E30)[arg0] = (Game305D0Reloc *)((u8 *)((Game305D0Reloc **)D_800B0E30)[arg0] + arg1);
        for (i = 0; ((Game305D0Reloc **)D_800B0E30)[arg0][i].start != 0; i++) {
            ((Game305D0Reloc **)D_800B0E30)[arg0][i].start += arg1;
            ((Game305D0Reloc **)D_800B0E30)[arg0][i].end += arg1;
        }
        ((u8 *)D_800B0E34)[arg0] = i;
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

extern s32 D_800B0E10[4];
extern s32 D_800B0E20[4];
extern u32 D_800B0E40[4];
extern s8 D_800B0E38;
extern Game305D0AssetEntry *D_800B0E50;
extern Game305D0Scene *levelSettings;
extern s32 *D_80082B20[];
void *func_10003C40(s32, s32, s32, s32);
void func_100226F0(void *, s32);
void func_15003120(s32, s32, s32);
void func_150034B4(void);
void func_150039BC(s32);
void func_150049A4(void *, s32, s32);
void *func_1502B6BC(u32 *, s32, s32 *, s32, s32, s32);
s32 func_1510CE60(s32, s32, s32, s32, void *);
s32 textureResourceLoad(s32, s32 *, s32, s32);

void func_150031EC(s32 level) {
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
    D_800B0E50 = entries;
    for (i = 1; i != 4; i++) {
        levelAssetCommands[i] = 0;
        D_800B0E10[i] = 0;
        D_800B0E40[i] = 0;
    }
    func_150034B4();
    if (success != 0) {
        D_800B0E30 = (s32)func_10003C40(count * 4, 1, 0, 0);
        D_800B0E34 = (s32)func_10003C40(count, 1, 0, 0);
        func_100226F0((void *)D_800B0E34, count);
        func_100226F0((void *)D_800B0E30, count);
        D_800B0E38 = count;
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
                func_15003120(index, (s32)asset, asset->field20);
                if (index < 4) {
                    levelAssetCommands[index] = asset->commands;
                    commands = levelAssetCommands[index];
                    D_800B0E10[index] = (s32)(asset + 1);
                    D_800B0E40[index] = (commands - (u32)(asset + 1)) >> 4;
                    D_800B0E20[index] = asset->field8;
                    if (index == 0) {
                        func_150039BC(asset->resource);
                        commands = levelAssetCommands[index];
                    }
                    func_150049A4((void *)commands, D_800B0E10[index] + 0xFF000000, (s32)asset);
                    func_1510CE60(levelAssetCommands[index], 0, 1, 0x3F, 0);
                } else {
                    func_150049A4((void *)asset->commands, 0, (s32)asset);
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
extern s32 D_800B0E58[];
extern s8 D_800BC448[];
extern s32 currentLevel;
extern s32 D_800D9F58;
extern s32 D_800D9F5C;
extern u8 D_800D9F60;

void func_150034B4(void) {
    s32 i;

    for (i = 0; i < 0x1E52; i++) {
        D_800B0E58[i] = -1;
        D_800BC448[i] = 0;
    }
    D_800D9F58 = 0xFFFF;
    D_800D9F5C = -1;
    if ((currentLevel != 1) && (currentLevel != 0x32)) {
        D_800D9F60 = 0;
        return;
    }
    D_800D9F60 = 1;
}
void func_10004074(s32);
void *func_10003C40(s32, s32, s32, s32);
void func_10004514(s32, s32, s32, s32);
extern u8 D_1A37E0;
extern u16 D_80091D20;
extern s16 D_800B87A0;
extern s16 D_800BC444;

void func_15003570(void) {
    u8 *buf;
    u32 rom;
    s32 i;
    s32 odd;
    u8 *p;
    s32 val;
    s16 *dst;

    buf = func_10003C40(0x10, 1, 2, 0);
    rom = (u32)&D_1A37E0;
    dst = &D_800B87A0;
    for (i = 0; i < 0x1E52; i++) {
        if ((&D_80091D20)[i]) {} // FAKE: extra size-IV reference ties its priority with the store IV (lower bit wins: size IV s2, store IV s3)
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
        rom += (&D_80091D20)[i] + odd;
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
extern s32 D_8003809C;
extern s32 D_800D2C2C;
extern s8 D_800D2C68;
extern s32 D_800D3668[1];
extern s32 D_800D366C;
extern s32 pendingTriangleCount;
extern s32 collisionTriangles;
extern s8 D_800DBE62;
extern s32 placedObjectCount;
extern Game305D0Record *placedObjects;

void func_15003668(s32 arg0) {
    s32 size;
    s32 offset;
    s32 secondOffset;
    s32 index;
    s32 start;
    Game305D0Record *record;

    D_800DBE62 = 0;
    func_15001970();
    D_800D2C68 = 0;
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
    D_800D2C68 = 1;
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
    D_800D2C68 = 0;
    groundHits[0] = 0;
    groundHits[1] = collisionTriangles << 8;
    collisionSelectSet(0);
    size = (func_15002878() + 7) & ~7;
    D_800D3668[0] = D_8003809C;
    D_800D366C = D_800D3668[0] + size;
    collisionSelectSet(2);
}
void func_15001A08(void);
void func_15001BC8(s32, s16 *, s16 *);
void func_15001CEC(s32);
void func_150025FC(void);
extern s16 D_800DBE2A;
extern s16 D_800DBE2C;
extern s8 D_800DBE62;

void func_150038A0(void) {
    func_15001A08();
    func_15001BC8(0, &D_800DBE2A, &D_800DBE2C);
    func_15001BC8(1, 0, 0);
    func_15001CEC(2);
    collisionSelectSet(0);
    func_150025FC();
    D_800DBE62 = 1;
}
/* Descriptive role: flat_asset_find_cached_index.
 * Evidence: docs/evidence/assets/naming/model_resource_role_names.md.
 */
s32 func_1500390C(s32 cachedAddress) {
    s32 resourceIndex;

    for (resourceIndex = 0; resourceIndex < 0x1E52; resourceIndex++) {
        if (cachedAddress == D_800B0E58[resourceIndex]) {
            return resourceIndex;
        }
    }
    return -1;
}
void func_150039B0(s32 arg0) {

}
extern s32 triangleAttributes;

void func_150039BC(s32 arg0) {
    s32 v;

    v = arg0;
    triangleAttributes = v;
    if (v != 0) {
        v = (s32)(((u32)v + 8U) & 0xFFFFFFFFFFFFFFFFu);
        triangleAttributes = v;
    }
}
