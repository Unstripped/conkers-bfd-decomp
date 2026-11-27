// func_15072B44 (src/game/game_981E0.c): stage 5: full=8 text=4 reloc=4 shape=8 (152/152 insns, same tree and tables): only the two jump-table index subtractions are placed lower: target 'addiu t7,v0,-0x12C' sits in the delay slot of the first bnez and 'addiu t6,v0,-0x26F' in the delay slot of the second, ours emits them in the table blocks (ugen: addu $14,$2,-623 right before bgeu; uopt output has 'ldc 0; add' + xjp 623-628, no explicit sub). reloc=4 = jtbl placement (lw 452/476(at)): needs a reviewed rodata placement of the two tables (0x18 + 0x12C bytes, 6 and 75 entries) by the lead. Tried model u16 / switch(model=...) / all variants.py recipes: no change.
void func_1507F640(void);
void func_1505E650(u8 *, s32, f32, f32, f32, f32, s32);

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
