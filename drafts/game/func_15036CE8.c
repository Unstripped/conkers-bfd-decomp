// func_15036CE8 (src/game/game_64120.c): stage 5 (parked NON_MATCHING in game_64120): full=6 text=2 reloc=4 shape=6; one instruction order left (lui t3,%hi(D_800C3E78) before lui at,%hi(D_80098354) in the 0x100 arm); regs, frame 0x78, count 186 match. Keys: u8 mode (s32 leaves mode unallocated), padA/padB + f32 tmp (FAKE) for slot spacing. as1probe scan: no route; permuter best was the tmp idea. The C switch emits a jump table (.rodata reloc instead of jtbl_80098254_game): needs a reviewed rodata layout.
void func_15036CE8(void) {
    Game64120Record *record;
    s32 first;
    f32 tmp; // FAKE: extra temp, as1 load order
    Game64120InitBlock *block;
    f32 value;
    s32 padA[2]; // FAKE: unused words, target slot spacing
    s32 last;
    s32 padB[1]; // FAKE: unused word
    u8 mode;

    record = &D_800CC2D0[D_800C3E78];
    block = record->block324;
    if (block != 0) {
        switch (record->pad0[4]) {
        case 0x3B:
        case 0x75:
        case 0x80:
        case 0x88:
        case 0x90:
        case 0x96:
        case 0x98:
        case 0x9C:
        case 0x9D:
        case 0x9F:
        case 0xA0:
        case 0xB0:
        case 0xB1:
        case 0xB2:
        case 0xB4:
            if (D_800C3FFA == 0) {
                D_800C3FFA = 1;
                return;
            }
            break;
        }
        if (D_800C35EA == 1 && D_800C3FFA == 0) {
            D_800C3FFA = 1;
            return;
        }
        first = 0;
        last = 1;
        if (D_800C3FFA == 0) {
            mode = 7;
            last = 0;
            first = 1;
            if (*(u16 *)((u8 *)D_800D154C + 0x2F8) & 0x100) {
                block->field3A[0] = 0x2D;
                block->field40[0] = 0x40;
                tmp = D_80098354;
                value = tmp;
            } else {
                value = D_80098358;
                if (value == block->first[0]) {
                    D_800C3FFA = 1;
                    return;
                }
            }
        } else {
            mode = 0xC;
            value = D_8009835C;
        }
        if (D_800C3FFA == 0 && !(*(u16 *)((u8 *)D_800D154C + 0x2F8) & 0x100)) {
            D_800C3FE8[0] = value;
            D_800C3FE8[1] = value;
            D_800C3FE8[2] = value;
        } else {
            func_150379DC(D_800C3FE8, mode, 0, D_800C3E78, 90.0f, 0xFF, 0);
        }
        func_15038620(mode, 0, D_800C3FE8, D_800C3E78, first, 0,
                       D_800C3FFA, 3, 0, 0, 0, last, 0);
        D_800C3FFA++;
    }
}
