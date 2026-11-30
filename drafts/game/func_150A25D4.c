// func_150A25D4 (src/game/game_CDE80.c): stage 6: full=24 text=13 reloc=10 shape=19 (D5C, base 8e1e902f; relocs = .bss/.rodata vs D_800D3090/jtbl, expected until placed). Levers: func_150E7290 must be (s32,s32,s32) or K&R (target passes arg2 unmasked; definition game_114740.c is (u8,u8,s32)); D_800D3090 (only user: this function) is a FUNCTION-LOCAL static u8 (uopt treats it as a variable: li v0,30 / lbu v0 / per-access lui; a file-scope static becomes an lda web in s0) -> needs a game_CDE80 TU .bss carve for 1 byte at 0x800D3090 + jtbl_8009F648_game (0x2C) placement. Case 3 arg '((u8 *)&arg0->value18)[3] & 0xFF' burns the target's 2 ring temps (as1-deleted mask). Remaining text diff: case 6 'andi t9 / li t5,500' (mine t8/t9: one hidden ring alloc missing between lw arg5 and andi), final D=0 via 'move v0,zero; sb v0' vs target 'sb zero'; FAKEs: if (arg3) {} (target never homes a3), unused case-block local u16 value (.endb keeps sb zero before the case jump). Re-reading *(u16 *)(arg1+0xB2) (no value local) gives lhu v0 like the target; u16 value local takes v1.
typedef struct GameA25D4Event {
    u8 pad0[0x17];
    u8 type;
    s32 value18;
    s32 value1C;
    s32 value20;
} GameA25D4Event;

typedef struct GameA25D4Color {
    u8 r;
    u8 g;
    u8 b;
} GameA25D4Color;

void func_150E7290(s32, s32, s32); // PROTO: lever -- target passes arg2 as a full word (definition in game_114740.c is (u8, u8, s32))
void func_150E68B0(void *, s32, void *, u8);
void func_10010344(s32, void *, s32, s32, s32);
void func_151C8674(void *, s32);
void func_1515F270(void *, void *);
void func_151CE51C(void *, void *);
extern GameA25D4Color D_800D9EB8[];
extern s32 frameTicks;

void func_150A25D4(GameA25D4Event *arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    static u8 D_800D3090;
    GameA25D4Color *color;

    if (arg3) {} // FAKE: keeps a3 unhomed (target never stores a3)
    switch (arg0->type) {
    case 0:
        break;
    case 1:
        if (arg2 != 0xFF) {
            func_150E7290(arg2, 0xFF, 0);
        }
        break;
    case 2:
        if (arg2 != 0xFF) {
            color = &D_800D9EB8[arg2];
            color->r = arg0->value18;
            color->g = arg0->value1C;
            color->b = arg0->value20;
        }
        break;
    case 3:
        if (arg2 != 0xFF) {
            func_150E68B0(arg1, arg2, arg0, ((u8 *)&arg0->value18)[3] & 0xFF);
        }
        break;
    case 6: {
        u16 value; // FAKE: unused block local, its .endb keeps sb zero before the case jump

        if (!(arg5 & 1)) {
            D_800D3090 = 0x1E;
            func_10010344(0x66F, arg1, 0x5DC0, 0x190, 0x1F4);
        }
        D_800D3090 += frameTicks;
        if (D_800D3090 < 0x1F) {
            return;
        }
        if (*(u16 *)((u8 *)arg1 + 0xB2) >= 0x5A1) {
            *(u16 *)((u8 *)arg1 + 0xB2) = 0x4B0;
        } else if (*(u16 *)((u8 *)arg1 + 0xB2) < 0xF1) {
            *(u16 *)((u8 *)arg1 + 0xB2) = 0x5A;
        } else {
            *(u16 *)((u8 *)arg1 + 0xB2) = *(u16 *)((u8 *)arg1 + 0xB2) - 0xF0;
        }
        D_800D3090 = 0;
    }
        break;
    case 8:
        func_151C8674(arg1, (s32)arg0);
        break;
    case 9:
        func_1515F270(arg1, arg0);
        break;
    case 10:
        func_151CE51C(arg1, arg0);
        break;
    }
}
