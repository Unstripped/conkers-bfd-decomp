// func_1506E46C (src/game/game_981E0.c): stage 6: full=16 text=16 reloc=0 shape=4; frame 0x30, 101 insns, blocks match; only regs differ: or a3,t5,t4 vs t4,t5; sel web srl v0 pre-call (expr cand val>>16 coloured v0, var t v1) vs v1; (t&0x1F) cand v0 + val&0x7FFF t8 vs ring t8,t9; final lw t9 vs t0 (permuter variant adds u16 new_var=func_150ADA20()&0xFF scoring 135). Needs real callee arity func_100107F8(u8*), func_151F2CDC(void); t=*arg1&0x7FFF (ilod stops copy-prop so v1 is saved across calls); t is 6th local at 0x18, val 2nd at 0x28 (pads FAKE); case2 newv=f()==1 and block-scoped pad1 in then-arm fix schedule.
/* needs: s32 func_100107F8(u8 *); s32 func_151F2CDC(void); (callee arities: EF410 defines func_100107F8(u8 *), others call func_151F2CDC(void)); s32 func_10010894(s32); extern u8 *D_800BE5A8[]; */
s32 func_1506E46C(u8 *arg0, s32 *arg1, s32 arg2) {
    s32 pad0;
    s32 val;
    s32 pad2;
    s32 newv;
    s32 pad3;
    u32 t;
    s32 temp;

    val = *arg1;
    t = *arg1 & 0x7FFF;
    if (val & 0x200000) {
        switch (arg2) {
        case 0:
            if (func_100107F8(arg0) != 0) {
                return 0;
            }
            break;
        case 1:
            if (func_10010894((s32)arg0) != 0) {
                return 0;
            }
            break;
        case 2:
            newv = func_151F2CDC() == 1;
            if (newv) {
                return 0;
            }
            break;
        }
    }
    if (t >= 0x7D0U) {
        temp = *(s32 *)(D_800BE5A8[arg0[0x288]] + t * 4 - 0x1F40);
        if (temp == 0) {
            return 0;
        }
        val = val & 0xFF200000;
        if (val != 0) {
            val = (temp & 0xFFFFFF) | val;
        } else {
            val = val | temp;
        }
    }
    t = (u32)val >> 16;
    if (t != 0) {
        if ((u32)val >> 24 >= (func_150ADA20() & 0xFF)) {
            s32 pad1;
            val = val & 0x7FFF;
            if ((t & 0x1F) != 0) {
                val = func_1000F568(val, t & 0x1F);
            }
        } else {
            return 0;
        }
    }
    *arg1 = val;
    return 1;
}
