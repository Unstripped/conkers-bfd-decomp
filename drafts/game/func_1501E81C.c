// func_1501E81C (src/game/game_49D30.c): stage 5 (parked NON_MATCHING in game_49D30): full=35 text=25 reloc=6 shape=22; frame 0x48 and 189 insns match. Left: (a) target keeps 0x25 in t0 via li hoisted before the beqz on D_800C35C2 and uses move a0,t0 in the mode==0x25 arm (ours li t0 inside the arm, li a0,0x25), D_800C35C2 in v1 not v0; (b) lw v1,0x2c(sp) reload right after the func_15169040 call and lbu/lw arg order for func_1501D258. u8 event[1] fixes the 0x40 slot. as1probe: swap of li/beq gives full=20.
void func_150235DC(s32);
void func_1501E81C(s32 arg0, s32 arg1) {
    Game49D30TransitionView *view;
    u8 event[1];
    s32 code;
    s32 previousMode;
    u8 mode;

    view = D_800DBFF0;
    if (D_800C35EA[arg1] != 0) {
        event[0] = (&D_800C35E8)[arg1];
        code = arg0 != 0 ? 0xF : 0x10;
        func_15169040((s32)event, (u8)code);
        D_800C35B8[arg1] = -0x64;
        D_800C35B0[arg1] = D_800C3C8E;
        func_1501D258(D_800BE9F0, (&D_800C35E8)[arg1]);
        D_800C35EA[arg1] = 0;
        D_800C3638 = 0;
        func_1501E73C(arg1);
        func_150233E4();
        D_800C3662 = 0;
        D_800C3683 = 0;
        func_150235DC(arg1);
        func_1501EA18(arg1);
        func_1501E540(arg1);
        D_800C3648 = 0.0f;
        D_800C364C = 0.0f;
        D_800C3650 = 0.0f;
        func_1510B32C(0, view->field19C, view->field1A0, 1.0f);
        if (D_800C35C2 != 0) {
            D_800C35EA[arg1] = 2;
            mode = D_800C35C3;
            if (mode == 0x25) {
                previousMode = D_800BE9F0;
                D_800BE9F0 = 0x25;
                mode = 0x25;
            }
            D_800C3671 = 0;
            func_1501D348(mode, D_800C35C2 - 1, arg1,
                         D_800C3C90, D_800C3C94);
            if (D_800C35C3 == 0x25) {
                D_800BE9F0 = previousMode;
            }
        } else {
            if (D_800C3C8B != 0) {
                func_1517EE40(0, 0, 0, 0x1E, 0, 0);
            }
            D_8008FD84 = 0;
            D_800C3670 = 0;
            D_800C3671 = 0;
        }
    }
}
