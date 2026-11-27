// func_1511E780 (src/game/game_14BC30.c): stage 5: full=18 text=2 reloc=16 shape=16; only diff = raw lw of f3C>>16 takes v0 (target v1) and sra t4,v0 (target v1): uopt colours the shared (f3C>>16) candidate 57 v0; merged dir/sel var v1; r var/expr v0 matches; tried split sel var, separate vars, switch for step, permuter 420s no hit; needs the shift expression not coloured v0 (r live later?)
#include "types.h"
extern s32 frameTicks;
extern s16 D_80089260[][6];
u32 func_150ADA20();
f32 func_15047D60(f32);
void func_15114D24(s32, s32, s32, s16, s32, s32);

void func_1511E780(void *arg0) {
    f32 step;
    f32 range;
    f32 rate;
    s32 state;
    s32 snd;
    s32 v;

    state = *(u8 *)((u8 *)arg0 + 0x73) & 3;
    v = -1;
    if (*(s32 *)((u8 *)arg0 + 0x80) == 1) {
        if (state == 0 || state == 1) {
            state = 2;
            v = 0;
        }
        step = 1.0f;
    } else if (*(s32 *)((u8 *)arg0 + 0x80) == 0) {
        if (state == 3 || state == 2) {
            state = 1;
            v = 1;
        }
        step = -1.0f;
    } else {
        step = 90.0f;
    }
    if (v != -1) {
        snd = *(s32 *)((u8 *)arg0 + 0x3C);
        snd = D_80089260[(u16)snd][v];
        if (snd > 0) {
            func_15114D24((s32)arg0, snd, 0x5DC0, 0xC8, 0x9C4, 0);
        }
    }
    step *= (f32)frameTicks;
    range = 70.0f;
    rate = 6.0f;
    v = *(s32 *)((u8 *)arg0 + 0x3C) >> 16;
    if ((*(s32 *)((u8 *)arg0 + 0x3C) >> 16) != 2 && (*(s32 *)((u8 *)arg0 + 0x3C) >> 16) != 4) {
        if ((*(s32 *)((u8 *)arg0 + 0x3C) >> 16) == 6) {
            rate = 3.0f;
            range = 82.0f;
        }
    } else {
        range = 80.0f;
    }
    switch (v) {
    case 0:
        if (*(s32 *)((u8 *)arg0 + 0x7C) == 0) {
            *(f32 *)((u8 *)arg0 + 0x84) = *(f32 *)((u8 *)arg0 + 0x8);
        }
        *(f32 *)((u8 *)arg0 + 0x8) = *(f32 *)((u8 *)arg0 + 0x8) - step * rate;
        if (*(f32 *)((u8 *)arg0 + 0x84) < *(f32 *)((u8 *)arg0 + 0x8)) {
            *(f32 *)((u8 *)arg0 + 0x8) = *(f32 *)((u8 *)arg0 + 0x84);
            state = 0;
        }
        if (*(f32 *)((u8 *)arg0 + 0x8) < -110.0f) {
            *(f32 *)((u8 *)arg0 + 0x8) = -110.0f;
            state = 3;
        }
        break;
    case 3:
        if (*(s32 *)((u8 *)arg0 + 0x7C) == 0) {
            *(f32 *)((u8 *)arg0 + 0x84) = *(f32 *)((u8 *)arg0 + 0x4);
        }
        *(f32 *)((u8 *)arg0 + 0x4) = *(f32 *)((u8 *)arg0 + 0x4) - step * 3.0f;
        if (*(f32 *)((u8 *)arg0 + 0x4) < 260.0f) {
            *(f32 *)((u8 *)arg0 + 0x4) = 260.0f;
            state = 3;
        }
        if (*(f32 *)((u8 *)arg0 + 0x84) < *(f32 *)((u8 *)arg0 + 0x4)) {
            *(f32 *)((u8 *)arg0 + 0x4) = *(f32 *)((u8 *)arg0 + 0x84);
            state = 0;
        }
        break;
    case 2:
    case 8:
        if (*(s32 *)((u8 *)arg0 + 0x7C) == 0) {
            *(f32 *)((u8 *)arg0 + 0x84) = *(f32 *)((u8 *)arg0 + 0x4);
        }
        *(f32 *)((u8 *)arg0 + 0x4) = *(f32 *)((u8 *)arg0 + 0x4) + step * rate;
        if (*(f32 *)((u8 *)arg0 + 0x84) + range < *(f32 *)((u8 *)arg0 + 0x4)) {
            *(f32 *)((u8 *)arg0 + 0x4) = *(f32 *)((u8 *)arg0 + 0x84) + range;
            state = 3;
        }
        if (*(f32 *)((u8 *)arg0 + 0x4) < *(f32 *)((u8 *)arg0 + 0x84)) {
            *(f32 *)((u8 *)arg0 + 0x4) = *(f32 *)((u8 *)arg0 + 0x84);
            state = 0;
        }
        break;
    case 4:
    case 6:
    case 7:
        if (*(s32 *)((u8 *)arg0 + 0x7C) == 0) {
            *(f32 *)((u8 *)arg0 + 0x84) = *(f32 *)((u8 *)arg0 + 0x4);
        }
        *(f32 *)((u8 *)arg0 + 0x4) = *(f32 *)((u8 *)arg0 + 0x4) - step * rate;
        if (*(f32 *)((u8 *)arg0 + 0x84) < *(f32 *)((u8 *)arg0 + 0x4)) {
            *(f32 *)((u8 *)arg0 + 0x4) = *(f32 *)((u8 *)arg0 + 0x84);
            state = 0;
        }
        if (*(f32 *)((u8 *)arg0 + 0x4) < *(f32 *)((u8 *)arg0 + 0x84) - range) {
            *(f32 *)((u8 *)arg0 + 0x4) = *(f32 *)((u8 *)arg0 + 0x84) - range;
            state = 3;
        }
        break;
    case 10:
        *(f32 *)((u8 *)arg0 + 0x84) = *(f32 *)((u8 *)arg0 + 0x84) + 0.01f;
    case 11:
        *(f32 *)((u8 *)arg0 + 0x84) = *(f32 *)((u8 *)arg0 + 0x84) + 0.04f * (f32)frameTicks;
        *(f32 *)((u8 *)arg0 + 0x8) = func_15047D60(*(f32 *)((u8 *)arg0 + 0x84)) * 10.0f;
        if (12.566371f < *(f32 *)((u8 *)arg0 + 0x84)) {
            *(f32 *)((u8 *)arg0 + 0x84) -= 12.566371f * (f32)((func_150ADA20() & 4) + 1);
            func_15114D24((s32)arg0, 0x503, 0x1F40, 0x96, 0x258, 0);
        }
        break;
    case 12:
        *(f32 *)((u8 *)arg0 + 0x84) = *(f32 *)((u8 *)arg0 + 0x84) + 0.01f;
    case 13:
        *(f32 *)((u8 *)arg0 + 0x84) = *(f32 *)((u8 *)arg0 + 0x84) + 0.04f * (f32)frameTicks;
        *(f32 *)((u8 *)arg0 + 0x8) = 180.0 - func_15047D60(*(f32 *)((u8 *)arg0 + 0x84)) * 10.0f;
        break;
    }
    *(s32 *)((u8 *)arg0 + 0x7C) = 1;
    *(u8 *)((u8 *)arg0 + 0x73) &= 0xFFFC;
    *(u8 *)((u8 *)arg0 + 0x73) |= state;
}
