// func_150BDB70 (src/game/game_EB020.c): stage 6: full=19 text=19 reloc=0 shape=0 (with 1 FAKE; without it full=35 shape=11, one insn long); D8B lever pass (base fe06c7c9). DERIVED (1) instruction count / la placement: a coloured constant's load is emitted at the start of the uopt node where its live range begins (Q1827); the target loads &actors (a2) and 0x32C (a3) in the node after the waitState if/else (before the multiplayer test), ours only in the unk13C!=0 node, which also makes the $37 join reload them and as1 emit beqzl+copied lbu (+1 insn). A reference to actors in that node fixes both: deadsweep 'if (actors) {}' after the waitState if/else gives full=19 shape=0 (kept here, FAKE); natural C still unknown (something in the original reads actors/0x32C before the multiplayer test). (2) remaining = owner-block registers only (target unk13C v1, owner v0, unk31C v1; ours v0/v1/a0) + ring names after: uopt -l 5 adjsave: cfe temp of the chained 'unk76 = unk7A = f' (M -34vreg, 1 def + 2 uses in one block) 3.0 > owner 2.0 (savings 4 / bucket(5 blocks)=2, Q1417), so the temp takes v0 first and owner is forbidden v0. Need owner savings >= 6 (tie -> lower bit 41 wins) or the temp gone/uncoloured. Tried: u16/s32/s16 casts and u16 lvalues (u16 gives cfc1/ctc1 conversion), two statements (reload +8 insns), s32/s16/f32 block temps (coloured v0, 41-131), f32 yaw reuse (f0), owner as macro expression (20), deadsweep --extra owner 'if (owner && owner) {}' (18, no register change), D_800D18A0 dead read (18). Next: a C form where the chained value is a ring temp (no cfe temp) or owner gains 2 references in its 5-block range.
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
