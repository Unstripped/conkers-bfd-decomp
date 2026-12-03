// func_1512AD54 (src/game/game_157840.c): stage 6: full=7 text=5 reloc=2 shape=4; D8AI: 19->7. Literal 1.2f = D_800A3674 (ROM 0x3F99999A, lead moves game_157840 rodata to 0x800A3674/0x14). DERIVED RULE (as1probe scan, insert label at the record before scaleA=6.0f: 19->7): as1 hoists the join block's springApproach a0/a1/a2 setup above the scale if only when the if's test block starts at an as1 block boundary right after func_1508EF80's post-call constant reloads; C: open a { f32 scaleA; f32 scaleB; ... } scope AFTER the func_1508EF80 call (its .bgnb is the boundary) and close it after the 0x5F8=0 store (an .endb before that store takes the b delay slot). Remaining (both from the tail D_800DC1FC read): (1) spill 0x40 vs 0x44: the frame proves the target has NO tail pointer local (words: x,depth,y,height,vec[3],scaleA,scaleB, cfe nested-ternary temp at -40, spill -44; if/else clamps lose the ternary temp but change 50 lines); (2) compare order: uopt puts the 0.0 first (c.eq.s zero,val) for every ilod/pointer read of D_800DC1FC, value-first only for an f32 local copy (then coloured f0, not the target's ugen ring f8). Direct reads (no pointer): spill fixed but D_800DC1FC is a PRE'd uilod candidate coloured f0 (full 8). Tried: ternary/void-comma in call args (cfe hoists them before mst, +8 frame), pointer/array/(u32)/(s32)/&F0+3 spellings, register, pointer defined in an earlier block, height reuse (disturbs height regs), if/else clamps. Dead read 'if (D_800DC1FC == 0) {}' after the if fixes the ring regs (full 5) but not the compare order (FAKE, not kept).
#include "game_render_view.h"
s32 func_1512B53C(u8 *);
void func_1501A764(s16, f32, f32, f32, f32 *, f32 *, f32 *);
void func_1512B1B8(u8 *, s32, s32, s32);
s32 func_1512B730(u8 *, f32 *, s32);
void func_1508EF80(f32 *, f32 *, f32, f32 *);
void springApproach(f32 *, f32, f32 *, f32, f32, f32);
f32 fabsf(f32);
#pragma intrinsic(fabsf)
extern f32 D_800DC1F0;
extern f32 D_800DC1F4;
extern f32 D_800DC1F8;
extern f32 D_800DC1FC;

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
    x = ((s32)D_800DC1F0 < (s32)renderViews[((u8 *)arg0)[0x23D]].left) ? (s32)renderViews[((u8 *)arg0)[0x23D]].left
        : ((s32)renderViews[((u8 *)arg0)[0x23D]].right < (s32)D_800DC1F0) ? (s32)renderViews[((u8 *)arg0)[0x23D]].right
        : (s32)D_800DC1F0;
    y = ((s32)D_800DC1F4 < (s32)renderViews[((u8 *)arg0)[0x23D]].top) ? (s32)renderViews[((u8 *)arg0)[0x23D]].top
        : ((s32)renderViews[((u8 *)arg0)[0x23D]].bottom < (s32)D_800DC1F4) ? (s32)renderViews[((u8 *)arg0)[0x23D]].bottom
        : (s32)D_800DC1F4;
    if (((f32)x < renderViews[((u8 *)arg0)[0x23D]].left) || (renderViews[((u8 *)arg0)[0x23D]].right <= (f32)x) ||
        ((f32)y < renderViews[((u8 *)arg0)[0x23D]].top) || (renderViews[((u8 *)arg0)[0x23D]].bottom <= (f32)y)) {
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
        func_1508EF80(&vec.x, (f32 *)((u8 *)arg0 + 0x2BC), *(f32 *)((u8 *)arg0 + 0x3EC), &vec.x);
        {
            f32 scaleA;
            f32 scaleB;

            scaleA = 6.0f;
            scaleB = 8.0f;
            if (**(u16 **)((u8 *)arg0 + 0x36C) & 3) {
                scaleA *= 1.2f;
                scaleB *= 1.2f;
            }
            springApproach((f32 *)((u8 *)arg0 + 0x2F8), vec.x, (f32 *)((u8 *)arg0 + 0x3FC), scaleA, scaleB,
                          *(f32 *)((u8 *)arg0 + 0x7B4));
            springApproach((f32 *)((u8 *)arg0 + 0x2FC), vec.y, (f32 *)((u8 *)arg0 + 0x400), scaleA, scaleB,
                          *(f32 *)((u8 *)arg0 + 0x7B4));
            springApproach((f32 *)((u8 *)arg0 + 0x300), vec.z, (f32 *)((u8 *)arg0 + 0x404), scaleA, scaleB,
                          *(f32 *)((u8 *)arg0 + 0x7B4));
            *(s16 *)((u8 *)arg0 + 0x5F8) = 0;
        }
    } else {
        *(s16 *)((u8 *)arg0 + 0x5F8) = 1;
    }
    {
        f32 *offset = &D_800DC1FC;

        if (*offset != 0.0f) {
            *(f32 *)((u8 *)arg0 + 0x2FC) -= *offset;
        }
    }
    if (*(s32 *)((u8 *)arg0 + 0x240) == 1) {
        *(s32 *)((u8 *)arg0 + 0x240) = 0;
    }
    *(s32 *)((u8 *)arg0 + 0x698) = 0;
}
