// func_1510BF60 (src/game/game_139410.c): stage 6 (D2E2): full=7 text=7 reloc=0 shape=0; all registers/frame/schedule match except the ugen ring in two blocks: target evaluates (lowest & 0xFF) before the *out load in '*out += lowest & 0xFF' (andi t9 then lw t6; ours lw t9 then andi t6) and the return block follows (lw t8 vs t6). Levers found: s32 return + prototype (lead lever); shift loops are index loops 'for (i = 0; i < n; i++) vals[i] >>= 1' (uopt LFTR gives the pointer IV; i = 0 duplicated in arm ends); block-scoped found in the state-1 arm (.endb gives the state-2 label a 2nd as1 reference -> bnel/li at,2 copy); block-scoped locals in the 5/6/1x arm make the arm-exit join J so the -33 reload (a0) lands only on arm exits; return through a variable (count = (maxIndex + 1) + base - *out; return count;) gives subu a0/sra v0 and index-first; vals[11] = ((W0>>15)&7)*4 + ((W1>>30)&3); flag = 0 after the *out update; one FAKE pad word (frame needs 25 named words). cfe always emits the *out ilod first (tested +=, =, int-first, (s32) casts, &(*out)[k], (u8)); next: find C that evaluates the index first
typedef struct {
    u8 pad0[8];
    s16 x, y;
    u8 padC[4];
} Game139410Vertex;
extern u32 D_800B0E58[];
s32 func_1510D0EC(s32, s32 *, s32, s32);

#define D2E2Op(p) (*(s8 *)(s32)(p))
#define D2E2W0(p) (*(u32 *)(s32)(p))
#define D2E2W1(p) (*(u32 *)((s32)(p) + 4))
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
    s32 count;

    func_1510D0EC(texture, &size, 3, 0);
    *out = NULL;
    state = 0;
    maxIndex = 0;
    depth = 0;
    flag = 0;
    for (;;) {
        op = D2E2Op(arg0);
        if (state == 0) {
            if (op == -0x21) {
                return 0;
            }
            if (op == -3 && D2E2W1(arg0) == D_800B0E58[texture] && skip-- < 1) {
                state++;
            }
        } else if (state == 1) {
            s32 found;

            found = 0;
            if (op != 5 && op != 6 && (op >> 4) != 1) {
                for (;;) {
                    if (op == 1) {
                        found = 1;
                        break;
                    }
                    op = D2E2Op(arg0 + 8);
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
                        op = D2E2Op(arg0 - 8);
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
                base = (Game139410Vertex *)D2E2W1(arg0);
                if (*out == 0 || base < *out) {
                    *out = base;
                }
            } else if (op == 5 || op == 6 || (op >> 4) == 1) {
                s32 lowest;
                s32 pad; // FAKE: frame word (target local area is one word larger)

                if (op == 5) {
                    n = 3;
                    vals[0] = (D2E2W0(arg0) >> 16) & 0xFF;
                    vals[1] = (D2E2W0(arg0) >> 8) & 0xFF;
                    vals[2] = D2E2W0(arg0) & 0xFF;
                    for (i = 0; i < n; i++) {
                        vals[i] >>= 1;
                    }
                } else if (op == 6) {
                    n = 6;
                    vals[0] = (D2E2W0(arg0) >> 16) & 0xFF;
                    vals[1] = (D2E2W0(arg0) >> 8) & 0xFF;
                    vals[2] = D2E2W0(arg0) & 0xFF;
                    vals[3] = (D2E2W1(arg0) >> 16) & 0xFF;
                    vals[4] = (D2E2W1(arg0) >> 8) & 0xFF;
                    vals[5] = D2E2W1(arg0) & 0xFF;
                    for (i = 0; i < n; i++) {
                        vals[i] >>= 1;
                    }
                } else {
                    n = 12;
                    vals[0] = (D2E2W1(arg0) >> 25) & 0x1F;
                    vals[1] = (D2E2W1(arg0) >> 20) & 0x1F;
                    vals[2] = (D2E2W1(arg0) >> 15) & 0x1F;
                    vals[3] = (D2E2W1(arg0) >> 10) & 0x1F;
                    vals[4] = (D2E2W1(arg0) >> 5) & 0x1F;
                    vals[5] = D2E2W1(arg0) & 0x1F;
                    vals[6] = (D2E2W0(arg0) >> 10) & 0x1F;
                    vals[7] = (D2E2W0(arg0) >> 5) & 0x1F;
                    vals[8] = D2E2W0(arg0) & 0x1F;
                    vals[9] = (D2E2W0(arg0) >> 23) & 0x1F;
                    vals[10] = (D2E2W0(arg0) >> 18) & 0x1F;
                    vals[11] = ((D2E2W0(arg0) >> 15) & 7) * 4 + ((D2E2W1(arg0) >> 30) & 3);
                }
                for (i = 0; i < n; i++) {
                    if (maxIndex < vals[i]) {
                        maxIndex = vals[i];
                    }
                }
                if (depth == 0) {
                    lowest = vals[0];
                    if (flag != 0) {
                        for (i = 1; i < n; i++) {
                            if (vals[i] < lowest) {
                                lowest = vals[i];
                            }
                        }
                        *out += lowest & 0xFF;
                        flag = 0;
                    }
                }
            }
        }
        arg0 += 8;
    }
    count = (maxIndex + 1) + base - *out;
    return count;
}
#undef D2E2Op
#undef D2E2W0
#undef D2E2W1
