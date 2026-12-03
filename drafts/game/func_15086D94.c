// func_15086D94 (src/game/game_B4080.c): stage 5: full=85 text=85 reloc=0 shape=13 (D8AG rewrite, was 189; frame 0x90, saved s0/s1/fs0-fs5, arg homes, best/t homes 0x50/0x54 and t in fs4 across the loop all match; 213 vs 212 lines). Rules: (1) z/dx/dz stay on their home slots and x in fs5 with no volatile: ANSI f32 params in a2/a3 are not coloured in straight-line code (Q1658); (2) pathNodes + (i << 4) (not i * 0x10) removes the strength-reduced node walker (saved s2); (3) u8 neighbor index; (4) the two target mov.s copies are abs copies of d0/d1: d0 is made positive in place but d1's abs lives in its own e1 = d1 assigned BEFORE the crossing test (e0 copy too gives 0x98 and loses fs4 for t); d1 is then reused for the second-endpoint value (16 locals = 0x90). Remaining (FP regalloc/schedule): z's block-local CSE takes fs3 (f26, shared later with e1) where the target loads z into ft0 at first use, so nx/nz/zero shift (ours f22/f24/f20, target fs2 f24/fs3 f26/fs1 f22, e1 fs0 f20); d1 evaluates (x+dx)*a before (z+dz)*b.
f32 func_15086D94(f32 x, f32 y, f32 z, f32 dx, f32 dz) {
    u8 *node;
    u8 *other;
    s32 group;
    s32 i;
    s32 k;
    u8 n;
    f32 nx;
    f32 nz;
    f32 a;
    f32 b;
    f32 c;
    f32 d0;
    f32 d1;
    f32 e1;
    f32 t;
    f32 best;

    group = func_15085DA8(y);
    best = 100.0f;
    for (i = 0; i < pathNodeCount; i++) {
        node = pathNodes + (i << 4);
        if (node[0xE] == 1 && group == node[6]) {
            for (k = 0; k < 5; k++) {
                n = node[9 + k];
                if (n != 0xFF && i < n) {
                    other = pathNodes + (n << 4);
                    if (other[0xE] == 1) {
                        a = *(s16 *)(other + 4) - *(s16 *)(node + 4);
                        nx = *(s16 *)node;
                        b = -(f32)(*(s16 *)other - *(s16 *)node);
                        nz = *(s16 *)(node + 4);
                        c = -(nx * a + b * nz);
                        d0 = x * a + z * b + c;
                        d1 = (x + dx) * a + (z + dz) * b + c;
                        e1 = d1;
                        if ((d1 < 0.0f && d0 >= 0.0f) || (d0 < 0.0f && d1 >= 0.0f)) {
                            if (d1 < 0.0f) e1 = -d1;
                            if (d0 < 0.0f) d0 = -d0;
                            t = d0 / (d0 + e1);
                            c = a;
                            a = -b;
                            b = c;
                            c = -(nx * a + b * nz);
                            d0 = (t * dx + x) * a + (t * dz + z) * b + c;
                            d1 = (f32)*(s16 *)other * a + b * (f32)*(s16 *)(other + 4) + c;
                            if (((d1 > 0.0f && d0 > 0.0f && d0 <= d1) || (d1 < 0.0f && d0 < 0.0f && d1 <= d0)) && t < best) {
                                best = t;
                            }
                        }
                    }
                }
            }
        }
    }
    if (best <= 1.0f) {
        return sqrtf(dx * dx + dz * dz) * t;
    }
    return -1.0f;
}
