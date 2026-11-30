// func_1507AA48 (src/game/game_A28B0.c): stage 3 (formally: +1 insn from as1 delay-slot fill; text otherwise identical, stage-5 in nature): full=9 text=5 reloc=4 shape=9; jtbl_8009A1E8 (9 words, 0x24) switch, D_80004000 relocs are constants (0x8000/0x4000). Only diff: target hoists li.s 2^31 'lui at,0x4f00' above cfc1 and uses beqzl+mfc1; ours fills the beqz slot with 'lui at'. as1probe scan: deleting uopt's '.alias $4,$sp' after case 3's 'b' (before case-4 label) or the return .livereg gives text-identical. That unal comes from the &currentActor a0 region (cases 0-3 + case-4 post-call) whose run ends at case 3 (case-4 pre-call uses a0 for the op0 point). s32 rotation + (u16) conversion fixed regs (v0 sum, t2 op3). Tried: return in case 3/4, default, u32/s32 angle, first/second locals, no points local, sum order, rotation+=.
extern f32 D_8009A20C;

void func_1507AA48(void) {
    u16 angle;
    s32 rotation;
    GameA28B0ValueGrid *points;

    angle = (scriptOperand0 << 8) | scriptOperand1;
    switch (scriptOperand2) {
    case 0:
        currentActor->field_78 = currentActor->field_76 + angle;
        break;
    case 1:
        currentActor->field_78 = currentActor->field_76 - angle;
        break;
    case 2:
        currentActor->field_78 = angle;
        break;
    case 3:
        currentActor->field_76 = currentActor->field_78;
        currentActor->field_7A = currentActor->field_78;
        break;
    case 4:
        points = pathPointTables[currentActor->pad10F[0x30]];
        rotation = (u16)(func_150484A0(points->values[scriptOperand1][0] - points->values[scriptOperand0][0],
                                       points->values[scriptOperand1][2] - points->values[scriptOperand0][2]) *
                         D_8009A20C) +
                   (scriptOperand3 << 8);
        currentActor->field_78 = rotation + 0x4000;
        break;
    case 5:
        currentActor->field_78 = randomU32();
        break;
    case 6:
        currentActor->field_78 = currentActor->field_76;
        break;
    case 7:
        currentActor->field_76 = *(u16 *)((u8 *)&D_800CC34A + currentActor->targetSlot * 0x32C) + angle;
        break;
    case 8:
        currentActor->field_76 = currentActor->field_7A;
        break;
    }
}
