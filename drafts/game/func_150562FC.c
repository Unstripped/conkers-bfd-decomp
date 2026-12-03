// func_150562FC (src/game/game_83300.c): stage 6: full=14 text=13 reloc=2 shape=14 (reloc = frameSteps vs D_800BE9A0 symbol name; frame/regs/insn count match; park unchanged in src). D8AO lever pass: only the func_1505A184 call block differs. ugen emits register args (lhu $4 first), stack args, then pre-call saves t0,t1,t2,f18; as1 hoists 'lhu a0' into the preceding bnel slot and, with the lhu in the same as1 block, schedules the saves reversed (f18,t2,t1,t0) ahead of a1/a2. Target: bnel slot = 'addiu t4,sp,108' (&offZ stack argument), then addiu t5/sw 20/sw 16, lhu a0, lw a1, li a2, addiu a3, sw t0,t1,t2, jal, swc1 f18: the target's join block starts with the stack-argument address setup. as1probe: label after the lhu (rec 451) or before the saves (rec 460) -> 6 (saves fixed, lhu still hoisted); 3-round greedy scan finds nothing further. Tried: block-scoped pointer temps for &offZ/&offY or a u16 angle temp (Q0801), call inside/after its own typedef scope or a {f32 *pz;} scope: each +1 insn (27; any record change after the join label costs the bnel fill). Park carries 5 FAKE + 2 LAYOUT + untagged scope/do-while steers: a match would still exceed the 2-FAKE limit.
struct Game83300Actor;
struct Game83300State585F0;

typedef struct D3UAnimSub {
    u16 anim;
    u8 speed;
    u8 pad3;
} D3UAnimSub;

typedef struct D3UAnimRec {
    u8 pad0[0xA];
    D3UAnimSub sub[3];
    u8 pad16[2];
} D3UAnimRec;

typedef struct D3UBlock {
    u8 pad0[0x1A];
    s16 field1A;
} D3UBlock;

typedef struct D3ULink {
    u8 pad0[0x240];
    D3UBlock block240;
} D3ULink;

typedef struct D3UActor {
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
    D3ULink *link;
    u8 pad1D8[0x44];
    u16 timer;
} D3UActor;

extern struct127 actors[];
extern u8 currentActorIndex;
extern u8 frameSteps;
extern u8 levelJustLoaded;
extern void *modelDataTable[];
extern f32 D_80099448;
extern f32 D_8009944C;
u8 func_150599C8(struct Game83300State585F0 *, u8, u16);
void func_1505A184(u16, f32, f32, f32 *, f32 *, f32 *);
void actorStartAnimation(struct Game83300Actor *, u16, f32, f32, f32, f32, s32);
u32 actorFindAnimationIndex(s32, void *);
void func_150649A0(u32, u32);

void func_150562FC(D3UActor *arg0) {
    void *ptr;
    D3UAnimRec *anims;
    D3UBlock *blk;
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
    D3UActor *other;

    slot = arg0->field13D - 0x64;
    if (0) {
        actorFindAnimationIndex(0, &slot); // FAKE: dead escape keeps slot memory-resident (target sb/lbu home)
    }
    flag = 0;
    limit = 5.0f;
    arg0->field125 = 0x1E;
    other = (D3UActor *)&actors[slot];
    variant = 0;
    sfx = 0xD;
    arg0->field180 = other->field180;
    arg0->field1CC = arg0->y;
    arg0->field24 = 4.5f;
    arg0->field20 = 0; // FAKE: int-0 spelling keeps this single-use zero out of the shared 0.0f constant web
    if (arg0->timer < 0x1E) {
        arg0->timer += frameSteps;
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
        tmp = other->field84; limit = 16.0f; // LAYOUT: one line lets as1 put li.s 16.0 before the field84 load
        flag = 1;
        if (tmp == 0x286) {
            variant = 2;
        }
        if (tmp == 0x27E) {
            variant = 1;
        }
    }
    animIdx = actorFindAnimationIndex(sfx, arg0);
    ptr = modelDataTable[arg0->id];
    anims = *(D3UAnimRec **)((u8 *)ptr - 8);
    if (other->kind == 1 && other->modeAD != 0) {
        arg0->field5C = 4;
        flag = 1; if (anims[animIdx].sub[1].anim != 0) { // LAYOUT: one line lets as1 put the index addu before the flag store
            variant = 1;
        }
    }
    tmp = arg0->timer;
    if (tmp < 0x14) {
        blend = (f32)(u32)tmp / 50.0f;
        if (levelJustLoaded != 0) {
            blend = 1.0f;
        }
    } else {
        blend = D_80099448;
    }
    offX = (f32)arg0->field10F;
    {
        typedef s32 D3UBar;

        func_150599C8((struct Game83300State585F0 *)arg0, 0x10, other->angle + (arg0->field13E << 8));
        if (other->link != 0) {
            climb = (f32)(arg0->field10C / 100);
            if (other->kind != 0x15) {
                tmp = arg0->timer;
                blk = &other->link->block240;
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
            animIdx = actorFindAnimationIndex(0x39, arg0);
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
    }
    func_1505A184(other->angle, offX, 0, &offX, &offZ, &offY);
    destX = other->x + offX;
    destZ = other->z + offZ;
    arg0->x = arg0->x + (destX - arg0->x) * blend;
    arg0->z = arg0->z + (destZ - arg0->z) * blend;
    {
        typedef s32 D3UBar2;

        animSpeed = (f32)anims[animIdx].sub[variant].speed;
        do {
        } while (0);
        animSpeed /= 100.0f;
        actorStartAnimation((struct Game83300Actor *)arg0, anims[animIdx].sub[variant].anim,
                      animSpeed, limit, 0, 0, 0);
    }
    if (flag != 0) {
        arg0->field65 = slot + 1;
        arg0->field101 |= 4;
    } else {
        arg0->field65 = 0;
    }
}
