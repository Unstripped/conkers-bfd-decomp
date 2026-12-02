// func_150BDB70 (src/game/game_EB020.c): stage 6: full=0 text=0 reloc=0 shape=0 - MATCHED by D8I (base 23821116) with 2 FAKEs: fdiff TEXT OK in .scratch/D8I/game_EB020.c, objdump -dr identical except relocation-table order (multiplayerActive HI16/LO16 listed later; --reloc-ok: RELOC-EQUIV OK). Rule: the s16 value stored to unk7A/unk76 must colour after owner (bit 41, adjsave 2.0) and unk31C (bit 54, 2.0); a named s16 local with a dead read after the yaw if (past owner's last use) drops its adjsave 3.0 -> 2.0 (compute_save bucket); the ring after the stores needs 'yaw *= 10; arg0->unk2E4 = yaw;' emitted before 'unk2E8 = 1; unk66 |= 0x20' (as1 moves the s0 stores back). Keep only if the merge is lost.
void func_150BDB70(GameEB020Actor *arg0) {
    s32 waitState;
    s32 attackState;
    s32 attackAnim;
    s32 attackMode;
    f32 yaw;
    s32 freeSlots;
    s32 i;
    GameEB020Actor *owner;
    s16 angle;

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
    if (actors) {}  // FAKE: deadsweep dead statement (steers uopt; replace with natural C)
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
            angle = owner->unk31C->unk16C * D_8009FFF0;
            arg0->unk7A = angle;
            arg0->unk76 = angle;
            yaw = owner->unk31C->unk170;
            if (yaw > 180.0f) {
                yaw -= 360.0f;
            }
            yaw *= 10.0f;
            arg0->unk2E4 = yaw;
            arg0->unk2E8 = 1;
            arg0->unk66 |= 0x20;
            if (angle) {}  // FAKE: dead read extends angle's live range past owner's last use (colours it after owner/unk31C)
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
