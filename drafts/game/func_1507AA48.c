// func_1507AA48 (src/game/game_A28B0.c): stage 6, text-identical (D8AO, kept as C in the copy): full=6 text=2 reloc=4 shape=6; left = own jtbl_8009A1E8 (9 words) and splat's %hi/%lo(D_80004000) symbolization of the raw constants 0x8000 (unsigned cvt 0x80000000) and 0x4000 (rotation + 0x4000): identical linked bytes. Rule: uopt writes the '.alias $4,$sp' reset of the la-currentActor web (cases 0-3) at the start of the node after the web's last block; with case 3 one node that is between case 3's 'b' and case 4's label, an as1 fall-through record that changes case 4's unsigned float->u16 schedule (beqz + lui at in its slot instead of beqzl + mfc1 with lui at hoisted). An empty 'do {} while (0);' after case 3's stores (FAKE; wrapping them or 'if (1) {}' works too) starts a uopt node there, so the reset lands inside case 3 before its 'b'. Q1856 refined: avoidable with one no-code node.
extern f32 D_8009A20C;

void func_1507AA48(void) {
    u16 angle;
    s32 rotation;
    GameSpatialPoint *points;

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
        do {
        } while (0); // FAKE: empty uopt node ends the currentActor address web inside case 3, so its .alias reset is not a fall-through record before case 4's label
        break;
    case 4:
        points = pathPointTables[currentActor->pad10F[0x30]];
        rotation = (u16)(func_150484A0(points[scriptOperand1 + 1].x - points[scriptOperand0 + 1].x,
                                       points[scriptOperand1 + 1].z - points[scriptOperand0 + 1].z) *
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
