// func_150031EC (src/game/game_305D0.c): stage 6: full=30 text=25 reloc=5 shape=9; frame/slots/s-regs/first loop match (loop1 must use its own index i, not index); remaining: in the index<4 block &levelAssetCommands[index] must be computed before &D_800B0E10[index] (t3/t5 vs t3/t4) and one t-reg ring shift after it. Draft stores levelAssetCommands first (d0, fdiff 208); faithful store order variant (D_800B0E10 first, commands reloaded inside if(index==0)) scores fdiff 235: .scratch/D6J/v31EC_b7.c. Pointer locals commandSlot/vertexSlot grow the frame.
extern s32 D_800B0E30;
extern s32 D_800B0E34;
extern s32 levelAssetCommands[];
void func_150034B4(void);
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
s32 func_1510D0EC(s32, s32 *, s32, s32);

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
    Game305D0Asset *vertices;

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
                    commands = asset->commands;
                    vertices = asset + 1;
                    levelAssetCommands[index] = commands;
                    D_800B0E10[index] = (s32)vertices;
                    D_800B0E40[index] = (commands - (u32)vertices) >> 4;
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
            func_1510D0EC(value, &ignored, 0x3E, 0);
            value = D_80082B20[levelSettings->assetList][i];
            i++;
        }
    }
}
