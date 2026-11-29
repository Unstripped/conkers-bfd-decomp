// func_1507C3E0 (src/game/game_A9820.c): stage 3 (prologue/frame/callee-saved set now match, 324 vs 329 insns): full=100 text=92 reloc=8 shape=27 (was 205). D3B: the target's non-leaf-without-jal comes from a DEAD LOOP with calls that uopt keeps through colouring and ugen deletes (uopt folds only the pre-test to 'ldc 0; fjp'; plain 'if (dbg) f()' folds before colouring, Q1776). Draft uses two FAKE dead loops in the else arm of if(flag): a counter loop (i caller-saved+spilled -> its home = lowest local = frame 0xA0 via pad[8]; its dead init 'move' is what as1 deletes behind the then-arm's b) and a call-result-style loop with 3 calls (x crosses >=3 loop calls -> f20; 1-2 calls give f2/f12). Fixed: 0x2D/4/0x2C/a5 arms go through y; (f32)E6+(f32)E6; x += 120*..; then-arm order; multiplayerActive arms swapped (target tests !=0 first). Remaining: (1) the four x=90 cases store pos[0] from a separate ring temp (target: pos[0] not uopt-promoted; ours promotes pos[0] (M-8) to f14 -> 4 missing mtc1); (2) y colours f0 not f18 and the p-else arm's x/y split pieces (target f0/f2 with mov.s) differ; (3) pos[0]=x+x needs a second add.s. Tried: pos address passed to the dead call / v[15] array (still promoted), chained x=pos[0]=90 (no change).
extern u8 D_800B85A4[];
extern u8 multiplayerActive;

void func_1507C3E0(GameA9820Actor *a, s16 *out1, s16 *out2, s16 *out3) {
    f32 pos[2];
    f32 buf[13];
    f32 y;
    f32 x;
    s32 flag;
    s32 kind;
    s32 dbg; // FAKE: constant 0 that uopt folds only after colouring (dead loops below)
    s32 r; // FAKE: dead-loop control, redefined after the calls (no callee-saved register)
    GameA9820Nested *p;
    u8 *q;
    s32 pad[8]; // FAKE: 8 frame words so that i's spill home is the lowest local (sp+0x20, frame 0xA0)
    s32 i; // FAKE: dead-loop counter: caller-saved + spilled around the dead call (frame bottom), its init is the as1-deleted record behind the then-arm's `b`

    flag = 1;
    dbg = 0; // FAKE: see dbg
    buf[0] = 0.0f;
    kind = *(s32 *)a;
    if (kind == 0) {
        x = 60.0f;
        pos[1] = 180.0f;
        pos[0] = x;
    } else if (kind == 0x2D) {
        q = *(u8 **)((u8 *)a + 0x318);
        y = *(f32 *)(q + 0x960);
        x = *(f32 *)(q + 0x95C);
        pos[1] = y;
        pos[0] = x;
    } else if (kind == 4) {
        y = (f32)*(s16 *)((u8 *)a + 0xE6) * 6.0f;
        x = (f32)*(s16 *)((u8 *)a + 0xE4) * 3.0f;
        pos[1] = y;
        pos[0] = x;
    } else if (kind == 0x2C) {
        x = 80.0f;
        y = 160.0f;
        pos[0] = x;
        pos[1] = y;
    } else if (*((u8 *)a + 5) == 5) {
        y = (f32)*(s16 *)((u8 *)a + 0xE6) + (f32)*(s16 *)((u8 *)a + 0xE6);
        x = (f32)*(s16 *)((u8 *)a + 0xE4);
        pos[0] = x;
        pos[1] = y;
    } else {
        switch (*((u8 *)a + 4)) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 0x3B:
        case 0x75:
        case 0x80:
        case 0x82:
        case 0x88:
        case 0x90:
        case 0x96:
        case 0x98:
        case 0x9C:
        case 0x9D:
        case 0x9F:
        case 0xA0:
        case 0xB0:
        case 0xB1:
        case 0xB2:
        case 0xB4:
            p = a->nested;
            if (p != 0 && *(s32 *)((u8 *)p + 4) != 0) {
                x = 60.0f;
                y = 80.0f;
                pos[0] = x;
            } else if (p != 0 && *((u8 *)p + 0x17) != 0) {
                x = 70.0f;
                y = 300.0f;
                pos[0] = x;
            } else if (*((u8 *)a + 0xAD) != 0) {
                y = 180.0f;
                pos[0] = 90.0f;
                x = pos[0];
            } else {
                x = 60.0f;
                y = 180.0f;
                pos[0] = x;
                if (p != 0) {
                    q = *(u8 **)((u8 *)a + 0x318);
                    if ((q != 0 && *(s16 *)(q + 0x73C) != 0) || *((u8 *)p + 0x197) != 0 || *((u8 *)p + 0x1B3) != 0) {
                        x = pos[0] = x + x;
                    }
                    y = y + (f32)(u32) * (u16 *)((u8 *)p + 0x1A6);
                }
            }
            if (p != 0 && (*((u8 *)p + 0x4E) & 0xF) == 1 && *((u8 *)p + 0x4F) == 0 && *(f32 *)((u8 *)a + 0x3C) < 40.0f) {
                x = 110.0f;
                y = 500.0f;
                pos[0] = x;
            }
            break;
        case 0x25:
        case 0x2E:
            y = 70.0f;
            pos[0] = 90.0f;
            x = pos[0];
            break;
        case 0x36:
            y = 257.0f;
            pos[0] = 90.0f;
            x = pos[0];
            break;
        case 0x9A:
            y = 60.0f;
            x = 45.0f;
            flag = 0;
            pos[0] = x;
            break;
        case 0xAC:
            x = 30.0f;
            y = 90.0f;
            flag = 0;
            pos[0] = x;
            break;
        case 0x89:
        case 0xBA:
            y = 60.0f;
            x = 30.0f;
            flag = 0;
            pos[0] = x;
            break;
        case 0x53:
            if (multiplayerActive != 0) {
                x = 150.0f;
                y = 300.0f;
                pos[0] = x;
            } else {
                y = 250.0f;
                pos[0] = 90.0f;
                x = pos[0];
            }
            break;
        default:
            y = (f32)*(s16 *)((u8 *)a + 0xE6) + (f32)*(s16 *)((u8 *)a + 0xE6);
            x = (f32)*(s16 *)((u8 *)a + 0xE4);
            flag = 0;
            pos[0] = x;
            break;
        }
        if (*((u8 *)a + 0x13C) >= 0x65 && D_800B85A4[*((u8 *)a + 0x13C) * 0x32C] == 0x13) {
            x += 120.0f * *(f32 *)((u8 *)a + 0x14C);
            y += 100.0f * *(f32 *)((u8 *)a + 0x150);
        }
        pos[1] = y;
        if (flag != 0) {
            y *= *(f32 *)((u8 *)a + 0x150);
            pos[1] = y;
            x *= *(f32 *)((u8 *)a + 0x14C);
            pos[0] *= *(f32 *)((u8 *)a + 0x14C);
        } else {
            // FAKE: two dead loops: uopt keeps them (and their calls) through colouring, then folds the
            // pre-test to `ldc 0; fjp` and ugen deletes them. Target: non-leaf without jal, a1-a3 homed,
            // x callee-saved f20 (needs >= 3 calls in a loop), `b` to the join, frame 0xA0.
            for (i = dbg; i != 0; i--) {
                func_1507C370();
            }
            r = dbg;
            while (r != 0) {
                func_1507C370();
                func_1507C370();
                func_1507C370();
                r = dbg;
            }
        }
    }
    if (out1 != 0) {
        *out1 = (s16)pos[1];
    }
    if (out2 != 0) {
        *out2 = (s16)pos[0];
    }
    if (out3 != 0) {
        *out3 = (s16)x;
    }
}
