#include "types.h"

/*
 * Reviewed source unit: src/game/game_1A5440.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_isolated_selectors_and_calls.md
 *
 * TODO: Implement these source-unit functions:
 * - func_15177F90
 * - func_15178268
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct D2A4Packet {
    s32 f0;
    void *f4;
    s32 f8;
    s16 fC;
    s16 fE;
    s16 f10;
    s16 f12;
    s16 f14;
    s16 f16;
    s16 f18;
    s16 f1A;
    u8 f1C[3];
    u8 f1F;
    s16 f20;
    s16 f22;
    s16 f24;
    s16 f26;
    s16 f28;
    u8 f2A;
    u8 f2B;
    u8 f2C;
    u8 f2D;
    u8 f2E;
    u8 f2F;
    u8 f30[4];
    s16 f34;
    s16 f36;
} D2A4Packet;

typedef struct D2A4Child {
    u8 pad0[0x10];
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    u8 pad24[0xA];
    s16 f2E;
    s16 f30;
    s16 f32;
    u8 f34;
    u8 f35;
    u8 f36;
    u8 f37;
    u8 pad38[0x10];
    s8 f48;
} D2A4Child;

extern s32 D_8008CA64;
void *func_15167A68(); // PROTO: unprototyped in this unit: u8 arg8 is promoted (ucvt candidate, s7)
u32 func_150ADA20();
f32 func_15048A40(u8);
f32 func_150489B0(u8);
void func_10023A10(void *, void *, s32);

void func_15177F90(u8 arg0, s32 arg1, u8 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, u8 arg8, s32 arg9, s32 arg10) {
    D2A4Packet packet;
    D2A4Child *child;
    s32 i;
    s32 count;
    D2A4Child *child2;
    s32 angle;
    f32 sinv;
    f32 cosv;
    f32 dist;
    s32 x;
    s32 y;
    s32 z;

    child = func_15167A68(0x3A, 0, 0x38, 0, arg8, 1);
    if (child == NULL) {
        return;
    }
    if (arg10 == 0) {
        arg10 = 0x118;
    } else {
        arg10 = 0x8C;
    }
    if (arg1 != 0) {
        child->f10 = arg1;
        child->f14 = 0x80000000;
    } else {
        child->f10 = (arg3 << 16) | (arg4 & 0xFFFF);
        child->f14 = arg5 << 16;
    }
    child->f18 = arg3;
    child->f1C = arg4;
    child->f20 = arg5;
    child->f30 = 0;
    child->f32 = 0x320;
    child->f35 = arg0;
    child->f34 = arg2;
    child->f37 = arg9;
    child->f2E = 0;
    packet.f0 = D_8008CA64;
    packet.f4 = child;
    packet.f16 = 0;
    packet.f18 = 0;
    packet.f1A = 0;
    packet.f1F = 6;
    packet.f20 = 0;
    packet.f22 = 0;
    packet.f24 = arg10;
    packet.f26 = arg10;
    packet.f28 = arg7;
    packet.f2A = 0;
    packet.f2C = 0xFF;
    packet.f2D = 0xFF;
    packet.f2E = 0xFF;
    packet.f2F = 0xFF;
    packet.f34 = 0;
    count = arg0; // FAKE: dead store; ends the pre-test block so i = 0 sits in the preheader (shares s3 with arg2) and the hoisted ucvt(arg0) bound takes s4
    for (i = 0; i < arg0; i++) {
        angle = func_150ADA20() & 0xFF;
        sinv = func_15048A40(angle);
        cosv = func_150489B0(angle);
        dist = (func_150ADA20() & 0xFFFF) * 50.0f * 0.0000152587890625f;
        x = (f32)arg3 + dist * sinv;
        z = (f32)arg5 + dist * cosv;
        y = (func_150ADA20() & 0xFF) + arg4 - 0x4E;
        packet.f2B = (func_150ADA20() & 7) + 7;
        packet.fC = 0;
        packet.fE = 0;
        packet.f10 = x;
        packet.f12 = y;
        packet.f14 = z;
        child2 = func_15167A68(0x3B, 0, 0x4C, 0, arg8, 1);
        if (child2 == NULL) {
            return;
        }
        func_10023A10(&packet, (u8 *)child2 + 0x10, 0x38);
        child2->f48 = -1;
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/game_1A5440/func_15178268.s")
