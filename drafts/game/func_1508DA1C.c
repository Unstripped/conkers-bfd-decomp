// func_1508DA1C (src/game/game_B4080.c): stage 6: full=4 text=4 reloc=0 shape=2 (deadsweep); D4A: as1probe keep+scan+full 720-permutation of the 6 preheader records proves the target ugen emits the p2/p4 walker inits (move v1,a1 / move t2,a3) BEFORE p1's (move v0,a0) with the same registers; ours (and every C variant) emits inits in store order p1,p2,p4,p3,p5 (IVE processing order = body order; colours = same order). Tried: all 120 declaration orders of p1..p5 (all 4), u32 pointer types, *(p+i), separate j counter (13), while/do-guard, labels/scopes between stores, ++i, table-local/no-local bases (46-49), reordered body probe (inits+regs both follow the body). Unknown which C makes IVE create p2/p4 walkers first. | stage 6: full=4 text=4 reloc=0 shape=0 (objdump diff lines, deadsweep not run); natural form 6 base pointers p0..p5 indexed by i, no FAKE; same frame/regs/55 insns; remaining: preheader move order (target or v1,a1; or t2,a3; or v0,a0; li a0,1; or t3,a2; or t4,t0; ours v0,t2,t3,t4 then li a0,1); init-order grid of p1..p5 (45 of 120 perms) no better
void func_1508DA1C(void) {
    s32 *p0;
    s32 *p1;
    s32 *p2;
    s32 *p3;
    s32 *p4;
    s32 *p5;
    s32 i;

    p0 = (s32 *)((u8 *)D_800D23B0 + 0xEB0);
    p1 = (s32 *)((u8 *)D_800D23B0 + 0xF70);
    p2 = (s32 *)((u8 *)D_800D23B0 + 0xFF0);
    p3 = (s32 *)((u8 *)D_800D23B0 + 0x1070);
    p4 = (s32 *)((u8 *)D_800D23B0 + 0x10F0);
    p5 = (s32 *)((u8 *)D_800D23B0 + 0x12F4);
    for (i = 0; i < *(s32 *)((u8 *)D_800D23B0 + 0x10); i++) {
        p0[i] = -1;
    }
    for (i = 0; i < *(s32 *)((u8 *)D_800D23B0 + 0xEA4); i++) {
        p1[i] = -1;
        p2[i] = 0;
        p4[i] = -1;
        p3[i] = 1;
        p5[i] = 0;
    }
}
