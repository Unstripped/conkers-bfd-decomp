#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_6D800.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_dispatcher_callback_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - gfxValidateDisplayList
 * - func_15040A78
 * - func_15040CC8
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

extern s32 D_800848B0[];
extern void (*D_800844B0[])(void *);
extern s32 D_800C6860[];
extern u8 D_800C68A0;
extern u8 D_800C68A1;
void gfxValidateDisplayList(u32 *, u32, u32 *);

void func_15040350(s32 displayList, s32 end) {
    s32 i;

    D_800C68A0 = D_800848B0[0] = 0;
    D_800C68A1 = 0;
    for (i = 0; i < 16; i++) {
        D_800C6860[i] = -1;
    }
    D_800C6860[0] = 0;
    gfxValidateDisplayList((u32 *)displayList, end, NULL);
}
extern s32 activityCode;
extern u8 drawBufferIndex;
void func_10007DA0(void);
void func_150AD770(void);
void func_15040CC8(s32);
s32 func_15040754(u32 *);
s32 func_1504082C(u32 *);
s32 func_150408CC(s32 *);

/* Walks an F3DEX2 display list (to G_ENDDL, or up to `end` when it is non-zero), checking it. */
void gfxValidateDisplayList(u32 *displayList, u32 end, u32 *parent) {
    s32 needsPipeSync;
    u32 *cmd;
    u32 addr;
    s32 error;

    error = 0;
    cmd = displayList;
    while ((end == 0 && *(s8 *)cmd != (s8)0xDF) || (end > 0 && (u32)cmd < end)) {
        needsPipeSync = 0;
        switch (*(s8 *)cmd) {
        case (s8)0xDE: /* G_DL */
            { // FAKE: scope closes mid-case: an .endb after the case's final `b` is an as1 fall-through predecessor of the next case label and flips the loop-bottom bnezl; scoping `seg` keeps it out of the frame
                u32 seg;

                addr = cmd[1];
                error = func_150408CC((s32 *)cmd);
                seg = (addr >> 24) & 0xF;
                addr &= 0xFFFFFF;
                addr += D_800C6860[seg];
                addr |= 0x80000000;
                if (++D_800C68A1 == 20) {
                    func_15040CC8((s32)cmd);
                    activityCode = 0xC00005B;
                    func_150AD770();
                }
            }
            if (addr > 0x80000000 && addr < 0xA0000000 && !(addr & 7)) {
                gfxValidateDisplayList((u32 *)addr, 0, cmd);
            } else {
                func_15040CC8((s32)cmd);
                activityCode = 0xC00005B;
                func_150AD770();
                drawBufferIndex = 1 - drawBufferIndex;
                func_10007DA0();
                drawBufferIndex = 1 - drawBufferIndex;
            }
            if (D_800C68A1 > 0) {
                D_800C68A1--;
            } else {
                activityCode = 0xC00005B;
                func_150AD770();
                drawBufferIndex = 1 - drawBufferIndex;
                func_10007DA0();
                drawBufferIndex = 1 - drawBufferIndex;
            }
            break;
        case (s8)0xE7: /* G_RDPPIPESYNC */
            D_800C68A0 = 0;
            break;
        case (s8)0xE4: /* G_TEXRECT */
        case (s8)0xE5: /* G_TEXRECTFLIP */
        case (s8)0xF6: /* G_FILLRECT */
        case 0x06:     /* G_TRI2 */
        case 0x07:     /* G_QUAD */
        case 0x10:
        case 0x11:
        case 0x12:
        case 0x13:
        case 0x14:
        case 0x15:
        case 0x16:
        case 0x17:
        case 0x18:
        case 0x19:
        case 0x1A:
        case 0x1B:
        case 0x1C:
        case 0x1D:
        case 0x1E:
        case 0x1F:
            D_800C68A0 = 1;
            break;
        case 0x05: /* G_TRI1 */
            error = func_1504082C(cmd);
            D_800C68A0 = 1;
            break;
        case 0x01: /* G_VTX */
            error = func_15040754(cmd);
            break;
        case (s8)0xFD: /* G_SETTIMG */
            D_800848B0[0] = cmd[1];
            break;
        case (s8)0xFF: /* G_SETCIMG */
            needsPipeSync = 1;
            break;
        case (s8)0xE2: /* G_SETOTHERMODE_L */
        case (s8)0xE3: /* G_SETOTHERMODE_H */
        case (s8)0xEC: /* G_SETCONVERT */
        case (s8)0xED: /* G_SETSCISSOR */
        case (s8)0xEE: /* G_SETPRIMDEPTH */
        case (s8)0xF7: /* G_SETFILLCOLOR */
        case (s8)0xF8: /* G_SETFOGCOLOR */
        case (s8)0xF9: /* G_SETBLENDCOLOR */
        case (s8)0xFB: /* G_SETENVCOLOR */
        case (s8)0xFC: /* G_SETCOMBINE */
        case (s8)0xFE: /* G_SETZIMG */
            needsPipeSync = 1;
            break;
        case (s8)0xEA: /* G_SETKEYGB */
        case (s8)0xEB: /* G_SETKEYR */
            needsPipeSync = 1;
            break;
        case (s8)0xDB: /* G_MOVEWORD */
            {
                u8 index = cmd[0] >> 16;
                s32 offset = cmd[0] & 0xFFFF;
                u32 data = cmd[1];

                if (index == 6) { /* G_MW_SEGMENT */
                    D_800C6860[offset / 4] = data;
                }
            }
            break;
        case (s8)0xD3:
        case (s8)0xD4:
        case (s8)0xD5:
        case (s8)0xD6:
        case (s8)0xD7:
        case (s8)0xD8:
        case (s8)0xD9:
        case (s8)0xDA:
        case (s8)0xDC:
        case (s8)0xDD:
        case (s8)0xDF:
        case (s8)0xE0:
        case (s8)0xE1:
        case (s8)0xE6:
        case (s8)0xE8:
        case (s8)0xE9:
        case (s8)0xEF:
        case (s8)0xF0:
        case (s8)0xF1:
        case (s8)0xF2:
        case (s8)0xF3:
        case (s8)0xF4:
        case (s8)0xF5:
        case (s8)0xFA:
        case 0x00:
        case 0x02:
        case 0x03:
        case 0x04:
        case 0x08:
            break;
        default:
            activityCode = 0xC00005B;
            func_150AD770();
            break;
        }
        if (needsPipeSync && D_800C68A0) {
            func_15040CC8((s32)cmd);
            D_800C68A0 = 0;
            activityCode = 0xC00005B;
            func_150AD770();
            drawBufferIndex = 1 - drawBufferIndex;
            func_10007DA0();
            drawBufferIndex = 1 - drawBufferIndex;
        }
        if (error) {
            error = 0;
            func_15040CC8((s32)cmd);
            activityCode = 0xC00005B;
            func_150AD770();
            drawBufferIndex = 1 - drawBufferIndex;
            func_10007DA0();
            drawBufferIndex = 1 - drawBufferIndex;
        }
        cmd += 2;
    }
}

s32 func_1504072C(s32 address) {
    if (address & 7) {
        return 1;
    }
    return 0;
}
void func_15040748(s32 unused) {

}
s32 func_15040754(u32 *cmd) {
    s32 a = (cmd[0] >> 1) & 0x7F;
    s32 b = (cmd[0] >> 12) & 0xFF;
    a -= b;
    if (a < 0) {
        return 1;
    }
    return func_1504072C(cmd[1]);
}
void func_150407A0(void) {

}
void func_150407A8(s32 unused) {
}
void func_150407B4(s32 unused) {
}
void func_150407C0(s32 unused) {
}
void func_150407CC(s32 unused) {
}
void func_150407D8(s32 unused) {
}
void func_150407E4(s32 unused) {
}
void func_150407F0(s32 unused) {
}
void func_150407FC(s32 unused) {
}
void func_15040808(s32 unused) {
}
void func_15040814(s32 unused) {
}
void func_15040820(s32 unused) {
}
s32 func_1504082C(u32 *cmd) {
    u32 hi = (*cmd >> 16) & 0xFF;
    u32 mid = (*cmd >> 8) & 0xFF;
    u32 lo = *cmd & 0xFF;

    if ((hi & 1) || (mid & 1) || (lo & 1)) {
        return 1;
    }
    return 0;
}
void func_1504086C(s32 unused) {
}
void func_15040878(s32 unused) {
}
void func_15040884(s32 unused) {
}
void func_15040890(s32 unused) {
}
void func_1504089C(s32 unused) {
}
void func_150408A8(s32 unused) {
}
void func_150408B4(s32 unused) {
}
void func_150408C0(s32 unused) {
}
s32 func_150408CC(s32 *cmd) {
    return func_1504072C(cmd[1]);
}
void func_150408F0(s32 unused) {
}
void func_150408FC(s32 unused) {

}
void func_15040908(s32 unused) {

}
void func_15040914(s32 unused) {

}
void func_15040920(s32 unused) {

}
void func_1504092C(s32 unused) {

}
void func_15040938(s32 unused) {

}
void func_15040944(s32 unused) {

}
void func_15040950(s32 unused) {

}
void func_1504095C(s32 unused) {

}
void func_15040968(s32 unused) {

}
void func_15040974(s32 unused) {

}
void func_15040980(s32 unused) {

}
void func_1504098C(s32 unused) {

}
void func_15040998(s32 unused) {

}
void func_150409A4(s32 unused) {

}
void func_150409B0(s32 unused) {

}
void func_150409BC(s32 unused) {

}
void func_150409C8(s32 unused) {

}
void func_150409D4(s32 unused) {

}
void func_150409E0(s32 unused) {

}
void func_150409EC(s32 unused) {

}
void func_150409F8(s32 unused) {

}
void func_15040A04(s32 unused) {

}
void func_15040A10(s32 unused) {

}
void func_15040A1C(s32 unused) {

}
void func_15040A28(s32 unused) {

}
void func_15040A34(s32 unused) {

}
void func_15040A40(s32 unused) {

}
void func_15040A4C(void) {

}
void func_15040A54(s32 unused) {

}
void func_15040A60(s32 unused) {

}
void func_15040A6C(s32 unused) {

}
typedef struct {
    u32 word0;
    u32 word1;
} Game6D800Command;

#if 0 /* CONKER_DEFERRED_CANDIDATE func_15040A78 CURRENT (5288) */
void func_15040A78(u32 arg0, u32 arg1, u32 arg2) {
    u32 stack[20];
    u8 active;
    s32 depth;
    s32 *segment;
    u32 current;
    u8 opcode;
    u32 address;
    u32 word;
    s32 offset;
    s32 count;
    s32 index;

    depth = 0;
    for (segment = D_800C6860; segment != D_800C6860 + 16; segment++) {
        *segment = -1;
    }
    D_800C6860[0] = 0;
    active = 0;
    current = arg0;
    if (arg2 >= current) {
        do {
            if (current == arg1) {
                active = 1;
            }
            opcode = *(u8 *)current;
            if (active) {
                D_800844B0[opcode]((void *)current);
            }
            if (current == arg2) {
                active = 0;
            }
            switch (opcode) {
            case 0xDF:
                depth--;
                current = stack[depth];
                break;
            case 0xDE:
                stack[depth] = current + 8;
                address = ((Game6D800Command *)current)->word1;
                depth++;
                current += 8;
                if (D_800C6860[(address >> 24) & 0xF] != -1) {
                    current = ((address & 0xFFFFFF) + D_800C6860[(address >> 24) & 0xF]) | 0x80000000;
                } else {
                    depth--;
                }
                break;
            case 0xDB:
                word = ((Game6D800Command *)current)->word0;
                address = ((Game6D800Command *)current)->word1;
                offset = word & 0xFFFF;
                if (((word >> 16) & 0xFF) == 6) {
                    D_800C6860[offset >> 2] = address;
                }
                current += 8;
                break;
            case 1:
                if (active) {
                    word = ((Game6D800Command *)current)->word0;
                    count = (word >> 12) & 0xFF;
                    index = 0;
                    if (count > 0) {
                        do {
                            index++;
                        } while (index != count);
                    }
                }
                current += 8;
                break;
            case 0xDA:
                current += 8;
                break;
            case 0xDC:
                current += 8;
                break;
            default:
                current += 8;
                break;
            }
        } while (arg2 >= current || depth > 0);
    }
}
#endif /* CONKER_DEFERRED_CANDIDATE func_15040A78 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_6D800/func_15040A78.s")

#if 0 /* CONKER_DEFERRED_CANDIDATE func_15040CC8 CURRENT (1908) */
void func_15040CC8(s32 arg0) {
    s32 var_s0;
    u8 *var_s0_2;

    var_s0 = 0;
    do {
        var_s0 += 1;
    } while (var_s0 < 0x10);
    var_s0_2 = (u8 *)arg0 - 0xA0;
    do {
        D_800844B0[*var_s0_2](var_s0_2);
        var_s0_2 += 8;
    } while (var_s0_2 != (u8 *)arg0 - 0x50);
    if (D_800848B0[0] != 0) {
        func_1500390C(D_800848B0[0]);
    }
}
#endif /* CONKER_DEFERRED_CANDIDATE func_15040CC8 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_6D800/func_15040CC8.s")
void func_15040D60(s32 unused) {

}
void func_15040D6C(s32 unused) {

}
void func_15040D78(s32 unused) {

}
