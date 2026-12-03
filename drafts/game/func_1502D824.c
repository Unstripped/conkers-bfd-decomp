// func_1502D824 (src/game/game_58F80.c): stage 6 (parked NON_MATCHING in D8AT copy): full=7 text=7 reloc=0 shape=1 (193 vs 194 lines; same frame 0x68 and callee-saved set). D8AT levers (57->7): (1) second 1.0f spelled 1.f = separate uopt constant; it stays uncoloured (target's lui/mtc1 in the loop) only when its savings 10 <= first-use cost clamp(curstaticno*0.25), i.e. >= 40 CFG nodes: do{}while(0) around each copy pair (+4 nodes, 37->41) gives that naturally; (2) param itself as base (or fp,a0 in prologue) + struct view with per-pass arrays (base-first addu, 0x1D0 IV); (3) limit - 1.0f inline (add.s order); (4) source = field re-read + w*f (load CSE a2); (5) part-1 ALIGN written right before its first use: uopt hoists the busy expression into a t1 temp used across blocks (target's move s1,t1 / move a1,t1); (6) part-2 ALIGN before 'source -=' (ring t4/t5/t6); (7) part 2 'length = misalignment; length += width;' (permuter hint; keeps var length live in part 2: length s0 > output s1 > misalignment s2). Remaining rule: target keeps part-1 misalignment in a1 (caller-saved) with a copy 'move s2,a1' in the join block and part 2 defining s2 directly; here the u8 var is s2 throughout (one less insn, source CSE takes a1 not a2). A separate part-2 u8 variable puts part 1 in a2 but drops the copy (20); late 'source -=' (11) and 'source - m' args (138) worse; deadsweep + 2 permuter runs found nothing below 7. fdiff --non-matching prints 'unreviewed reference to rodata' for this C.
typedef struct D8ATStream {
    u8 pad0[8];
    f32 position[4];
    f32 limit[4];
    s32 source[2];
    s32 output[2];
    u8 wrapLength[4];
    s16 passCount;
    u8 pad3E[7];
    u8 width;
    u8 pad46[2];
    u8 divisor;
    u8 pad49[0x1D0 - 0x49];
} D8ATStream;

void func_1502D824(D8ATStream *base, s32 actorAddress, s32 output) {
    u8 *actor;
    s32 pad;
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
    passes = 1;
    if (actor != 0) {
        if (*(u16 *)(actor + 0x84) == 0xFFFF) actorResetAnimationState((void *)actor);
        base = *(D8ATStream **)(actor + 0x2D0);
    }
    if (base != 0) {
        if (base->passCount > 0) passes = 2;
        for (index = 0; index < passes; index++) {
            width = base[index].width;
            wrap = 0;
            if (width == 0) {
                base->wrapLength[index] = 0;
            } else {
                if (base->source[index] != 0) {
                    position = base->position[index];
                    limit = base->limit[index];
                    length = width * 2;
                    frame = (s32)position;
                    if (limit <= (f32)frame) frame = (s32)(limit - 1.0f);
                    divisor = base[index].divisor + 1;
                    if (divisor >= 2) {
                        if (limit - 1.0f <= (f32)frame) {
                            frame = (s32)((limit - 1.0f + (f32)(divisor - 1)) / (f32)divisor);
                        } else {
                            frame /= divisor;
                        }
                    }
                    source = base->source[index] + (u32)width * (u32)frame;
                    misalignment = source & 3;
                    source -= misalignment;
                    if (limit <= position + 1.f) {
                        wrap = 1;
                        length = width;
                    } else {
                        base->wrapLength[index] = width;
                    }
                    length += misalignment;
                    output = ((u32)(output + 15) >> 4) << 4;
                    base->output[index] = misalignment + output;
                    do {
                        if (length < 200U) func_1000480C(source, output, length);
                        else func_10004514(source, output, (length + 15) & ~15U, 1);
                    } while (0);
                    output += length;
                    if (wrap != 0) {
                        source = base->source[index];
                        misalignment = source & 1;
                        output = ((u32)(output + 15) >> 4) << 4;
                        source -= misalignment;
                        length = misalignment;
                        length += width;
                        do {
                            if (length < 200U) func_1000480C(source, output, length);
                            else func_10004514(source, output, (length + 15) & ~15U, 1);
                        } while (0);
                        base->wrapLength[index] = (output + misalignment) - base->output[index];
                        output += length;
                    }
                }
            }
        }
    }
}
