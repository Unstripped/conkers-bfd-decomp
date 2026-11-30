// func_151A7950 (src/game/game_1D4E00.c): stage 6: full=1 text=1 reloc=0 shape=0; only diff: end computation addu t3,a2,t2 (target base-first) vs addu t3,t2,a2. Levers found: func_100226F0 is the 2-arg (void *, s32) callee (the 4-arg file prototype forbade a3 for the 24 constant web, burning t0); end store before timer store. Tried: &points[n], n+points, typed/raw/u32/u8* casts, (s32)/(s16)/+0 index, chained assign, local points (reassociates), data+n (reassociates), comma (all >=2). 'trail->end = trail->points; trail->end += n;' gives the right addu but keeps an extra dead store.
void *func_10022EC0(void *, const void *, u32);
void func_100226F0(void *, s32);

typedef struct D5BTrail {
    u8 pad0[0x10];
    u8 desc[0x50];      /* copy of the 0x50-byte descriptor; s16 count at +2 */
    f32 (*end)[6];      /* 0x60 */
    f32 (*points)[6];   /* 0x64 */
    f32 timer;          /* 0x68 */
    u8 pad6C[0x10];     /* 0x6C */
    s32 field7C;        /* 0x7C */
    f32 data[1][6];     /* 0x80 */
} D5BTrail;

void *func_151A7950(u8 *arg0, s32 arg1, u8 arg2, s32 arg3) {
    D5BTrail *trail;

    trail = func_15167A68(0x2D, arg3, *(s16 *)(arg0 + 2) * sizeof(f32[6]) + arg1 + 0x80, 1, arg2, 1);
    if (trail == 0) {
        return 0;
    }
    func_10022EC0(trail->desc, arg0, 0x50);
    trail->points = trail->data;
    trail->end = trail->points + *(s16 *)(arg0 + 2);
    trail->timer = 0.0f;
    trail->points[0][0] = 0.0f;
    trail->points[0][1] = 0.0f;
    trail->points[0][2] = 0.0f;
    trail->points[*(s16 *)(arg0 + 2) - 1][0] = 0.0f;
    trail->points[*(s16 *)(arg0 + 2) - 1][1] = 0.0f;
    trail->points[*(s16 *)(arg0 + 2) - 1][2] = 1.0f;
    func_100226F0(trail->pad6C, 0x10);
    trail->field7C = (*(s16 *)(trail->desc + 2) << 6) + 0x140;
    return trail;
}
