// func_1512B1B8 (src/game/game_157840.c): stage 4: full=132 text=129 reloc=4 shape=46; frame 0xA78 matches, renderViews[id].left/.right, D_800DC200[id][col] record, D_800DC0C0 as 0x4C-byte probe sets (shift-expanded index like target), arg2 reused as value (home store at entry). Remaining: start home 0x54 vs 0x50 (one named word short), blend coloured f0 not f12 (target x=f0,y=f2,blend=f12), call-arg moves a0/a3 not lifted above the left/right compare, target negates the scaled index (negu after sll) where C folds to subu, s6/s7/fp register order.
s32 func_1512B630(void *, u8 *, s32, s32, s32, s32);
extern u8 D_80089630[];
extern const f32 D_800A3678;

/* Packed height sample decoding table: value = base + (mantissa << shift). */
typedef struct D8KHeightScale {
    s32 shift;
    s32 base;
} D8KHeightScale;

/* D_800DC0C0 holds one 0x4C-byte probe set per player view. */
typedef struct D8KProbeSet {
    u8 left[0xC];
    u8 right[0x40];
} D8KProbeSet;

void func_1512B1B8(u8 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s16 radius;
    s32 depths[640];
    s32 index;
    Game157840Record *record;
    s32 targetY;
    u16 packed;
    D8KHeightScale *scale;
    f32 blend;
    s32 start;

    blend = D_800A3678;
    record = &D_800DC200[arg0[0x23D]][*(s16 *)(arg0 + 0x1B4)];
    radius = record->halves[0];
    targetY = record->halves[1];
    *(f32 *)(arg0 + 0x60C) += ((f32)radius - *(f32 *)(arg0 + 0x60C)) * blend;
    radius = (s16)((f32)(s16)*(f32 *)(arg0 + 0x60C) + 0.5f);
    *(f32 *)(arg0 + 0x610) += ((f32)targetY - *(f32 *)(arg0 + 0x610)) * blend;
    start = radius / 4;
    for (index = start; index < radius; index++) {
        if (renderViews[arg0[0x23D]].left < (f32)(arg1 - index)) {
            packed = *(u16 *)(*(u8 **)(arg0 + 0x8BC) + arg1 * 2 + -(index * 2));
            scale = (D8KHeightScale *)(D_80089630 + (packed >> 13) * 8);
            arg2 = arg3 - ((u32)(scale->base + (((packed >> 2) & 0x7FF) << scale->shift)) >> 3);
            *(s32 *)((u8 *)(depths + radius) + -(index * 4)) = arg2;
            if (func_1512B630(arg0, ((D8KProbeSet *)&D_800DC0C0)[arg0[0x23D]].left, arg2, index, radius * 3 / 4, 0) != 0) {
                index = radius;
            }
        }
    }
    for (index = start; index < radius; index++) {
        if ((f32)(arg1 + index) < renderViews[arg0[0x23D]].right) {
            packed = *(*(u16 **)(arg0 + 0x8BC) + arg1 + index);
            scale = (D8KHeightScale *)(D_80089630 + (packed >> 13) * 8);
            arg2 = arg3 - ((u32)(scale->base + (((packed >> 2) & 0x7FF) << scale->shift)) >> 3);
            *(depths + index + radius) = arg2;
            if (func_1512B630(arg0, ((D8KProbeSet *)&D_800DC0C0)[arg0[0x23D]].right, arg2, index, radius * 3 / 4, 0) != 0) {
                index = radius;
            }
        }
    }
}
