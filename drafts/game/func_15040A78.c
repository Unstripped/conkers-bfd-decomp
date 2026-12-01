// func_15040A78 (src/game/game_6D800.c): stage 3: full=73 text=69 reloc=3 shape=35; frame 0xB0 vs 0xB8 (needs 2 more local words; target homes: active u8 0x62, depth 0x48, stack[] 0x64) and text 157 vs 160 lines: target colours the loop-invariant 0xFFFFFF/0x80000000 into t3/t4 (rematerialised at loop head + after jalr), ours gets -ve adjsave (uopt -l5: needreglod also at bb29/bb33 after the case-1 inner loop); -1 const takes a2 before active (adjsave 4.5 vs 3.7) -> active/-1 a2/t0 swapped; DE then-arm second D_800C6860[seg] address is lifted above beq in target (Q1981). Matched: switch shape, jtbl jtbl_80098A94_game (6 words, cases 0xDA-0xDF; ROM 0x15040C88,0x15040C04,0x15040C90,0x15040C98,0x15040BA8,0x15040B94), DB case (sibling-style block locals, offset>>2), DE case block-scoped addr/seg with break inside the scope (else-arm b delay slot). Tried: do-while/pointer init loop (W1/W2 worse), D1/D2 inner-loop diag unfinished
#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include "PR/gbi.h"
#include "PR/R4300.h"

extern void (*D_800844B0[])(void *);
extern s32 D_800C6860[];
typedef struct {
    u32 word0;
    u32 word1;
} Game6D800Command;

void func_15040A78(u32 start, u32 from, u32 to) {
    u32 stack[20];
    u8 opcode;
    u8 active;
    s32 i;
    u32 current;
    s32 count;
    s32 depth;

    depth = 0;
    for (i = 0; i < 16; i++) {
        D_800C6860[i] = -1;
    }
    D_800C6860[0] = 0;
    active = 0;
    current = start;
    while (current <= to || depth > 0) {
        if (current == from) {
            active = 1;
        }
        opcode = *(u8 *)current;
        if (active) {
            D_800844B0[opcode]((void *)current);
        }
        if (current == to) {
            active = 0;
        }
        switch (opcode) {
        case 0xDF:
            depth--;
            current = stack[depth];
            break;
        case 0xDE:
            {
                u32 addr;
                u32 seg;

                stack[depth] = current + 8;
                addr = ((u32 *)current)[1];
                depth++;
                current += 8;
                seg = (addr >> 24) & 0xF;
                if (D_800C6860[seg] != -1) {
                    addr &= 0xFFFFFF;
                    addr += D_800C6860[seg];
                    addr |= K0BASE;
                    current = addr;
                } else {
                    depth--;
                }
                break;
            }
        case 0xDB:
            {
                u8 index = ((u32 *)current)[0] >> 16;
                s32 offset = ((u32 *)current)[0] & 0xFFFF;
                u32 data = ((u32 *)current)[1];

                if (index == G_MW_SEGMENT) {
                    D_800C6860[offset >> 2] = data;
                }
            }
            current += 8;
            break;
        case 1:
            if (active) {
                count = (((Game6D800Command *)current)->word0 >> 12) & 0xFF;
                for (i = 0; i < count; i++) {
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
    }
}
