// func_15060F28 (src/game/game_83300.c): stage 6: full=2 text=2 reloc=0 shape=0 (G83Near); no `flags` stays u16 local (phantom web takes v1) -> slot a0 / cvt a1 / temp v0 right; header copy lands a2 instead of v1 (move a2,v0 / sb t6,2(a2)). Needs header coloured before the phantom flags web yet after the entry webs: adjsave header 1.0 < slot 1.67 < phantom 2.0 < entry 3.0; 3 header refs flip it to v0 (temp v1), 2 refs stay below slot. Tried: arm1/arm3/flag-test header-vs-actor->header grid, Q0546 copy+dead reassign (5-6), no-flags-var (7), reassign header (Q1049) no change, decl order neutral.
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
    s32 slot;
    u16 flags;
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
    if (effect != 0) func_1516972C(effect);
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
        if (((Game83300CleanupChildX *)actor->child)->allocation != 0) func_10004074(((Game83300CleanupChildX *)actor->child)->allocation);
    }
    func_10010AA8(arg0);
    func_150303E4(arg0);
    func_15060D54((Game83300ActorLink *)arg0);
    func_15188AD0((s32)arg0);
    if (actor->child != 0) func_10004074(actor->child);
    func_1505F188((u32)arg0);
}
