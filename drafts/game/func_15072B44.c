// func_15072B44 (src/game/game_981E0.c): stage 5: full=8 text=4 reloc=4 shape=8 (deadsweep reduced TU, no data); LEVER: whole-file compile is text-identical (only jtbl_80099F50/F68 rodata relocs left) when the TU defines the 87-word callback table of game data 0x80086388 (entry 11 = func_15072B44): as1 address-taken switch edge hoists the two index subs (Q0552). Needs: lead carves that table into game_981E0.c .data and places the two jump tables (6 + 75 entries after the existing 0x1C4 rodata bytes).
/* Lever (Lev98): text-identical in whole-file compile ONLY when this TU also defines the function-pointer callback table of game data 0x80086388 (87 words, game.data.bin 0x3868; entry 11 = func_15072B44 at 0x800863B4): as1 marks the entry label address-taken (.word func_15072B44) -> false switch-to-entry edge -> wider XBB window -> hoists both index subtractions into the first two bnez delay slots (Q0552). Probe: `void (*Probe[1])(void) = { func_15072B44 };` after the function. Remaining reloc diff = jtbl_80099F50_game (6 entries) / jtbl_80099F68_game (75 entries) rodata placement (lw 452/476(at) in the object .rodata after the 0x1C4 bytes of the existing sections). */
void func_1507F640(void);
void func_15072B44(void) {
    s32 model;
    s32 next;

    next = -1;
    model = *(u16 *)(currentActor + 0x84);
    switch (model) {
    case 0x26F:
    case 0x270:
    case 0x271:
    case 0x272:
    case 0x273:
        next = model + 1;
        break;
    case 0x274:
        next = 0x26F;
        break;
    case 0x1D6:
        next = 0x1D7;
        break;
    case 0x1D7:
        next = 0x1D8;
        break;
    case 0x175:
        next = 0x177;
        break;
    case 0x176:
        next = 0x177;
        break;
    case 0x35:
        next = 0x3A;
        break;
    case 0x3F:
        next = 0x3A;
        break;
    case 0x1CD:
        next = 0x1CE;
        break;
    case 0x1CF:
        next = 0x1CE;
        break;
    case 0xFD:
        next = 0xFE;
        break;
    case 0x10A:
        next = 0x10A;
        break;
    case 0x12C:
        next = 0x12D;
        break;
    case 0x142:
        next = 0x12D;
        break;
    case 0x138:
        next = 0x3E;
        break;
    case 0x10C:
        if ((*(u8 **)(currentActor + 0x31C))[0x197] != 0) {
            next = 0x10A;
        } else {
            func_1507F640();
        }
        break;
    case 0x156:
        if ((*(u8 **)(currentActor + 0x31C))[0x197] != 0) {
            next = 0x157;
        } else {
            func_1507F640();
        }
        break;
    case 0x167:
        if ((*(u8 **)(currentActor + 0x31C))[0x197] != 0) {
            next = 0x165;
        } else {
            func_1507F640();
        }
        break;
    default:
        if (model == 0xBE || (model == 0xC1 &&
            !(*(s32 *)(*(u8 **)(currentActor + 0x31C) + 0x38) & 0x2000))) {
            next = 0xBF;
        }
        break;
    }
    if (next != -1) {
        func_1505E650(currentActor, next & 0xFFFF, 1.0f, 4.0f, 0.0f, 0.0f, 0);
    }
}
