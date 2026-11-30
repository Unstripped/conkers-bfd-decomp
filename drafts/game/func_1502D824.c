// func_1502D824 (src/game/game_58F80.c): stage 3: full=57 text=58 reloc=0 shape=16 (190 vs 194 insns); D4G: passes declared 8th (after width) gives the target frame 0x68 and passes home 0x48 (uopt Mmt = lowest referenced local, Q0561). Remaining: target materialises a second 1.0f for 'position + 1.0f' (lui/mtc1/nop in the loop) while 'limit - 1.0f' x2 share hoisted fs0; one literal everywhere shares fs0, a differently spelled literal (1, 1.f, (f32)1) becomes a second coloured constant (f22, frame +8) -- need the second constant uncoloured; aligned output ((output+15)>>4)<<4 is a separate CSE (t1) copied into s1 (target uses t1 for the first copy call and misalignment+output); register order: target s2 misalignment, s3 width, s4 fields (base-first addu fp,t2), mine s4/s2/s3.
void func_1502D824(void *model, s32 actorAddress, s32 output) {
    u8 *actor;
    u8 *base;
    u8 *row;
    u8 *fields;
    s32 index;
    s32 wrap;
    s32 width;
    s32 passes;
    s32 frame;
    s32 divisor;
    s32 source;
    u32 length;
    u8 misalignment;
    f32 position;
    f32 limit;
    f32 last;

    actor = (u8 *)actorAddress;
    base = model;
    passes = 1;
    if (actor != 0) {
        if (*(u16 *)(actor + 0x84) == 0xFFFF) func_1505DFDC(actor);
        base = *(u8 **)(actor + 0x2D0);
    }
    if (base != 0) {
        if (*(s16 *)(base + 0x3C) > 0) passes = 2;
        index = 0;
        if (passes > 0) {
            row = base;
            do {
                width = row[0x45];
                wrap = 0;
                fields = base + index * 4;
                if (width == 0) {
                    base[index + 0x38] = 0;
                } else {
                    source = *(s32 *)(fields + 0x28);
                    if (source != 0) {
                        position = *(f32 *)(fields + 8);
                        limit = *(f32 *)(fields + 0x18);
                        output = ((u32)(output + 15) >> 4) << 4;
                        length = width * 2;
                        frame = (s32)position;
                        if (limit <= (f32)frame) frame = (s32)(limit - 1.0f);
                        divisor = row[0x48] + 1;
                        if (divisor >= 2) {
                            last = limit - 1.0f;
                            if (last <= (f32)frame) {
                                frame = (s32)((last + (f32)(divisor - 1)) / (f32)divisor);
                            } else {
                                frame /= divisor;
                            }
                        }
                        source = (u32)source + (u32)width * (u32)frame;
                        misalignment = source & 3;
                        source -= misalignment;
                        if (limit <= position + 1.0f) {
                            wrap = 1;
                            length = width;
                        } else {
                            base[index + 0x38] = width;
                        }
                        length += misalignment;
                        *(s32 *)(fields + 0x30) = misalignment + output;
                        if (length < 200U) func_1000480C(source, output, length);
                        else func_10004514(source, output, (length + 15) & ~15U, 1);
                        output += length;
                        if (wrap != 0) {
                            source = *(s32 *)(fields + 0x28);
                            misalignment = source & 1;
                            length = misalignment + width;
                            output = ((u32)(output + 15) >> 4) << 4;
                            source -= misalignment;
                            if (length < 200U) func_1000480C(source, output, length);
                            else func_10004514(source, output, (length + 15) & ~15U, 1);
                            base[index + 0x38] = (output + misalignment) - *(s32 *)(fields + 0x30);
                            output += length;
                        }
                    }
                }
                index++;
                row += 0x1D0;
            } while (index != passes);
        }
    }
}
