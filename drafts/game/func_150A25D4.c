// func_150A25D4 (src/game/game_CDE80.c): stage 3: full=43 text=31 reloc=8 shape=25; 124 vs 130 insns. func_150E7290 must be (s32,s32,s32)/K&R (target passes full word). Unresolved: target a3 not homed -> arg3 read somewhere (only a FAKE 'if (arg3) {}' removes the sw a3); &D_800D3090 lda candidate coloured s0 (adjsave 1.0) where target re-luis each access and keeps const 30/timer in v0. jtbl_8009F648_game 11 words (0x2C) owned if matched.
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

void func_150E7290(s32, s32, s32);
void func_150E68B0(void *, s32, void *, u8);
void func_10010344(s32, void *, s32, s32, s32);
void func_151C8674(void *, s32);
void func_1515F270(void *, void *);
void func_151CE51C(void *, void *);
extern GameA25D4Color D_800D9EB8[];
extern u8 D_800D3090;
extern s32 frameTicks;

void func_150A25D4(GameA25D4Event *arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    u16 value;
    s32 timer;
    GameA25D4Color *color;

    if (arg3) {}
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
            func_150E68B0(arg1, arg2, arg0, ((u8 *)&arg0->value18)[3]);
        }
        break;
    case 6:
        if (!(arg5 & 1)) {
            D_800D3090 = 0x1E;
            func_10010344(0x66F, arg1, 0x5DC0, 0x190, 0x1F4);
        }
        timer = D_800D3090 + frameTicks;
        D_800D3090 = timer;
        if (D_800D3090 < 0x1F) {
            return;
        }
        value = *(u16 *)((u8 *)arg1 + 0xB2);
        if (value >= 0x5A1) {
            *(u16 *)((u8 *)arg1 + 0xB2) = 0x4B0;
        } else if (value < 0xF1) {
            *(u16 *)((u8 *)arg1 + 0xB2) = 0x5A;
        } else {
            *(u16 *)((u8 *)arg1 + 0xB2) = value - 0xF0;
        }
        D_800D3090 = 0;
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
