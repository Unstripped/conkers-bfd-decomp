// func_15079B30 (src/game/game_A28B0.c): stage 5: full=10 text=4 reloc=4 shape=10 (reloc = own jtbl_8009A19C 11 words + jtbl_8009A1C8 7 words); D4I: switch (scriptOperand1) {case 0: case 1: ... default:} gives the target's dead 'move v0,v1' switch temp (36->26); block scopes in case 4/5 (saved_state/saved_index), case 8 (u16 angle) and case 9 (u16 value) are the as1 barriers that keep 'la a2,currentActor' first (Q1647/finding 77) and fill the -g3 frame (26->10). Left: entry only: ours hoists 'li at,1' and 'lui t2' into the lbu->beqz stall; target keeps beqz;move;li at,1;bne;lui t2. Tried: if-forms, index=op1;switch(index) (no move), default first, assignment-in-if.
void func_15079B30(void) {
    s32 index;
    s32 *counter;

    switch (scriptOperand1) {
    case 0:
    case 1:
        index = currentActorIndex;
        break;
    default:
        index = findActorIndexByUniqueId(scriptOperand1 - 2);
        if (index == -1) {
            return;
        }
        break;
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
    case 5: {
        GameA28B0State *saved_state;
        s32 saved_index;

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
    }
    case 6:
        *(f32 *)((u8 *)&D_800CC398 + index * 0x32C) = (f32)(u32)scriptOperand0;
        return;
    case 7:
        *(f32 *)((u8 *)&D_800CC388 + index * 0x32C) = 0.0f;
        return;
    case 8: {
        u16 angle;

        angle = func_15079A98(currentActor->targetSlot);
        if ((func_15079A98(currentActorIndex) - angle) & 0x8000) {
            currentActor->pad21F[2] = scriptOperand0;
        }
        return;
    }
    case 9: {
        u16 value;

        value = (scriptOperand3 << 8) | scriptOperand0;
        *(s16 *)((u8 *)currentActor + 0x244) = value;
        return;
    }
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
