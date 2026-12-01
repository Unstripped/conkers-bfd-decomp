// func_15165C80 (src/game/game_193130.c): stage 6: full=6 text=6 reloc=0 shape=0; only the count load: target lbu v0,0x67(sp) + move t2,t8 before blez / move t1,zero in delay; draft lbu t2 and the two moves swapped. Key fixes: 10 slot locals in this order (sine used, limit var), x/y computed before the loop with x first (permuter hint), do-while i != count. Tried s32/u8 param+casts, u8 count, n local, web split, i=0 placement
f32 func_150AD780(f32);
f32 func_150AD78C(f32);
extern f32 D_800A6C70;
extern s32 frameTicks;

void func_15165C80(f32 *angleRef, u8 *vertices, f32 radius, f32 *speedRef,
                   f32 upper, f32 lower, u8 *indices, u8 indexCount) {
    f32 sine;
    f32 cosine;
    f32 vertical;
    s32 x;
    s32 y;
    f32 speed;
    s32 i;
    s32 count;
    f32 angle;
    f32 limit;
    f32 position;

    position = *angleRef;
    angle = position * D_800A6C70;
    speed = *speedRef;
    sine = func_150AD78C(angle);
    vertical = sine * radius;
    cosine = func_150AD780(angle);
    x = (s16)(cosine * radius);
    y = (s16)vertical;
    count = (u8)(indexCount >> 1);
    i = 0;
    if (count > 0) {
        do {
            *(s16 *)(vertices + indices[i] * 16) = -x;
            *(s16 *)(vertices + indices[i] * 16 + 2) = y;
            *(s16 *)(vertices + indices[i + count] * 16) = x;
            *(s16 *)(vertices + indices[i + count] * 16 + 2) = y;
            i++;
        } while (i != count);
    }
    *angleRef += speed * frameTicks;
    position = *angleRef;
    limit = upper;
    if (limit <= position) {
        *speedRef = -speed;
        *angleRef = limit;
    } else {
        limit = lower;
        if (position <= limit) {
            *speedRef = -speed;
            *angleRef = limit;
        }
    }
}
