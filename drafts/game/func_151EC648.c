// func_151EC648 (src/game/game_215960.c): stage 4: full=492 text=447 reloc=42 shape=229; 681 vs 661 insns, frame 0xE0 vs 0x118 (target ~12 more block-local words); structure/branches match, prologue s3=a0 matches; remaining: D_800900F8 address hoisted into a reg (target re-lui per use), per-emission command locals frame words, extra spills (pulse/limit/a2 dir) vs target keeping s-regs; floats ABAEC..B00 are rodata literals (0.8f, 0.62831855f twice, 0.09817469f, 0.7853975f, 0.14285715f), gDPPipeSync/gDPSetEnvColor macros used
/* G21_C648 draft: needs the file decl at "void *func_151EC648(void *);" changed to "void *func_151EC648();" (param is Game215960Command *); rodata literals 0.8f,0.62831855f x2,0.09817469f,0.7853975f,0.14285715f own D_800ABAEC..B00 */
typedef struct {
    f32 f00;
    u8 pad04[4];
    f32 f08;
    f32 f0C;
    u8 pad10[0x1C];
    s8 b2C;
    u8 pad2D[0x13];
    s8 b40;
    s8 b41;
} G21C648Menu;

#define G21C648_MENU ((G21C648Menu *)D_8008FDD4)

extern s8 D_800900F8;
extern s32 D_800900D8[];
extern s32 D_800900FC[];
extern f32 D_8008FDE8;
extern s8 D_8008FE2C;
extern s8 D_8008FE40;
extern s8 D_8008FE44[];
extern s8 D_800E0B90[];
extern s32 D_800E0BA0[];
extern u8 D_800E0C88[];
extern s32 D_800BE9AC;
extern u8 D_800E0A94;
extern u8 D_88C[];
extern u8 D_87B[];
extern char D_800ABAC8[];
extern char D_800ABACC[];
extern char D_800ABAD0[];
f32 func_15047C00(f32);
f32 func_15047D60(f32);
void func_15060F28(s32, s32);
void func_151E7F60(s32, s32);
s32 func_151E24F0(s32 *);
extern s32 func_151EA15C(s32, s32, s16, s32);

void *func_151EC648(Game215960Command *arg0) {
    s32 alpha;
    s32 fade;
    s32 y;
    s32 w;
    s32 h;
    f32 scale;
    s32 prev;
    s32 next;
    s32 idx;
    s32 step;
    s32 pulse;
    s32 baseX;
    s32 limit;
    s32 count;
    s32 slot;
    s32 dir;
    s32 j;
    s32 sel;
    s32 value;
    s32 *entry;
    s32 *p;
    u8 *chan;
    s8 *slotTab;
    f32 t;
    s32 sp8C[3];
    s32 listIdx;

    alpha = (s32)((G21C648_MENU->f00 - 0.5f) * 512.0f);
    if (alpha < 0) alpha = -alpha;
    if (alpha >= 0x100) alpha = 0xFF;
    gDPPipeSync(arg0++);
    if (G21C648_MENU->f08 == 0.0f && G21C648_MENU->f0C == 0.0f) {
        D_800900F8 = G21C648_MENU->b2C;
    } else if (G21C648_MENU->b2C == 0 && G21C648_MENU->f0C < 0.0f) {
        D_800900F8 = 4;
    }
    if (G21C648_MENU->b2C == 0) {
        y = 0x6A;
        fade = 0xFF - (s32)(G21C648_MENU->f08 * 300.0f);
    } else {
        fade = alpha;
        if (D_800900F8 == 4) {
            t = 68.0f;
        } else {
            t = 76.0f;
        }
        y = 0x6A - (s32)(G21C648_MENU->f08 * t);
    }
    if (G21C648_MENU->b40 != 3) {
        if (fade > 0) {
            entry = &D_800900D8[D_800900F8];
            if (*entry != 0) {
                gDPSetEnvColor(arg0++, 0xFF, 0xFF, 0xFF, fade);
                w = 2;
                if (D_800900F8 == 4) {
                    scale = 0.8f;
                    h = 2;
                } else {
                    scale = 1.0f;
                    h = 1;
                    if (D_800900F8 != 0) w = 3;
                }
                D_80090060 = *entry;
                arg0 = func_151ED430(arg0, &D_80090060, 0x94, y, w, h, scale, 0);
            }
        }
        fade = 0xFF - (s32)(G21C648_MENU->f08 * 300.0f);
        if (fade > 0) {
            gDPPipeSync(arg0++);
            gDPSetEnvColor(arg0++, 0xFF, 0xFF, 0xFF, fade);
            D_80090060 = (s32)D_88C;
            arg0 = func_151ED430(arg0, &D_80090060, 0x94, 0x1E, 3, 1, 1.0f, 0);
        }
    }
    switch (G21C648_MENU->b40) {
    case 0:
        D_800E0C88[0] = 0;
        D_800E0C88[1] = 0xFF;
        D_800E0C88[2] = 0xFF;
        D_800E0C88[3] = 0xFF;
        if (G21C648_MENU->f08 >= 0.5f && G21C648_MENU->b2C == 4) {
            pulse = (D_800E0A94 * D_800E0A95) >> 8;
            if (pulse >= 0xFE) pulse = 0xFF;
            t = 0.62831855f + (0.62831855f + 0.62831855f * D_8008FDE8);
            idx = G21C648_MENU->b41 - 4;
            step = 1;
            prev = 0x7E - (s32)(func_15047C00(t) * 52.0f);
            if (idx < 0) idx += 5;
            do {
                t -= 0.62831855f;
                p = &D_800900FC[idx];
                next = 0x7E - (s32)(func_15047C00(t) * 52.0f);
                value = next - prev;
                if (prev < next) {
                    gDPPipeSync(arg0++);
                    gDPSetEnvColor(arg0++, 0xFF, 0xFF, 0xFF, pulse);
                    baseX = (value >> 1) + prev;
                    scale = (f32)value * 0.03125f;
                    D_80090060 = *p;
                    arg0 = func_151ED430(arg0, &D_80090060, 0x53, baseX, 2, 1, scale, -1);
                    if (D_8008FDE8 == 0.0f && step == 5 && D_8008FE2C == 0) {
                        sel = (D_800BE9AC * 2) & 0x7F;
                        if (sel >= 0x40) sel = 0x7F - sel;
                        value = (pulse * (sel * 3 + 0x3F)) >> 8;
                        if (value >= 0x100) value = 0xFF;
                        gDPSetEnvColor(arg0++, 0xFF, 0xFF, 0xFF, value);
                        D_80090060 = *p + 2;
                        arg0 = func_151ED430(arg0, &D_80090060, 0x53, baseX, 2, 1, scale, -1);
                    }
                }
                idx++;
                step++;
                if (idx >= 5) idx -= 5;
                prev = next;
            } while (step != 8);
        }
        break;
    case 4:
        slot = 0x28;
        pulse = (D_800E0A95 * (s32)((func_15047D60((f32)(D_800BE9AC & 0x3F) * 0.09817469f + 0.7853975f) + 1.0f) * 127.0f)) >> 8;
        if (G21C648_MENU->b2C == 7) {
            slot = 0x70;
            limit = 2;
        } else {
            limit = 4;
        }
        count = func_151E24F0(sp8C);
        if (count != 0) listIdx = 0;
        chan = D_800E0C88;
        idx = 0;
        if (limit > 0) {
            do {
                sel = -1;
                dir = 1;
                j = 0;
                if (D_8008FE40 > 0) {
                    do {
                        if (idx == D_8008FE44[j]) {
                            sel = j;
                            j = D_8008FE40;
                            dir = -1;
                        }
                        j++;
                    } while (j < D_8008FE40);
                }
                if (idx != 0 && D_800E0BA0[0] != 0) {
                    p = &D_800E0BA0[idx];
                    if (*chan != 0xFF) {
                        if (*p == 0 && sel != -1) {
                            func_151E7F60(idx, D_800E0B90[sel]);
                        }
                    } else if (*p != 0) {
                        func_15060F28(*p, 1);
                        *p = 0;
                    }
                }
                fade = *chan + dir * (frameTicks * 8);
                if (fade >= 0x100) {
                    fade = 0xFF;
                } else if (fade < 0) {
                    fade = 0;
                }
                *chan = fade;
                gDPPipeSync(arg0++);
                gDPSetEnvColor(arg0++, 0xFF, 0xFF, 0xFF, D_800E0A95);
                D_80090060 = (s32)(D_89C + 2);
                y = 0x8C - (s32)((f32)fade * 0.14285715f);
                arg0 = func_151ED430(arg0, &D_80090060, slot, y, 1, 1, 1.0f, 0);
                if (fade > 0) {
                    gDPPipeSync(arg0++);
                    gDPSetEnvColor(arg0++, 0xFF, 0xFF, 0xFF, pulse);
                    arg0 = func_151ED430(arg0, &D_80090060, slot, y, 1, 1, 1.0f, 1);
                }
                if (fade > 0) {
                    gDPPipeSync(arg0++);
                    fade = (D_800E0A95 * fade) >> 8;
                    if (fade >= 0xFE) fade = 0xFF;
                    gDPSetEnvColor(arg0++, 0xFF, 0xFF, 0xFF, fade);
                    D_80090060 = (s32)D_87B;
                    arg0 = func_151ED430(arg0, &D_80090060, slot, 0x82, 1, 1, 1.0f, 0);
                }
                func_1504332C(0xFF, 0xFF, 0xFF, D_800E0A95);
                next = idx + 1;
                func_15042D94(slot, 0x41, 0x80, (s32)D_800ABAC8, next);
                if (count != 0 && sel >= 0 && D_8008FE44[sel] >= 0) {
                    count--;
                    func_15042D94(slot, 0xA8, 0, (s32)D_800ABACC, 0x38);
                    func_15042D94(slot, 0xA2, 0x81, (s32)D_800ABAD0, sp8C[listIdx] + 1);
                    listIdx++;
                }
                idx = next;
                chan++;
                slot += 0x48;
            } while (next != limit);
        }
        break;
    case 3:
        arg0 = (Game215960Command *)func_151EA15C((s32)arg0, 0x6A, 0xFF, 0);
        break;
    }
    return arg0;
}
