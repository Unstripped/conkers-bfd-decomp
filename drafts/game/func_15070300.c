// func_15070300 (src/game/game_981E0.c): stage 6: full=2 text=2 reloc=0 shape=2 (was 106). Levers applied in D3I copy (whole-file fdiff OK): K&R 's32 *findFirstActiveOwnedActor();' + call with currentActor (currentActor precoloured a0, kind v0, no move a0); 'void func_151C0698(u8 *, s32, s32 *, u8, u8, s32);' (callee reads params 4/5 by lbu home+3; mode precoloured a3, owner uncoloured as target) with func_15070144 passing var_v0 instead of var_v0 & 0xFF (still matches); second kind as 's8 slot' declared right after 'u8 active' (packs into active's word: index v0 / slot v1, no new frame word; s32 slot grew frame 0xB0->0xB8); 'mode = 1' inside the 0x77 arm (as1 then fills the bne delay slot with li a3,1); active = X ? 1 : 0 in both arms (0x28 arm matches). Left (2 lines): 0x77 else arm: target hoists 'move a1,zero' above the lw/lbu test and keeps an empty else block 'b join+1; lw a0,0xA8(sp)'; ours puts 'move a1,zero' in that else block's b delay slot. Tried active=0 + if (4), if/else, else-if chains, ==0 forms (6), dead else stores (8), block pointer local (120).
/* needs (applied in .scratch/D3I/game_981E0.c): s32 *findFirstActiveOwnedActor(); (K&R; definition in this file takes s32) and void func_151C0698(u8 *, s32, s32 *, u8, u8, s32); (callee reads params 4/5 with lbu home+3) with func_15070144 passing var_v0 (no & 0xFF) */
void func_15070300(s32 arg0) {
    u8 active;
    s8 slot;
    u8 *owner;
    u8 mode;
    u8 *partner;
    s32 kind;
    struct { s32 flags; u8 *owner; u8 *partner; u8 *source; } request;
    Game981E0CopiedVector input;
    Game981E0CopiedVector second;
    f32 ranges[2];
    f32 transformed[3];
    f32 *inputPointer;
    f32 *outputPointer;
    s32 index;
    u32 secondRandom;
    u32 firstRandom;

    partner = NULL;
    kind = currentActor[4];
    if (kind == 0x77) {
        mode = 1;
        index = ((Game981E0ActorRecord *)currentActor - (Game981E0ActorRecord *)&actors) & 0xFF;
        owner = currentActor;
        if (index < 2 && (slot = D_800E0BCE[index], active = 1, slot != 0)) {
            partner = (u8 *)((Game981E0ActorRecord *)&actors + slot);
        } else {
            active = (*(u8 **)(owner + 0x31C))[0x197] != 0 ? 1 : 0;
        }
    } else if (kind == 0x28) {
        owner = (u8 *)findFirstActiveOwnedActor(currentActor);
        mode = 0;
        active = (*(u8 **)(owner + 0x31C))[0x197] != 0 ? 1 : 0;
    } else {
        return;
    }
    func_151C1FB8(owner);
    if (partner != NULL) {
        func_151C1FB8(partner);
    }
    if (multiplayerActive != 0) {
        if ((*(u8 **)(currentActor + 0x31C))[0x128] & 0x10) {
            commandArg = 10;
            mode = 2;
            (*(u16 **)(currentActor + 0x31C))[0x12C / 2] -= 1;
        } else {
            commandArg = 9;
        }
    } else {
        commandArg = 5;
    }
    if (active != 0) {
        request.flags = 3;
        request.owner = owner;
        request.partner = partner;
        request.source = currentActor;
        func_151C0698(owner, (s32)partner, &request.flags, mode, 0xFF, 1);
    } else {
        func_1506CE6C();
    }
    if (*(s32 *)(currentActor + 0x1D4) != 0 && (currentActor[0x74] & 0xF) != 0xF) {
        input = D_80099B70;
        second = D_80099B7C;
        ranges[0] = func_150ADA68() * 30.0f + 40.0f;
        ranges[1] = func_150ADA68() * D_80099EA4 + D_80099EA8;
        inputPointer = input.values;
        outputPointer = transformed;
        func_15145EA4((s32 *)&inputPointer, (s32 *)&outputPointer,
                      *(s32 *)(currentActor + 0x1D4) + 0x100, 1);
        firstRandom = func_150ADA20();
        secondRandom = func_150ADA20();
        func_15102B38((s32)currentActor, 4, (s32)&input, (s32)&second,
                      ranges, firstRandom % 5U + 5, secondRandom % 56U + 200,
                      func_150ADA68() * 510.0f + 1296.0f,
                      (s32)transformed, 0xFF, 0, -1, 0xFF, 1);
        func_151C1860(transformed, 0xFF, 1);
    }
}
