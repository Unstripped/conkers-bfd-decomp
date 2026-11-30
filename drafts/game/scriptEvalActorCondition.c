// scriptEvalActorCondition (src/game/game_A28B0.c): stage 1: score=none; not attempted/scored this pass (budget): retired-tool candidate with field_222 -> targetSlot; 19-case switch on scriptOperand2 + 6 comparison modes. Next: m2c/similar, jtbl, case-6 angle conversion.
s32 scriptEvalActorCondition(s32 arg0) {
    s32 value;
    u8 heading;
    s32 difference;
    GameA28B0State *other;
    u8 *nested;

    switch (scriptOperand2) {
    case 0:
        value = (s32)*(f32 *)((u8 *)&D_800CC30C + arg0 * 0x32C);
        break;
    case 1:
        value = *(s32 *)((u8 *)&D_800CC5B4 + arg0 * 0x32C);
        break;
    case 2:
        value = *(s32 *)((u8 *)&D_800CC5B8 + arg0 * 0x32C);
        break;
    case 3:
        value = *(s32 *)((u8 *)&D_800CC5BC + arg0 * 0x32C);
        break;
    case 4:
        value = (s32)*(f32 *)((u8 *)&D_800CC2E8 + arg0 * 0x32C);
        break;
    case 5:
        value = (s32)*(f32 *)((u8 *)&D_800CC314 + arg0 * 0x32C);
        break;
    case 6:
        other = (GameA28B0State *)((u8 *)&actors + arg0 * 0x32C);
        heading = (other->field_7A >> 8) - 0x40;
        difference = ((u32)(func_150484A0(other->position_x - currentActor->position_x,
            other->position_z - currentActor->position_z) * D_8009A198) - heading) & 0xFF;
        value = difference;
        if (difference > 128) {
            value = 256 - difference;
        }
        break;
    case 7:
        value = *((u8 *)&D_800CC40C + arg0 * 0x32C);
        break;
    case 8:
        value = D_800CC3D4[arg0 * 0x32C];
        break;
    case 9:
        nested = *(u8 **)((u8 *)&D_800CC5EC + arg0 * 0x32C);
        value = 0;
        if (*(s16 *)(nested + 8) != 0 && nested[0x16] != 0) {
            value = 2;
        }
        break;
    case 10:
        value = (s32)*(f32 *)((u8 *)&D_800CC2F8 + arg0 * 0x32C);
        break;
    case 11:
        value = *((u8 *)D_800CC5EC + 0x78);
        break;
    case 12:
        value = *((u8 *)D_800CC5EC + 0x7D);
        break;
    case 13:
        value = D_800CC3D2;
        break;
    case 14:
        value = D_800BE9EC;
        break;
    case 15:
        value = *((u8 *)&D_800CC2D4 + currentActor->targetSlot * 0x32C);
        break;
    case 16:
        value = *((u8 *)&D_800CC49A + arg0 * 0x32C);
        break;
    case 17:
        value = *((u8 *)&D_800CC502 + currentActor->targetSlot * 0x32C);
        break;
    case 18:
        value = *((u8 *)&D_800CC359 + arg0 * 0x32C);
        break;
    }
    if (((scriptOperand1 == 0) && (value == scriptOperand3)) ||
        ((scriptOperand1 == 1) && (value != scriptOperand3)) ||
        ((scriptOperand1 == 2) && (value < scriptOperand3)) ||
        ((scriptOperand1 == 3) && (scriptOperand3 < value)) ||
        ((scriptOperand1 == 4) && (scriptOperand3 >= value)) ||
        ((scriptOperand1 == 5) && (value >= scriptOperand3))) {
        return 1;
    }
    return 0;
}
