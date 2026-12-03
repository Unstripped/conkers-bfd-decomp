#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include "PR/gbi.h"
#include "PR/R4300.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_6D800.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_dispatcher_callback_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - gfxValidateDisplayList
 * - func_15040A78
 * - gfxDumpDisplayListContext
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

extern s32 displayListTextureImage[];
extern void (*displayListCommandDumpers[])(void *);
extern s32 displayListSegmentBases[];
extern u8 displayListDrawnSincePipeSync;
extern u8 displayListCallDepth;
void gfxValidateDisplayList(u32 *, u32, u32 *);

void gfxValidateDisplayListRoot(s32 displayList, s32 end) {
    s32 i;

    displayListDrawnSincePipeSync = displayListTextureImage[0] = 0;
    displayListCallDepth = 0;
    for (i = 0; i < 16; i++) {
        displayListSegmentBases[i] = -1;
    }
    displayListSegmentBases[0] = 0;
    gfxValidateDisplayList((u32 *)displayList, end, NULL);
}
extern s32 activityCode;
extern u8 drawBufferIndex;
void func_10007DA0(void);
void func_150AD770(void);
void gfxDumpDisplayListContext(s32);
s32 gfxCheckVertexLoad(u32 *);
s32 gfxCheckTriangle(u32 *);
s32 gfxCheckDisplayListCall(s32 *);

/* Walks an F3DEX2 display list (to G_ENDDL, or up to `end` when it is non-zero), checking it. */
void gfxValidateDisplayList(u32 *displayList, u32 end, u32 *parent) {
    s32 needsPipeSync;
    u32 *cmd;
    u32 addr;
    s32 error;

    error = 0;
    cmd = displayList;
    while ((end == 0 && *(s8 *)cmd != (s8)G_ENDDL) || (end > 0 && (u32)cmd < end)) {
        needsPipeSync = 0;
        switch (*(s8 *)cmd) {
        case (s8)G_DL:
            { // FAKE: scope closes mid-case: an .endb after the case's final `b` is an as1 fall-through predecessor of the next case label and flips the loop-bottom bnezl; scoping `seg` keeps it out of the frame
                u32 seg;

                addr = cmd[1];
                error = gfxCheckDisplayListCall((s32 *)cmd);
                seg = (addr >> 24) & 0xF;
                addr &= 0xFFFFFF;
                addr += displayListSegmentBases[seg];
                addr |= K0BASE;
                if (++displayListCallDepth == 20) {
                    gfxDumpDisplayListContext((s32)cmd);
                    activityCode = 0xC00005B;
                    func_150AD770();
                }
            }
            if (addr > K0BASE && addr < K1BASE && !(addr & 7)) {
                gfxValidateDisplayList((u32 *)addr, 0, cmd);
            } else {
                gfxDumpDisplayListContext((s32)cmd);
                activityCode = 0xC00005B;
                func_150AD770();
                drawBufferIndex = 1 - drawBufferIndex;
                func_10007DA0();
                drawBufferIndex = 1 - drawBufferIndex;
            }
            if (displayListCallDepth > 0) {
                displayListCallDepth--;
            } else {
                activityCode = 0xC00005B;
                func_150AD770();
                drawBufferIndex = 1 - drawBufferIndex;
                func_10007DA0();
                drawBufferIndex = 1 - drawBufferIndex;
            }
            break;
        case (s8)G_RDPPIPESYNC:
            displayListDrawnSincePipeSync = 0;
            break;
        case (s8)G_TEXRECT:
        case (s8)G_TEXRECTFLIP:
        case (s8)G_FILLRECT:
        case G_TRI2:
        case G_QUAD:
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
            displayListDrawnSincePipeSync = 1;
            break;
        case G_TRI1:
            error = gfxCheckTriangle(cmd);
            displayListDrawnSincePipeSync = 1;
            break;
        case G_VTX:
            error = gfxCheckVertexLoad(cmd);
            break;
        case (s8)G_SETTIMG:
            displayListTextureImage[0] = cmd[1];
            break;
        case (s8)G_SETCIMG:
            needsPipeSync = 1;
            break;
        case (s8)G_SETOTHERMODE_L:
        case (s8)G_SETOTHERMODE_H:
        case (s8)G_SETCONVERT:
        case (s8)G_SETSCISSOR:
        case (s8)G_SETPRIMDEPTH:
        case (s8)G_SETFILLCOLOR:
        case (s8)G_SETFOGCOLOR:
        case (s8)G_SETBLENDCOLOR:
        case (s8)G_SETENVCOLOR:
        case (s8)G_SETCOMBINE:
        case (s8)G_SETZIMG:
            needsPipeSync = 1;
            break;
        case (s8)G_SETKEYGB:
        case (s8)G_SETKEYR:
            needsPipeSync = 1;
            break;
        case (s8)G_MOVEWORD:
            {
                u8 index = cmd[0] >> 16;
                s32 offset = cmd[0] & 0xFFFF;
                u32 data = cmd[1];

                if (index == G_MW_SEGMENT) {
                    displayListSegmentBases[offset / 4] = data;
                }
            }
            break;
        case (s8)G_SPECIAL_3:
        case (s8)G_SPECIAL_2:
        case (s8)G_SPECIAL_1:
        case (s8)G_DMA_IO:
        case (s8)G_TEXTURE:
        case (s8)G_POPMTX:
        case (s8)G_GEOMETRYMODE:
        case (s8)G_MTX:
        case (s8)G_MOVEMEM:
        case (s8)G_LOAD_UCODE:
        case (s8)G_ENDDL:
        case (s8)G_SPNOOP:
        case (s8)G_RDPHALF_1:
        case (s8)G_RDPLOADSYNC:
        case (s8)G_RDPTILESYNC:
        case (s8)G_RDPFULLSYNC:
        case (s8)G_RDPSETOTHERMODE:
        case (s8)G_LOADTLUT:
        case (s8)G_RDPHALF_2:
        case (s8)G_SETTILESIZE:
        case (s8)G_LOADBLOCK:
        case (s8)G_LOADTILE:
        case (s8)G_SETTILE:
        case (s8)G_SETPRIMCOLOR:
        case G_NOOP:
        case G_MODIFYVTX:
        case G_CULLDL:
        case G_BRANCH_Z:
        case G_LINE3D:
            break;
        default:
            activityCode = 0xC00005B;
            func_150AD770();
            break;
        }
        if (needsPipeSync && displayListDrawnSincePipeSync) {
            gfxDumpDisplayListContext((s32)cmd);
            displayListDrawnSincePipeSync = 0;
            activityCode = 0xC00005B;
            func_150AD770();
            drawBufferIndex = 1 - drawBufferIndex;
            func_10007DA0();
            drawBufferIndex = 1 - drawBufferIndex;
        }
        if (error) {
            error = 0;
            gfxDumpDisplayListContext((s32)cmd);
            activityCode = 0xC00005B;
            func_150AD770();
            drawBufferIndex = 1 - drawBufferIndex;
            func_10007DA0();
            drawBufferIndex = 1 - drawBufferIndex;
        }
        cmd += 2;
    }
}

s32 isAddressMisaligned(s32 address) {
    if (address & 7) {
        return 1;
    }
    return 0;
}
void func_15040748(s32 unused) {

}
s32 gfxCheckVertexLoad(u32 *cmd) {
    s32 a = (cmd[0] >> 1) & 0x7F;
    s32 b = (cmd[0] >> 12) & 0xFF;
    a -= b;
    if (a < 0) {
        return 1;
    }
    return isAddressMisaligned(cmd[1]);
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
s32 gfxCheckTriangle(u32 *cmd) {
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
s32 gfxCheckDisplayListCall(s32 *cmd) {
    return isAddressMisaligned(cmd[1]);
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

void func_15040A78(u32 start, u32 from, u32 to) {
    s32 pad;
    u32 stack[20];
    u8 opcode;
    u8 active;
    s32 i;
    u32 current;
    s32 count;
    u32 addr;
    u32 seg;
    s32 depth;

    depth = 0;
    for (i = 0; i < 16; i++) displayListSegmentBases[i] = -1;
    displayListSegmentBases[0] = 0;
    active = 0;
    current = start;
    while (current <= to || depth > 0) {
        if (current == from) {
            active = 1;
        }
        opcode = *(u8 *)current;
        if (active) {
            displayListCommandDumpers[opcode]((void *)current);
        }
        if (current == to) {
            active = 0;
        }
        switch (opcode) {
        case G_ENDDL:
            depth--;
            current = stack[depth];
            break;
        case G_DL:
            stack[depth] = current + 8;
            addr = ((u32 *)current)[1];
            if (active) {} // FAKE: splits the push block: current+8 drops to 15 (a0) and active gains the in-loop reference that beats the -1 web for a2
            depth++;
            current += 8;
            seg = (addr >> 24) & 0xF;
            if (displayListSegmentBases[seg] != -1) {
                {
                    s32 *segment = &displayListSegmentBases[seg];

                    addr &= 0xFFFFFF;
                    addr += *segment;
                }
                if (current + 0xFFFFFF == K0BASE) {} // FAKE: second loop references of the 0xFFFFFF and K0BASE webs colour them t3/t4; the extra block drops addr below the segment index (v0)
                current = addr | K0BASE;
            } else {
                depth--;
            }
            break;
        case G_MOVEWORD:
            {
                u8 index = ((u32 *)current)[0] >> 16;
                s32 offset = ((u32 *)current)[0] & 0xFFFF;
                u32 data = ((u32 *)current)[1];

                if (index == G_MW_SEGMENT) {
                    displayListSegmentBases[offset >> 2] = data;
                }
            }
            current += 8;
            break;
        case G_VTX:
            if (active) {
                count = (((Game6D800Command *)current)->word0 >> 12) & 0xFF;
                for (i = 0; i < count; i++) {
                }
            }
            current += 8;
            break;
        case G_MTX:
            current += 8;
            break;
        case G_MOVEMEM:
            current += 8;
            break;
        default:
            current += 8;
            break;
        }
    }
}

void gfxDumpDisplayListContext(s32 arg0) {
    s32 i;

    for (i = 0; i < 16; i++) {
    }
    for (i = -20; i < 10; i++) {
        displayListCommandDumpers[*(u8 *)((i << 3) + arg0)]((void *)((i << 3) + arg0));
    }
    i = 0; // FAKE: later def of i keeps the slti loop exit (no LFTR to li/bne, Q0849)
    if (displayListTextureImage[0] != 0) {
        textureResourceFindByAddress(displayListTextureImage[0]);
    }
}
void func_15040D60(s32 unused) {

}
void func_15040D6C(s32 unused) {

}
void func_15040D78(s32 unused) {

}
