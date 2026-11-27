// func_1505B9C4 (src/game/game_83300.c): stage 3: full=409 text=408 reloc=8 shape=175; 542 vs 533 insns, frame 0x70 vs 0x68 (target keeps &buf as coloured var p at 0x3C; here uopt folds it into a temp slot), currentActor/Index lui/addiu address CSE not reproduced; draft needs func_10010630 prototype changed to void* (later decl uses Game83300DispatchState*) and uses goto skip
typedef struct G83BBlock {
    u8 pad0[0x1A];
    s16 field1A;
} G83BBlock;

typedef struct G83BLink {
    u8 pad0[0x240];
    G83BBlock block240;
} G83BLink;

typedef struct G83BState {
    u8 pad0[0x4E];
    u8 field4E;
    u8 pad4F[5];
    u8 field54;
    u8 pad55[0x16];
    u8 field6B;
    u8 pad6C[0x29];
    u8 field95;
    u8 pad96[2];
    u8 field98;
} G83BState;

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
    u8 pad2C[0xE];
    u8 field3A;
    u8 field3B;
    f32 field3C;
    u8 pad40[0x1C];
    s32 field5C;
    u8 pad60[0x5];
    u8 field65;
    u8 pad66[0x10];
    u16 angle76;
    u8 pad78[0x2];
    u16 angle;
    u8 pad7C[0x8];
    u16 field84;
    u8 pad86[0x27];
    u8 modeAD;
    u8 padAE[0x16];
    f32 fieldC4;
    u8 padC8[0x8];
    u8 fieldD0;
    u8 padD1[0x27];
    u32 flagsF8;
    u8 padFC[0x4];
    u8 field100;
    u8 field101;
    u8 pad102[0x2];
    u8 field104;
    u8 field105;
    u8 field106;
    u8 field107;
    u8 field108;
    u8 field109;
    u8 field10A;
    u8 field10B;
    s16 field10C;
    u8 pad10E[0x1];
    u8 field10F;
    u8 pad110[0x14];
    u8 field124;
    u8 field125;
    u8 pad126[0x11];
    u8 field137;
    u8 pad138[0x4];
    u8 field13C;
    u8 field13D;
    u8 field13E;
    u8 pad13F[0x41];
    f32 field180;
    u8 pad184[0x46];
    u8 field1CA;
    u8 pad1CB[0x1];
    f32 field1CC;
    u8 pad1D0[0x4];
    G83BLink *link;
    u8 pad1D8[0x40];
    s32 field218;
    u16 timer;
    u8 pad21E[0x14];
    u8 field232;
    u8 pad233[0x6];
    u8 field239;
    u8 pad23A[0x1];
    u8 field23B;
    u8 pad23C[0xC0];
    u8 field2FC;
    u8 pad2FD[0x1F];
    G83BState *state31C;
} G83BActor;

extern u8 actors[];
extern u8 currentActorIndex;
u32 func_1505E7CC(s32, void *);
s32 func_1505A630(f32, f32, s32);

typedef struct G83BEntry {
    u8 flags0;
    u8 pad1[3];
    s32 command4;
    u8 field8;
    u8 pad9[6];
    u8 flagsF;
    u8 field10;
    u8 pad11[3];
    f32 field14;
    f32 field18;
    f32 field1C;
    u8 field20;
    u8 pad21;
    u8 field22;
    u8 pad23;
    u16 flags24;
    u8 pad26[2];
} G83BEntry;

extern void *currentActor;
extern u8 D_800BE616;
extern u8 D_800CC5EC[];
extern f32 D_800CC270;
extern f32 D_800CC274;
extern f32 D_800CC278;
extern f32 D_80099518;
extern u16 D_800D1582;
extern s32 commandArg;
extern void (*D_80086694[])(G83BActor *, G83BActor *, u8 *);
f32 func_1506AD30(void *, f32, u8);
void func_151AE264(void *);
void func_151E5FF4(void *, void *, u8);
void func_15169070(s32, s32, s32, u8);
s32 func_1506E46C(u8 *, s32 *, s32);
void func_1505E874(u8, void *);
void func_10010630(u16, void *, s32, s32, s32);

void func_1505B9C4(s32 *arg0, void *arg1, void *arg2, void *arg3, s32 arg4, s32 arg5, s32 arg6) {
    u8 b;
    s32 actorIdx;
    G83BActor *prev;
    u8 savedIdx;
    G83BActor *peer;
    G83BState *state;
    s32 sel;
    s32 amount;
    struct {
        void *actor;
        u8 field4;
    } buf;
    s32 p;
    G83BEntry *entryB;
    G83BActor *dst;
    G83BEntry *entryA;

#define G83B_SRC ((G83BActor *)arg0)
    dst = arg1;
    entryB = (G83BEntry *)((u8 *)arg3 + ((u8 *)&arg4)[3] * 0x28);
    if (entryB->flags0 & 0x80) {
        b = entryB->flags0 & 0x7F;
        entryA = (G83BEntry *)((u8 *)arg2 + ((u8 *)&arg4)[3] * 0x28);
    } else {
        entryA = (G83BEntry *)((u8 *)arg2 + ((u8 *)&arg4)[3] * 0x28);
        b = entryA->flags0 & 0x7F;
    }
    dst->field10B = 0;
    if ((entryA->flags24 & 1) && dst->field104 != 0) {
        ((u8 *)&arg6)[3] = 0;
    }
    if (!(entryB->flagsF & 0x40)) {
        dst->angle76 = entryB->field10 * 256 + G83B_SRC->angle76;
        if (entryA->flags24 & 0x10) {
            dst->angle76 = func_1505A630(dst->x - G83B_SRC->x, G83B_SRC->z - dst->z, 0);
        }
        if (G83B_SRC->id == 0x44) {
            dst->angle76 = 0;
        }
    }
    if ((entryB->flagsF | entryA->flagsF) & 0x20) {
        dst->field10B |= 2;
    }
    dst->field3A = 0;
    amount = dst->field1CA;
    dst->field109 = entryB->field20;
    dst->field20 = entryB->field18;
    dst->field3C = entryB->field14;
    dst->field24 = entryB->field1C;
    dst->field100 &= 0xD6;
    sel = entryB->flagsF & ((u8 *)&arg6)[3];
    if (sel < amount) {
        dst->field1CA = amount - sel;
    } else {
        dst->field1CA = 0;
    }
    if (dst->kind == 1) {
        prev = currentActor;
        savedIdx = currentActorIndex;
        currentActor = dst;
        currentActorIndex = ((u8 *)dst - actors) / 0x32C;
        state = ((G83BActor *)(actors + currentActorIndex * 0x32C))->state31C;
        if (state->field4E != 2) {
            state->field4E = 0;
        }
        func_1506AD30(dst, 800.0f, 1);
        currentActor = prev;
        currentActorIndex = savedIdx;
        dst->flagsF8 &= 0xFEFF7FFF;
        dst->state31C->field95 = 0;
        dst->state31C->field6B = 0;
        state = dst->state31C;
        if (state->field98 != 0) {
            func_151AE264(dst);
            state = dst->state31C;
        }
        state->field54 = 0;
        dst->field137 = 0;
        if (dst->field65 != 0) {
            peer = (G83BActor *)(actors + (u8)(dst->field65 - 1) * 0x32C);
            if ((peer->id == 0x8A || peer->id == 0x23) && dst->field1CA != 0 &&
                (D_800BE616 == 0 || !(30.0f < dst->field20))) {
                goto skip;
            }
            sel = peer->id == 0x8A;
            if (peer->id == 0x23) {
                sel = 0xA;
            }
            if (peer->id == 0xC) {
                sel = 0xF;
            }
            if (sel != 0) {
                peer->field232 = sel;
                peer->field218 = 0;
            }
            peer->field2FC = 0;
            peer->field13C = 0;
            dst->field239 = 0;
            dst->field65 = 0;
        }
    }
skip:
    sel = entryB->field8;
    if (sel == 0) {
        sel = entryA->field8;
    }
    if (b != 0x27) {
        D_80086694[sel](G83B_SRC, dst, &b);
    }
    if (D_800BE616 != 0) {
        func_151E5FF4(G83B_SRC->field124 != 0 ? (G83BActor *)(actors + (G83B_SRC->field124 - 1) * 0x32C) : G83B_SRC, dst, b);
    }
    p = (s32)&buf;
    buf.actor = G83B_SRC;
    buf.field4 = G83B_SRC->field3B;
    func_15169070(0, 0x68, p, 2);
    buf.actor = dst;
    buf.field4 = dst->field3B;
    func_15169070(0, 0x68, p, 2);
    if (entryA->command4 != 0) {
        commandArg = entryA->command4;
        if (func_1506E46C((u8 *)dst, &commandArg, 0) != 0) {
            func_10010630(D_800D1582, dst, 0x6D60, 0x12C, 0x708);
        }
    } else if (entryB->command4 != 0) {
        commandArg = entryB->command4;
        if (func_1506E46C((u8 *)dst, &commandArg, 0) != 0) {
            func_10010630(D_800D1582, dst, 0x6D60, 0x12C, 0x708);
        }
    }
    G83B_SRC->field107 = 0x3C;
    if (D_800BE616 == 0 || dst->kind != 1) {
        dst->timer = 0;
    }
    if (entryA->flags24 & 0x100) {
        dst->field218 = 0;
    }
    dst->fieldD0 = 0;
    if (G83B_SRC->field124 != 0) {
        dst->field10A = G83B_SRC->field124 + 0x7F;
    } else {
        dst->field10A = currentActorIndex | 0x80;
    }
    actorIdx = arg5 - 1;
    G83B_SRC->field108 = actorIdx | 0x80;
    if (b != 0x27) {
        if ((entryA->flags24 & 0x40) && dst->kind == 1) {
            *(u16 *)(*(u8 **)(D_800CC5EC + actorIdx * 0x32C) + 0x46) = 0x1F40;
        } else {
            dst->field104 = 0xFE;
            if (dst->field23B != 0) {
                b = dst->field23B;
            }
            dst->field105 = 0;
            dst->field106 = func_1505E7CC(b, dst);
            dst->field84 = 0xFFFF;
            func_1505E874(actorIdx, dst);
            if (entryA->flags24 & 0x200) {
                dst->field10B |= 0x20;
            }
            if (dst->field20 > 0.0f) {
                dst->field28 += D_80099518;
            }
            if (entryA->flags24 & 8) {
                dst->field10B |= 0x40;
                D_800CC270 = G83B_SRC->x;
                D_800CC274 = G83B_SRC->z;
                D_800CC278 = G83B_SRC->y;
            }
        }
        if (entryA->flags24 & 2) {
            dst->field10B |= 0x80;
        }
    }
    if ((entryA->flags24 & 0x400) || (entryB->flags24 & 0x400)) {
        dst->field10B |= 4;
    }
    if (entryA->field22 & 0x80) {
        dst->field125 = entryA->field22 & 0x3F;
    }
#undef G83B_SRC
}
