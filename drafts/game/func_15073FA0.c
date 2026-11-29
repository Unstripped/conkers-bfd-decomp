// func_15073FA0 (src/game/game_981E0.c): stage 5: full=213 text=205 reloc=4 shape=86 (D3W, from 417; line count now 498=target): renamed stale D_800BE616/D_800D2104 to multiplayerActive/pathPointTables; 'cur = G98_CUR;' read at the post-moveFlag join with a live use (Q0887) makes uopt PRE the currentActor reload into the func_15143134 block end (target lui a0/lw a0 there) and drops the &currentActor t1 address web; cur reused for the first two multiplayerActive-block reads (h2, 213; h1 cur only in the pos copy 215). Left: cur is its own candidate (move v0,a0 at the join; needs E's LR to end there), first-call arg order (addiu a1,s0,20 first), a3/f0 restore before the a0 reload, heading in v0 (target a1) with li a1,255 placement, t/f ring shifts, one spill slot 56 vs 60 (sp+0x38).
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
    slot = func_15083E0C(cmd);
    if (slot != -1) {
        mode = 1;
        D_800D210C[slot] = 0;
        slot = func_15082A44(&D_800D20FC[slot], slot, 0, 0, 0);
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
                    func_15143134(0, G98_NEW.pos, G98_CUR->field_1D4 + (sp6C << 6));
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
                    obj = func_1503195C(currentActor, 0x64, 0);
                } else {
                    obj = func_1503195C(currentActor, 0x2C, 0);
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
                    func_150F16DC(currentActor, func_150ADA20() & 1, func_150ADA20() & 3, 0xFF, 1);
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
                rnd = (func_150ADA20() & 0xFFF) - 0x800;
                mode = 7;
                func_1505A184((G98_CUR->field_76 + rnd) & 0xFFFF,
                              30.0f - (f32)(s16)(func_150ADA20() % 800U) * D_8009A0E0, 0, &vx2, &vz2, &vy2);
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
