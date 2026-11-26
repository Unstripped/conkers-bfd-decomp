// func_1508DA1C (src/game/game_B4080.c): stage 6: full=23 text=23 reloc=0 shape=2 (permuter-guided: loop-1 walker reuses var_t4, new_var intermediate); same frame/callee-saved; remaining: loop-2 walker regs (ours v1=second,t3=third,t4=fifth,v0=fourth,t2=sixth; target v0=second,v1=third,t2=fifth,t3=fourth,t4=sixth)
void func_1508DA1C(void) {
    s32 *new_var;
    s32 *var_t2_2;
    s32 *var_t3;
    s32 *var_t4;
    s32 *var_v0;
    s32 *var_v1;
    s32 var_t1;
    s32 *second;
    s32 *third;
    s32 *fourth;
    s32 *fifth;
    s32 *sixth;

    var_t3 = (s32 *)((u8 *)D_800D23B0 + 0xEB0);
    new_var = (s32 *)((u8 *)D_800D23B0 + 0xF70);
    var_v0 = new_var;
    second = var_v0;
    third = (s32 *)((u8 *)D_800D23B0 + 0xFF0);
    fourth = (s32 *)((u8 *)D_800D23B0 + 0x1070);
    fifth = (s32 *)((u8 *)D_800D23B0 + 0x10F0);
    sixth = (s32 *)((u8 *)D_800D23B0 + 0x12F4);
    var_t1 = 0;
    if (*(s32 *)((u8 *)D_800D23B0 + 0x10) > 0) {
        var_t4 = var_t3;
        do {
            *var_t4 = -1;
            var_t1 += 1;
            var_t4 += 1;
        } while (var_t1 < *(s32 *)((u8 *)D_800D23B0 + 0x10));
        var_t1 = 0;
    }
    var_v1 = third;
    var_t2_2 = fifth;
    if (*(s32 *)((u8 *)D_800D23B0 + 0xEA4) > 0) {
        var_v0 = second;
        var_t3 = fourth;
        var_t4 = sixth;
        do {
            *var_v0 = -1;
            *var_v1 = 0;
            *var_t2_2 = -1;
            *var_t3 = 1;
            *var_t4 = 0;
            var_t1 += 1;
            var_v0 += 1;
            var_v1 += 1;
            var_t2_2 += 1;
            var_t3 += 1;
            var_t4 += 1;
        } while (var_t1 < *(s32 *)((u8 *)D_800D23B0 + 0xEA4));
    }
}
