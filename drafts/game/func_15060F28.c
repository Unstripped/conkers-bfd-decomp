// func_15060F28 (src/game/game_83300.c): stage 6: full=4 text=4 reloc=0 shape=0; scoped u8 *entry in the third arm (.bgnb barrier) fixes the b-delay-slot fill (7->4); left: actor->header load v0 / header copy v1 swapped. header/actor->header use mixes 7-14 (flags/arm1 via actor->header + arm3 via header gives the right copy direction but slot/flags/header colours a0/a1/v1 permuted, 10; decl order neutral). variants.py scan best 4. Types renamed *X to avoid clashing with the stale file typedefs.
typedef struct Game83300CleanupHeaderX {
    u16 flags;
    u8 released;
} Game83300CleanupHeaderX;
typedef struct Game83300CleanupChildX {
    u8 pad0[0x11C];
    s32 allocation;
} Game83300CleanupChildX;
typedef struct Game83300CleanupActorX {
    u8 pad0[5], kind, pad6[0x139], slot, pad140[4];
    Game83300CleanupHeaderX *header;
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
} Game83300CleanupActorX;

s32 func_1514D310(void *);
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
extern u8 *D_800D210C;

void func_15060F28(u8 *arg0, s32 arg1) {
    Game83300CleanupActorX *actor;
    Game83300CleanupHeaderX *header;
    u8 *entry;
    s32 slot, flags;
    s32 allocation;
    u8 *effect;

    actor = (Game83300CleanupActorX *)arg0;
    func_1514D310(arg0);
    func_151695F0(arg0, 0);
    if (actor->kind != 2 && actor->kind != 3) {
        func_15084558(arg0);
        func_150626EC((s32)arg0, arg1);
    }
    if (arg1 == 1) {
        func_1504AF10(arg0, 1, 0);
        func_1503E260((arg0 - (u8 *)&D_800CC2D0) / 0x32C);
    }
    slot = actor->slot;
    if (slot != 0xFF) {
        if (arg1 != 2) {
            if (actor->header != 0) {
                header = actor->header;
                flags = header->flags;
                if (flags & 0x20) {
                    header->released = 1;
                    D_800D210C[actor->slot] = 0;
                } else if (flags & 1) {
                    D_800D210C[slot] = 0;
                } else {
                    actor->header->released = 1;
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
    if (effect != 0) func_1516972C(effect);
    if (actor->viewAllocations[0] != 0) {
        arg1 = 0;
        if (D_80082FA0 >= 0) {
            do {
                func_100043B4(actor->viewAllocations[arg1], 4);
                arg1 = (arg1 + 1) & 0xFF;
            } while (D_80082FA0 >= arg1);
        }
    }
    if (actor->allocation314 != 0) func_100043B4(actor->allocation314, 4);
    if (actor->allocation2D0 != 0) func_10004074(actor->allocation2D0);
    if (actor->allocation324 != 0) func_10004074(actor->allocation324);
    if (actor->child != 0) {
        if (((Game83300CleanupChildX *)actor->child)->allocation != 0) func_10004074(((Game83300CleanupChildX *)actor->child)->allocation);
    }
    func_10010AA8(arg0);
    func_150303E4(arg0);
    func_15060D54((Game83300ActorLink *)arg0);
    func_15188AD0((s32)arg0);
    if (actor->child != 0) func_10004074(actor->child);
    func_1505F188((u32)arg0);
}
