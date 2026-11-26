// func_1512AD54 (src/game/game_157840.c): stage 6: full=46 text=48 reloc=0 shape=13; frame/slots/branch shape match (no base local; scales block-scoped: .bgnb keeps 'sh zero; b; nop'). Remaining: (1) D_800A3674 load colored f0 before scaleA/scaleB (target scales f0/f2, K f12) - deadsweep FAKE 'if (D_800A3674 && D_800A3674) {}' inside the then-arm fixes all registers (full=19); (2) target computes the first func_150495B0 call's a0 (reload of 0x2F8 CSE temp, lw a0,0x44), a1 (vec.x) and a2 (base+0x3FC) in the block before the 6/8 scale if, mine at the join. Tried: if/else scales (80), scale init before func_1508EF80 (111), function-scope scales (49)
s32 func_1512B53C(u8 *);
void func_1501A764(s16, f32, f32, f32, f32 *, f32 *, f32 *);
void func_1512B1B8(u8 *, s32, s32, s32);
s32 func_1512B730(u8 *, f32 *, s32);
void func_1508EF80(f32 *, f32 *, f32, f32 *);
void func_150495B0(f32 *, f32, f32 *, f32, f32, f32);
f32 fabsf(f32);
#pragma intrinsic(fabsf)
extern f32 D_800DC1F0;
extern f32 D_800DC1F4;
extern f32 D_800DC1F8;
extern f32 D_800DC1FC;
extern f32 D_800A3674;

void func_1512AD54(void *arg0) {
    s32 x;
    s32 depth;
    s32 y;
    f32 height;
    Vec3f vec;

    height = *(f32 *)((u8 *)arg0 + 0x2C0);
    if (func_1512B53C(arg0) != 0) {
        return;
    }
    if (!(*(s32 *)((u8 *)arg0 + 0x84) & 0x10) &&
        (*(f32 *)(*(u8 **)((u8 *)arg0 + 0x3D0) + 0x180) < *(f32 *)(*(u8 **)((u8 *)arg0 + 0x3D0) + 0x17C)) &&
        (*(f32 *)(*(u8 **)((u8 *)arg0 + 0x3D0) + 0x17C) - 40.0f <= height)) {
        height = *(f32 *)(*(u8 **)((u8 *)arg0 + 0x3D0) + 0x17C) - 40.0f;
    }
    func_1501A764(((u8 *)arg0)[0x23D], *(f32 *)((u8 *)arg0 + 0x2BC), height, *(f32 *)((u8 *)arg0 + 0x2C4),
                  &D_800DC1F0, &D_800DC1F4, &D_800DC1F8);
    depth = D_800DC1F8;
    x = ((s32)D_800DC1F0 < (s32)D_800BE628[((u8 *)arg0)[0x23D]].left) ? (s32)D_800BE628[((u8 *)arg0)[0x23D]].left
        : ((s32)D_800BE628[((u8 *)arg0)[0x23D]].right < (s32)D_800DC1F0) ? (s32)D_800BE628[((u8 *)arg0)[0x23D]].right
        : (s32)D_800DC1F0;
    y = ((s32)D_800DC1F4 < (s32)D_800BE628[((u8 *)arg0)[0x23D]].top) ? (s32)D_800BE628[((u8 *)arg0)[0x23D]].top
        : ((s32)D_800BE628[((u8 *)arg0)[0x23D]].bottom < (s32)D_800DC1F4) ? (s32)D_800BE628[((u8 *)arg0)[0x23D]].bottom
        : (s32)D_800DC1F4;
    if (((f32)x < D_800BE628[((u8 *)arg0)[0x23D]].left) || (D_800BE628[((u8 *)arg0)[0x23D]].right <= (f32)x) ||
        ((f32)y < D_800BE628[((u8 *)arg0)[0x23D]].top) || (D_800BE628[((u8 *)arg0)[0x23D]].bottom <= (f32)y)) {
        *(s16 *)((u8 *)arg0 + 0x5F8) = 1;
        ((u8 *)arg0)[0x8B8] = 0;
        return;
    }
    ((u8 *)arg0)[0x8B8] = 1;
    *(s16 *)((u8 *)arg0 + 0x8BA) = y;
    func_1512B1B8(arg0, x, y, depth);
    vec = *(Vec3f *)((u8 *)arg0 + 0x2F8);
    func_1512B730(arg0, (f32 *)((u8 *)arg0 + 0x3EC), (s32)&D_800DC1FC);
    if (fabsf(*(f32 *)((u8 *)arg0 + 0x3EC)) > 3.0f) {
        f32 scaleA;
        f32 scaleB;

        func_1508EF80(&vec.x, (f32 *)((u8 *)arg0 + 0x2BC), *(f32 *)((u8 *)arg0 + 0x3EC), &vec.x);
        scaleA = 6.0f;
        scaleB = 8.0f;
        if (**(u16 **)((u8 *)arg0 + 0x36C) & 3) {
            scaleA = 6.0f * D_800A3674;
            scaleB = 8.0f * D_800A3674;
        }
        func_150495B0((f32 *)((u8 *)arg0 + 0x2F8), vec.x, (f32 *)((u8 *)arg0 + 0x3FC), scaleA, scaleB,
                      *(f32 *)((u8 *)arg0 + 0x7B4));
        func_150495B0((f32 *)((u8 *)arg0 + 0x2FC), vec.y, (f32 *)((u8 *)arg0 + 0x400), scaleA, scaleB,
                      *(f32 *)((u8 *)arg0 + 0x7B4));
        func_150495B0((f32 *)((u8 *)arg0 + 0x300), vec.z, (f32 *)((u8 *)arg0 + 0x404), scaleA, scaleB,
                      *(f32 *)((u8 *)arg0 + 0x7B4));
        *(s16 *)((u8 *)arg0 + 0x5F8) = 0;
    } else {
        *(s16 *)((u8 *)arg0 + 0x5F8) = 1;
    }
    if (D_800DC1FC != 0.0f) {
        *(f32 *)((u8 *)arg0 + 0x2FC) -= D_800DC1FC;
    }
    if (*(s32 *)((u8 *)arg0 + 0x240) == 1) {
        *(s32 *)((u8 *)arg0 + 0x240) = 0;
    }
    *(s32 *)((u8 *)arg0 + 0x698) = 0;
}
