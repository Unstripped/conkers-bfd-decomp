// func_150BDB70 (src/game/game_EB020.c): stage 5: full=35 text=26 reloc=0 shape=11 (one insn long); D7L first pass. Frame 0x60 exact with 8 named words (waitState/attackState/attackAnim/attackMode homes 0x5C..0x50 = spill homes; t0 spill at 0x38 is a uopt spill temp, so no named loop actor). Loop part (post-findOwnedActor) matches exactly: for (i = 0; i < 25; i++) { while (!((1 << i) & freeSlots) && i < 25) i++; if (i >= 25) break; ((GameEB020Actor *)actors)[i].field tests (multu = struct-array ixa) }. Remaining owner block only: (1) chained arg0->unk76 = arg0->unk7A = f makes a cfe s16 temp (vreg -34) that uopt colours v0 before the owner pointer, so owner->v1, unk13C->v0, unk31C->a0 (target unk13C v1, owner v0, unk31C v1, value in ring t5); two stores with read-back (unk76 = unk7A) give the target registers but an lh reload (+2 insns); (s16)/(s32) casts on the chained form change nothing. (2) target loads &actors (a2) and 0x32C (a3) in the multiplayerActive test block (beqz t4; li a3 delay), ours keeps la actors in the unk13C block and as1 emits beqzl t4 + copied lbu (+1 insn). Next: find the form where the heading value is an uncoloured single-block value (no cfe temp) and the constants' range starts above the multiplayer test.
void func_150BDB70(GameEB020Actor *arg0) {
    s32 waitState;
    s32 attackState;
    s32 attackAnim;
    s32 attackMode;
    f32 yaw;
    s32 freeSlots;
    s32 i;
    GameEB020Actor *owner;

    waitState = 1;
    if (arg0->unk4 == 0x23) {
        waitState = 0xA;
        attackState = 0xB;
        attackAnim = 0xC;
        attackMode = 1;
    } else {
        attackState = 2;
        attackAnim = 3;
        attackMode = 3;
    }
    arg0->unk2E8 = 0;
    arg0->unk2FC = 0;
    arg0->unk2E4 -= arg0->unk2E4 >> 3;
    if (multiplayerActive != 0) {
        arg0->unk66 &= 0xFFDF;
    }
    if (arg0->unk13C != 0) {
        owner = &((GameEB020Actor *)actors)[arg0->unk13C - 100];
        if (owner->unk318 != NULL) {
            arg0->unk2FC = 1 << owner->unk318->unk23D;
        }
        if (owner->unk31C != NULL && owner->unk31C->unk197 != 0) {
            arg0->unk76 = arg0->unk7A = owner->unk31C->unk16C * D_8009FFF0;
            yaw = owner->unk31C->unk170;
            if (yaw > 180.0f) {
                yaw -= 360.0f;
            }
            arg0->unk2E8 = 1;
            arg0->unk66 |= 0x20;
            yaw *= 10.0f;
            arg0->unk2E4 = yaw;
        }
    }
    func_15052590((struct Game7FA40Owner *)arg0);
    if (attackState == arg0->unk232) {
        func_15052F9C((u8 *)arg0, 100.0f, attackMode, 4, 0, attackAnim, 0, 0, 0, 0);
        return;
    }
    if (waitState == arg0->unk232 && (~D_800D18A0 & contactSlotMask) && findOwnedActor(arg0, 0) == NULL) {
        freeSlots = ~D_800D18A0 & contactSlotMask;
        for (i = 0; i < 25; i++) {
            while (!((1 << i) & freeSlots) && i < 25) {
                i++;
            }
            if (i >= 25) {
                break;
            }
            if (((GameEB020Actor *)actors)[i].unk127 != 0xFF && ((GameEB020Actor *)actors)[i].unk65 == 0 &&
                ((GameEB020Actor *)actors)[i].unk31C->unk19B == 0 && ((GameEB020Actor *)actors)[i].unk31C->unk197 == 0 &&
                ((GameEB020Actor *)actors)[i].unk13C == 0) {
                arg0->unk124 = i;
                func_1505327C((u8 *)arg0, 44.0f, 3.2f, attackState, attackMode);
                ((GameEB020Actor *)actors)[i].unk31C->unk24 = 0x258;
                ((GameEB020Actor *)actors)[i].unk31C->unk19E = 0;
                return;
            }
        }
    }
}
