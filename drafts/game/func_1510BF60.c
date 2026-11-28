// func_1510BF60 (src/game/game_139410.c): stage 6 (D2C3): full=177 text=177 reloc=0 shape=28; frame 0xA8, s0-s3+ra, stack, control flow match; prototype in file must become s32 return (u8 gives andi). Remaining: -33 const must be hoisted into a0 (target: li a0,-33 in preheader + reload at the arm-end join, state in ra, n=a3 maxIndex=t0 swapped). Diagnosis (uopt_trace -l 5 + uoptreg2.c): -33 web is split by split() into piece1 (cand 358: blocks 2,3,5-10,31-38,44-47,74,75; uses 2x10) and piece2 (cand 369, all regs forbidden); piece1 adjsave=0.0 = 2 uses*10 - 2 needreglod boundary blocks (74,75)*10, so it stays uncoloured. A third (dead) -0x21 use in any piece-1 block (if (op==-0x21){} at head/state0/state2) makes the whole web coloured with a NEW callee reg (s2, 3 uses=30 > firstUseCost 27.5) and shifts flag/skip to s3/s4 (full 218): wrong. Need piece1 to lose one boundary block (e.g. state-1 arm 11-30 and arm 39-43 joining piece1 so only block 74 needs the reload) or whole-web total <27.5 but piece1>0. Removing the continue statements (v_E.c) is codegen-identical. Permuter 600s run (permute score scale 3505 best vs 4055 base, none zero; not a hit). Untried: reduce piece1 interference count (split BFS stops when regsleft*2 < numintf+shared) e.g. fewer hoisted const webs/locals live across the loop.
typedef struct {
    u8 pad0[8];
    s16 x, y;
    u8 padC[4];
} Game139410Vertex;
extern u32 D_800B0E58[];
s32 func_1510D0EC(s32, s32 *, s32, s32);

#define D2B1Op(p) (*(s8 *)(s32)(p))
#define D2B1W0(p) (*(u32 *)(s32)(p))
#define D2B1W1(p) (*(u32 *)((s32)(p) + 4))
s32 func_1510BF60(s32 arg0, s32 texture, Game139410Vertex **out, s32 skip) {
    s32 state;
    s32 size;
    s32 depth;
    s32 flag;
    Game139410Vertex *base;
    s32 maxIndex;
    s8 op;
    s32 i;
    s32 vals[12];
    s32 n;
    s32 found;
    s32 lowest;
    s32 *p;
    s32 *end;

    func_1510D0EC(texture, &size, 3, 0);
    *out = NULL;
    state = 0;
    maxIndex = 0;
    depth = 0;
    flag = 0;
    for (;;) {
        op = D2B1Op(arg0);
        if (state == 0) {
            if (op == -0x21) {
                return 0;
            }
            if (op == -3 && D2B1W1(arg0) == D_800B0E58[texture] && skip-- < 1) {
                state++;
            }
        } else if (state == 1) {
            found = 0;
            if (op != 5 && op != 6 && (op >> 4) != 1) {
                for (;;) {
                    if (op == 1) {
                        found = 1;
                        break;
                    }
                    op = D2B1Op(arg0 + 8);
                    arg0 += 8;
                    if (op == 5 || op == 6 || (op >> 4) == 1) {
                        break;
                    }
                }
            }
            state++;
            if (found == 0) {
                flag = 1;
                if (op != 1) {
                    do {
                        if (op == -3) {
                            depth--;
                        }
                        op = D2B1Op(arg0 - 8);
                        arg0 -= 8;
                    } while (op != 1);
                }
            }
            arg0 -= 8;
            continue;
        } else if (state == 2) {
            if (op == -0x21) {
                break;
            }
            if (op == -3) {
                depth++;
                if (depth > 0) {
                    break;
                }
            } else if (op == 1) {
                maxIndex = 0;
                base = (Game139410Vertex *)D2B1W1(arg0);
                if (*out == 0 || base < *out) {
                    *out = base;
                }
            } else if (op == 5 || op == 6 || (op >> 4) == 1) {
                if (op == 5) {
                    n = 3;
                    vals[0] = (D2B1W0(arg0) >> 16) & 0xFF;
                    vals[1] = (D2B1W0(arg0) >> 8) & 0xFF;
                    vals[2] = D2B1W0(arg0) & 0xFF;
                    for (p = vals, end = p + 3; p < end; p++) {
                        *p >>= 1;
                    }
                } else if (op == 6) {
                    n = 6;
                    vals[0] = (D2B1W0(arg0) >> 16) & 0xFF;
                    vals[1] = (D2B1W0(arg0) >> 8) & 0xFF;
                    vals[2] = D2B1W0(arg0) & 0xFF;
                    vals[3] = (D2B1W1(arg0) >> 16) & 0xFF;
                    vals[4] = (D2B1W1(arg0) >> 8) & 0xFF;
                    vals[5] = D2B1W1(arg0) & 0xFF;
                    for (p = vals, end = p + 6; p < end; p++) {
                        *p >>= 1;
                    }
                } else {
                    n = 12;
                    vals[0] = (D2B1W1(arg0) >> 25) & 0x1F;
                    vals[1] = (D2B1W1(arg0) >> 20) & 0x1F;
                    vals[2] = (D2B1W1(arg0) >> 15) & 0x1F;
                    vals[3] = (D2B1W1(arg0) >> 10) & 0x1F;
                    vals[4] = (D2B1W1(arg0) >> 5) & 0x1F;
                    vals[5] = D2B1W1(arg0) & 0x1F;
                    vals[6] = (D2B1W0(arg0) >> 10) & 0x1F;
                    vals[7] = (D2B1W0(arg0) >> 5) & 0x1F;
                    vals[8] = D2B1W0(arg0) & 0x1F;
                    vals[9] = (D2B1W0(arg0) >> 23) & 0x1F;
                    vals[10] = (D2B1W0(arg0) >> 18) & 0x1F;
                    vals[11] = ((D2B1W1(arg0) >> 30) & 3) + ((D2B1W0(arg0) >> 15) & 7) * 4;
                }
                for (i = 0; i < n; i++) {
                    if (maxIndex < vals[i]) {
                        maxIndex = vals[i];
                    }
                }
                if (depth == 0) {
                    lowest = vals[0];
                    if (flag != 0) {
                        flag = 0;
                        for (i = 1; i < n; i++) {
                            if (vals[i] < lowest) {
                                lowest = vals[i];
                            }
                        }
                        *out += lowest & 0xFF;
                    }
                }
            }
        }
        arg0 += 8;
    }
    return base + (maxIndex + 1) - *out;
}
#undef D2B1Op
#undef D2B1W0
#undef D2B1W1
