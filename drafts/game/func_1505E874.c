// func_1505E874 (src/game/game_83300.c): stage 3: full=146 text=144 reloc=2 shape=35; reloc=jtbl .rodata only; 320 vs 322 lines: target has 'b L; nop' after the rate=1.0f arm that the C lacks. Frame 0x70, all stack slots match with 11 locals declared in order actor,records,child,loc{s32 id;u16 pad;u16 anim;s32 pad2;f32 pitch},flag(u8),other,sel,state,entry,rate,rec (loc as ONE aggregate keeps anim memory-resident; separate u16 gets promoted to t1). Remaining: records=t0/rec=t1 vs target t1/t0 (adjsave records 0.556 > rec 0.5), D_800D1588[idx] temp t8 vs v0, state a2/v1 vs v0, block-1 pointer v0 vs v1, flag has extra moves, move a0,s0 / li a2,1 scheduling. func_1506E5FC called with no args (a0/a1 leftovers): keep file's void f(void). func_15060A30/B04 declared K&R above (defined later in file with struct param)
/* jump table: C switch emits its own .rodata (jtbl_80099540_game in the target); needs a reviewed rodata placement */
extern void *D_800D1588[];
extern s32 D_800BE9F0;
extern s32 D_800D1580;
void func_1506E5FC(void);
void func_1506E8D8(void);
void func_1507CD64(void *, s32);
void func_1517F488(s32, s32, s32, s32, s32, s32);
void func_1505E650(Game83300Actor *, s32, f32, f32, f32, f32, s32);

s32 func_1506E46C(void *, s32 *, s32);
void func_15060A30();
void func_15060B04();

void func_1505E874(u8 arg0, void *arg1) {
    u8 *actor;
    u8 *records;
    u8 *child;
    struct { s32 id; u16 pad; u16 anim; s32 pad2; f32 pitch; } loc;
    u8 flag;
    u8 *other;
    s32 sel;
    s32 state;
    u8 *entry;
    f32 rate;
    u8 *rec;

    actor = arg1;
    loc.pitch = 6.0f;
    state = actor[4];
    if (state == 0xFF) {
        return;
    }
    loc.anim = actor[0x106];
    records = *(u8 **)((u8 *)D_800D1588[state] - 8);
    if (records == 0) {
        return;
    }
    if (actor[0x105] == 0) {
        child = *(u8 **)(actor + 0x31C);
        entry = records + loc.anim * 0x18;
        actor[0x8A] = 0;
        actor[0x10F] = entry[8];
        if (child != 0) {
            child[0x26] = 0;
        }
        if (actor[4] == 0x5E && actor[0x13D] != 0) {
            loc.pitch = 0.0f;
        }
        loc.id = *(s32 *)(entry + 4);
        if (loc.id != 0) {
            if (func_1506E46C(actor, &loc.id, 1) != 0) {
                if (loc.id != 0x33) {
                    func_15060A30(loc.id, actor);
                } else {
                    func_15060B04(loc.id, actor, 0x5DC0);
                }
            }
        }
    }
    state = actor[0x105];
    *(s32 *)(actor + 0xF4) &= 0xFFF3FEB1;
    if (state < 3) {
        rec = records + loc.anim * 0x18;
        entry = rec + state * 4;
        actor[0x10B] &= 0xFFFE;
        flag = entry[0xD] & 0xFE;
        actor[0x10B] |= entry[0xD] & 1;
        if (actor[0x127] != 0xFF && state == 0) {
            child = *(u8 **)(actor + 0x31C);
            if (child != 0) {
                other = *(u8 **)(actor + 0x318);
                if (other != 0 && child[0x197] != 0) {
                    func_1517F488(0xFF, 0, 0, 0xB4, 0x14, other[0x23D]);
                }
            }
        }
        if (actor[0x127] != 0xFF && actor[0x1CA] == 0) {
            sel = actor[0x105];
            entry = rec + sel * 4;
            state = sel;
            while (*(u16 *)(entry + 0xA) != 0) {
                state++;
                entry += 4;
            }
            if (state < 2) {
                state = 2;
            }
            if (state == sel + 1) {
                state = records[loc.anim * 0x18];
                if (actor[4] == 0x9A) {
                    sel = 0xE;
                } else if (actor[4] == 0x53) {
                    sel = 0xA;
                } else if (actor[0xAD] != 0) {
                    sel = 4;
                } else if ((((*(s32 *)(actor + 0x184)) & 0x1F) == 0xE ||
                            ((*(s32 *)(actor + 0x184)) & 0x1F) == 0x13) &&
                           D_800BE9F0 != 0x34) {
                    sel = 0xD;
                } else {
                    switch (state) {
                    case 0x20:
                    case 0x21:
                    case 0x25:
                    case 0x26:
                    case 0x33:
                    case 0x34:
                    case 0x48:
                        sel = 0;
                        break;
                    case 0x2D:
                    case 0x2E:
                    case 0x2F:
                        sel = 7;
                        break;
                    case 0x2C:
                        sel = 8;
                        break;
                    case 0x42:
                        sel = 0xC;
                        break;
                    case 0x43:
                        sel = 0xB;
                        break;
                    case 0xE:
                    case 0xF:
                        sel = 0x10;
                        break;
                    case 0x10:
                        (*(u8 **)(actor + 0x31C))[0x1AC] = 1;
                        D_800D1580 = 0xFF010434;
                        sel = 0;
                        func_1506E5FC();
                        D_800D1580 = 0xFF070169;
                        func_1506E8D8();
                        break;
                    default:
                        sel = 1;
                        break;
                    }
                }
                func_1507CD64(actor, sel);
                actor[0x105] = 3;
                return;
            }
        }
        if (flag == 0xC8) {
            *(s32 *)(actor + 0xF4) |= 8;
            actor[0x10B] |= 1;
        }
        state = actor[0x105];
        *(s16 *)(actor + 0x10C) = flag * 100;
        entry = rec + state * 4;
        rate = (f32)(u32)entry[0xC] / 100.0f;
        loc.anim = *(u16 *)(entry + 0xA);
        sel = loc.anim;
        if (sel != 0) {
            actor[0x105] = state + 1;
        }
        if (rate == 0.0f) {
            rate = 1.0f;
        }
    } else {
        *(s16 *)(actor + 0x10C) = 0x4E20;
        rate = 1.0f;
        loc.anim = 0;
        sel = 0;
    }
    if (sel == 0) {
        *(s32 *)(actor + 0xF4) &= ~8;
        actor[0x104] = 0;
        actor[0x10B] = 0;
        actor[0x10F] = 0;
        if (*(s32 *)actor == 1) {
            (*(u8 **)(actor + 0x31C))[0x58] = 0;
            *(s32 *)(actor + 0xF8) &= 0xFEFFFDFF;
        }
    } else {
        func_1505E650(actor, loc.anim, rate, loc.pitch, 0.0f, 0.0f, 0);
    }
}
