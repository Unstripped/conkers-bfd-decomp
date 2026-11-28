// func_15035808 (src/game/game_623D0.c): stage 3 (D2E2 re-check, C unchanged from D2B4): full=208 text=203 reloc=0 shape=55; 349 vs 345 insns (4 extra, so stage 3 despite frame 0xD8/slots matching): the first func_15034F30 call stages stack args differently (ours adds sw s4,20(sp)/sw t8,16(sp) and lwc1/swc1 44(sp) of actor+0x14 before the call); callee-saved permutation at entry: target s0 alpha, s1 limit, s2 size, s3 &D_800C3E88, s4 actor; ours s0 limit, s1 alpha, s2 &D_800C3E88, s3 actor, s4 size. D2E2 spent its budget on func_1510BF60; next: fix the call-argument staging (instruction count) first, then uopt_trace -l 5 colouring order
extern u8 actors[];
extern u8 *cameras;
extern u8 drawBufferIndex;
extern u8 D_800C35EA;
extern u16 D_800C3E7A;
extern u16 D_800C3E7C;
extern u32 D_800C3E88;
extern u32 D_800C3E8C;
extern u8 *D_800C3EE0;
s32 func_1502DB20(s32);
s32 func_150AD9A0(s32, s32, s32);
void func_1502D54C(s32, void *);
s32 func_15031070(void *, void *, s32 *, s32 *);
void *func_10003C40(s32, s32, s32, s32);

void func_15035808(s32 arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8, f32 arg9) {
    u8 *actor;
    u8 *entry;
    s32 color[3];
    void *matrix;
    s32 hit[4];
    u8 *node;
    u8 *next;
    s32 size;
    s32 limit;
    s32 dist;
    s32 fade;
    u8 alpha;
    s32 scaled;
    s32 flag;

    limit = 0x578;
    if ((u8)D_800C3F00 == 0xF) {
        return;
    }
    if (arg0 == 0) {
        if (*(s32 *)(actors + arg1 * 0x32C) != 1) {
            return;
        }
    }
    actor = actors + arg1 * 0x32C;
    if (*(s32 *)(actor + 0x1D4) == 0) {
        return;
    }
    if ((actor[0x74] & 0xF) == 0xF) {
        return;
    }
    alpha = actor[7];
    if (alpha == 0) {
        return;
    }
    size = func_1502DB20(actor[4]);
    if ((D_800C3E7C << 6) < D_800C3E88 + size * 64 - D_800C3E8C) {
        return;
    }
    if (D_800C35EA == 1) {
        limit = 0x2710;
    }
    dist = func_150AD9A0((s32)(*(f32 *)(cameras + 0x2F8) - *(f32 *)(actor + 0x14)),
                         (s32)(*(f32 *)(cameras + 0x2FC) - *(f32 *)(actor + 0x18)),
                         (s32)(*(f32 *)(cameras + 0x300) - *(f32 *)(actor + 0x1C)));
    if ((f32)limit < (f32)dist) {
        return;
    }
    if ((f32)(limit - 200) < (f32)dist) {
        fade = (s32)((((f32)limit - (f32)dist) * 256.0f) / (f32)(limit - 200));
    } else {
        fade = 0x100;
    }
    if (alpha != 0xFF) {
        fade = (fade * alpha) >> 8;
    }
    entry = func_150356C8();
    if (entry == 0) {
        return;
    }
    *(u32 *)entry = D_800C3E88;
    func_1502D54C(arg1, color);
    entry[5] = color[0];
    entry[6] = color[1];
    entry[7] = color[2];
    entry[0xB] = 0;
    entry[8] = arg1;
    entry[9] = actor[0x3B];
    matrix = *(void **)(actor + 0x1D4);
    func_15034F30(actor, entry, arg0, matrix, *(void **)entry, size, arg2, arg3, arg4, arg5, arg6,
                  *(f32 *)(actor + 0x14), *(f32 *)(actor + 0x18), *(f32 *)(actor + 0x1C), arg7, arg8, arg9, 0, 0);
    entry[4] = (entry[4] * fade) >> 8;
    if (func_15035714(arg0, actor, matrix, arg3) != 0) {
        D_800C3F00 = (u8)D_800C3F00 - 1;
        return;
    }
    D_800C3E88 += size << 6;
    D_800C3E7A += size;
    node = D_800C3EE0;
    while (node != 0) {
        next = *(u8 **)(node + 0x54);
        if (node[0] != actor[0x3B] || node[3] == 0) {
            node = next;
            continue;
        }
        entry = func_150356C8();
        if (entry == 0) {
            return;
        }
        entry[5] = color[0];
        entry[6] = color[1];
        entry[7] = color[2];
        entry[0xB] = 1;
        entry[8] = arg1;
        entry[9] = actor[0x3B];
        entry[0xA] = node[6];
        if (func_15031070(node, actor, (s32 *)&matrix, hit) == 0) {
            node = next;
            continue;
        }
        size = 1;
        if (*(u8 **)(node + 0x48) != 0) {
            size = (*(u8 **)(node + 0x48))[0x3F4];
        }
        if (*(void **)(node + 0x4C + drawBufferIndex * 4) == 0) {
            *(void **)(node + 0x4C + drawBufferIndex * 4) = func_10003C40(size << 6, 1, 2, 0);
        }
        *(void **)entry = *(void **)(node + 0x4C + drawBufferIndex * 4);
        scaled = ((s32)arg9 * node[3]) >> 8;
        flag = 1;
        if (*(s32 *)(node + 0x34) == 0 && *(s32 *)(node + 0x48) == 0) {
            flag = 0;
        }
        func_15034F30(0, entry, arg0, matrix, *(void **)(node + 0x4C + drawBufferIndex * 4), size, arg2, arg3, arg4, arg5, arg6,
                      *(f32 *)(actor + 0x14), *(f32 *)(actor + 0x18), *(f32 *)(actor + 0x1C), arg7, arg8,
                      (f32)scaled, flag, 1);
        entry[4] = (entry[4] * fade) >> 8;
        node = next;
    }
}
