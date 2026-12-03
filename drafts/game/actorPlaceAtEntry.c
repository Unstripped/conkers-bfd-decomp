// actorPlaceAtEntry (src/game/game_B21B0.c): stage 4: full=41 text=43 reloc=0 shape=0 (with one deadsweep FAKE; park C alone full=75 shape=15; 3 deadsweep FAKEs reach full=31 shape=0). D8AH diagnosis (uopt_trace/ucode): two independent rules. (A) FP colouring: without a uopt block boundary between the f40 statement and arg0->fB8 = ..., uopt makes the pre-loop read arg0->f18 (f30 = f18) part of the global arg0->f18 candidate ($f2, also the post-loop f180/f1CC reads) so 0.0f gets $f0 and every FP temp shifts; the target reads it into a ugen temp ($f6) and gives f18 $f0 / 0.0f $f2. A code-free boundary there (deadsweep: if (D_800D18A8 == 0) {} after the f40 line) makes every FP register match (shape 0); no natural form found (scope block around the angle statements, for-loop init, u16 angle: no). (B) angle: target ucode keeps the u8 load of sp6A in uopt $v1 and angle = v1 << 8 in uopt $v0 (lbu v1; sll v0,v1,8); ours copy-propagates angle's def into the s7A store, CSEs the whole shift into $v1 and copies it to $v0 (ugen: lbu $3; sll $9,$3,8; move $3,$9; move $2,$3), as1 coalesces to ring t1 and every later ring register is one off. Tried: angle = sp6A; angle <<= 8; separate u8 rotation local (packed or not; frame 0x88 when unpacked); per-use sp6A << 8 (reloads sp6A after each arg0 store: sp6A is address-taken); angle def moved before the f14 block / after the call (worse). Needed: C where the sp6A load itself is the CSE'd value and angle stays a variable (not copy-propagated).
typedef struct GameB21B0ActorInner {
    u8 pad0[0x23];
    u8 f23;
    u8 pad24[0x78 - 0x24];
    u8 f78;
    u8 pad79[0x114 - 0x79];
    s16 f114;
    s16 f116;
    s16 f118;
    u8 pad11A[0x19B - 0x11A];
    u8 f19B;
} GameB21B0ActorInner;

typedef struct GameB21B0Actor {
    u8 pad0[0x14];
    f32 f14;
    f32 f18;
    f32 f1C;
    u8 pad20[8];
    f32 f28;
    f32 f2C;
    f32 f30;
    f32 f34;
    u8 pad38[3];
    u8 f3B;
    u8 pad3C[4];
    f32 f40;
    u8 pad44[0x76 - 0x44];
    s16 s76;
    s16 s78;
    s16 s7A;
    u8 pad7C[7];
    u8 f83;
    u8 pad84[0xB8 - 0x84];
    f32 fB8;
    u8 padBC[0x127 - 0xBC];
    u8 f127;
    u8 pad128[0x164 - 0x128];
    f32 f164;
    f32 f168;
    f32 f16C;
    f32 f170;
    u8 pad174[0x180 - 0x174];
    f32 f180;
    u8 pad184[0x1CC - 0x184];
    f32 f1CC;
    u8 pad1D0[0x22C - 0x1D0];
    u16 s22C;
    u8 pad22E[0x2F8 - 0x22E];
    u16 s2F8;
    u8 pad2FA[0x318 - 0x2FA];
    s32 f318;
    GameB21B0ActorInner *inner;
} GameB21B0Actor;

typedef struct GameB21B0Desc {
    GameB21B0Actor *actor;
    u8 byte;
} GameB21B0Desc;

void func_15084D70(s32, s32, s32, void *, void *, void *, void *, void *, void *, s32, s32 *);
void actorRunEventTimeline(void *, s32, s32);
void func_1507C3E0(void *, s16 *, s16 *, s16 *);
void actorCollideWithActors(void *, s32);
void func_15005818(s32, void *, void *);
void effectBroadcastAll(void *, s32);
extern u8 multiplayerActive;
extern u8 currentActorIndex;
extern u8 actors[];
extern void *currentActor;
extern u8 D_800D18A8;

void actorPlaceAtEntry(GameB21B0Actor *arg0, s32 arg1, s32 arg2) {
    s16 sp78[3];
    u8 sp6C[12];
    u8 sp6B;
    u8 sp6A;
    s32 sp64;
    s32 sp60;
    void *savedActor;
    s32 savedIndex;
    GameB21B0Desc desc;
    s32 angle;

    func_15084D70(arg0->f127, arg1, D_800D18A8, sp78, sp6C, &sp6B, &sp6A, &sp60, &sp64, arg2, 0);
    savedActor = currentActor;
    savedIndex = currentActorIndex;
    currentActor = arg0;
    currentActorIndex = ((u8 *)arg0 - actors) / 0x32C;
    actorRunEventTimeline(arg0, 0x44480000, 1);
    currentActor = savedActor;
    currentActorIndex = savedIndex;
    arg0->f14 = sp78[0];
    arg0->f18 = sp78[1];
    arg0->f1C = sp78[2];
    arg0->f2C = arg0->f14;
    arg0->f30 = arg0->f18;
    arg0->f34 = arg0->f1C;
    angle = sp6A << 8;
    arg0->s7A = angle;
    arg0->s78 = angle;
    arg0->s76 = angle;
    arg0->f40 = (f32)(s16)(angle + 0x4000) * 0.0054931640625f;
    if (D_800D18A8 == 0) {}  // FAKE: deadsweep dead statement (steers uopt; replace with natural C)
    arg0->fB8 = (sp6B * 0x168) >> 8;
    while (arg0->fB8 > 180.0f) {
        arg0->fB8 -= 360.0f;
    }
    arg0->f28 = 0.0f;
    arg0->f180 = arg0->f18;
    if (arg0->inner != 0) {
        func_1507C3E0(arg0, &arg0->inner->f114, &arg0->inner->f116, &arg0->inner->f118);
    }
    arg0->f1CC = arg0->f18;
    arg0->s2F8 &= 0xFFEF;
    arg0->s22C |= 0x200;
    arg0->f164 = 0.0f;
    arg0->f168 = 0.0f;
    arg0->f16C = 0.0f;
    arg0->f170 = 0.0f;
    if (arg0->f127 != 0xFF) {
        arg0->inner->f23 = sp64;
        if (multiplayerActive != 0 && D_800D18A8 != 0) {
            actorCollideWithActors(arg0, ((u8 *)arg0 - actors) / 0x32C);
        }
        if (arg0->inner->f78 == 0) {
            if (arg0->inner->f19B != 4 && arg0->inner->f19B != 7) {
                arg0->f83 = 0;
            }
        }
    } else {
        arg0->f83 = 0;
    }
    if (arg0->f318 != 0) {
        func_15005818(arg0->f318, arg0, sp6C);
    }
    desc.actor = arg0;
    desc.byte = arg0->f3B;
    effectBroadcastAll(&desc, 4);
}
