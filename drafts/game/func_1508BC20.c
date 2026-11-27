// func_1508BC20 (src/game/game_B4080.c): stage 3: full=95 text=95 reloc=0 shape=72 (195 vs 195 lines); frame 0x98 vs 0x88: target keeps baseStep (0x6C) and countFloat (0x48) in their declared homes, we hoist them to ugen temps (+16 bytes), used[] clear loop as for(i<16) unrolls like target; row=a1 spilled at 0x84 matches; tried volatile baseStep/countFloat (frame 0x90), arrays, outer-loop shape
void func_1508BC20(void) {
    s32 row;
    s32 count;
    s32 divisor;
    s32 index;
    s32 direction;
    s32 brightness;
    s32 baseStep;
    s32 step;
    s32 written;
    s8 *output;
    s8 used[16];
    s8 *mark;
    f32 countFloat;
    s32 i;
    s32 cursor;

    count = D_8008FD8C;
    output = (s8 *)D_800D23B0 + 0x15B4;
    divisor = count >> 1;
    if (divisor < 2) divisor = 2;
    baseStep = 0xAA / divisor;
    row = 0;
    if (count > 0) {
        countFloat = count;
        do {
            direction = -1;
            brightness = 0x55;
            step = baseStep;
            for (i = 0; i < 16; i++) {
                used[i] = 0;
            }
            index = (s32)(func_150ADA68() * countFloat);
            if (func_150ADA68() > 0.5f) direction = 1;
            mark = used + index;
            written = 0;
            row++;
            while (*mark != 0) {
                index += direction;
                if (index < 0) index = count - 1;
                if (index >= count) index = 0;
                mark = used + index;
            }
            *mark = 1;
            if (count > 0) {
                do {
                    if (brightness < 0x100) output[index] = brightness;
                    else output[index] = 0xFF;
                    index++;
                    brightness += step;
                    if (index >= count) index = 0;
                    written++;
                    if (brightness >= 0x100) step = -step;
                } while (written != count);
            }
            output += 0x10;
        } while (row != count);
    }
}
