// func_1507C3E0 (src/game/game_A9820.c): stage 3: full=368 text=411 reloc=8 shape=93; control flow, 3 jtbl tables (one switch -> decision tree: tbl B4A0 0x75..0xBA 70 entries, B5B8 0x25..0x53 47 entries, B674 0..4 5 entries; D_8009B688 = 257.0f own literal) match; frame 0xA0 / insn count 305 vs 319 differ: target keeps x in fs0(f20) and y in f18 with constants 60.0/180.0 in f0/f2 (mine colours x,y f2/f0 first), reserves 17 unused words below f32 buf[13]@0x64, ra+fs0 saved; locals: f32 pos[2]@0x98 (out2=pos[0], out1=pos[1], out3=x register), f32 buf[13] store 0.0f at 0x64; 0x14C/0x150 loads not CSE'd in target
extern u8 D_800B85A4[];
extern u8 D_800BE616;

void func_1507C3E0(GameA9820Actor *a, s16 *out1, s16 *out2, s16 *out3) {
    f32 pos[2];
    f32 buf[13];
    f32 y;
    f32 x;
    s32 flag;
    s32 kind;
    GameA9820Nested *p;
    u8 *q;

    flag = 1;
    buf[0] = 0.0f;
    kind = *(s32 *)a;
    if (kind == 0) {
        x = 60.0f;
        pos[1] = 180.0f;
        pos[0] = x;
    } else if (kind == 0x2D) {
        q = *(u8 **)((u8 *)a + 0x318);
        pos[1] = *(f32 *)(q + 0x960);
        x = *(f32 *)(q + 0x95C);
        pos[0] = x;
    } else if (kind == 4) {
        pos[1] = (f32)*(s16 *)((u8 *)a + 0xE6) * 6.0f;
        x = (f32)*(s16 *)((u8 *)a + 0xE4) * 3.0f;
        pos[0] = x;
    } else if (kind == 0x2C) {
        x = 80.0f;
        pos[0] = x;
        pos[1] = 160.0f;
    } else if (*((u8 *)a + 5) == 5) {
        x = (f32)*(s16 *)((u8 *)a + 0xE4);
        y = (f32)*(s16 *)((u8 *)a + 0xE6);
        pos[0] = x;
        pos[1] = y + y;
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
                x = 90.0f;
                pos[0] = x;
            } else {
                x = 60.0f;
                y = 180.0f;
                pos[0] = x;
                if (p != 0) {
                    q = *(u8 **)((u8 *)a + 0x318);
                    if ((q != 0 && *(s16 *)(q + 0x73C) != 0) || *((u8 *)p + 0x197) != 0 || *((u8 *)p + 0x1B3) != 0) {
                        x = x + x;
                        pos[0] = x;
                    }
                    y = y + (f32)(u32) * (u16 *)((u8 *)p + 0x1A6);
                }
            }
            if (p != 0 && (*((u8 *)p + 0x4E) & 0xF) == 1 && *((u8 *)p + 0x4F) == 0 && *(f32 *)((u8 *)a + 0x3C) < 40.0f) {
                x = 140.0f;
                y = 500.0f;
                pos[0] = x;
            }
            break;
        case 0x25:
        case 0x2E:
            y = 70.0f;
            x = 90.0f;
            pos[0] = x;
            break;
        case 0x36:
            y = 257.0f;
            x = 90.0f;
            pos[0] = x;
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
            if (D_800BE616 == 0) {
                y = 250.0f;
                x = 90.0f;
                pos[0] = x;
            } else {
                x = 150.0f;
                y = 300.0f;
                pos[0] = x;
            }
            break;
        default:
            y = (f32)*(s16 *)((u8 *)a + 0xE6);
            x = (f32)*(s16 *)((u8 *)a + 0xE4);
            flag = 0;
            y = y + y;
            pos[0] = x;
            break;
        }
        if (*((u8 *)a + 0x13C) >= 0x65 && D_800B85A4[*((u8 *)a + 0x13C) * 0x32C] == 0x13) {
            x = x + 120.0f * *(f32 *)((u8 *)a + 0x14C);
            y = y + 100.0f * *(f32 *)((u8 *)a + 0x150);
        }
        pos[1] = y;
        if (flag != 0) {
            y = y * *(f32 *)((u8 *)a + 0x150);
            pos[0] = pos[0] * *(f32 *)((u8 *)a + 0x14C);
            x = x * *(f32 *)((u8 *)a + 0x14C);
            pos[1] = y;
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
