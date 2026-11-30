// func_150B7220 (src/game/game_E4070.c): stage 3: full=75 text=74 reloc=0 shape=39; frame 0x88 vs 0x80, arg1 kept in its home instead of s2; inline (arg0<<16)|(arg1&0xFFFF) CSEs spill like the target (0x30/0x34). Target: descriptor + 3 named words above the two spill words; four named top/bottom/left/right locals beat one reused pos (135 vs 183 difflines). Next: give arg1 a callee-saved register.
typedef struct {
    void *resource;
    void *resource2;
    s32 field08;
    s32 field0C;
    s32 field10;
    s16 position[3];
    u8 pad1A[2];
    f32 scale_x;
    f32 scale_y;
    s16 field24;
    s16 field26;
    s16 field28;
    s16 field2A;
    s16 field2C;
    s16 field2E;
    u8 field30;
    u8 field31;
    u8 field32;
    u8 field33;
    u8 field34;
    u8 field35;
    u8 field36;
    u8 field37;
    u8 field38;
    u8 field39;
} GameE4070Descriptor;

extern u8 D_80091924;
extern s32 D_800BE638;

void func_150B7220(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    GameE4070Descriptor descriptor;
    s32 extent;
    s32 top;
    s32 bottom;
    s32 left;
    s32 right;

    descriptor.field2A = 0x1000;
    descriptor.resource = &D_80091924;
    descriptor.field08 = (arg0 << 16) | (arg1 & 0xFFFF);
    descriptor.field28 = 0x1000;
    descriptor.field0C = arg2;
    descriptor.position[0] = arg2;
    descriptor.position[2] = 0;
    descriptor.field24 = 0;
    descriptor.field26 = 0;
    descriptor.field2C = 0x10;
    descriptor.field2E = 0x10;
    descriptor.field30 = 7;
    descriptor.field31 = 2;
    descriptor.field32 = 0xFF;
    descriptor.field33 = 0;
    descriptor.field34 = 0;
    descriptor.field35 = 0xFF;
    descriptor.field36 = 7;
    descriptor.field37 = 0x11;
    if (arg0 < (D_800BE638 >> 1)) {
        extent = D_800BE638 - arg0;
    } else {
        extent = arg0;
    }
    top = arg1 - extent;
    descriptor.field10 = (arg0 << 16) | (top & 0xFFFF);
    descriptor.field39 = 0;
    descriptor.position[1] = 0;
    descriptor.scale_x = arg0;
    descriptor.scale_y = top;
    func_15169900(&descriptor, arg3);
    bottom = arg1 + extent;
    descriptor.field10 = (arg0 << 16) | (bottom & 0xFFFF);
    descriptor.field39 = 8;
    descriptor.scale_y = bottom;
    func_15169900(&descriptor, arg3);
    left = arg0 - extent;
    descriptor.scale_x = left;
    descriptor.field10 = (left << 16) | (arg1 & 0xFFFF);
    descriptor.field39 = 4;
    descriptor.position[1] = 0x100;
    descriptor.scale_y = arg1;
    func_15169900(&descriptor, arg3);
    right = arg0 + extent;
    descriptor.field10 = (right << 16) | (arg1 & 0xFFFF);
    descriptor.field39 = 0;
    descriptor.scale_x = right;
    func_15169900(&descriptor, arg3);
}
