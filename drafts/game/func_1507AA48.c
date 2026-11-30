// func_1507AA48 (src/game/game_A28B0.c): stage 5 in nature (formally 3: +1 insn from as1 delay-slot fill): full=9 text=5 reloc=4 shape=9 (reloc = own jtbl_8009A1E8 9 words + D_80004000 constants). D4I: as1probe scan again: only deleting uopt's '.alias $4,$sp' after case 3's b (or the return .livereg) gives text-identical (only D_80004000 reloc spellings left). uopt source (uoptemit.c func_00422AF0 reemit): the reset is written at the start of case 4's node because baseregexpr[a0]=&currentActor (noalias set in case 0 by base_in_reg on an Smt lda) != case-4 block's a0 web (op0-point uixa); unavoidable while cases 0-3 ilod through the a0 lda and case 4 pre-call colours a0 to something else. Tried: block scope in case 4 (same), points outside/rotation in scope (10), case-3 local (80).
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
