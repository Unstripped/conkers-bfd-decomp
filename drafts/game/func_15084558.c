// func_15084558 (src/game/game_AEB40.c): stage 3: full=118 text=99 reloc=18 shape=37; retired-tool candidate (from the #if 0 block) scored only this round, not reworked: actors address hoisted into s8 vs target per-use lui, branch order of the model-byte tests (lbu 4/5 swap), stack 68 vs 64 slot
extern s32 D_800C5C08[];
extern s32 D_800C6070[];
extern s32 D_800C6360[];
void func_15084558(GameAEB40State *arg0) {
    void *route;
    s32 pad0;
    s32 pad1;
    s32 pad2;
    s32 count;
    u8 *list;
    s32 model;
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    s32 freeShared;
    s32 freeRoute;
    s32 freeDefaults;
    u8 *other;
    u8 *entries;
    void *resource;

    model = arg0->pad0[4];
    if (model != 0xFF && modelStreamBase[model] != NULL) {
        count = arg0->field_2C9;
        list = arg0->field_2C4;
        func_1508434C(arg0);
        for (i = 0; i < count; i++) {
            freeShared = 1;
            freeRoute = 1;
            freeDefaults = 1;
            for (j = 0; j < i; j++) {
                if (list[j] == list[i]) {
                }
            }
            for (j = 0; j < 25; j++) {
                if (j != ((u8 *)arg0 - (u8 *)&actors) / 0x32C) {
                    other = (u8 *)&actors + j * 0x32C;
                    if (*(s32 *)other != 0 && other[4] != 0xFF && other[5] != 2) {
                        n = other[0x2C9];
                        entries = *(u8 **)(other + 0x2C4);
                        for (k = 0; k < n; k++) {
                            if (entries[k] == list[i]) {
                                freeShared = 0;
                            }
                            if (modelDataTable[entries[k]] == modelDataTable[list[i]] && modelDataTable[entries[k]] != NULL) {
                                freeRoute = 0;
                            }
                            if (modelInfoTable[entries[k]] == modelInfoTable[list[i]] && modelInfoTable[entries[k]] != NULL) {
                                freeDefaults = 0;
                            }
                        }
                    }
                }
            }
            if (freeRoute) {
                route = modelDataTable[list[i]];
                if (route != NULL) {
                    func_100043B4((s32)((u8 *)route - 0x10), 3);
                    for (k = 0; k < 187; k++) {
                        if (route == modelDataTable[k]) {
                            modelDataTable[k] = NULL;
                        }
                    }
                }
            }
            if (freeDefaults) {
                if (modelInfoTable[list[i]] != NULL) {
                    func_100043B4((s32)(modelInfoTable[list[i]] - 0x10), 3);
                    modelInfoTable[list[i]] = NULL;
                }
            }
            if (freeShared) {
                if (modelStreamBase[list[i]] != NULL) {
                    if (D_800C5C08[model] != 0) {
                        func_10004074(D_800C5C08[model]);
                        D_800C5C08[model] = 0;
                        func_10004074(D_800C6070[model]);
                        D_800C6070[model] = 0;
                    }
                    if (D_800C6360[model] != 0) {
                        func_10004074(D_800C6360[model]);
                        D_800C6360[model] = 0;
                    }
                }
            }
        }
    }
}
