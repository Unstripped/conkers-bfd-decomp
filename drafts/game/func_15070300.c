// func_15070300 (src/game/game_981E0.c): stage 4: full=146 text=161 reloc=0 shape=33; frame 0xB0 and structure match, diffs regalloc/ring: target currentActor a0, kind web1 v0, D_800E0BCE value web v1, active a1, &actors a2, mode a3, owner uncoloured (reloaded from 0xA8), index ring t7 (no variable); ours owner a3, active a2, mode t0, index a0. Ideas: separate s8 slot var, index as duplicated expression; partner=&actors+slot*0x32C hoists const 812 (div zero-check, multu) unlike target in-place shift chain t8; m2c shift chain gives distinct ring temps. func_1507515C called with a0 already currentActor. Permuter 3639->2636 only via semantic-breaking edits.
void func_15070300(s32 arg0) {
    u8 active;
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
    mode = 1;
    if (kind == 0x77) {
        index = ((s32)((u32)currentActor - (u32)&actors) / 0x32C) & 0xFF;
        owner = currentActor;
        if (index < 2 && (kind = D_800E0BCE[index], active = 1, kind != 0)) {
            partner = (u8 *)((u32)&actors + ((((((((((u32)kind << 2) - kind) << 2) + kind) << 2) - kind) << 2) - kind) << 2));
        } else {
            active = 0;
            if ((*(u8 **)(owner + 0x31C))[0x197] != 0) {
                active = 1;
            }
        }
    } else if (kind == 0x28) {
        owner = (u8 *)func_1507515C((s32)currentActor);
        mode = 0;
        active = 0;
        if ((*(u8 **)(owner + 0x31C))[0x197] != 0) {
            active = 1;
        }
    } else {
        return;
    }
    func_151C1FB8(owner);
    if (partner != NULL) {
        func_151C1FB8(partner);
    }
    if (D_800BE616 != 0) {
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
