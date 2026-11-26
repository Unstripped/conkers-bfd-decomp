// func_1508D850 (src/game/game_B4080.c): stage 3: full=59 text=55 reloc=6 shape=20; old candidate unchanged (not retried); frame 0x58 vs 0x50; 5000.0f must be extern f32 D_8009DA8C (literal emits .rodata reloc)
s32 func_1508D850(s32 arg0) {
    s32 *target_base;
    s32 *timer_base;
    f32 temp_fa0;
    f32 temp_fv0;
    f32 temp_fv1;
    s32 *temp_a3;
    s32 *temp_t0;
    s32 temp_a1;
    s32 temp_a2;
    s32 var_v0;
    GameB4080TargetActor *temp_t1;
    GameB4080TargetActor *temp_v0;

    target_base = (s32 *)((u8 *)D_800D23B0 + 0x11C);
    timer_base = (s32 *)((u8 *)D_800D23B0 + 0x29C);
    temp_a2 = arg0 * 4;
    temp_t0 = (s32 *)((u8 *)target_base + temp_a2);
    temp_t1 = (GameB4080TargetActor *)(&D_800CC2D0 + arg0 * 0x32C);
    temp_t1->state31C->target129 = (s8)*temp_t0;
    temp_a1 = *temp_t0;
    if (temp_a1 < 0) {
        return 0;
    }
    temp_v0 = (GameB4080TargetActor *)(&D_800CC2D0 + temp_a1 * 0x32C);
    temp_fv1 = temp_v0->x14 - temp_t1->x14;
    temp_fa0 = temp_v0->z1C - temp_t1->z1C;
    temp_fv0 = sqrtf(temp_fv1 * temp_fv1 + temp_fa0 * temp_fa0);
    if (5000.0f < temp_fv0) {
        var_v0 = 0;
    } else if (temp_fv0 > 2000.0f) {
        var_v0 = 1;
    } else {
        var_v0 = 2;
    }
    temp_a3 = (s32 *)((u8 *)timer_base + temp_a2);
    if (D_80087320[D_800E0BD0][var_v0] < *temp_a3) {
        *temp_a3 = 0;
        if ((0x10000 << *temp_t0) & *(s32 *)((u8 *)D_800D23B0 + temp_a2 + 0x16C0)) {
            func_1508EB90(arg0, 0x61, 0x2000);
        }
    }
    if (*temp_a3 == 0) {
        temp_t1->state31C->active12A = 0;
        if (D_800872E8[D_800E0BD0] < (s32)(func_150ADA68() * 100.0f)) {
            temp_t1->state31C->active12A = 1;
        }
    }
}
