// func_1506E46C (src/game/game_981E0.c): stage 6: full=11 text=11 reloc=0 shape=5 (D3D draft; lever s32 func_100107F8(u8 *); s32 func_151F2CDC(void); applied in D3I copy, whole-file fdiff OK). D3I diagnosis: 'val>>16' {446|1} is copy-propagated into 't != 0' by GLOBAL copy propagation (a no-code label between def and compare does not stop it; is_incr is only param+-const so 't = val; t >>= 16' changes nothing); the candidate interferes with t (v1) so takes v0. In-place 't &= 0x1F; val &= 0x7FFF; if (t) val = f(val, t);' reproduces the target t8 (t&0x1F) / t9 (val&0x7FFF) ring order and 'move a1,t8' (y4 with t = val & 0x7FFF: second half matches but t colours a1, first part recomputed: 19), but with t = *arg1 & 0x7FFF t becomes -ve save and uncoloured (46). Needs a way to keep the ushr out of the compare so t keeps v1; tried inline >>16 twice (60/46), mask locals n (15), if/else arms (55-69).
/* needs (applied in .scratch/D3I/game_981E0.c lines 1154-1155): s32 func_100107F8(u8 *); s32 func_151F2CDC(void); */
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
