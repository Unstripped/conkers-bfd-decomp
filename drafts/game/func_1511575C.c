// func_1511575C (src/game/game_142A70.c): stage 1: full=387 text=387 reloc=0 shape=265 (438 vs 495 lines); first pass = m2c output made compilable (raw offset views, callee prototypes func_10010E78 11-arg s32 / func_10010F88 10-arg s32 / func_100111C8(u16) as other game files declare them; extern D_800A2F98/D_800A2F9C). Shape: 0x3C = per-axis s8 offsets (<<6) + u8 speed (>>16), 0x7C/0x80 packed start xy / z|s8 state<<16|u8 alpha<<24, 0x84 = sound handle<<16 | sound id; fade-in/out of x/y/z with (u32)(255.0f/(f32)speed) unsigned conversions and start/stop sound calls; target keeps many shorts in stack homes across the calls and colours $ra as a value register. Not yet restructured from m2c temps.
s32 func_10010E78(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 func_10010F88(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
void func_100111C8(u16);
extern f32 D_800A2F98;
extern f32 D_800A2F9C;

void func_1511575C(void *arg0) {
    u8 sp97;
    s16 sp94;
    s16 sp8A;
    s16 sp88;
    s32 sp84;
    s32 sp80;
    s32 sp7C;
    s16 sp7A;
    s16 sp78;
    s16 sp76;
    s16 sp72;
    s32 sp68;
    u16 sp62;
    f32 sp5C;
    f32 sp58;
    f32 sp54;
    f32 sp50;
    s32 sp4C;
    f32 sp48;
    f32 sp44;
    f32 temp_fv0;
    f32 temp_fv0_2;
    s16 temp_a1;
    s16 temp_a2;
    s16 temp_t9_2;
    s32 temp_a0;
    s32 temp_t0;
    s32 temp_t1;
    s32 temp_t2;
    s32 temp_t4;
    s32 temp_t7;
    s32 temp_t9;
    s32 temp_v0;
    s32 temp_v1;
    s32 var_a3;
    s32 var_s1;
    s32 var_t3;
    s32 var_v1;
    s8 var_t5;

    temp_v0 = *(s32 *)((u8 *)arg0 + 0x3C);
    var_a3 = 0;
    sp97 = (u8) (temp_v0 >> 0x10);
    sp94 = (s8) temp_v0 << 6;
    temp_v1 = *(s32 *)((u8 *)arg0 + 0x84);
    sp62 = (u16) temp_v1;
    temp_t0 = *(s16 *)((u8 *)arg0 + 0x10);
    sp84 = (s32) temp_t0;
    temp_t1 = *(s16 *)((u8 *)arg0 + 0x12);
    temp_a1 = (s8) (temp_v0 >> 0x18) << 6;
    sp80 = (s32) temp_t1;
    temp_t2 = *(s16 *)((u8 *)arg0 + 0x14);
    sp7C = (s32) temp_t2;
    temp_a2 = (s8) (temp_v0 >> 8) << 6;
    var_s1 = (temp_v1 >> 0x10) & 0xFFFF;
    if ((*(u8 *)((u8 *)arg0 + 0x4F) & 4) == 4) {
        var_a3 = 1;
    }
    var_v1 = *(s32 *)((u8 *)arg0 + 0x7C);
    if (var_v1 == 0) {
        var_v1 = (temp_t0 << 0x10) | (temp_t1 & 0xFFFF);
        *(s32 *)((u8 *)arg0 + 0x7C) = var_v1;
        *(s32 *)((u8 *)arg0 + 0x80) = (s32) (temp_t2 & 0xFFFF);
    }
    temp_t9 = *(s32 *)((u8 *)arg0 + 0x80);
    temp_t4 = var_v1 >> 0x10;
    var_t5 = (s8) (temp_t9 >> 0x10);
    var_t3 = (temp_t9 >> 0x18) & 0xFF;
    sp8A = var_v1 + temp_a1;
    sp88 = temp_t9 + temp_a2;
    sp76 = (s16) temp_t9;
    if (var_t5 == 0) {
        if (((s16) temp_t4 == temp_t0) && ((s16) var_v1 == temp_t1) && (sp76 == temp_t2)) {
            if (var_a3 != 0) {
                var_t5 = 0x64;
            }
        } else {
            var_t3 -= (u32) (255.0f / (f32) sp97) & 0xFF;
            if (var_t3 <= 0) {
                var_t3 = 0;
                var_t5 = -0x64;
                if (var_s1 != 0) {
                    sp78 = (s16) var_v1;
                    sp68 = 0;
                    sp7A = (s16) temp_t4;
                    sp72 = -0x64;
                    func_100111C8(var_s1 & 0xFFFF);
                    var_s1 = 0;
                    func_10010F88(0x83, 0x5000, 0, 0, 0, (s32) *(s16 *)((u8 *)arg0 + 0x10), (s32) *(s16 *)((u8 *)arg0 + 0x12), (s32) *(s16 *)((u8 *)arg0 + 0x14), 0xC8, 0x3E8);
                    var_t3 = sp68;
                    var_t5 = -0x64;
                }
            } else if ((sp62 != 0) && (var_s1 == 0)) {
                sp78 = (s16) var_v1;
                sp68 = var_t3;
                sp7A = (s16) temp_t4;
                sp72 = (s16) var_t5;
                var_s1 = func_10010E78(var_s1 & 0xFFFF, sp62, 0x7FFF, 0, 0, 0, (s32) temp_t0, (s32) temp_t1, (s32) temp_t2, 0xC8, 0x3E8) & 0xFFFF;
            }
            temp_fv0 = (f32) var_t3 * D_800A2F98;
            *(s16 *)((u8 *)arg0 + 0x10) = (s16) (s32) ((f32) (s16) temp_t4 + ((f32) ((s16) ((s16) temp_t4 + sp94) - (s16) temp_t4) * temp_fv0));
            *(s16 *)((u8 *)arg0 + 0x12) = (s16) (s32) ((f32) (s16) var_v1 + ((f32) (sp8A - (s16) var_v1) * temp_fv0));
            *(s16 *)((u8 *)arg0 + 0x14) = (s16) (s32) ((f32) sp76 + ((f32) (sp88 - sp76) * temp_fv0));
        }
    }
    sp4C = (s32) sp62;
    if (var_t5 > 0) {
        sp5C = (f32) (s16) temp_t4;
        sp58 = (f32) (s16) var_v1;
        sp54 = (f32) (sp8A - (s16) var_v1);
        temp_t9_2 = var_t5 - 1;
        var_t5 = (s8) temp_t9_2;
        sp50 = (f32) sp76;
        sp48 = (f32) (sp88 - sp76);
        sp44 = (f32) ((s16) ((s16) temp_t4 + sp94) - (s16) temp_t4);
        if (var_t3 < 0xFF) {
            var_t5 = 0x64;
            var_t3 += (u32) (255.0f / (f32) sp97) & 0xFF;
            if ((sp62 != 0) && (var_s1 == 0)) {
                sp72 = 0x64;
                sp68 = var_t3;
                var_t5 = 0x64;
                var_s1 = func_10010E78(var_s1 & 0xFFFF, (u16) sp4C, 0x7FFF, 0, 0, 0, (s32) *(s16 *)((u8 *)arg0 + 0x10), (s32) *(s16 *)((u8 *)arg0 + 0x12), (s32) *(s16 *)((u8 *)arg0 + 0x14), 0xC8, 0x3E8) & 0xFFFF;
            }
            if (var_t3 >= 0x100) {
                var_t3 = 0xFF;
            }
        } else {
            var_t3 = 0xFF;
            if (var_s1 != 0) {
                temp_a0 = var_s1 & 0xFFFF;
                var_s1 = 0;
                sp68 = 0xFF;
                sp72 = temp_t9_2;
                func_100111C8(temp_a0);
                func_10010F88(0x83, 0x5000, 0, 0, 0, (s32) *(s16 *)((u8 *)arg0 + 0x10), (s32) *(s16 *)((u8 *)arg0 + 0x12), (s32) *(s16 *)((u8 *)arg0 + 0x14), 0xC8, 0x3E8);
                var_t3 = 0xFF;
                var_t5 = (s8) sp72;
            }
        }
        temp_fv0_2 = (f32) var_t3 * D_800A2F9C;
        *(s16 *)((u8 *)arg0 + 0x10) = (s16) (s32) (sp5C + (sp44 * temp_fv0_2));
        *(s16 *)((u8 *)arg0 + 0x12) = (s16) (s32) (sp58 + (sp54 * temp_fv0_2));
        *(s16 *)((u8 *)arg0 + 0x14) = (s16) (s32) (sp50 + (sp48 * temp_fv0_2));
    }
    if (var_t5 < 0) {
        var_t5 = (s8) (s16) (var_t5 + 1);
    }
    temp_t7 = *(s32 *)((u8 *)arg0 + 0x80) & 0xFFFF;
    *(s32 *)((u8 *)arg0 + 0x80) = temp_t7;
    *(s32 *)((u8 *)arg0 + 0x80) = (s32) (temp_t7 | ((var_t5 & 0xFF) << 0x10) | (var_t3 << 0x18));
    *(s16 *)((u8 *)arg0 + 0x5A) = (s16) (*(s16 *)((u8 *)arg0 + 0x10) - sp84);
    *(s16 *)((u8 *)arg0 + 0x5C) = (s16) (*(s16 *)((u8 *)arg0 + 0x12) - sp80);
    *(s16 *)((u8 *)arg0 + 0x5E) = (s16) (*(s16 *)((u8 *)arg0 + 0x14) - sp7C);
    *(s32 *)((u8 *)arg0 + 0x84) = (s32) ((var_s1 << 0x10) | sp4C);
}
