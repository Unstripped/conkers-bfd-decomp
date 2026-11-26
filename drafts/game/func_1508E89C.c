// func_1508E89C (src/game/game_B4080.c): stage 4: full=32 text=31 reloc=0 shape=22; insn count equal, frame 0x50 equal, sp48/sp3F slots equal; remaining: spill-temp slots (target 0x1C/0x20/0x24 + actor temp 0x2C, mine 0x18/0x1C/0x20 sharing actor), li 812 vs lui D_800CC2D0 register swap (t0/a3), sb 0x125 vs lw 0x31C order, lhu/or t-reg order in the first D_800D18A0 block; 3 unused locals reserve slots (FAKE)
typedef struct T4B21B0Mgr {
    u8 pad0[0x18];
    s32 f18;
    u8 pad1C[0x9C - 0x1C];
    s32 a9C[0xC0];
    s32 a39C[0x10];
    s32 a3DC[0x2B5];
    s32 aEB0[0x30];
    s32 aF70[0x1D4];
    s32 a16C0[0x10];
} T4B21B0Mgr;

typedef struct T4B21B0MoveInner {
    u8 pad0[0x84];
    u8 f84;
    u8 pad85[0x1AA - 0x85];
    s16 s1AA;
    u8 pad1AC[3];
    u8 f1AF;
} T4B21B0MoveInner;

typedef struct T4B21B0MoveActor {
    u8 pad0[0x3B];
    u8 f3B;
    u8 pad3C[0x125 - 0x3C];
    u8 f125;
    u8 pad126[0x13C - 0x126];
    u8 f13C;
    u8 pad13D[0x318 - 0x13D];
    struct CameraCameraTargetState *f318;
    T4B21B0MoveInner *inner;
} T4B21B0MoveActor;

#define T4B21B0M ((T4B21B0Mgr *)D_800D23B0)
#define T4B21B0ACT ((T4B21B0MoveActor *)(&D_800CC2D0 + arg0 * 0x32C))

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
    s32 unusedB;
    s32 unusedC;

    if (D_800D18A4[arg0] >= 0x33) {
        if (!(D_800D18A2 & (1 << arg0))) {
            D_800D18A0 &= ~(1 << arg0);
            D_800D18A2 |= 1 << arg0;
            D_800D18A0 |= 1 << arg1;
            func_15085710(arg0, 2, func_150859AC(arg1, 3));
            func_15085710(arg1, 2, 0);
            if (T4B21B0M->f18 != 0) {
                T4B21B0M->f18 &= ~(1 << arg0);
                T4B21B0M->f18 |= 1 << arg1;
            }
            if (T4B21B0M->a9C) {
                T4B21B0M->a9C[arg0] = T4B21B0M->a9C[arg1];
            }
            if (T4B21B0M->a39C) {
                T4B21B0M->a39C[arg0] = T4B21B0M->a39C[arg1];
            }
            if (T4B21B0M->a3DC) {
                T4B21B0M->a3DC[arg0] = T4B21B0M->a3DC[arg1];
            }
            if (T4B21B0M->aEB0) {
                T4B21B0M->aEB0[arg0] = T4B21B0M->aEB0[arg1];
                if (T4B21B0M->aEB0[arg0] >= 0) {
                    T4B21B0M->aF70[T4B21B0M->aEB0[arg0]] = arg0;
                }
            }
            T4B21B0M->a16C0[arg0] = T4B21B0M->a16C0[arg1];
            sp48 = T4B21B0ACT->inner->s1AA;
            func_15062800(&D_800CC2D0 + arg1 * 0x32C, T4B21B0ACT);
            if (D_800BE9F0 == 0x3F) {
                if (T4B21B0ACT->f13C >= 0x64) {
                    sp3F = T4B21B0ACT->f13C - 0x64;
                    resource = func_1509B570(D_800D2E48);
                    if (resource != 0) {
                        index = ((u8 *)T4B21B0ACT - &D_800CC2D0) / 0x32C;
                        entry = (&D_800CC2D0 + sp3F * 0x32C)[0x3B] - 0x14;
                        slot = (u8 *)resource + entry * 4;
                        *(s32 *)(slot + 0x24B8) = index | 0x2000;
                        *(s32 *)(slot + 0x24DC) = index;
                    }
                }
            }
            T4B21B0ACT->inner->f84 = 0;
            T4B21B0ACT->f125 = 0x5A;
            T4B21B0ACT->inner->s1AA = sp48;
            T4B21B0ACT->inner->f1AF = 0x40;
            func_15128774(T4B21B0ACT->f318, (struct CameraCameraTarget *)T4B21B0ACT);
            D_8008FD94 += 1;
        }
    }
    return 0;
}
