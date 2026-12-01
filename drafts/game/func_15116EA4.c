// func_15116EA4 (src/game/game_143DE0.c): stage 6: full=44 text=44 reloc=0 shape=0; frame 0x58/s0 match (13 named words: size 1st, current 9th, frames 11th, step 12th; u16 index+u8 romIndex share a word; rom range is a CSE temp at 0x20); buffer field read as u8* (s32 read added a cvt-u32 candidate that stole t1); 'i = frame + 1' gives the a1 next-frame CSE, then-arm keeps (frame + 1) so frameSize stays a t4 candidate; loop store written base + interp. Left: from/to loop IVs a0/v1 swapped and fp add operand order in the 3 interpolations (try writing to-pointer first / from-pointer IV order, as1probe scan); typed D6IRomRange/D6IAnimEntry externs replace u8[] D_8002AAD0/D_80089320
s32 func_10003C40(s32, s32, s32, s32);
void func_10004514(s32, s32, s32, s32);
typedef struct D6IRomRange {
    s32 start;
    s32 end;
} D6IRomRange;

typedef struct D6IAnimEntry {
    u8 romIndex;
    u8 frameCount;
} D6IAnimEntry;

extern D6IRomRange D_8002AAD0[];
extern D6IAnimEntry D_80089320[];
extern f32 D_800A2FD4;
extern u8 drawBufferIndex;

void func_15116EA4(u8 *arg0) {
    s32 size;
    f32 position;
    s32 frame;
    f32 fraction;
    u32 frameSize;
    s32 count;
    s16 *from;
    s16 *to;
    s32 current;
    s32 i;
    s32 frames;
    s32 step;
    u16 index;
    u8 romIndex;

    index = *(s32 *)(arg0 + 0x3C);
    romIndex = D_80089320[index].romIndex;
    current = *(s32 *)(arg0 + 0x84);
    frames = D_80089320[index].frameCount;
    size = D_8002AAD0[romIndex].end - D_8002AAD0[romIndex].start;
    step = *(s32 *)(arg0 + 0x3C) >> 16;
    if (*(u8 **)(arg0 + 0x80) == NULL) {
        *(u8 **)(arg0 + 0x80) = (u8 *)func_10003C40(size, 1, 2, 0);
        func_10004514(D_8002AAD0[romIndex].start, (s32)*(u8 **)(arg0 + 0x80), size, 1);
    }
    position = frames * (current * D_800A2FD4);
    frame = position;
    fraction = position - frame;
    if (frames == frame) {
        fraction = 1.0f;
        frame--;
    }
    frameSize = (size / frames) & ~1;
    count = frameSize / 6;
    i = frame + 1;
    from = (s16 *)(*(u8 **)(arg0 + 0x80) + frame * frameSize);
    if (frames != i) {
        to = (s16 *)(*(u8 **)(arg0 + 0x80) + (frame + 1) * frameSize);
    } else {
        to = from;
    }
    for (i = 0; i < count; i++) {
        *(s16 *)(*(s32 *)(arg0 + 0x20 + drawBufferIndex * 4) + i * 0x10 + 0) = *(s16 *)(arg0 + 0x10) + (((f32)to[i * 3 + 0] - (f32)from[i * 3 + 0]) * fraction + (f32)from[i * 3 + 0]);
        *(s16 *)(*(s32 *)(arg0 + 0x20 + drawBufferIndex * 4) + i * 0x10 + 4) = *(s16 *)(arg0 + 0x12) + (((f32)to[i * 3 + 2] - (f32)from[i * 3 + 2]) * fraction + (f32)from[i * 3 + 2]);
        *(s16 *)(*(s32 *)(arg0 + 0x20 + drawBufferIndex * 4) + i * 0x10 + 2) = *(s16 *)(arg0 + 0x14) + (((f32)to[i * 3 + 1] - (f32)from[i * 3 + 1]) * fraction + (f32)from[i * 3 + 1]);
    }
    if (*(s32 *)(arg0 + 0x7C) < current) {
        current -= step;
        if (current < *(s32 *)(arg0 + 0x7C)) {
            current = *(s32 *)(arg0 + 0x7C);
        }
    } else if (current < *(s32 *)(arg0 + 0x7C)) {
        current += step;
        if (*(s32 *)(arg0 + 0x7C) < current) {
            current = *(s32 *)(arg0 + 0x7C);
        }
    }
    *(s32 *)(arg0 + 0x84) = current;
}
