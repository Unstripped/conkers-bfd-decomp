#include "types.h"

/*
 * Reviewed source unit: src/game/game_2D540.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_directly_called_families.md
 *
 * TODO: Implement these source-unit functions:
 * - func_150000B0
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

void func_15000090(void) {
    func_1000DEC4();
}

typedef struct D9BMusicCfg {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ u16 unk02;
    /* 0x04 */ u16 unk04;
    /* 0x06 */ s16 unk06;
    /* 0x08 */ u16 unk08;
    /* 0x0A */ u16 unk0A;
    /* 0x0C */ u8 mode;
    /* 0x0D */ u8 unk0D;
} D9BMusicCfg; /* size = 0xE */

extern void *levelSettings;
extern u8 *gameFlags;
extern u8 levelJustLoaded;
extern s32 previousLevel;
extern u8 D_80041F00;
extern s32 D_80041F04, D_80041F08, D_80041F0C;
s32 func_1000B548(s32 *);
void func_1000E2F4(s32);
s32 func_1000E46C(s32, s32, s32, s32);
void func_1000E40C(s32, s32);
void func_1000DF68(s32, s32, s32);
void func_1000DE1C(s32, s32);
void func_1000D96C(s32, s32, s32);
void func_10017944(s32, s32);

void func_150000B0(void) {
    D9BMusicCfg cfg;
    s32 count;
    s32 j;
    s32 arr[3];
    s32 i;
    s32 n;
    s32 flag;

    n = 0;
    flag = 0;
    D_80041F00 = 0;
    if (levelSettings) {
        cfg = *(D9BMusicCfg *)((u8 *)levelSettings + 0x2C);
    } else {
        cfg.mode = 1;
        cfg.unk02 = 0;
        cfg.unk08 = 0;
        cfg.unk0D = 2;
        cfg.unk00 = 0;
        cfg.unk06 = 0;
    }
    D_80041F04 = 0;
    D_80041F08 = 0;
    D_80041F0C = 0;
    if (cfg.unk00 == 1 && (gameFlags[4] & 0x80)) {
        cfg.unk00 = 0x46;
        cfg.unk04 = 0x10;
    }
    switch (cfg.mode) {
        case 2:
            flag = 1;
        case 0:
        case 4:
            func_1000DEC4();
            break;
        case 3:
            flag = 1;
        case 1:
            if (levelJustLoaded == 2) {
                func_1000DEC4();
            } else if (previousLevel != 0x22) {
                flag = 0;
                cfg.unk00 = -1;
                cfg.unk06 = -1;
            }
            break;
    }
    count = i = func_1000B548(arr);
    for (; i < 3; i++) {
        arr[i] = -1;
    }
    if (cfg.mode == 4 && cfg.unk06 >= 0) {
        for (i = 0; i < 3; i++) {
            if (arr[i] == cfg.unk06) {
                if (cfg.unk00 >= 0) {
                    for (j = 0; j < 3; j++) {
                        if (arr[j] == cfg.unk00) {
                            cfg.unk06 = 0;
                        }
                    }
                }
                if (cfg.unk06 >= 0) {
                    cfg.unk00 = cfg.unk06;
                    cfg.unk04 = cfg.unk0A;
                    cfg.unk02 = cfg.unk08;
                }
            }
        }
        if (cfg.unk06 >= 0) {
            cfg.unk06 = 0;
        }
    }
    func_1000E2F4(0);
    if (!flag) {
        for (i = 0; i < 3; i++) {
            if (arr[i] != -1) {
                if (arr[i] == cfg.unk00) {
                    func_1000E46C(cfg.unk00, 0, cfg.unk04, 0);
                    func_1000E46C(cfg.unk00, 100, cfg.unk04 ^ 0xFFFF, 0);
                    func_1000E40C(cfg.unk00, cfg.unk02);
                    func_1000DF68(cfg.unk00, 0x7FFF, 0);
                    arr[i] = -1;
                    cfg.unk00 = -1;
                    count--;
                } else if (arr[i] == cfg.unk06) {
                    func_1000E46C(cfg.unk06, 0, cfg.unk0A, 0);
                    func_1000E46C(cfg.unk06, 100, cfg.unk0A ^ 0xFFFF, 0);
                    func_1000E40C(cfg.unk06, cfg.unk08);
                    func_1000DF68(cfg.unk06, 0x7FFF, 0);
                    arr[i] = -1;
                    cfg.unk06 = -1;
                    count--;
                }
            }
        }
    }
    if (cfg.unk00 >= 0) {
        n = 1;
    }
    if (cfg.unk06 >= 0) {
        n++;
    }
    if (count != 0 && n < count) {
        j = count - n;
        for (i = 2; i >= 0 && j != 0; i--) {
            if (arr[i] != -1) {
                func_1000DE1C(arr[i], 4);
                arr[i] = -1;
                j--;
            }
        }
    }
    if (cfg.unk00 >= 0) {
        j = -1;
        for (i = 0; i < 3; i++) {
            if (arr[i] != -1) {
                j = i;
            }
        }
        if (j == -1) {
            if (cfg.unk00 > 0) {
                func_1000D96C(cfg.unk00, 0, 0);
            }
        } else {
            if (cfg.unk00 > 0) {
                func_1000D96C(cfg.unk00, arr[j], 5);
            } else {
                func_1000DE1C(arr[j], 4);
            }
            arr[j] = -1;
        }
        if (cfg.unk00 > 0) {
            func_1000E46C(cfg.unk00, 0, cfg.unk04, 0);
            func_1000E40C(cfg.unk00, cfg.unk02);
        }
    }
    if (cfg.unk06 >= 0) {
        j = -1;
        for (i = 0; i < 3; i++) {
            if (arr[i] != -1) {
                j = i;
            }
        }
        if (j == -1) {
            if (cfg.unk06 > 0) {
                func_1000D96C(cfg.unk06, 0, 0);
            }
        } else {
            if (cfg.unk06 > 0) {
                func_1000D96C(cfg.unk06, arr[j], 5);
            } else {
                func_1000DE1C(arr[j], 4);
            }
            arr[j] = -1;
        }
        if (cfg.unk06 > 0) {
            func_1000E46C(cfg.unk06, 0, cfg.unk0A, 0);
            func_1000E40C(cfg.unk06, cfg.unk08);
        }
    }
    func_10017944(1, cfg.unk0D);
}
void func_15000940(s32);
void *effectAttachmentViewBufferCreate(s32);
extern s32 maxPlayerIndex;
extern f32 D_800D3670, farClipDistance, nearClipDistance;
extern f32 viewFovPending[], viewClipPending[];
extern u8 viewPrimColor[4][3], viewEnvColor[4][3];
extern u8 D_800D9B84[], D_800D9B88[];
extern u8 D_800D9BD0[];
extern s32 D_800D9E10[];
extern u8 D_800D9E20;
extern u8 viewFovPendingFlag, viewClipPendingFlag, D_800D9B8B, D_800D9B8C;

void func_150006E0(s32 arg0) {
    s32 i;
    s32 j;
    u8 *first;
    u8 *second;

    nearClipDistance = (f32)(u32)*(u16 *)((u8 *)levelSettings + 2);
    farClipDistance = (f32)(u32)*(u16 *)levelSettings;
    D_800D3670 = 100.0f - farClipDistance;
    func_15000940(arg0);
    for (j = 0; j < 4; j++) {
        for (i = 0; i < 3; i++) {
            viewPrimColor[j][i] = 0;
            viewEnvColor[j][i] = 0;
        }
    }
    for (i = 0; i < 3; i++) {
        D_800D9B84[i] = 0;
        D_800D9B88[i] = 0;
    }
    D_800D9B8B = 0xFF;
    D_800D9B8C = 0xFF;
    D_800D9E20 = 0xB;
    for (i = 0; i <= maxPlayerIndex; i++) {
        D_800D9E10[i] = (s32)effectAttachmentViewBufferCreate(D_800D9E20);
    }
    for (j = 0; j <= maxPlayerIndex; j++) {
        for (i = 0; i < 2; i++) {
            D_800D9BD0[j * 16 + i * 8 + 0] = D_800D9BD0[j * 16 + i * 8 + 4] = 0xFF;
            D_800D9BD0[j * 16 + i * 8 + 1] = D_800D9BD0[j * 16 + i * 8 + 5] = 0xFF;
            D_800D9BD0[j * 16 + i * 8 + 2] = D_800D9BD0[j * 16 + i * 8 + 6] = 0xFF;
        }
    }
    for (j = 0; j <= maxPlayerIndex; j++) {
        viewFovPending[j * 3] = -1.0f;
    }
    viewFovPendingFlag = 0;
    for (j = 0; j <= maxPlayerIndex; j++) {
        viewClipPending[j * 2] = -1.0f;
    }
    viewClipPendingFlag = 0;
}
