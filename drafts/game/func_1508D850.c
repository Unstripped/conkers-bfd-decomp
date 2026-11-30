// func_1508D850 (src/game/game_B4080.c): stage 6: full=4 text=4 reloc=0 shape=4; D4A: limit local loaded through a flat s16 index ((s16 *)D_80087320)[D_800E0BD0 * 3 + var_v0] (target computes idx*3 then <<1; 2-D [i][j] gives mul 6) and assigned before temp_a3 replaces the permuter 'expired' flag: lui v1 hoist, slt at, a3/t-ring all match. Only remaining: actor (t1) call spill at 0x1c vs target 0x24 (target = 11th local homed at -44 = non-propagated variable; ours = copy-propagated expression temploc after 2 unused templocs). An 11th local (other actor ptr) grows frame to 0x58 while temp_t1 stays propagated.
extern f32 D_8009DA8C;

s32 func_1508D850(s32 arg0) {
    s32 *target_base;
    s32 *timer_base;
    f32 temp_fv0;
    s32 *temp_a3;
    s32 *temp_t0;
    s32 temp_a1;
    s32 temp_a2;
    s32 limit;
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
    limit = ((s16 *)D_80087320)[D_800E0BD0 * 3 + var_v0];
    temp_a3 = (s32 *)((u8 *)timer_base + temp_a2);
    if (limit < *temp_a3) {
        *temp_a3 = 0;
        if (*(s32 *)((u8 *)D_800D23B0 + temp_a2 + 0x16C0) & (0x10000 << *temp_t0)) {
            func_1508EB90(arg0, 0x61, 0x2000);
        }
    }
    if (*temp_a3 == 0) {
        temp_t1->state31C->active12A = 0;
        if (D_800872E8[D_800E0BD0] < (s32)(randomUnitFloat() * 100.0f)) {
            temp_t1->state31C->active12A = 1;
        }
    }
}
