// func_15058898 (src/game/game_83300.c): stage 3 (frame 0x98 vs 0x80): full=224 text=218 reloc=2 shape=94 (deadsweep, v6; the earlier v3 spelling scored full=188 text=214 reloc=4 shape=100 with a different local set). Control flow matches the target block-for-block (goto fallback1/fallback2 shape, ternary replaced by named p, 15-arg func_1510E8BC call, D_8009948C/D_800994A0 externs). Named-local layout decoded from the target stack ops: sp7C f32 (0x7C), 4 unused words, fx 0x68, fz 0x64, a narrow local between fz and sp60, sp60 u16 0x60, 3 unused words, sp50 0x50 => 12 words, no spill temps; ours reproduces that region exactly (-4..-48 in uopt_trace M-vars) but uopt propagates sp50 (arg0+0x18C) into a spill temploc and leaves ~5 frame holes below, so frame is 0x98. Also in target the flags word is a v0 expression temp (no named flags), mode lives in a0, v1 flag var in v1, idx in a1; ours swaps v1/a0. Final block: target hoists mtc1 zero,$f16 to the join (delay-slot copies); ours loads 0.0f at the stores.
void func_1506E5FC(void);
extern s32 commandArg;
s32 func_1505A630(f32, f32, s32);
void func_1502178C(void *, s32, s32);
s32 func_150A3FC4(f32, f32, s32, void *, f32 *);
void func_1510E8BC(s32, s32, f32 *, s32, s32, s32, f32, f32, f32, f32, u16, s32, f32, f32, s32);
f32 func_1510F648(f32, f32, f32);
s32 func_15044380(f32, f32, f32, void *, s32, s32);
void func_150B9ED0(void *, f32, f32, u8, s32);
s32 func_1505DADC(void *, u16 *, s32, s32, s32);
s32 func_1507BB28(s32, s32);
extern f32 D_80099488;
extern f32 D_8009948C;
extern f32 D_80099490;
extern f32 D_80099494;
extern f32 D_80099498;
extern f32 D_8009949C;
extern f32 D_800994A0;
extern s8 D_800CBDD3;
extern u8 D_800B8698[];
extern u8 D_800CC3C8[];

void func_15058898(u8 *arg0, s32 arg1) {
    f32 sp7C;
    s32 v1;
    s32 mode;
    s32 idx;
    void *p;
    f32 fx;
    f32 fz;
    u8 type;
    u16 sp60;
    s32 var_a0;
    s32 ang;
    s32 kind;
    void *sp50;

    *(f32 *)(arg0 + 0x118) = D_80099488;
    func_1502178C(arg0, 0, -1);
    if (*(s32 *)(arg0 + 0xF8) & 0x8000) {
        if (arg0[5] == 7) {
            *(f32 *)(arg0 + 0x28) = 0.0f;
        } else {
            *(f32 *)(arg0 + 0x28) = 1.0f;
        }
        return;
    }
    if (*(s32 *)(arg0 + 0xF8) & 0x200000) {
        *(f32 *)(arg0 + 0x180) = (f32)*(s16 *)(arg0 + 0x224);
        return;
    }
    mode = arg0[0x13C];
    v1 = *(s32 *)(arg0 + 0xF8) & 2;
    idx = mode - 0x64;
    if (mode >= 0x64 && idx == 0) {
        v1 = *(s32 *)(D_800CC3C8 + idx * 0x32C) & 2;
    }
    if (v1 != 0) {
        sp50 = arg0 + 0x18C;
        if (func_150A3FC4(*(f32 *)(arg0 + 0x14), *(f32 *)(arg0 + 0x1C), *(s32 *)(arg0 + 0x188), arg0 + 0x18C, &sp7C) == 0) {
            goto fallback1;
        }
        if (*(s32 *)(arg0 + 0xF8) & 8) {
            *(f32 *)(arg0 + 0x118) = func_1510F648(*(f32 *)(arg0 + 0x14), *(f32 *)(arg0 + 0x18), *(f32 *)(arg0 + 0x1C));
        }
    } else {
fallback1:
        sp50 = arg0 + 0x18C;
        if (*(s32 *)(arg0 + 0xF8) & 8) {
            p = arg0 + 0x118;
        } else {
            p = 0;
        }
        func_1510E8BC((s32)(arg0 + 0x188), (s32)(arg0 + 0x18C), &sp7C,
                      (s32)p,
                      (s32)(arg0 + 0x184), (s32)(arg0 + 0x1A2),
                      *(f32 *)(arg0 + 0x14), *(f32 *)(arg0 + 0x18), *(f32 *)(arg0 + 0x1C), *(f32 *)&arg1,
                      0, (s32)arg0, D_8009948C, *(f32 *)(arg0 + 0x18),
                      *(s32 *)(arg0 + 0xF8) & 0x04000000);
    }
    mode = arg0[0x13C];
    var_a0 = *(s32 *)(arg0 + 0xF8);
    if (mode != 0 && arg0[4] != 0x9A) {
        var_a0 = *(s32 *)(D_800B8698 + mode * 0x32C);
    }
    if ((var_a0 & 4) && arg0[0x13D] == 0 &&
        (arg0[0x127] != 0xFF || *(f32 *)(arg0 + 0x2C) != *(f32 *)(arg0 + 0x14) ||
         sp7C != *(f32 *)(arg0 + 0x30) || *(f32 *)(arg0 + 0x28) != 0.0f ||
         *(f32 *)(arg0 + 0x34) != *(f32 *)(arg0 + 0x1C))) {
        type = arg0[4];
        fx = *(f32 *)(arg0 + 0x14);
        fz = *(f32 *)(arg0 + 0x1C);
        if (type == 0x1B || type == 0x7E) {
            D_800CBDD3 = 1;
        }
        func_15044380(*(f32 *)(arg0 + 0x2C), *(f32 *)(arg0 + 0x30), *(f32 *)(arg0 + 0x34), arg0, 1, 0);
        type = arg0[4];
        if (type == 0x1B || type == 0x7E) {
            D_800CBDD3 = 0;
        }
        if (fx != *(f32 *)(arg0 + 0x14) || fz != *(f32 *)(arg0 + 0x1C)) {
            *(s32 *)(arg0 + 0xF4) |= 0x10000;
            if (arg0[0x24E] != 0) {
                if (arg0[4] == 0xC) {
                    func_150B9ED0(arg0, fx, fz, 0xFF, 0);
                }
                arg0[0x232] = arg0[0x24E];
                arg0[0x24E] = 0;
                *(s32 *)(arg0 + 0x218) = 0;
                *(u16 *)(arg0 + 0x7A) = *(u16 *)(arg0 + 0x76);
                *(u16 *)(arg0 + 0x78) = *(u16 *)(arg0 + 0x76);
            }
            if (*(s32 *)(arg0 + 0xF8) & 0x1000) {
                ang = func_1505A630(*(f32 *)(arg0 + 0x14) - fx, fz - *(f32 *)(arg0 + 0x1C), 0);
                kind = *(s32 *)arg0;
                *(u16 *)(arg0 + 0x76) = ang - *(u16 *)(arg0 + 0x76) + ang + 0x8000;
                if (kind == 0x21) {
                    *(f32 *)(arg0 + 0x3C) *= D_80099490;
                } else if (kind == 0x26) {
                    *(f32 *)(arg0 + 0x3C) *= D_80099494;
                } else if (kind != 4 || arg0[0x103] == 0) {
                    *(f32 *)(arg0 + 0x3C) *= D_80099498;
                } else {
                    *(f32 *)(arg0 + 0x3C) *= D_8009949C;
                    *(u16 *)(arg0 + 0x7A) = *(u16 *)(arg0 + 0x76);
                    if (func_1505DADC(arg0, &sp60, 0, (u8)(arg0[0x124] - 1), 0x14) != 0xFF) {
                        *(u16 *)(arg0 + 0x76) = sp60;
                    }
                }
                if (*(s32 *)(arg0 + 0x2CC) != 0 && 5.0f < *(f32 *)(arg0 + 0x3C)) {
                    commandArg = *(s32 *)(arg0 + 0x2CC);
                    func_1506E5FC();
                }
                if (*(s32 *)arg0 == 4) {
                    arg0[0x102] = 0;
                    *(f32 *)(arg0 + 0x24) = 3.0f;
                }
            }
            if (*(s32 *)(arg0 + 0xF8) & 2) {
                if (func_150A3FC4(*(f32 *)(arg0 + 0x14), *(f32 *)(arg0 + 0x1C), *(s32 *)(arg0 + 0x188), sp50, &sp7C) == 0) {
                    goto fallback2;
                }
            } else {
fallback2:
                func_1510E8BC((s32)(arg0 + 0x188), (s32)sp50, &sp7C, (s32)(arg0 + 0x118),
                              (s32)(arg0 + 0x184), (s32)(arg0 + 0x1A2),
                              *(f32 *)(arg0 + 0x14), *(f32 *)(arg0 + 0x18), *(f32 *)(arg0 + 0x1C), *(f32 *)&arg1,
                              0, (s32)arg0, D_800994A0, *(f32 *)(arg0 + 0x18),
                              *(s32 *)(arg0 + 0xF8) & 0x04000000);
            }
        }
    }
    if (arg0[0x255] != 0 && arg0[0x104] == 0 &&
        sp7C < *(f32 *)(arg0 + 0x180) - (f32)(arg0[0x256] * 8)) {
        *(f32 *)(arg0 + 0x20) = 0.0f;
        *(f32 *)(arg0 + 0x24) = 0.0f;
        *(f32 *)(arg0 + 0x3C) = 0.0f;
        *(s32 *)(arg0 + 0x218) = func_1507BB28(0, arg0[0x255]);
        *(u16 *)(arg0 + 0x21C) = 0;
        arg0[0x255] = 0;
        return;
    }
    *(f32 *)(arg0 + 0x180) = sp7C;
}
