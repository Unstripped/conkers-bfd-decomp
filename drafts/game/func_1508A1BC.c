// func_1508A1BC (src/game/game_B4080.c): stage 3: first draft, deadsweep full=313 text=296 reloc=10 shape=156; 339 vs 336 insns, frame 0xB8 vs 0xA8, extra s8 (&D_800D23B0 hoisted; target keeps lui/lw reload). Body statements/unrolled clear+shift loops match structurally; diff is regalloc/spill: target keeps ids(t3)/scores(t1)/base(t2) in t-regs spilled around func_150859AC(s16,s16) and a base copy in s1; mine puts ids/base in s-regs. Declaration order guess (kinds,ids,scores consecutive homes 0x64/0x60/0x5C; cursor 0x78,mask 0x74,count 0x70,tags,valid) didn't change frame. Permuter 560s: 10381 -> 7308, no zero. File's 'void func_1508A1BC(void);' must become s32.
/* needs GameB4080Table/D_800D23B0 (typed global), extern u8 actors, extern s8 D_8008FD90, sqrtf intrinsic; file's `void func_1508A1BC(void);` must become s32 */
s32 func_150859AC(s16, s16);

s32 func_1508A1BC(void) {
    s32 *cursor;
    s32 *kinds;
    s32 *tags;
    s32 *valid;
    s32 *ids;
    s32 *scores;
    s32 count;
    s32 mask;
    s32 tick;
    s32 base;
    s32 own;
    s32 groupMask;
    s32 j;
    s32 filled;
    s32 best;
    s32 raw;
    s32 score;
    s32 pos;
    s32 k;
    s32 selector;
    f32 dx;
    f32 dz;
    u8 *actor;
    u8 *other;

    filled = 0;
    cursor = (s32 *)((u8 *)D_800D23B0 + 0xE64);
    count = *(s32 *)((u8 *)D_800D23B0 + 0x10);
    mask = *(s32 *)((u8 *)D_800D23B0 + 0x14);
    kinds = (s32 *)((u8 *)D_800D23B0 + 0x15C);
    tags = (s32 *)((u8 *)D_800D23B0 + 0x9C);
    valid = (s32 *)((u8 *)D_800D23B0 + 0x39C);
    ids = (s32 *)((u8 *)D_800D23B0 + 0x5DC);
    scores = (s32 *)((u8 *)D_800D23B0 + 0x9DC);
    *(s8 *)((u8 *)D_800D23B0 + 0x1704) = *(s8 *)((u8 *)D_800D23B0 + 0x1704) + 1;
    best = 0x7D00;
    tick = *(s8 *)((u8 *)D_800D23B0 + 0x1704);
    if (*(s32 *)((u8 *)D_800D23B0 + 0x10) == tick) {
        *(s8 *)((u8 *)D_800D23B0 + 0x1704) = 0;
        tick = *(s8 *)((u8 *)D_800D23B0 + 0x1704);
    }
    base = tick * 16;
    if (!((1 << tick) & mask)) {
        for (k = 0; k < 16; k++) {
            ids[base + k] = -1;
        }
        return 0;
    }
    own = cursor[tick];
    groupMask = *(s32 *)((u8 *)D_800D23B0 + tick * 4 + 0x16C0);
    for (j = 0; j < count; j++) {
        if (valid[j] > 0 && own != cursor[j]) {
            actor = &actors + j * 0x32C;
            selector = *(s16 *)((u8 *)D_800D23B0 + 0x16BC);
            if (actor != NULL) {
                other = &actors + tick * 0x32C;
                dx = *(f32 *)(other + 0x14) - *(f32 *)(actor + 0x14);
                dz = *(f32 *)(other + 0x1C) - *(f32 *)(actor + 0x1C);
                score = (s32)sqrtf(dx * dx + dz * dz);
            } else {
                score = 0x7D00;
            }
            raw = score;
            if (tags[tick] != tags[j]) {
                score += 0x1F4;
            }
            if ((0x10000 << j) & groupMask) {
                if (score >= 0xBB9 && *(u8 *)(actor + 0x65) != 0) {
                    score = -1;
                }
            } else {
                if (j >= D_8008FD90) {
                    score *= 2;
                }
                if (selector != 0xB8 && (kinds[j] == 2 || kinds[j] == 3)) {
                    score = -1;
                }
            }
            if (selector == 0xB7) {
                if (score == -1) {
                    score = raw;
                }
                if (*(u8 *)(actor + 0x13C) != 0) {
                    if (j >= D_8008FD90) {
                        score *= 2;
                    }
                    score = score / (func_150859AC((s16)j, 6) + 2);
                }
            }
            if (j < D_8008FD90 && score != -1) {
                score = (s32)((f32)score * *(f32 *)((u8 *)D_800D23B0 + 0x16B8));
            }
            if (score >= 0) {
                pos = 0;
                while (pos < filled && scores[base + pos] < score) {
                    pos++;
                }
                for (k = filled; k > pos; k--) {
                    ids[base + k] = ids[base + k - 1];
                    scores[base + k] = scores[base + k - 1];
                }
                ids[base + pos] = j;
                scores[base + pos] = score;
                filled++;
            }
            if (raw < best) {
                best = raw;
            }
        }
    }
    for (k = filled; k < 16; k++) {
        ids[base + k] = -1;
    }
    if ((u8 *)D_800D23B0 + 0x51C != NULL) {
        *(s32 *)((u8 *)D_800D23B0 + tick * 4 + 0x51C) = best;
    }
    return 0;
}
