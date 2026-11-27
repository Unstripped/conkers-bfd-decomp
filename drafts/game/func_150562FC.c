// func_150562FC (src/game/game_83300.c): stage 5: full=41 text=40 reloc=0 shape=35; alloc/frame match (frame 0x88, sfx a2, ptr v1, anims a3, blend f18); left: as1 schedule (0x5E arm mtc1/lhu, addu/sw, D_800BE9B4 lui, call-arg spill order), blk addiu a0,v1,0x240 folded, div.s in-place f16 (named animSpeed -> f0 steals x/z regs)
struct Game83300Actor;
struct Game83300State585F0;

typedef struct G83BAnimSub {
    u16 anim;
    u8 speed;
    u8 pad3;
} G83BAnimSub;

typedef struct G83BAnimRec {
    u8 pad0[0xA];
    G83BAnimSub sub[3];
    u8 pad16[2];
} G83BAnimRec;

typedef struct G83BBlock {
    u8 pad0[0x1A];
    s16 field1A;
} G83BBlock;

typedef struct G83BLink {
    u8 pad0[0x240];
    G83BBlock block240;
} G83BLink;

typedef struct G83BActor {
    s32 kind;
    u8 id;
    u8 pad5[0xF];
    f32 x;
    f32 y;
    f32 z;
    f32 field20;
    f32 field24;
    f32 field28;
    u8 pad2C[0x10];
    f32 field3C;
    u8 pad40[0x1C];
    s32 field5C;
    u8 pad60[5];
    u8 field65;
    u8 pad66[0x14];
    u16 angle;
    u8 pad7C[8];
    u16 field84;
    u8 pad86[0x27];
    u8 modeAD;
    u8 padAE[0x16];
    f32 fieldC4;
    u8 padC8[0x39];
    u8 field101;
    u8 pad102[0xA];
    s16 field10C;
    u8 pad10E;
    u8 field10F;
    u8 pad110[0x15];
    u8 field125;
    u8 pad126[0x17];
    u8 field13D;
    u8 field13E;
    u8 pad13F[0x41];
    f32 field180;
    u8 pad184[0x48];
    f32 field1CC;
    u8 pad1D0[4];
    G83BLink *link;
    u8 pad1D8[0x44];
    u16 timer;
} G83BActor;

extern u8 actors[];
extern u8 currentActorIndex;
extern u8 D_800BE9A0;
extern u8 D_800BE9B4;
extern void *D_800D1588[];
extern f32 D_80099448;
extern f32 D_8009944C;
u8 func_150599C8(struct Game83300State585F0 *, u8, u16);
void func_1505A184(u16, f32, f32, f32 *, f32 *, f32 *);
void func_1505E650(struct Game83300Actor *, s32, f32, f32, f32, f32, s32);
u32 func_1505E7CC(s32, void *);
void func_150649A0(u32, u32);

void func_150562FC(G83BActor *arg0) {
    void *ptr;
    G83BAnimRec *anims;
    G83BBlock *blk;
    u32 animIdx;
    f32 climb;
    f32 offX;
    f32 offZ;
    f32 offY;
    f32 destX;
    u8 slot;
    f32 blend;
    s32 variant;
    s32 flag;
    s32 sfx;
    f32 limit;
    f32 destZ;
    f32 animSpeed;
    s32 tmp;
    G83BActor *other;

    slot = arg0->field13D - 0x64;
    if (0) {
        func_1505E7CC(0, &slot); // FAKE: dead escape keeps slot memory-resident (target sb/lbu home)
    }
    flag = 0;
    limit = 5.0f;
    arg0->field125 = 0x1E;
    other = (G83BActor *)(actors + slot * 0x32C);
    variant = 0;
    sfx = 0xD;
    arg0->field180 = other->field180;
    arg0->field1CC = arg0->y;
    arg0->field24 = 4.5f;
    arg0->field20 = 0; // FAKE: int-0 spelling keeps this single-use zero out of the shared 0.0f constant web
    if (arg0->timer < 0x1E) {
        arg0->timer += D_800BE9A0;
    }
    if (arg0->id == 0x57) {
        arg0->field5C = 9;
        if (arg0->timer < 0xA) {
            return;
        }
        tmp = other->field84;
        flag = 1;
        if (tmp == 0x114) {
            sfx = 0x24;
        }
        if (tmp == 0x116) {
            variant = 1;
        }
        if (tmp == 0x117) {
            variant = 2;
        }
        func_150649A0(slot, currentActorIndex);
    } else if (arg0->id == 0x8C) {
        arg0->field5C = 4;
        if (arg0->timer < 0xA) {
            return;
        }
        tmp = other->field84;
        flag = 1;
        if (tmp == 0x1A6) {
            variant = 1;
        }
        if (tmp == 0x1A7) {
            variant = 2;
        }
        func_150649A0(slot, currentActorIndex);
    } else if (arg0->id == 0xA8 || arg0->id == 0xA9) {
        arg0->field5C = 9;
        tmp = other->field84;
        flag = 1;
        if (tmp == 0x1B0) {
            variant = 1;
        }
        if (tmp == 0x1B1) {
            variant = 2;
        }
    } else if (arg0->id == 0x5E) {
        arg0->field5C = 9;
        tmp = other->field84;
        limit = 16.0f;
        flag = 1;
        if (tmp == 0x286) {
            variant = 2;
        }
        if (tmp == 0x27E) {
            variant = 1;
        }
    }
    animIdx = func_1505E7CC(sfx, arg0);
    ptr = D_800D1588[arg0->id];
    anims = *(G83BAnimRec **)((u8 *)ptr - 8);
    if (other->kind == 1 && other->modeAD != 0) {
        arg0->field5C = 4;
        flag = 1;
        if (anims[animIdx].sub[1].anim != 0) {
            variant = 1;
        }
    }
    tmp = arg0->timer;
    if (tmp < 0x14) {
        blend = (f32)(u32)tmp / 50.0f;
        if (D_800BE9B4 != 0) {
            blend = 1.0f;
        }
    } else {
        blend = D_80099448;
    }
    offX = (f32)arg0->field10F;
    func_150599C8((struct Game83300State585F0 *)arg0, 0x10, other->angle + (arg0->field13E << 8));
    ptr = other->link;
    if (ptr != 0) {
        climb = (f32)(arg0->field10C / 100);
        if (other->kind != 0x15) {
            tmp = arg0->timer;
            blk = &((G83BLink *)ptr)->block240;
            if (tmp >= 7) {
                arg0->y = (f32)blk->field1A;
                if (tmp < 0xE) {
                    climb = (f32)(u32)tmp / 14.0f * climb;
                }
                arg0->y = arg0->y + climb;
            }
            if (arg0->id == 0xE) {
                arg0->fieldC4 = 0; // FAKE: int-0 spelling (separate constant web)
            } else if (arg0->id == 0x13) {
                offX = 204.0f;
                arg0->fieldC4 = 0; // FAKE: int-0 spelling (separate constant web)
            }
        }
    }
    if (other->kind == 0x15) {
        animIdx = func_1505E7CC(0x39, arg0);
        arg0->angle = other->angle;
        arg0->y = other->y - 10.0f;
        if (arg0->field28 > 100.0f && arg0->timer >= 0x15) {
            variant = 1;
        } else {
            limit = 0; // FAKE: int-0 spelling (separate constant web)
        }
        offX = 0.0f;
        arg0->fieldC4 = arg0->fieldC4 + (other->fieldC4 - arg0->fieldC4) * D_8009944C;
        arg0->field3C = 0.0f;
    }
    func_1505A184(other->angle, offX, 0, &offX, &offZ, &offY);
    destX = other->x + offX;
    destZ = other->z + offZ;
    arg0->x = arg0->x + (destX - arg0->x) * blend;
    arg0->z = arg0->z + (destZ - arg0->z) * blend;
    animSpeed = (f32)anims[animIdx].sub[variant].speed;
    func_1505E650((struct Game83300Actor *)arg0, anims[animIdx].sub[variant].anim,
                  animSpeed / 100.0f, limit, 0, 0, 0);
    if (flag != 0) {
        arg0->field65 = slot + 1;
        arg0->field101 |= 4;
    } else {
        arg0->field65 = 0;
    }
}
