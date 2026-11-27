// func_1508D850 (src/game/game_B4080.c): stage 5: full=16 text=14 reloc=2 shape=9; frame 0x50 and insn count 131 match; remaining: pointer/int regalloc (actors base a3, temp_t0 t0, temp_t1 t1, timer t2), expired flag lands in v1 not at, hoisted lui v1 D_80087320, spill slots 0x18/0x1c vs target 0x18/0x24; 5000.0f stays extern D_8009DA8C; removed temp_v0/fa0/fv1 locals for frame, '&' operand order flipped (permuter), expired local from permuter
extern f32 D_8009DA8C;

s32 func_1508D850(s32 arg0) {
    s32 *target_base;
    s32 *timer_base;
    f32 temp_fv0;
    s32 *temp_a3;
    s32 *temp_t0;
    s32 temp_a1;
    s32 temp_a2;
    s32 expired;
    s32 var_v0;
    GameB4080TargetActor *temp_t1;

    target_base = (s32 *)((u8 *)D_800D23B0 + 0x11C);
    timer_base = (s32 *)((u8 *)D_800D23B0 + 0x29C);
    temp_a2 = arg0 * 4;
    temp_t0 = (s32 *)((u8 *)target_base + temp_a2);
    temp_t1 = (GameB4080TargetActor *)(&actors + arg0 * 0x32C);
    temp_t1->state31C->target129 = (s8)*temp_t0;
    temp_a1 = *temp_t0;
    if (temp_a1 < 0) {
        return 0;
    }
    temp_fv0 = sqrtf((((GameB4080TargetActor *)(&actors + temp_a1 * 0x32C))->x14 - temp_t1->x14) * (((GameB4080TargetActor *)(&actors + temp_a1 * 0x32C))->x14 - temp_t1->x14) + (((GameB4080TargetActor *)(&actors + temp_a1 * 0x32C))->z1C - temp_t1->z1C) * (((GameB4080TargetActor *)(&actors + temp_a1 * 0x32C))->z1C - temp_t1->z1C));
    if (D_8009DA8C < temp_fv0) {
        var_v0 = 0;
    } else if (temp_fv0 > 2000.0f) {
        var_v0 = 1;
    } else {
        var_v0 = 2;
    }
    temp_a3 = (s32 *)((u8 *)timer_base + temp_a2);
    expired = D_80087320[D_800E0BD0][var_v0] < *temp_a3;
    if (expired) {
        *temp_a3 = 0;
        if (*(s32 *)((u8 *)D_800D23B0 + temp_a2 + 0x16C0) & (0x10000 << *temp_t0)) {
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
