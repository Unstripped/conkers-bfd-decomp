// func_15044660 (src/game/game_71820.c): stage 3: full=63 text=59 reloc=3 shape=12; frame 0x30 and homes exact (height/width/depth 0x2E/0x2C/0x2A, kind 0x24, index 0x20, half+pad below), uninitialised index read on the 0x2D/0x2E/0x2C path reproduces the target's lw a3,0x20(sp) (ORIG read, no volatile); 2 instructions short: target does not hoist the height reload above the kind==0x25 test (two lh a2) and loads height into a t-temp in the index-check arm; a1/a2 swap of &D_800CBDDC vs height; add.s operand order (height/20.0f/half first) not reproduced by either source order. D7G 2026-12-01
void func_1507C3E0(void *, s16 *, s16 *, s16 *);
extern s8 playerActorCount;
extern f32 D_800CBDD8;
extern f32 D_800CBDDC;

void func_15044660(Game71820Global *arg0, f32 arg1, f32 arg2, f32 arg3) {
    s16 height;
    s16 width;
    s16 depth;
    s32 kind;
    s32 index;
    s32 half;
    s32 pad;

    func_1507C3E0(arg0, &height, &width, &depth);
    kind = *(s32 *)arg0;
    if (kind == 0x2D || kind == 0x2E || kind == 0x2C) {
        D_800CBDDC = 0.0f;
        D_800CBDD8 = height;
    } else {
        index = ((u8 *)arg0 - actors) / 0x32C;
        height = fabsf(arg2 - arg0->y) + (f32)height;
    }
    if (arg0->pad0[5] == 5) {
        D_800CBDDC = 0.0f;
        D_800CBDD8 = height;
        return;
    }
    if (arg0->pad20[0x8D] != 0) {
        D_800CBDD8 = height;
        D_800CBDDC = height >> 1;
        return;
    }
    kind = arg0->pad0[4];
    if (kind == 0x53) {
        D_800CBDD8 = height;
        D_800CBDDC = height >> 1;
        return;
    }
    if (kind == 0x28) {
        D_800CBDD8 = height - 20;
        D_800CBDDC = 20.0f + D_800CBDD8 * 0.5f;
        return;
    }
    if (index >= 0 && index < playerActorCount && *(f32 *)((u8 *)arg0 + 0x28) != 0.0f) {
        D_800CBDD8 = height;
        D_800CBDDC = height >> 1;
        return;
    }
    if (kind == 0x25) {
        half = height / 2;
        D_800CBDD8 = height - half;
        D_800CBDDC = half + D_800CBDD8 * 0.5f;
        return;
    }
    D_800CBDD8 = height;
    D_800CBDDC = height >> 1;
}
