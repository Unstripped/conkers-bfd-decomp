// func_15060F28 (src/game/game_83300.c): stage 6: full=2 text=2 reloc=0 shape=0 (D3F, unchanged from G83Near); only header copy a2 vs v1. Adjsave (Q1417 bucket formula) from uopt_trace -l 5: ILOD actor->header 2.5 (v0), u16 flags phantom 2.0 (takes v1), slot 1.67 (a0), cvt flags 1.5 (a1), header 1.0 (a2). Phantom interferes with header, slot and cvt, so header=v1 needs no phantom + header>slot (S>=4 at n<=5) + ILOD>slot: total refs short by one. Tried: header assigned in the else arm (h1: regs right, but as1 leaves move v1,v0 in bb14's delay slot instead of bb12's stall, also with move/andi swapped by as1probe), 78-variant grid (null test expr/var/assign x header position x flags/arm1/arm3 header-vs-actor->header x u16/s32/none: best = base), deadsweep --rounds 1 --extra header flags slot (1302 variants, none), permuter 570s (no improvement). Next: a different source structure for the flags/header block (two webs, copy in bb12).
typedef struct D3FCleanupHeader {
    u16 flags;
    u8 released;
} D3FCleanupHeader;
typedef struct D3FCleanupChild {
    u8 pad0[0x11C];
    s32 allocation;
} D3FCleanupChild;
typedef struct D3FCleanupActor {
    u8 pad0[5], kind, pad6[0x139], slot, pad140[4];
    D3FCleanupHeader *header;
    u8 pad148[0x90];
    s32 allocation1D8;
    u8 pad1DC[0x84];
    s32 allocation260;
    u32 allocations[3];
    u8 pad270[0x60];
    s32 allocation2D0;
    u8 *effect;
    u8 pad2D8[0x2C];
    s32 viewAllocations[4];
    u32 allocation314;
    u8 pad318[4];
    u32 child;
    u8 pad320[4];
    s32 allocation324;
} D3FCleanupActor;

s32 actorReleaseEffects(void *);
void func_151695F0(void *, u8);
void func_15084558(void *);
void func_150626EC(s32, s32);
void func_1504AF10(void *, s32, s32);
void func_1503E260(s32);
void func_10004074(s32);
void func_100043B4(s32, s32);
void func_10010AA8(u8 *);
s32 func_150303E4(void *);
void func_15060D54(Game83300ActorLink *);
void func_15188AD0(s32);
void func_1505F188(u32);
extern u8 *D_800D210C;
extern u8 actors[];
extern s32 maxPlayerIndex;

void func_15060F28(u8 *arg0, s32 arg1) {
    D3FCleanupActor *actor;
    D3FCleanupHeader *header;
    u8 *entry;
    s32 slot;
    u16 flags;
    s32 allocation;
    u8 *effect;

    actor = (D3FCleanupActor *)arg0;
    actorReleaseEffects(arg0);
    func_151695F0(arg0, 0);
    if (actor->kind != 2 && actor->kind != 3) {
        func_15084558(arg0);
        func_150626EC((s32)arg0, arg1);
    }
    if (arg1 == 1) {
        func_1504AF10(arg0, 1, 0);
        func_1503E260((arg0 - (u8 *)&actors) / 0x32C);
    }
    slot = actor->slot;
    if (slot != 0xFF) {
        if (arg1 != 2) {
            if (actor->header != 0) {
                header = actor->header;
                flags = actor->header->flags;
                if (flags & 0x20) {
                    actor->header->released = 1;
                    D_800D210C[actor->slot] = 0;
                } else if (flags & 1) {
                    D_800D210C[slot] = 0;
                } else {
                    header->released = 1;
                    {
                        u8 *entry = actor->slot + D_800D210C;
                        *entry &= 0x80;
                    }
                }
            } else {
                entry = slot + D_800D210C;
                *entry &= 0x80;
            }
        } else {
            D_800D210C[slot] = 0;
        }
    }
    if (actor->allocation260 != 0) func_10004074(actor->allocation260);
    if (actor->allocations[0] != 0) func_10004074(actor->allocations[0]);
    if (actor->allocations[1] != 0) func_10004074(actor->allocations[1]);
    if (actor->allocations[2] != 0) func_10004074(actor->allocations[2]);
    if (actor->allocation1D8 != 0) func_10004074(actor->allocation1D8);
    effect = actor->effect;
    if (effect != 0) effectNodeDestroy(effect);
    if (actor->viewAllocations[0] != 0) {
        arg1 = 0;
        if (maxPlayerIndex >= 0) {
            do {
                func_100043B4(actor->viewAllocations[arg1], 4);
                arg1 = (arg1 + 1) & 0xFF;
            } while (maxPlayerIndex >= arg1);
        }
    }
    if (actor->allocation314 != 0) func_100043B4(actor->allocation314, 4);
    if (actor->allocation2D0 != 0) func_10004074(actor->allocation2D0);
    if (actor->allocation324 != 0) func_10004074(actor->allocation324);
    if (actor->child != 0) {
        if (((D3FCleanupChild *)actor->child)->allocation != 0) func_10004074(((D3FCleanupChild *)actor->child)->allocation);
    }
    func_10010AA8(arg0);
    func_150303E4(arg0);
    func_15060D54((Game83300ActorLink *)arg0);
    func_15188AD0((s32)arg0);
    if (actor->child != 0) func_10004074(actor->child);
    func_1505F188((u32)arg0);
}
