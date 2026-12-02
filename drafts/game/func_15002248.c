// func_15002248 (src/game/game_2DF70.c): stage 1: score=none (retired-tool candidate does not compile against the current file: collisionTriangles is R5BVtxTri *, D_800DBE44 is D2G1BoundsY *); D7L first pass reached only diagnosis. Target facts: frame 0xC8, s0=0x80000001, s1=&triangle+0x24 end, s2-s5 args, s6 index, s7 lowMask, fp highMask, fs0=0.0f, ra=initialized, t0 cursor/t2 count/t3 i/t4 arg4/t5 arg5 caller-saved and spilled to their homes around func_15049260 (homes: i 0xC4, count 0xBC, total 0xB8, output 0xB0, initialized 0xA4, triangle 0x74..0x97, cursor 0x70 => decl order i,?,count,total,?,output,?,?,initialized,?,?,?,triangle,cursor); matched sibling func_15002008 shows the natural triangle-copy form (Vec3f tri[3]; func_15049260(*(Game76710CallArgs *)tri); collisionTriangles[index].p[j]). Next: rewrite the candidate on the sibling's types, then frame/decl order.
s32 func_15002248(s32 arg0, s32 arg1, s32 arg2, s32 arg3,
                 s32 *arg4, s32 *arg5, s16 *arg6, s16 **arg7) {
    s32 i;
    f32 *end;
    s32 count;
    s32 total;
    u16 index;
    s16 *output;
    s32 lowMask;
    s32 highMask;
    s32 initialized;
    s32 minimum;
    s32 maximum;
    s16 *bounds;
    Game76710CallArgs triangle;
    s16 *cursor;
    f32 *position;
    s16 **source;
    s16 *point;

    highMask = 1 << (maxPlayerIndex + 1);
    lowMask = highMask - 1;
    highMask = -highMask;
    func_150492CC((f32)(arg1 - arg0), 32000.0f, (f32)(arg3 - arg2));
    count = 0;
    total = (u16)*arg6 + 1;
    output = (s16 *)func_10003C40(total * 2, 1, 0, 0);
    *arg7 = output;
    *arg4 = 0;
    *arg5 = 0;
    initialized = 0;
    i = 1;
    cursor = arg6 + 1;
    end = (f32 *)(&triangle + 1);
    if (total >= 2) {
        do {
            index = (u16)*cursor;
            position = (f32 *)triangle.words;
            source = (s16 **)((u8 *)collisionTriangles + index * 12);
            do {
                point = *source;
                if ((u32)point >= 0x80000001U) {
                    position[0] = (f32)(point[0] - ((arg0 + arg1) >> 1));
                    position[1] = (f32)(*source)[1];
                    position[2] = (f32)((*source)[2] - ((arg2 + arg3) >> 1));
                } else {
                    position[0] = 0.0f;
                    position[1] = 0.0f;
                    position[2] = 0.0f;
                }
                position += 3;
                source++;
            } while (position != end);
            if (func_15049260(triangle) == 0) {
                count++;
                output[count] = index;
                if (initialized != 0) {
                    bounds = D_800DBE44 + index * 2;
                    minimum = (bounds[0] - lowMask) & highMask;
                    if (minimum < *arg4) {
                        *arg4 = minimum;
                        bounds = D_800DBE44 + index * 2;
                    }
                    maximum = ((bounds[1] + lowMask) & highMask) + lowMask;
                    if (*arg5 < maximum) {
                        *arg5 = maximum;
                    }
                } else {
                    initialized = 1;
                    *arg4 = (D_800DBE44[index * 2] - lowMask) & highMask;
                    *arg5 = ((D_800DBE44[index * 2 + 1] + lowMask) & highMask) + lowMask;
                }
            }
            i++;
            cursor++;
        } while (i != total);
    }
    output[0] = count;
    return count;
}
