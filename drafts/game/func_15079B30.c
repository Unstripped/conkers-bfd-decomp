// func_15079B30 (src/game/game_A28B0.c): stage 5: full=36 text=20 reloc=14 shape=36; same insn count and frame 0x30; reloc = own jtbl_8009A19C (11 words) + jtbl_8009A1C8 (7 words). Two switches (op2-1, op3); reusing index for scriptOperand1 fixed regs. Left: target 'beqz v1; move v0,v1; li at,1; bne v1,at' (dead v0 copy of op1) vs ours 'bnel v1,at; addiu a0,v1,-2'; op2 load placement vs currentActorIndex la; a2=&currentActor order in cases 4/8. Next: a selection local copied from op1 alongside index.
void func_15079B30(void) {
    s32 selection;
    s32 *counter;
    GameA28B0State *saved_state;
    s32 saved_index;
    u16 angle;
    s32 index;

    index = scriptOperand1;
    if (index == 0 || index == 1) {
        index = currentActorIndex;
    } else {
        index = findActorIndexByUniqueId(index - 2);
        if (index == -1) {
            return;
        }
    }
    switch (scriptOperand2) {
    case 1:
        counter = (s32 *)(index * 0x32C + 0x2E4 + (u8 *)&actors);
        break;
    case 2:
        counter = (s32 *)(index * 0x32C + 0x2E8 + (u8 *)&actors);
        break;
    case 3:
        counter = (s32 *)(index * 0x32C + 0x2EC + (u8 *)&actors);
        break;
    case 4:
    case 5:
        saved_state = currentActor;
        saved_index = currentActorIndex;
        currentActor = (GameA28B0State *)((u8 *)&actors + index * 0x32C);
        currentActorIndex = index;
        if (currentActor->field_232 != scriptOperand0) {
            currentActor->field_232 = scriptOperand0;
            *(s32 *)((u8 *)currentActor + 0x218) = actorFindScript(0, currentActor->field_232);
            *(s16 *)((u8 *)currentActor + 0x21C) = 0;
        }
        currentActorIndex = saved_index;
        currentActor = saved_state;
        return;
    case 6:
        *(f32 *)((u8 *)&D_800CC398 + index * 0x32C) = (f32)(u32)scriptOperand0;
        return;
    case 7:
        *(f32 *)((u8 *)&D_800CC388 + index * 0x32C) = 0.0f;
        return;
    case 8:
        angle = func_15079A98(currentActor->targetSlot);
        if ((func_15079A98(currentActorIndex) - angle) & 0x8000) {
            currentActor->pad21F[2] = scriptOperand0;
        }
        return;
    case 9:
        *(s16 *)((u8 *)currentActor + 0x244) = (scriptOperand3 << 8) | scriptOperand0;
        return;
    case 10:
        currentActor->field_236 = currentActor->field_23D + (s8)scriptOperand0;
        return;
    case 11:
        currentActor->pad22A[0] = scriptOperand0;
        return;
    }
    switch (scriptOperand3) {
    case 0:
        *counter = scriptOperand0;
        break;
    case 1:
        *counter -= 1;
        break;
    case 2:
        *counter += frameTicks;
        break;
    case 3:
        *counter += 1;
        break;
    case 4:
        *counter -= frameTicks;
        break;
    case 5:
        *counter -= D_800CC264;
        break;
    case 6:
        *counter += D_800CC264;
        break;
    }
}
