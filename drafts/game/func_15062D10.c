// func_15062D10 (src/game/game_83300.c): stage 6: full=26 text=26 reloc=0 shape=0; row-pointer local restores the a1 base load; remaining regalloc only (ptr a3/word a2/lo2 a0/hi2 v1 in target). permuter 600s best hint trivial.
extern u8 D_800C4488[];
extern u8 D_800D19A0[];

void func_15062D10(s32 arg0, volatile s32 arg1, s32 arg2, s32 arg3, s32 arg4,
                   s32 arg5) {
    s32 temp_a0;
    s32 temp_a1;
    s32 temp_a1_2;
    s32 temp_a2;
    s32 temp_v0;
    s32 temp_v1;
    s32 var_v0;
    s32 var_v1;
    u8 *row;
    u8 *temp_a3;

    temp_v0 = arg0 * 4;
    if (*(s32 *)(D_800D19A0 + temp_v0) != 0) {
        row = *(u8 **)(*(u8 **)(D_800C4488 + temp_v0) + (arg4 * 4));
        temp_a3 = row + (arg1 * 8);
        temp_a2 = *(s32 *)(temp_a3 + 4);
        temp_v1 = ((temp_a2 >> 0xC) & 0xFFF) + 2;
        temp_a0 = (temp_a2 & 0xFFF) + 2;
        temp_a2 = *(s32 *)temp_a3;
        if (arg5 != 0) {
            var_v0 = arg2 & 0xFFF;
        } else {
            temp_a1 = ((temp_a2 >> 0xC) & 0xFFF) + arg2;
            var_v0 = temp_a1;
            if (temp_v1 < temp_a1) {
                var_v0 = temp_a1 - temp_v1;
            } else if (temp_a1 < 0) {
                var_v0 = temp_a1 + temp_v1;
            }
        }
        if (arg5 != 0) {
            var_v1 = arg3 & 0xFFF;
        } else {
            temp_a1_2 = (temp_a2 & 0xFFF) + arg3;
            var_v1 = temp_a1_2;
            if (temp_a0 < temp_a1_2) {
                var_v1 = temp_a1_2 - temp_a0;
            } else if (temp_a1_2 < 0) {
                var_v1 = temp_a1_2 + temp_a0;
            }
        }
        *(s32 *)temp_a3 = (temp_a2 & 0xFF000000) |
                           (var_v1 & 0xFFF) | ((var_v0 & 0xFFF) << 0xC);
    }
}
