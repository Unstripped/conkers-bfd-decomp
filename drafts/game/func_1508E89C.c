// func_1508E89C (src/game/game_B4080.c): stage 4: full=42 text=42 reloc=0 shape=0 (objdump diff lines); 216 insns equal, frame 0x50, FAKE unused locals gone (actor as local act, B40N prefix) and spill temps 0x1C/0x20/0x24 match; remaining: actor temploc at 0x20 sharing t1 slot (target 0x2C), li 812/lui actors t0<->a3, sb 0x125/lw 0x31C order, ring lhu t3 vs t9, or t9 vs t4
typedef struct B40NMgr {
    u8 pad0[0x18];
    s32 f18;
    u8 pad1C[0x9C - 0x1C];
    s32 a9C[0xC0];
    s32 a39C[0x10];
    s32 a3DC[0x2B5];
    s32 aEB0[0x30];
    s32 aF70[0x1D4];
    s32 a16C0[0x10];
} B40NMgr;

typedef struct B40NMoveInner {
    u8 pad0[0x84];
    u8 f84;
    u8 pad85[0x1AA - 0x85];
    s16 s1AA;
    u8 pad1AC[3];
    u8 f1AF;
} B40NMoveInner;

typedef struct B40NMoveActor {
    u8 pad0[0x3B];
    u8 f3B;
    u8 pad3C[0x125 - 0x3C];
    u8 f125;
    u8 pad126[0x13C - 0x126];
    u8 f13C;
    u8 pad13D[0x318 - 0x13D];
    struct CameraCameraTargetState *f318;
    B40NMoveInner *inner;
} B40NMoveActor;

#define B40NM ((B40NMgr *)D_800D23B0)
#define B40NACT ((B40NMoveActor *)(&actors + arg0 * 0x32C))

s32 func_150859AC(s16, s16);
void func_15085710(s16, s16, s32);
void func_15062800(void *, void *);
extern u8 D_800D18A4[];
extern u16 D_800D18A2;
extern s32 D_800BE9F0;
extern s8 D_8008FD94;

s32 func_1508E89C(s32 arg0, s32 arg1) {
    s32 index;
    s32 sp48;
    void *resource;
    u8 *slot;
    u8 sp3F;
    s32 entry;
    B40NMoveActor *act;

    if (D_800D18A4[arg0] >= 0x33) {
        if (!(D_800D18A2 & (1 << arg0))) {
            D_800D18A0 &= ~(1 << arg0);
            D_800D18A2 |= 1 << arg0;
            D_800D18A0 |= 1 << arg1;
            func_15085710(arg0, 2, func_150859AC(arg1, 3));
            func_15085710(arg1, 2, 0);
            if (B40NM->f18 != 0) {
                B40NM->f18 &= ~(1 << arg0);
                B40NM->f18 |= 1 << arg1;
            }
            if (B40NM->a9C) {
                B40NM->a9C[arg0] = B40NM->a9C[arg1];
            }
            if (B40NM->a39C) {
                B40NM->a39C[arg0] = B40NM->a39C[arg1];
            }
            if (B40NM->a3DC) {
                B40NM->a3DC[arg0] = B40NM->a3DC[arg1];
            }
            if (B40NM->aEB0) {
                B40NM->aEB0[arg0] = B40NM->aEB0[arg1];
                if (B40NM->aEB0[arg0] >= 0) {
                    B40NM->aF70[B40NM->aEB0[arg0]] = arg0;
                }
            }
            B40NM->a16C0[arg0] = B40NM->a16C0[arg1];
            act = B40NACT;
            sp48 = act->inner->s1AA;
            func_15062800(&actors + arg1 * 0x32C, act);
            if (D_800BE9F0 == 0x3F) {
                if (act->f13C >= 0x64) {
                    sp3F = act->f13C - 0x64;
                    resource = func_1509B570(D_800D2E48);
                    if (resource != 0) {
                        index = ((u8 *)act - &actors) / 0x32C;
                        entry = (&actors + sp3F * 0x32C)[0x3B] - 0x14;
                        slot = (u8 *)resource + entry * 4;
                        *(s32 *)(slot + 0x24B8) = index | 0x2000;
                        *(s32 *)(slot + 0x24DC) = index;
                    }
                }
            }
            act->inner->f84 = 0;
            act->f125 = 0x5A;
            act->inner->s1AA = sp48;
            act->inner->f1AF = 0x40;
            func_15128774(act->f318, (struct CameraCameraTarget *)act);
            D_8008FD94 += 1;
        }
    }
    return 0;
}
