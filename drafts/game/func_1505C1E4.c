// func_1505C1E4 (src/game/game_83300.c): stage 4 (frame 0x70 ok; text 186 lines off, ring temps + slot order): full=194 text=186 reloc=2 shape=79 (deadsweep; 408 expected/406 got). Head/loop shape matches target: named locals i,done,key,record,table,angle (reused s32 so cfe makes no hidden call-result vreg),val,buf[4],arg,sp4C; entry/arg3*40/first are unnamed expressions; count named; pointer IV 'move a3,v1' appears with (table+i*4)[k] indexing. Remaining: target keeps arg3*40 (0x48), arg2+temp (0x44), IV a3 (0x40), loop bound (0x3C), (s32)val CSE (0x38) as frame words in that order; ours puts named count at 0x48 and shifts the rest (target count must be an unnamed loop-invariant expression in a temploc, but any unnamed spelling is recomputed at the loop tail or LFTR-scaled 'sll v0,v1,2; slt'). val: target keeps 'move a2,v1; andi t3,a2,0x7f', ours folds to andi t4,v1. Rejected: const globals, named sel (u8/s32), volatile, named temp/first/step (uopt copy-propagates them, homes stay unused, frame grows to 0x78).
/* needs (already declared in game_83300.c before this point): commandArg, func_1505A630, func_1505C140, func_1506E5FC;
   func_1505B9C4 / D_8009A6D8 are declared only after the function in the file (identical re-declarations below). */
typedef struct G83AOther {
    s32 kind;
    u8 pad4[0x10];
    f32 x;
    u8 pad18[4];
    f32 z;
    u8 pad20[0x5A];
    u16 angle7A;
    u8 pad7C[0x54];
    u8 padD0;
    u8 pad_D1[0x36];
    u8 b107;
    u8 b108;
    u8 pad109[0x10E];
    s32 w218;
    u8 pad21C[0x10];
    u8 b232;
    u8 pad233[0xB9];
    s32 w2EC;
} G83AOther;

typedef struct G83AActor {
    s32 kind;
    u8 pad4[0x10];
    f32 x;
    u8 pad18[4];
    f32 z;
    f32 f20;
    f32 f24;
    f32 f28;
    u8 pad2C[0x10];
    f32 f3C;
} G83AActor;

extern const u8 D_8009A6A0[];
extern u8 D_8009A6D8[];
extern u8 *D_80086AA0[];
extern void (*D_80086694[])(s32 *, void *, u8 *);
void func_15060B04();
void func_1505B9C4(s32 *, void *, void *, void *, s32, s32, s32);
s32 func_1506E46C(s32 *, s32 *, s32);

s32 func_1505C1E4(s32 *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    s32 i;
    u8 done;
    u8 key;
    u8 *record;
    u8 *table;
    s32 angle;
    u8 val;
    u8 buf[4];
    u8 arg;
    s32 sp4C;
    s32 count;

    done = 0;
    key = *((u8 *)arg2 + arg3 * 0x28) & 0x7F;
    record = arg2;
    if ((*((u8 *)arg1 + 0x239) & 0x7F) != 0) {
        count = D_8009A6A0[*((u8 *)arg1 + 0x239) & 0x7F];
        table = D_80086AA0[*((u8 *)arg1 + 0x239) & 0x7F];
        for (i = 0; i < count; i++) {
            if ((((table + i * 4)[2] & 0x80) == 0 && key == (table + i * 4)[1]) || (((table + i * 4)[2] & 0x80) != 0 && key != (table + i * 4)[1])) {
                val = (table + i * 4)[2];
                val = val & 0x7F;
                if ((table + i * 4)[0] == 1) {
                    if (func_1505C140((void *)arg0, arg1) >= 0x4001) {
                        val = 0xFF;
                    }
                }
                if ((table + i * 4)[0] == 2) {
                    if (func_1505C140((void *)arg0, arg1) < 0x4000) {
                        val = 0xFF;
                    }
                }
                if ((table + i * 4)[0] == 3 && *((u8 *)arg1 + 0x104) == 0) {
                    val = 0xFF;
                }
                if ((table + i * 4)[0] == 4 && *((u8 *)arg1 + 0x104) != 0) {
                    val = 0xFF;
                }
                if (val < 2) {
                    angle = func_1505A630(((G83AOther *)arg0)->x - ((G83AActor *)arg1)->x,
                                          ((G83AActor *)arg1)->z - ((G83AOther *)arg0)->z, 0);
                    angle = angle - *(u16 *)((u8 *)arg1 + 0x7A) + 0x4000;
                    if (((angle >> 15) & 0xFFFF) == val) {
                        arg3 = (table + i * 4)[3];
                    }
                } else if (val == 2) {
                    arg3 = (table + i * 4)[3];
                } else if (val == 3) {
                    done = 1;
                } else if (val == 4) {
                    if ((table + i * 4)[3] != 0xFF) {
                        arg3 = (table + i * 4)[3];
                    }
                    arg6 = 0;
                } else if (val == 5) {
                    record = D_8009A6D8 + (table + i * 4)[3] * 0x28 - arg3 * 0x28;
                } else if (val == 6) {
                    arg6 = 0;
                    record = D_8009A6D8 + (table + i * 4)[3] * 0x28 - arg3 * 0x28;
                } else if (val == 7) {
                    if ((((u8 *)arg2 + arg3 * 0x28)[0xF] & arg6) >= *((u8 *)arg1 + 0x1CA)) {
                        record = D_8009A6D8 + (table + i * 4)[3] * 0x28 - arg3 * 0x28;
                        *((u8 *)arg1 + 0x1CA) = 0;
                    } else {
                        continue;
                    }
                } else if (val == 8) {
                    done = 1;
                    *(s32 *)((u8 *)arg1 + 0xF4) &= 0xFFFBFFBF;
                    arg5 |= 1 << (arg4 + 31);
                    ((G83AOther *)arg0)->b108 = arg4 + 0x7F;
                    ((G83AOther *)arg0)->b107 = 0x3C;
                    *(s32 *)((u8 *)arg1 + 0x1C4) = 0;
                    *(s32 *)((u8 *)arg1 + 0x218) = 0;
                    *((u8 *)arg1 + 0x89) = 1;
                    *((u8 *)arg1 + 0xD0) = 0;
                    *((u8 *)arg1 + 0x232) = (table + i * 4)[3];
                    commandArg = *(s32 *)((u8 *)arg2 + arg3 * 0x28 + 4);
                    if (*(s32 *)((u8 *)arg2 + arg3 * 0x28 + 4) != 0) {
                        func_1506E5FC();
                    }
                    if (((G83AActor *)arg1)->kind == 1) {
                        if ((*(u8 **)((u8 *)arg1 + 0x31C))[0x4E] == 2 && (*(u8 **)((u8 *)arg1 + 0x31C))[0x84] == 0) {
                            (*(u8 **)((u8 *)arg1 + 0x31C))[0x50] = 0x1E;
                            *((u8 *)arg1 + 0x81) = 0;
                            ((G83AActor *)arg1)->f20 = 50.0f;
                            ((G83AActor *)arg1)->f24 = 2.0f;
                        }
                    }
                } else if (val == 9) {
                } else if (val == 0xA) {
                    if (*(u16 *)((u8 *)arg1 + 0x84) == 0x283) {
                        *(u16 *)((u8 *)arg1 + 0x76) = ((G83AOther *)arg0)->angle7A;
                        ((G83AActor *)arg1)->f3C = 25.0f;
                        commandArg = 0xFF0102E2;
                        func_1506E5FC();
                        ((G83AOther *)arg0)->padD0 = 0;
                        ((G83AOther *)arg0)->b232 = 0xD;
                        ((G83AOther *)arg0)->w218 = 0;
                        done = 1;
                    }
                } else if (val == 0xB) {
                    if (8.0f < ((G83AActor *)arg1)->f28) {
                        done = 1;
                    }
                } else if (val == 0xC) {
                    if (((G83AActor *)arg1)->f28 == 0.0f) {
                        ((G83AOther *)arg0)->w2EC = 100;
                        ((G83AOther *)arg0)->padD0 = 0;
                    }
                    done = 1;
                } else if (val == 0xD) {
                    commandArg = *(s32 *)((u8 *)arg2 + arg3 * 0x28 + 4);
                    arg = ((u8 *)arg2 + arg3 * 0x28)[8];
                    if (*(s32 *)((u8 *)arg2 + arg3 * 0x28 + 4) != 0) {
                        func_1506E5FC();
                    }
                    D_80086694[arg](arg0, arg1, buf);
                    if (*(s32 *)((u8 *)arg1 + 0xFC) != 0) {
                        sp4C = *(s32 *)((u8 *)arg1 + 0xFC);
                        if (func_1506E46C(arg0, &sp4C, 1) != 0) {
                            func_15060B04(sp4C, arg1, 0x5DC0);
                        }
                    }
                    arg5 |= 1 << (arg4 + 31);
                    done = 1;
                } else {
                    continue;
                }
                break;
            }
        }
    }
    if (done != 0) {
        return arg5;
    }
    func_1505B9C4(arg0, arg1, arg2, record, arg3, arg4, arg6);
    return arg5 | (1 << (arg4 + 31));
}
