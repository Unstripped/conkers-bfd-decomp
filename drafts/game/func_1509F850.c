// func_1509F850 (src/game/game_CCD00.c): stage 5: full=12 text=10 reloc=2 shape=6 (before table reloc); frame 0x48 and size match; remaining: case 1 'move v0,zero' hoisted above beqz (target has it in b-delay after sb), then ring regs in case 19 (t5/t9 vs t9/t0) and case 23 (t0 vs t4). Only game_CCD00-owned jtbl_8009F4A4_game reloc differs; D_800D2E43/44,D_800DDE38 must be u8 to get separate li webs; cases 7,8,18 end with break.
struct GameCCD00Node;
typedef struct R5DNode {
    u16 flags;
    u8 pad2[4];
    u16 f6;
    u8 pad8[2];
    u16 fA;
} R5DNode;

struct GameCCD00Node *func_1509B704(s16);
s32 func_1509B5AC(s32, s32);
void func_100226F0(void *, s32);
void func_1501C730(s32, s32, s32, s32, s32);
void func_15172E7C(struct Game1A0100Actor *, s32, s32);
void func_151E53E8(s32);
void func_150AE280(void);
s32 func_10024770(void);
void func_151E8214(void);
void func_151E4DC4(void);
extern u8 D_80087410[];
extern u8 *D_800D2E4C;
extern s32 D_800D2F58;
extern u8 D_800D2E43;
extern s32 D_800D2E48;
extern s32 D_800D3840;
extern u8 D_800D2E69;
extern u8 D_800D2E60[];
extern s32 D_800D3000;
extern s32 D_800D3004;
extern u8 D_800DDE38;
extern s32 D_800E9D00;
extern s32 D_800D2120;
extern s32 D_800D2124;
extern s32 D_80082FA0;
extern s8 D_800BE3DF;
extern u8 D_800BE3E0;
extern s32 D_800BE9F4;
extern u8 D_8009F4A0[];
extern u8 D_800D2E44;
extern u8 D_800CC2D0[];

s32 func_1509F850(s32 arg0, s32 arg1, s32 *arg2) {
    R5DNode *node2;
    R5DNode *node3;
    R5DNode *node5;
    R5DNode *node4;
    s32 bit;
    s32 value;
    s32 i;
    R5DNode *node11;

    switch (arg1) {
    case 2:
        node2 = (R5DNode *)func_1509B704((s16)arg0);
        D_800D2E4C[arg0 >> 3] = D_800D2E4C[arg0 >> 3] & 7 & (1 << (arg0 & 7));
        D_800D2F58 = 1;
        D_800D2E43 = 1;
        if (node2 == NULL) {
            return 0;
        }
        node2->flags |= 0x8000;
        return 1;
    case 1:
        if (D_80087410[1] != 0) {
            D_80087410[1] = 0;
            return 0;
        }
        D_800D2E4C[arg0 >> 3] |= 1 << (arg0 & 7);
        D_800D2F58 = 1;
        D_800D2E43 = 1;
        // fallthrough
    case 3:
        node3 = (R5DNode *)func_1509B704((s16)arg0);
        if (node3 == NULL) {
            return 0;
        }
        node3->flags |= 0x8000;
        if (arg0 == D_800D2E48) {
            func_150AE280();
            return 0;
        }
        return 1;
    case 5:
        node5 = (R5DNode *)func_1509B704((s16)arg0);
        if (node5 == NULL) {
            return 0;
        }
        func_100226F0((u8 *)node5 + node5->fA, node5->f6);
        return 0;
    case 4:
        node4 = (R5DNode *)func_1509B704((s16)arg0);
        if (node4 != NULL) {
            node4->flags |= 0x4000;
            return 1;
        }
        break;
    case 6:
        func_1509B5AC(arg0, 0);
        return 0;
    case 7:
        if (D_800D3840 == 4) {
            func_1501C730(2, arg2[2], arg2[3], 0, 0);
        }
        break;
    case 8:
        if (D_800D3840 == 4) {
            func_15172E7C((struct Game1A0100Actor *)D_800CC2D0, arg2[2] & 0xFFF, arg2[3] & 0xFFF);
        }
        break;
    case 9:
        D_800D2E69 = 1;
        if (arg2[2] != 0) {
            bit = arg2[3];
            D_800D2E60[bit >> 3] |= 1 << (bit & 7);
        } else {
            bit = arg2[3];
            D_800D2E60[bit >> 3] = D_800D2E60[bit >> 3] & 7 & (1 << (bit & 7));
        }
        D_800D2E43 = 1;
        break;
    case 10:
        func_151E53E8(arg2[2]);
        return 0;
    case 11:
        node11 = (R5DNode *)func_1509B704((s16)arg0);
        D_800D2E4C[arg0 >> 3] |= 1 << (arg0 & 7);
        D_800D2F58 = 1;
        D_800D2E43 = 1;
        if (node11 == NULL) {
            return 0;
        }
        node11->flags |= 0x8000;
        func_151E53E8(0);
        func_150AE280();
        return 0;
    case 12:
        if (arg2[2] < 0) {
            value = func_10024770();
            D_800D3000 = value;
            D_800D3004 = value;
        } else {
            func_10024770();
            D_800D3000 = func_10024770();
            return 0;
        }
        break;
    case 13:
        D_800DDE38 = 1;
        break;
    case 14:
        D_800E9D00 |= arg2[2];
        break;
    case 15:
        if (arg2[3] == 0) {
            D_800D2120 &= ~(1 << arg2[2]);
        } else {
            D_800D2124 &= ~(1 << arg2[2]);
        }
        break;
    case 16:
        if (arg2[3] == 0) {
            D_800D2120 |= 1 << arg2[2];
        } else {
            D_800D2124 |= 1 << arg2[2];
        }
        break;
    case 17:
        func_1517EE40(0, 0, 0, 0, 1, 0);
        return 0;
    case 18:
        for (i = 0; i <= D_80082FA0; i++) {
            func_1517EE40(arg2[2], arg2[3], arg2[4], arg2[5], arg2[6], i);
        }
        break;
    case 19:
        D_800BE3DF = arg2[2];
        D_800BE3E0 = arg2[3];
        D_800BE9F4 = D_800BE3DF;
        break;
    case 20:
        func_151E8214();
        return 0;
    case 21:
        func_151E4DC4();
        return 0;
    case 22:
        func_15042E3C((s32)D_8009F4A0, arg2[2]);
        return 0;
    case 23:
        if (arg2[2] != 0) {
            D_800D2E44 = 1;
        } else {
            D_800D2E44 = 0;
        }
        break;
    }
    return 0;
}
typedef struct GameCCD00Node {
    u16 flags;
    u16 value;
} GameCCD00Node;

GameCCD00Node *func_1509B704(s16);
s32 func_151E5F64(s32);
f32 func_150ADA68(void);
extern u8 *D_800D2E4C;
extern s32 D_800BE9F0;
extern s32 D_800BE9F8;
extern s8 D_8008FD8C;
extern s8 D_80087270[];
extern u16 D_800D18A0;
extern s8 D_800BE3DF;
extern u8 D_800BE3E0;
extern s8 D_8008FD90;
extern s8 D_800E0BB1;
extern u16 D_8008FDBC;
extern u16 D_800BE930[];
extern u8 D_800BE918[];
extern u8 D_800E0B94;
extern s32 D_800E9D00;
extern s32 D_800D3840;
extern u8 D_800D2E40;
