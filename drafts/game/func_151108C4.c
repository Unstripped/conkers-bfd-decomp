// func_151108C4 (src/game/game_13D350.c): stage 5: full=15 text=1 reloc=14 shape=14; switch(D_800BE9F0) jtbl_800A2E00 (0x42 entries, 0x108 bytes) + 6 own f32 literals D_800A2F08..2F1C (-1100,-1650,3495,4578,1218,1900); only diff: case 11 tail then-arm 'b CE8; li v1,0xA0' vs mine 'b CEC; li v0,0xA0' (r2 form: result=0x140; if(<2000){0xA0}else{0x140}; return result; tried break/return/goto/ternary forms: const-prop or likely-branch merge)
extern u8 D_800C35E8;

s32 func_151108C4(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4) {
    s32 result;
    s32 flag;

    switch (D_800BE9F0) {
    case 6:
    case 59:
        result = (s32)(arg1 * 40.0f / 1800.0f + 200.0f);
        break;
    case 20:
        result = (s32)(arg1 * 22.0f / 1800.0f + 113.0f);
        break;
    case 12:
        result = (s32)(arg1 * 90.0f / 1800.0f + 150.0f);
        break;
    case 0:
        if (arg1 < 1600.0f && 26.0f < arg3) {
            result = 0;
            break;
        }
        result = (s32)(arg1 * 51.0f / 1800.0f + 134.0f);
        break;
    case 7:
        if (arg2 < -1100.0f) {
            result = 0x140;
            break;
        }
        if (20.0f < arg3) {
            result = 0;
            break;
        }
        result = (s32)(arg1 * 54.0f / 1800.0f + 167.0f);
        break;
    case 65:
        result = 0x89;
        break;
    case 60:
        if (arg2 < -1650.0f || (3495.0f < arg0 && arg0 < 4578.0f && arg2 < 2960.0f)) {
            result = 0x140;
        } else {
            result = 0;
        }
        break;
    case 11:
        flag = 0;
        if (func_150A29C8(0, 0x18) == 1) {
            if (func_150A29C8(0, 0x2E) == 0) {
                if (0.0f < arg3) {
                    result = 0;
                } else {
                    flag = 1;
                }
            } else {
                result = 0;
            }
        } else {
            flag = 1;
        }
        if (flag != 0) {
            if (arg1 < 1218.0f) {
                result = 0x1E;
                break;
            }
            result = 0x140;
            if (arg1 < 2000.0f) {
                result = 0xA0;
            } else {
                result = 0x140;
            }
            return result;
        }
        break;
    case 19:
        if (D_800C35EA == 1 && (D_800C35E8 == 2 || D_800C35E8 == 1)) {
            result = 0x140;
            break;
        }
        if (arg1 < 1900.0f) {
            result = 0x10E;
        } else {
            result = 0x140;
        }
        break;
    case 28:
        result = (s32)(arg1 * 34.0f / 1800.0f + 130.0f);
        break;
    case 14:
        result = 0xA5;
        break;
    case 57:
        result = 0x54;
        break;
    case 45:
        result = (s32)(arg1 * 53.0f / 1800.0f + 139.0f);
        break;
    case 48:
        result = (s32)(arg1 * 53.0f / 1800.0f + 139.0f);
        break;
    default:
        result = 0x140;
        break;
    }
    return result;
}
