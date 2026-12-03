// func_1508BC20 (src/game/game_B4080.c): stage 6: full=2 text=2 reloc=0 shape=2 (D8AG; was 95; frame 0x88, saved set, 195 insns match). Rules: (1) baseStep stays in its home (0x6C) only because the divisor variable is REUSED (one i for the divisor, the used[] clear loop and the inner for loop), so 0xAA/i is killed before 'step = baseStep' and uopt cannot copy-propagate it into a spill temp; i is caller-saved v1; (2) no countFloat variable: (f32)count is a uopt loop-invariant spill temp; 10 scalars above used[16] (row first, baseStep 7th) give the 0x88 frame; (3) inner loop is for (i = 0; i < count; i++) with 'if (index >= count) index = 0;' BEFORE 'brightness += step;'; (4) u8 *output keeps the 0xFF store constant 255 (s4) apart from direction's -1; (5) clear loop BEFORE direction/brightness/step inits puts 'addiu v0,sp,0x50' first; (6) row++ lands between the second randomUnitFloat() and its compare only via a float temp: '{ f32 r; index = ...; r = randomUnitFloat(); row++; if (r > 0.5f) direction = 1; }' (scope opened before the first call: opened later it adds a nop before the 2nd jal). Remaining 2 lines: the (f32)count spill temp at sp+0x40 vs 0x48 (g2 form without r: 0x44 and row++ after bc1fl = 4 lines); the block local r takes a temp word above it; spilltemps takes the first free slot below lower-bit chains, so the target has one fewer reserved chain above (f32)count.
void func_1508BC20(void) {
    s32 row;
    s32 count;
    s8 *mark;
    s32 index;
    s32 direction;
    s32 brightness;
    s32 baseStep;
    s32 step;
    s32 i;
    u8 *output;
    s8 used[16];

    count = playerActorCount;
    output = (u8 *)D_800D23B0 + 0x15B4;
    i = count >> 1;
    if (i < 2) i = 2;
    baseStep = 0xAA / i;
    row = 0;
    if (count > 0) {
        do {
            for (i = 0; i < 16; i++) used[i] = 0;
            direction = -1;
            brightness = 0x55;
            step = baseStep;
            {
                f32 r;

                index = (s32)(randomUnitFloat() * count);
                r = randomUnitFloat();
                row++;
                if (r > 0.5f) direction = 1;
            }
            mark = used + index;
            while (*mark != 0) {
                index += direction;
                if (index < 0) index = count - 1;
                if (index >= count) index = 0;
                mark = used + index;
            }
            *mark = 1;
            for (i = 0; i < count; i++) {
                if (brightness < 0x100) output[index] = brightness;
                else output[index] = 0xFF;
                index++;
                if (index >= count) index = 0;
                brightness += step;
                if (brightness >= 0x100) step = -step;
            }
            output += 0x10;
        } while (row != count);
    }
}
