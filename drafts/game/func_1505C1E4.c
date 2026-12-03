// func_1505C1E4 (src/game/game_83300.c): stage 4: full=136 text=129 reloc=7 shape=64 (D8BT, base 074e617b; callees renamed since D3U: yawFromXZDelta, actorFacingAngleDifference((Game83300Position *)arg0, arg1), actorResolveSoundCommand((u8 *)arg0, ...), D_8009A6D8 -> actorLaunchProfiles). Left: target record = x*40 + negu(arg3*40 CSE temp at 0x48) + actorLaunchProfiles in val 5/6/7. Rule: uopt folds every source spelling of a+(-b) into subu (c3/c13/c14), distributes nothing for (x-arg3)*40 (no CSE, frame shrinks), and keeps (-arg3)*40 as negu of arg3 then mul (no CSE with the 0x48 temp); struct-array index [x-arg3] and pointer forms give subu/no CSE. A uneg over the CSE'd product needs a construct not found (likely cfe-generated, e.g. an original struct/array access whose index uopt reassociates).
/* needs (already declared in game_83300.c before this point): commandArg, yawFromXZDelta, actorFacingAngleDifference, func_1506E5FC;
   func_1505B9C4 / actorLaunchProfiles are declared only after the function in the file (identical re-declarations below). */
typedef struct D3UOtherC {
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
} D3UOtherC;

typedef struct D3UActorC {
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
} D3UActorC;

extern const u8 D_8009A6A0[];
extern u8 actorLaunchProfiles[];
extern u8 *D_80086AA0[];
extern void (*D_80086694[])(s32 *, void *, u8 *);
void func_15060B04();
void func_1505B9C4(s32 *, void *, void *, void *, s32, s32, s32);
s32 actorResolveSoundCommand(u8 *, s32 *, s32);

s32 func_1505C1E4(s32 *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    s32 i;
    u8 done;
    u8 key;
    u8 count;
    u8 *record;
    u8 *table;
    s32 angle;
    u8 val;
    u8 buf[4];
    u8 arg;
    s32 sp4C;

    done = 0;
    key = *((u8 *)arg2 + arg3 * 0x28) & 0x7F;
    record = arg2;
    if ((*((u8 *)arg1 + 0x239) & 0x7F) != 0) {
        count = D_8009A6A0[*((u8 *)arg1 + 0x239) & 0x7F];
        table = D_80086AA0[*((u8 *)arg1 + 0x239) & 0x7F];
        for (i = 0; i < count; i++) {
            if ((((table + i * 4)[2] & 0x80) == 0 && key == (table + i * 4)[1]) || (((table + i * 4)[2] & 0x80) != 0 && key != (table + i * 4)[1])) {
                val = (table + i * 4)[2] & 0x7F;
                if ((table + i * 4)[0] == 1) {
                    if (actorFacingAngleDifference((Game83300Position *)arg0, arg1) >= 0x4001) {
                        val = 0xFF;
                    }
                }
                if ((table + i * 4)[0] == 2) {
                    if (actorFacingAngleDifference((Game83300Position *)arg0, arg1) < 0x4000) {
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
                    angle = yawFromXZDelta(((D3UOtherC *)arg0)->x - ((D3UActorC *)arg1)->x,
                                          ((D3UActorC *)arg1)->z - ((D3UOtherC *)arg0)->z, 0);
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
                    record = actorLaunchProfiles + ((table + i * 4)[3] * 0x28 - arg3 * 0x28);
                } else if (val == 6) {
                    arg6 = 0;
                    record = actorLaunchProfiles + ((table + i * 4)[3] * 0x28 - arg3 * 0x28);
                } else if (val == 7) {
                    if ((((u8 *)arg2 + arg3 * 0x28)[0xF] & arg6) >= *((u8 *)arg1 + 0x1CA)) {
                        record = actorLaunchProfiles + ((table + i * 4)[3] * 0x28 - arg3 * 0x28);
                        *((u8 *)arg1 + 0x1CA) = 0;
                    } else {
                        continue;
                    }
                } else if (val == 8) {
                    done = 1;
                    *(s32 *)((u8 *)arg1 + 0xF4) &= 0xFFFBFFBF;
                    arg5 |= 1 << (arg4 + 31);
                    ((D3UOtherC *)arg0)->b108 = arg4 + 0x7F;
                    ((D3UOtherC *)arg0)->b107 = 0x3C;
                    *(s32 *)((u8 *)arg1 + 0x1C4) = 0;
                    *(s32 *)((u8 *)arg1 + 0x218) = 0;
                    *((u8 *)arg1 + 0x89) = 1;
                    *((u8 *)arg1 + 0xD0) = 0;
                    *((u8 *)arg1 + 0x232) = (table + i * 4)[3];
                    commandArg = *(s32 *)((u8 *)arg2 + arg3 * 0x28 + 4);
                    if (commandArg != 0) {
                        func_1506E5FC();
                    }
                    if (((D3UActorC *)arg1)->kind == 1) {
                        if ((*(u8 **)((u8 *)arg1 + 0x31C))[0x4E] == 2 && (*(u8 **)((u8 *)arg1 + 0x31C))[0x84] == 0) {
                            (*(u8 **)((u8 *)arg1 + 0x31C))[0x50] = 0x1E;
                            *((u8 *)arg1 + 0x81) = 0;
                            ((D3UActorC *)arg1)->f20 = 50.0f;
                            ((D3UActorC *)arg1)->f24 = 2.0f;
                        }
                    }
                } else if (val == 9) {
                } else if (val == 0xA) {
                    if (*(u16 *)((u8 *)arg1 + 0x84) == 0x283) {
                        *(u16 *)((u8 *)arg1 + 0x76) = ((D3UOtherC *)arg0)->angle7A;
                        ((D3UActorC *)arg1)->f3C = 25.0f;
                        commandArg = 0xFF0102E2;
                        func_1506E5FC();
                        ((D3UOtherC *)arg0)->padD0 = 0;
                        ((D3UOtherC *)arg0)->b232 = 0xD;
                        ((D3UOtherC *)arg0)->w218 = 0;
                        done = 1;
                    }
                } else if (val == 0xB) {
                    if (8.0f < ((D3UActorC *)arg1)->f28) {
                        done = 1;
                    }
                } else if (val == 0xC) {
                    if (((D3UActorC *)arg1)->f28 == 0.0f) {
                        ((D3UOtherC *)arg0)->w2EC = 100;
                        ((D3UOtherC *)arg0)->padD0 = 0;
                    }
                    done = 1;
                } else if (val == 0xD) {
                    commandArg = *(s32 *)((u8 *)arg2 + arg3 * 0x28 + 4);
                    arg = ((u8 *)arg2 + arg3 * 0x28)[8];
                    if (commandArg != 0) {
                        func_1506E5FC();
                    }
                    D_80086694[arg](arg0, arg1, buf);
                    if (*(s32 *)((u8 *)arg1 + 0xFC) != 0) {
                        sp4C = *(s32 *)((u8 *)arg1 + 0xFC);
                        if (actorResolveSoundCommand((u8 *)arg0, &sp4C, 1) != 0) {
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
