// func_1506E46C (src/game/game_981E0.c): stage 6: full=11 text=11 reloc=0 shape=5 (was 16); needs callee arity func_100107F8(u8 *), func_151F2CDC(void). Fixed: 'or a3,t4,t5' order via 'temp &= 0xFFFFFF; val = val | temp;' in the then-arm; '(s32)t & 0x1F' as the call arg stops uopt CSE-ing t&0x1F into a v0 candidate (now ring t9 like target's t8). Remaining: (1) val>>16 is a uopt expression candidate {446|1} coloured v0 (target srl straight into v1, t's register): t != 0 compare propagation; tried (s32)t/t>0/t/t>>=16//0x10000/u16/s16/s32 t, assignment-in-if: no change; (2) target computes t&0x1F (t8) before val&0x7FFF (t9); ours val&0x7FFF first (t8) and 'andi a1,v1,0x1f' not CSE'd into move a1,t8; sel local/else-arm forms worse. deadsweep --extra t val temp: no hit. Pads pad0/pad2/pad3/pad1 still FAKE.
/* needs (file declares these for this function only; change lines 1154-1155 to): s32 func_100107F8(u8 *); s32 func_151F2CDC(void); (func_100107F8 takes one arg, func_151F2CDC none -- other callers use (void)) */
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
            temp &= 0xFFFFFF;
            val = val | temp;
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
                val = func_1000F568(val, (s32)t & 0x1F);
            }
        } else {
            return 0;
        }
    }
    *arg1 = val;
    return 1;
}
