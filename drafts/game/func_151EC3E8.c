// func_151EC3E8 (src/game/game_215960.c): stage 3: full=90 text=78 reloc=7 shape=44 (184 vs 176 lines; frame 0x28 vs 0x30). Rewritten from asm with explicit 0xDE command block, gDPSetEnvColor/gDPSetOtherMode (F3D gbi: gSPDisplayList emits 0x06, keep explicit 0xDE). Remaining: target keeps the cursor (arg0) in s0 from entry (move s0,a0; s0 saved, frame 0x30) and the constant 1 in a2; ours keeps cursor in a0 (no s0) and 1 in a3 (Q0407: param needs adjsave above threshold for s0; try a cursor local copied at top / reference order). Option lookup must fold to D_800BE3F8 + sel*16 - 0x28 (lw -0x28 / lbu -0x24): the draft's [selection - 3] view emits addiu -3; use (Game215960MenuOption *)(D_800BE3F8 + selection * 0x10 - 0x28) as in the old candidate. Old candidate CURRENT 3247.
typedef struct {
    s32 value;
    u8 id;
    u8 pad05[0xB];
} Game215960MenuOption;

extern s8 D_8008FEF8;
extern s32 D_80090060;
extern s32 D_800900BC[];
extern u8 D_800900D4;
extern u8 D_800BE3F8[];
extern s32 frameTicks;
extern u8 D_800C35EA;
extern u8 D_800E0A95;
void *func_151EC648(void *);
void *func_151EE184(void *);
Game215960Command *func_151EEBE8(Game215960Command *, s32);

Game215960Command *func_151EC3E8(Game215960Command *arg0) {
    s32 fade;
    s32 mode;
    s32 selection;
    s32 alpha;
    Game215960MenuOption *option;

    if (D_800C35EA == 1) {
        D_800900D4 = 0;
        return arg0;
    }
    fade = D_800900D4 + frameTicks * 4;
    if (fade >= 0x100) {
        fade = 0xFF;
    }
    D_800900D4 = fade;
    { Game215960Command *command = arg0++; command->w0 = 0xDE000000; command->w1 = (u32)D_80090028; }
    mode = D_8008FDD4->mode;
    if (mode == 1) {
        return func_151EC648(arg0);
    }
    if (mode == 0) {
        selection = D_8008FDD4->selection;
        if (selection == 1 && D_8008FEF8 != 0) {
            arg0 = func_151EE184(arg0);
        } else {
            alpha = (D_8008FDD4->amount - 0.5f) * 512.0f;
            if (alpha < 0) {
                alpha = -alpha;
            }
            if (alpha >= 0x100) {
                alpha = 0xFF;
            }
            if (D_800900D4 < alpha) {
                alpha = D_800900D4;
            }
            if (selection == 1) {
                alpha = (D_800E0A95 * alpha) >> 8;
                if (alpha >= 0xFE) {
                    alpha = 0xFF;
                }
            }
            gDPSetEnvColor(arg0++, 0xFF, 0xFF, 0xFF, alpha);
            gDPSetOtherMode(arg0++, 0x2C3F, 0x504244);
            D_80090060 = D_800900BC[D_8008FDD4->selection];
            arg0 = func_151ED430(arg0, &D_80090060, 0x94, 0x1E, 3, 1, 1.0f, 0);
        }
        if (D_8008FDD4->transition >= 0.5f) {
            selection = D_8008FDD4->selection;
            if (selection >= 3) {
                option = &((Game215960MenuOption *)(D_800BE3F8 + 8))[selection - 3];
                if (option->value != -1) {
                    arg0 = func_151EEBE8(arg0, option->id);
                }
            }
        }
    }
    return arg0;
}
