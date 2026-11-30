// func_150A24C0 (src/game/game_CDE80.c): stage 6: full=53 text=53 reloc=0 shape=20 (pristine-base TU); TEXT-IDENTICAL (0 diff, relocs incl.) when func_150A2E4C is C in the same TU, regalloc-only diff (count in v0 not a0, ring shift) when 2E4C is GLOBAL_ASM: cross-function effect from a LATER function. Re-test once 2E4C matches.
void func_150A24C0(GameCDE80Zone *zone, s32 arg1) {
    s32 packed;
    s32 count;
    s32 result;

    if (arg1 != 0xFF) {
        packed = zone->packed;
        count = packed & 0xFF;
        if (count == 0 || zone->mode == 9) {
            result = func_15183290(zone->x, zone->y + (((u8 *)&zone->packed)[1] << 4), zone->z, zone->value & 0xFF,
                                   zone->mode, zone->radius, arg1, *(s16 *)&zone->value, ((u8 *)&zone->value)[2],
                                   ((u8 *)&zone->packed)[0], zone->state);
            if (result != -1 && zone->mode != 9) {
                zone->packed = (result << 8) | 0xF0 | (zone->packed & 0xFFFF0000);
            }
        } else {
            result = count;
            if (count < 2) {
                result = 2;
            }
            zone->packed = (packed & ~0xFF) | result;
        }
    }
}
