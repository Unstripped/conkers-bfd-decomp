// func_150169A0 (src/game/game_43D00.c): stage 3: full=440 text=430 reloc=16 shape=56; 548 vs 545 objdump lines (482 vs 478 insns). D10B lever pass: lever (b) (the four externs/prototypes moved above the function) changes nothing (440 = 440): extern/prototype declaration order does not number uopt candidates. Hoist diagnosis (as1probe ucode): uopt's code motion inserts E = lda actors; lod i; ldc 812; mpy; ixa into $a3 between the call's rpar and cup, i.e. at the end of the then-arm's first block (the cup ends it), which Chow-style PRE does only when E is partially available at the arm through the repaired back edge (i++ injury): the target's E stays at its use, so its E is not repairable there. Still hoisted (mini harness .scratch/D10B/mini/run.sh + D9X t3*): pointer sum (T *)actors + i (cfe mpy+add, not ixa), actors + i*sizeof, (u32)/(s32) integer address sums, ((T *)&actors[0])[i], second loop reusing i, dead i = 0 after the loop, do-while/top-tested loops; only casts/no loop/continue/arg-only keep it at the use. Level reload: piece 285 (blocks 1..11) has 1 use, adjsave 0; a second use (dead if (level) {}) colours it but in v0 (first fit, forbidden only a0/a1/s0): the target's a2 needs v0 and v1 occupied over the switch, source unknown; phantom func_15004F30(level) worse (455). Index-first descriptor sums (cnt + D10BDescriptors, cnt*48 + actorDescriptors) +1. Next: find what occupies v0/v1 across the level switch in the target, and a non-repairable spelling of the actors[i] product.
/* The first four declarations already exist in game_43D00.c right after this function's GLOBAL_ASM line: move them above it, do not duplicate. */
void *func_10003C40(s32, s32, s32, s32);
void func_100226F0(void *, s32);
extern s8 playerActorCount;
extern u8 D_800D2101;
typedef struct D10BDescriptor {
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
} D10BDescriptor;

#define D10BDescriptors ((D10BDescriptor *)actorDescriptors)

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
    actorDescriptorCount = size / sizeof(D10BDescriptor);
    D_800D2101 = actorDescriptorCount;
    actorDescriptorCount += func_1502B8E0(&D10BDescriptors[actorDescriptorCount], 0, 2, 0xE, level) / sizeof(D10BDescriptor);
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
            D10BDescriptors[i].field_2 = 0;
            switch (kind) {
                case 0:
                    if (currentLevel == 0x36 || currentLevel == 0x3A || currentLevel == 0x40) {
                        D10BDescriptors[i].model = 0x96;
                    } else {
                        D10BDescriptors[i].model = 0;
                    }
                    break;
                case 0x10:
                    D10BDescriptors[i].model = 0x96;
                    break;
                case 1:
                    D10BDescriptors[i].model = 0x3B;
                    break;
                case 2:
                    D10BDescriptors[i].model = 0x98;
                    break;
                case 3:
                    D10BDescriptors[i].model = 0x75;
                    break;
                case 4:
                    D10BDescriptors[i].model = 0x80;
                    break;
                case 0x25:
                    D10BDescriptors[i].model = 0xB0;
                    D10BDescriptors[i].field_24 = 0.6f;
                    D10BDescriptors[i].field_20 = D10BDescriptors[i].field_24;
                    break;
                case 0x26:
                    D10BDescriptors[i].model = 0xB1;
                    D10BDescriptors[i].field_24 = 0.6f;
                    D10BDescriptors[i].field_20 = D10BDescriptors[i].field_24;
                    break;
                case 0x27:
                    D10BDescriptors[i].model = 0xB2;
                    break;
                case 0x28:
                    D10BDescriptors[i].model = 0xB4;
                    break;
                case 0x21:
                    D10BDescriptors[i].model = 0x9F;
                    break;
                case 0x22:
                    D10BDescriptors[i].model = 0xA0;
                    break;
                case 0xB:
                    D10BDescriptors[i].model = 0x88;
                    break;
                case 0x23:
                    D10BDescriptors[i].model = 0x9B;
                    D10BDescriptors[i].state = 0x15;
                    break;
                case 0x24:
                    D10BDescriptors[i].model = 0x9A;
                    D10BDescriptors[i].state = 0x15;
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
                    D10BDescriptors[i].model = 0x9C;
                    break;
                case 0x1D:
                case 0x1E:
                case 0x1F:
                case 0x20:
                    D10BDescriptors[i].model = 0x9D;
                    break;
                case 0xC:
                case 0xD:
                case 0xE:
                case 0xF:
                    D10BDescriptors[i].model = 0x90;
                    if (i < humanPlayerCount) {
                        D10BDescriptors[i].state = 1;
                    } else {
                        D10BDescriptors[i].state = 0xC;
                    }
                    D10BDescriptors[i].flags_18 |= 4;
                    D10BDescriptors[i].field_D = 0xD;
                    break;
                case 8:
                    D10BDescriptors[i].model = 0x77;
                    D10BDescriptors[i].state = 0x1E;
                    D10BDescriptors[i].field_10 = 0xAA;
                    if (i >= humanPlayerCount) {
                        D10BDescriptors[i].field_D = 3;
                    } else {
                        D10BDescriptors[i].field_D = 1;
                    }
                    D10BDescriptors[i].flags_18 |= 0x180000;
                    D10BDescriptors[i].field_E |= 0x80;
                    break;
                case 0xA:
                    D10BDescriptors[i].model = 0x77;
                    D10BDescriptors[i].state = 0x25;
                    D10BDescriptors[i].field_10 = 0xA8;
                    D10BDescriptors[i].field_D = 3;
                    D10BDescriptors[i].flags_18 |= 0x100000;
                    break;
                case 9:
                    D10BDescriptors[i].model = 0x53;
                    D10BDescriptors[i].state = 0x1F;
                    D10BDescriptors[i].field_10 = 0xA8;
                    D10BDescriptors[i].field_D = 2;
                    D10BDescriptors[i].field_20 = 0.7f;
                    D10BDescriptors[i].field_24 = 0.7f;
                    D10BDescriptors[i].flags_18 |= 1;
                    break;
            }
            if (currentLevel == 0x33 || currentLevel == 0x32) {
                D10BDescriptors[i].flags_18 |= 0x4000000;
            }
            D10BDescriptors[i].x = ((struct127 *)actors)[i].x_position;
            D10BDescriptors[i].y = ((struct127 *)actors)[i].y_position;
            D10BDescriptors[i].z = ((struct127 *)actors)[i].z_position;
            D10BDescriptors[i].angle = ((struct127 *)actors)[i].movingAngle >> 8;
        } else {
            D10BDescriptors[i].field_2 = 1;
        }
    }
    modelSoundTablesCollect();
    for (j = 0; j < actorDescriptorCount; j++) {
        if (D10BDescriptors[j].uniqueId == 0) {
            D10BDescriptors[j].uniqueId = findFreeDescriptorId();
        }
    }
    func_1508295C(level, 1, 1);
    warpComplete(0);
    func_1508295C(level, 1, 0);
}
