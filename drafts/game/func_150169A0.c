// func_150169A0 (src/game/game_43D00.c): stage 3: full=440 text=430 reloc=16 shape=56 (was 642); 482 vs 478 insns. D9AN: indexing the second descriptor batch by the count itself, func_1502B8E0(&D9ANDescriptors[actorDescriptorCount], ...), fixes the D_800D2101 store (target stores the andi'd u8 value v0 and multiplies by it; reading D_800D2101 back forwarded the unmasked t9 to its own store and coloured &D_800D2101 in v1) - natural, D_800D2101 == actorDescriptorCount there. Remaining: (1) Q2313 hoist of &actors[i] (i*812) to the then-arm start before func_150859AC, spilled at 0x28 (+4 insns; shifts every coloured loop constant by one register: target a3=1,t1=0x96,t2=0x15,t4=0x77,t5=0xA8,ra=3,t0=&currentLevel,t3=&humanPlayerCount); per Q2006 PRE inserts into the switch block because the product is anticipated on every switch successor and repaired across i++; the target has no skip path, so the original actors access is something uopt does not treat as a repairable IV product. Tried: block-scoped and function-scope 'struct127 *actor = &actors[i]' at the join (still hoisted, frame 0x60), pointer-to-array cast (*(struct127 (*)[])actors)[i] (same), (u32)i (dropped by cfe), else-arm continue (no change). (2) level reload for the switch goes to a2 in target (uopt-coloured piece) vs ring t6 here: our piece (blocks 1..11) has 1 use, adjsave 0; one extra $t ring step through the prologue. (3) descriptor arg addu operand order (target offset first): actorDescriptors + count*sizeof, (T *)base + count, reversed sum: no gain. Rodata a match owns: jtbl_80096760_game (0x26 words, level-0x1A), jtbl_80096808_game (0x29 words, kind), 0.7f/0.6f at 0x800967F8/0x800967FC (dead preheader copies, words 3F333333/3F19999A) and 0.6f/0.7f at D_80096800/D_80096804 (3F19999A/3F333333).
/* The first four declarations already exist in game_43D00.c right after this function's GLOBAL_ASM line: move them above it, do not duplicate. */
void *func_10003C40(s32, s32, s32, s32);
void func_100226F0(void *, s32);
extern s8 playerActorCount;
extern u8 D_800D2101;
typedef struct D9ANDescriptor {
    u16 flags;
    u8 field_2;
    u8 state;
    u8 model;
    u8 pad5;
    s16 x;
    s16 y;
    s16 z;
    u8 angle;
    u8 field_D;
    u8 field_E;
    u8 field_F;
    u8 field_10;
    u8 pad11[7];
    u32 flags_18;
    u8 pad1C[4];
    f32 field_20;
    f32 field_24;
    u8 uniqueId;
    u8 pad29[7];
} D9ANDescriptor;

#define D9ANDescriptors ((D9ANDescriptor *)actorDescriptors)

void func_15004F30(void);
s32 func_1502B9B4(s32, ...);
s32 func_1502B8E0(void *, s32, s32, ...);
void func_10004514(s32, s32, s32, s32);
void func_15017114(s32);
s32 func_150859AC(s16, s16);
s32 findFreeDescriptorId(void);
void func_1508295C(s32, s32, s32);
void warpComplete(s32);
extern u8 D_1A33F0;
extern u8 D_1A34E0;
extern u8 D_1A37E0;
extern u8 *descriptorActorSlots;
extern s16 *D_800D2110;
extern s32 D_800D1548;
extern u16 activePlayerMask;
extern s32 currentLevel;
extern s8 humanPlayerCount;
extern u8 actors[];

void func_150169A0(s32 level) {
    s32 j;
    u32 romEnd;
    u32 romStart;
    u32 size;
    s32 extraSize;
    s32 count;
    s32 i;
    s32 kind;

    func_15004F30();
    switch (level) {
        case 0x1A:
        case 0x24:
        case 0x2B:
        case 0x2D:
        case 0x30:
        case 0x33:
        case 0x34:
        case 0x3F:
            romStart = (u32)&D_1A34E0;
            romEnd = (u32)&D_1A37E0;
            break;
        default:
            romStart = (u32)&D_1A33F0;
            romEnd = (u32)&D_1A34E0;
            break;
    }
    extraSize = func_1502B9B4(2, 0xE);
    size = romEnd - romStart;
    actorDescriptors = func_10003C40(extraSize + size, 1, 2, 0);
    func_10004514(romStart, (s32)actorDescriptors, size, 1);
    actorDescriptorCount = size / sizeof(D9ANDescriptor);
    D_800D2101 = actorDescriptorCount;
    actorDescriptorCount += func_1502B8E0(&D9ANDescriptors[actorDescriptorCount], 0, 2, 0xE, level) / sizeof(D9ANDescriptor);
    func_15017114(level);
    count = actorDescriptorCount;
    descriptorActorSlots = func_10003C40(count, 1, 0, 0);
    D_800D2110 = func_10003C40(count * sizeof(s16), 1, 0, 0);
    func_100226F0(descriptorActorSlots, count);
    func_100226F0(D_800D2110, count * sizeof(s16));
    D_800D1548 = 0;
    for (i = 0; i < playerActorCount; i++) {
        if ((1 << i) & activePlayerMask) {
            kind = func_150859AC(i, 1);
            D9ANDescriptors[i].field_2 = 0;
            switch (kind) {
                case 0:
                    if (currentLevel == 0x36 || currentLevel == 0x3A || currentLevel == 0x40) {
                        D9ANDescriptors[i].model = 0x96;
                    } else {
                        D9ANDescriptors[i].model = 0;
                    }
                    break;
                case 0x10:
                    D9ANDescriptors[i].model = 0x96;
                    break;
                case 1:
                    D9ANDescriptors[i].model = 0x3B;
                    break;
                case 2:
                    D9ANDescriptors[i].model = 0x98;
                    break;
                case 3:
                    D9ANDescriptors[i].model = 0x75;
                    break;
                case 4:
                    D9ANDescriptors[i].model = 0x80;
                    break;
                case 0x25:
                    D9ANDescriptors[i].model = 0xB0;
                    D9ANDescriptors[i].field_24 = 0.6f;
                    D9ANDescriptors[i].field_20 = D9ANDescriptors[i].field_24;
                    break;
                case 0x26:
                    D9ANDescriptors[i].model = 0xB1;
                    D9ANDescriptors[i].field_24 = 0.6f;
                    D9ANDescriptors[i].field_20 = D9ANDescriptors[i].field_24;
                    break;
                case 0x27:
                    D9ANDescriptors[i].model = 0xB2;
                    break;
                case 0x28:
                    D9ANDescriptors[i].model = 0xB4;
                    break;
                case 0x21:
                    D9ANDescriptors[i].model = 0x9F;
                    break;
                case 0x22:
                    D9ANDescriptors[i].model = 0xA0;
                    break;
                case 0xB:
                    D9ANDescriptors[i].model = 0x88;
                    break;
                case 0x23:
                    D9ANDescriptors[i].model = 0x9B;
                    D9ANDescriptors[i].state = 0x15;
                    break;
                case 0x24:
                    D9ANDescriptors[i].model = 0x9A;
                    D9ANDescriptors[i].state = 0x15;
                    break;
                case 0x11:
                case 0x12:
                case 0x13:
                case 0x14:
                case 0x15:
                case 0x16:
                case 0x17:
                case 0x18:
                case 0x19:
                case 0x1A:
                case 0x1B:
                case 0x1C:
                    D9ANDescriptors[i].model = 0x9C;
                    break;
                case 0x1D:
                case 0x1E:
                case 0x1F:
                case 0x20:
                    D9ANDescriptors[i].model = 0x9D;
                    break;
                case 0xC:
                case 0xD:
                case 0xE:
                case 0xF:
                    D9ANDescriptors[i].model = 0x90;
                    if (i < humanPlayerCount) {
                        D9ANDescriptors[i].state = 1;
                    } else {
                        D9ANDescriptors[i].state = 0xC;
                    }
                    D9ANDescriptors[i].flags_18 |= 4;
                    D9ANDescriptors[i].field_D = 0xD;
                    break;
                case 8:
                    D9ANDescriptors[i].model = 0x77;
                    D9ANDescriptors[i].state = 0x1E;
                    D9ANDescriptors[i].field_10 = 0xAA;
                    if (i >= humanPlayerCount) {
                        D9ANDescriptors[i].field_D = 3;
                    } else {
                        D9ANDescriptors[i].field_D = 1;
                    }
                    D9ANDescriptors[i].flags_18 |= 0x180000;
                    D9ANDescriptors[i].field_E |= 0x80;
                    break;
                case 0xA:
                    D9ANDescriptors[i].model = 0x77;
                    D9ANDescriptors[i].state = 0x25;
                    D9ANDescriptors[i].field_10 = 0xA8;
                    D9ANDescriptors[i].field_D = 3;
                    D9ANDescriptors[i].flags_18 |= 0x100000;
                    break;
                case 9:
                    D9ANDescriptors[i].model = 0x53;
                    D9ANDescriptors[i].state = 0x1F;
                    D9ANDescriptors[i].field_10 = 0xA8;
                    D9ANDescriptors[i].field_D = 2;
                    D9ANDescriptors[i].field_20 = 0.7f;
                    D9ANDescriptors[i].field_24 = 0.7f;
                    D9ANDescriptors[i].flags_18 |= 1;
                    break;
            }
            if (currentLevel == 0x33 || currentLevel == 0x32) {
                D9ANDescriptors[i].flags_18 |= 0x4000000;
            }
            D9ANDescriptors[i].x = ((struct127 *)actors)[i].x_position;
            D9ANDescriptors[i].y = ((struct127 *)actors)[i].y_position;
            D9ANDescriptors[i].z = ((struct127 *)actors)[i].z_position;
            D9ANDescriptors[i].angle = ((struct127 *)actors)[i].movingAngle >> 8;
        } else {
            D9ANDescriptors[i].field_2 = 1;
        }
    }
    modelSoundTablesCollect();
    for (j = 0; j < actorDescriptorCount; j++) {
        if (D9ANDescriptors[j].uniqueId == 0) {
            D9ANDescriptors[j].uniqueId = findFreeDescriptorId();
        }
    }
    func_1508295C(level, 1, 1);
    warpComplete(0);
    func_1508295C(level, 1, 0);
}
