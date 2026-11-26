// func_151720C4 (src/game/game_19F150.c): stage 6: full=27 text=25 reloc=2 shape=5; whole fn matches except tN scratch-ring names in FA000100 colour word + 0xFC30B5FF arm; needs: switch w/ real jump table (table reloc .rodata vs jtbl_800A7000_game expected), else{sel2=0x40} arm (as1 delay fill), tex/idx/cur/mode/mode2 reuse, idx read before word load (ring), D_800D2C9C|0x2000|0xC00|0x80|0x30 spelling; tried s16 colours, term reorder
typedef struct R5BCmd {
    u32 w0;
    u32 w1;
} R5BCmd;

R5BCmd *func_15094F70(R5BCmd *, u8 *, s32, s32 *, s32, s32, s32, s32, s32);
R5BCmd *func_15142FBC(R5BCmd *, s32, s32, s32 *);
extern s32 D_800D2C9C;
extern u32 D_800DD1B4;
extern s32 D_800DD1B8;
extern s16 D_800DD1BC;
extern s16 D_800DD1C0;
extern s16 D_800DD1C2;
extern s16 D_800DD1C4;
extern s16 D_800DD1C6;

R5BCmd *func_151720C4(R5BCmd *arg0, Game19F150Object *arg1, s32 arg2) {
    s32 mode2;
    s32 r;
    s32 g;
    s32 b;
    s32 a;
    s32 cur;
    s32 sel;
    s32 sp98[7];
    u32 tex;
    s32 idx;
    s32 flag;
    u8 *entry;
    s32 sp84;
    s32 sp80;
    u32 word;

    flag = 1;
    if (arg1->field_50 >= 2) {
        entry = D_8008CA4C[arg1->field_58];
        idx = arg1->field_52 >> 8;
        word = *(u32 *)entry;
        tex = word;
        if (word >= 0x10000000) {
            tex = ((u32 *)word)[idx];
            idx = 0;
        }
        if (tex != D_800DD1B4 || idx != D_800DD1B8) {
            arg0 = func_15094F70(arg0, entry, arg1->field_52, sp98, 0, 0, 0, 2, 3);
            D_800DD1B4 = tex;
            D_800DD1B8 = idx;
        }
        cur = D_800DD1BC & 0xF;
        sel = D_800DD1BC & 0xF0;
        if (!((u8)arg1->field_59 & 1)) {
            idx = 1;
        } else {
            idx = 2;
        }
        if (entry[0xA] == 5) {
            idx += 2;
        }
        if (cur != idx) {
            cur = idx;
            if (flag != 0) {
                { R5BCmd *c = arg0++; c->w0 = 0xE7000000; c->w1 = 0; }
            }
            flag = 0;
            switch (idx) {
            case 1:
                sp84 = 0;
                sp80 = 0x504DD8;
                break;
            case 2:
                sp84 = 0;
                sp80 = 0x504B50;
                break;
            case 3:
                sp84 = 0x100000;
                sp80 = 0x0C184DD8;
                break;
            case 4:
                sp84 = 0x100000;
                sp80 = 0x0C184B50;
                break;
            }
            { R5BCmd *c = arg0++; c->w0 = 0xE2001E01; c->w1 = 0; }
            { R5BCmd *c = arg0++; c->w0 = 0xD9EEFFFF; c->w1 = 0; }
        }
        arg0 = func_15142FBC(arg0, sp84 | 0x80000 | D_800D2C9C | 0x2000 | 0xC00 | 0x80 | 0x30, sp80, &flag);
        if (!((u8)arg1->field_59 & 8)) {
            if (entry[0xA] == 0) {
                if (arg1->field_56 != 0) {
                    mode2 = 0x10;
                } else {
                    mode2 = 0x20;
                }
            } else if (entry[0xA] == 5) {
                if (arg1->field_56 != 0) {
                    mode2 = 0x60;
                } else {
                    mode2 = 0x50;
                }
            } else {
                mode2 = 0x30;
            }
        } else {
            mode2 = 0x40;
        }
        if (sel != mode2) {
            sel = mode2;
            if (flag != 0) {
                { R5BCmd *c = arg0++; c->w0 = 0xE7000000; c->w1 = 0; }
            }
            switch (mode2) {
            case 0x10:
                { R5BCmd *c = arg0++; c->w0 = 0xFC30B261; c->w1 = 0xFF67FFFF; }
                break;
            case 0x20:
                { R5BCmd *c = arg0++; c->w0 = 0xFCFFB3FF; c->w1 = 0xFF64FE7F; }
                break;
            case 0x30:
                { R5BCmd *c = arg0++; c->w0 = 0xFCFF97FF; c->w1 = 0xFF2DFEFF; }
                break;
            case 0x40:
                { R5BCmd *c = arg0++; c->w0 = 0xFCFFFFFF; c->w1 = 0xFFFCF279; }
                break;
            case 0x50:
                { R5BCmd *c = arg0++; c->w0 = 0xFCFFB5FF; c->w1 = 0xFFFCFE38; }
                break;
            case 0x60:
                { R5BCmd *c = arg0++; c->w0 = 0xFC30B5FF; c->w1 = 0xFFFFFE38; }
                break;
            }
        }
        D_800DD1BC = cur | sel;
        r = (arg1->field_56 >> 8) & 0xF8;
        g = (arg1->field_56 >> 3) & 0xF8;
        b = (arg1->field_56 << 2) & 0xF8;
        if (arg1->field_50 >= 0x1A) {
            a = 0xFF;
        } else {
            a = arg1->field_50 * 10;
        }
        if (r != D_800DD1C0 || g != D_800DD1C2 || b != D_800DD1C4 || a != D_800DD1C6) {
            D_800DD1C0 = r;
            D_800DD1C2 = g;
            D_800DD1C4 = b;
            D_800DD1C6 = a;
            if (flag != 0) {
                { R5BCmd *c = arg0++; c->w0 = 0xE7000000; c->w1 = 0; }
            }
            { R5BCmd *c = arg0++; c->w0 = 0xFA000100; c->w1 = (r << 24) | ((g & 0xFF) << 16) | ((b & 0xFF) << 8) | (a & 0xFF); }
        }
        { R5BCmd *c = arg0++; c->w1 = (u32)((u8 *)arg1 + 0x10); c->w0 = 0x01004008; }
        { R5BCmd *c = arg0++; c->w0 = 0x05000204; c->w1 = 0; }
        { R5BCmd *c = arg0++; c->w0 = 0x05000406; c->w1 = 0; }
    }
    return arg0;
}
