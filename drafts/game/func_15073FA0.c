// func_15073FA0 (src/game/game_981E0.c): stage 5: full=213 text=205 reloc=4 shape=86 (D8AP); renamed stale symbols to current names (findDescriptorIndexById, descriptorActorSlots, actorDescriptors, actorSpawnFromDescriptor, coreNodeFind, matrixTransformOffset, randomU32). Derived rule (uopt_trace -l5/-l6): the target keeps the post-call currentActor reload (PRE'd into the matrixTransformOffset block end, emitted after the a3/f0 caller-save restores) in a0 and reads it directly in the moveFlag block and the first two multiplayerActive statements; 'cur = currentActor' at the join reproduces the PRE but cur (bit 74, adjsave 3.0) interferes with the load candidate (bit 42) and is coloured first (v0), giving 'move v0,a0' and every later ring/FP shift; all-G98_CUR (no cur) loses the PRE and colours the &currentActor lda web in t1 (417). Next: C in which the currentActor load candidate itself is anticipated at the join without a copy variable and with too few loads to colour the lda (fewer explicit currentActor reads, e.g. a sub-struct pointer local); deadsweep 1 round (extra cur sub) only 180 with shape 94 (rejected).
typedef struct G98_3FA0Sub {
    u8 pad0[0x12];
    s16 field_12;
    u8 pad14[0x64];
    u8 field_78;
    u8 pad79[0xF7];
    f32 field_170;
    u8 pad174[0x24];
    u8 field_198;
    u8 pad199[2];
    u8 field_19B;
    u16 field_19C;
} G98_3FA0Sub;

typedef struct G98_3FA0Actor {
    u8 hdr[4];
    u8 kind;
    u8 pad5[0xF];
    f32 pos[3];
    f32 field_20;
    f32 field_24;
    u8 pad28[0x13];
    u8 field_3B;
    f32 field_3C;
    u8 pad40[0x36];
    u16 field_76;
    u8 pad78[2];
    s16 field_7A;
    u8 pad7C[0x12];
    s16 field_8E;
    u8 pad90[0x94];
    u8 field_124;
    u8 field_125;
    u8 pad126[0x19];
    u8 field_13F;
    u8 pad140[0x8A];
    u8 field_1CA;
    u8 pad1CB[1];
    f32 field_1CC;
    u8 pad1D0[4];
    s32 field_1D4;
    u8 pad1D8[0x4A];
    u8 field_222;
    u8 pad223[0xF];
    u8 field_232;
    u8 pad233[0xB1];
    s32 field_2E4;
    u8 pad2E8[0x34];
    G98_3FA0Sub *field_31C;
    u8 pad320[0xC];
} G98_3FA0Actor;

void func_150F16DC(void *, u8, u8, u8, s32);
void func_100100E0(void (*)(void), void *, void *, void *, void *, s32);
void func_15033BDC(void);
extern u8 D_1000EE70[];
extern f32 D_8009A0DC, D_8009A0E0, D_8009A0E4;
extern f32 D_800CC2E4, D_800CC2EC;

#define G98_CUR ((G98_3FA0Actor *)currentActor)
#define G98_NEW (((G98_3FA0Actor *)&actors)[slot])
void func_15073FA0(void) {
    s32 mode;
    s32 slot;
    s32 moveFlag;
    s32 cmd;
    f32 height;
    G98_3FA0Actor *cur;
    s32 sp6C;
    u8 *obj;
    G98_3FA0Sub *sub;
    f32 vx;
    f32 vz;
    f32 vy;
    f32 vx2;
    f32 vz2;
    f32 vy2;
    s32 rnd;
    s16 heading;

    cmd = commandArg & 0xFFFF;
    slot = findDescriptorIndexById(cmd);
    if (slot != -1) {
        mode = 1;
        descriptorActorSlots[slot] = 0;
        slot = actorSpawnFromDescriptor(&actorDescriptors[slot], slot, 0, 0, 0);
        if (slot != 0) {
            slot--;
            G98_NEW.field_124 = currentActorIndex + 1;
            G98_NEW.field_3B = currentActorIndex + 0x96;
            height = 40.0f;
            moveFlag = 1;
            if (G98_CUR->field_1D4 != 0) {
                moveFlag = 0;
                switch (G98_CUR->kind) {
                case 0x75:
                case 0x80:
                    sp6C = 4;
                    break;
                case 0x5A:
                    sp6C = 0x13;
                    break;
                case 0x7B:
                    if (cmd == 0x10) {
                        sp6C = (commandArg >> 16) & 0xFF;
                    } else {
                        moveFlag = 1;
                    }
                    break;
                default:
                    moveFlag = 1;
                    break;
                }
                if (moveFlag == 0) {
                    matrixTransformOffset(0, G98_NEW.pos, G98_CUR->field_1D4 + (sp6C << 6));
                }
            }
            cur = G98_CUR;
            if (moveFlag != 0) {
                G98_NEW.pos[0] = cur->pos[0];
                G98_NEW.pos[1] = cur->pos[1] + 100.0f;
                G98_NEW.pos[2] = cur->pos[2];
            }
            if (multiplayerActive != 0) {
                mode = 5;
                G98_NEW.field_2E4 = cur->field_31C->field_19C;
                cur->field_31C->field_19B = 0;
                G98_CUR->field_31C->field_78 = 0;
                G98_NEW.field_24 = 4.0f;
                sub = G98_CUR->field_31C;
                height = (f32)(0xF0 - sub->field_19C) * 60.0f / 240.0f;
                height += 40.0f;
                if ((commandArg >> 16) & 1) {
                    height = 0.0f;
                }
                if (sub->field_198 != 0) {
                    func_1505A184((s32)((45.0f - sub->field_170) * D_8009A0DC) & 0xFFFF, height * 4.0f, 0, &vx, &vz, &vy);
                    G98_NEW.field_20 = -vz;
                } else {
                    G98_NEW.field_20 = 50.0f;
                }
                if (G98_CUR->kind == 0x75) {
                    obj = coreNodeFind(currentActor, 0x64, 0);
                } else {
                    obj = coreNodeFind(currentActor, 0x2C, 0);
                }
                if (obj != 0) {
                    G98_NEW.field_8E = *(s32 *)(obj + 0x3C);
                    func_100100E0(func_15033BDC, obj, currentActor, D_1000EE70, G98_NEW.hdr, G98_NEW.field_3B);
                }
            }
            sub = G98_CUR->field_31C;
            heading = G98_CUR->field_7A;
            if (sub != 0) {
                heading -= sub->field_12;
            }
            G98_NEW.field_7A = heading;
            G98_NEW.field_76 = heading;
            G98_NEW.field_3C = height;
            G98_NEW.field_1CC = G98_NEW.pos[1];
            if (G98_CUR->kind == 0x4A) {
                mode = 5;
                G98_NEW.field_3C = 0.0f;
                func_151A3390(G98_NEW.hdr, 0xFF);
                *(s16 *)(*(u8 **)(pathPointTables + G98_NEW.field_13F * 4) + 8) = (s32)D_800CC2E4;
                *(s16 *)(*(u8 **)(pathPointTables + G98_NEW.field_13F * 4) + 0xC) = (s32)D_800CC2EC;
            } else if (G98_CUR->kind == 0x7B) {
                if (cmd == 0x10) {
                    mode = 7;
                    *(s16 *)(*(u8 **)(pathPointTables + G98_NEW.field_13F * 4) + 8) = (s32)D_800CC2E4;
                    *(s16 *)(*(u8 **)(pathPointTables + G98_NEW.field_13F * 4) + 0xA) = 0x3D4;
                    *(s16 *)(*(u8 **)(pathPointTables + G98_NEW.field_13F * 4) + 0xC) = (s32)D_800CC2EC;
                    G98_NEW.field_3B = 0xFF - slot;
                    func_1506AC8C(G98_NEW.hdr, 0xC, 0);
                    func_150F16DC(currentActor, randomU32() & 1, randomU32() & 3, 0xFF, 1);
                } else if (cmd == 0xA) {
                    mode = 0xE;
                    G98_NEW.pos[1] = G98_CUR->pos[1];
                } else {
                    mode = 4;
                    G98_NEW.field_3B = 0x12;
                    G98_NEW.pos[1] = 1040.0f;
                    G98_NEW.field_3C = 0.0f;
                }
            } else if (G98_CUR->kind == 0x9A) {
                rnd = (randomU32() & 0xFFF) - 0x800;
                mode = 7;
                func_1505A184((G98_CUR->field_76 + rnd) & 0xFFFF,
                              30.0f - (f32)(s16)(randomU32() % 800U) * D_8009A0E0, 0, &vx2, &vz2, &vy2);
                G98_NEW.pos[0] = G98_NEW.pos[0] - vx2;
                G98_NEW.pos[2] = G98_NEW.pos[2] - vz2;
                G98_NEW.field_3C = G98_CUR->field_3C * D_8009A0E4 + 6.0f;
                G98_NEW.field_125 = 0xFF;
                G98_NEW.field_20 = G98_CUR->field_20;
                G98_NEW.pos[1] = G98_CUR->pos[1] - 40.0f;
                G98_NEW.field_222 = G98_CUR->field_222;
            }
            G98_NEW.field_1CA |= 0x80;
            G98_NEW.field_232 = mode;
        }
    }
}
#undef G98_NEW
#undef G98_CUR
