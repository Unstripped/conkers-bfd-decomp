// func_1506E46C (src/game/game_981E0.c): stage 6: full=8 text=8 reloc=0 shape=4 (D3N; was 11). Fixed: FAKE 'val |= 0;' right after 't = (u32)val >> 16;' kills uopt copy propagation of t into 't != 0' (no ushr candidate in v0; srl/beql/sw v1 now match); 'u8 n = t & 0x1F; val &= 0x7FFF; if (n) val = f(val, n);' makes ugen carry t&0x1F in a ring temp to 'move a1,tN' (no recompute). Remaining (8 lines): ring order in the block after the rand compare: target andi t8,v1,0x1f (t&0x1F) before andi t9,a3,0x7fff (val), ours val first (uopt sinks n's def to its fjp use, after val's store: n first in source, comma in condition, u8/u16/s8/s16/s32 n, temp-local, if/else both-arm mask (no PRE; swaps val/t regs) all fail); that also moves lw v1,24(sp) after andi t7. Permuter 600s (base e0): best hint 'newv = 0x1F; t & newv' (not better in deadsweep). Decl levers needed: s32 func_100107F8(u8 *); s32 func_151F2CDC(void);
/* needs (applied in .scratch/D3N/game_981E0.c lines 1154-1155): s32 func_100107F8(u8 *); s32 func_151F2CDC(void); */
s32 func_1506E46C(u8 *arg0, s32 *arg1, s32 arg2) {
    s32 pad0;
    s32 val;
    s32 pad2;
    s32 newv;
    s32 pad3;
    u32 t;
    s32 temp;
    u8 n;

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
    val |= 0; // FAKE: kills copy propagation of t into the t != 0 compare (srl lands in t's v1, no ushr candidate)
    if (t != 0) {
        if ((u32)val >> 24 >= (func_150ADA20() & 0xFF)) {
            s32 pad1; // FAKE: scope's .bgnb/.endb keeps the tail schedule (removing it: 8 -> 11)
            n = t & 0x1F;
            val = val & 0x7FFF;
            if (n) {
                val = func_1000F568(val, n);
            }
        } else {
            return 0;
        }
    }
    *arg1 = val;
    return 1;
}
