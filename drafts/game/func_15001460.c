// func_15001460 (src/game/game_2DF70.c): stage 5 (D2A3): full=30 text=30 reloc=0 shape=5, 340 vs 340 insns, frame ok (parked in game_2DF70.c under NON_MATCHING). Rules: (1) case-1 vtx loop reuses last as loop var (k merged with case-5 k interferes with w -> shifts w/first/cmd regs one up); (2) NO cmd local: every use is (arg0 + i)->wN so a1 is the (arg0+i) expression candidate and the case-5 loop keeps index k + bound li a0,3 (a cmd var makes cmd+k an IV); old cmd slot is local m used by the tri copy loop (frees v1 for its pointer IV); (3) for (k = 0;..) inside if (op == 5) folds the tri IV init to addiu v0,sp,120; (4) FAKE: ((u32)vtx[0] >= 0x100001) != 0 shifts uopt candidate numbering and fixes the j-loop IV counter/pointer a3/t0 colour order (102 -> 30; clean form without != 0 scores 102). Remaining diff: case 1 target w0=a2 / (w0>>1,sub)=v0, ours w0=v0 / last=a2 (w0 ucvt candidate adj 30 coloured before last adj 20-25; dead reads of last, separate loop var m, named w0 local, statement order, loop forms do not flip it), spill 0x30 vs 0x34, ring names (t8/t9 shift, sltu t9 vs at) follow. deadsweep sweep 1 round on this form: no hit; permuter 600s found only the != 0.
typedef struct {
    u32 w0;
    u32 w1;
} R5BCmd;

typedef struct {
    s16 v[3];
} R5BTri;

typedef struct {
    s16 minX;
    s16 minZ;
    s16 maxX;
    s16 maxZ;
} R5BBoundsXZ;

typedef struct {
    s16 *p[3];
} R5BVtxTri;

extern s32 D_800D2C28[];
extern u8 D_800D2C68;
extern s32 D_800DBE38;
extern s16 **D_800DBE3C;
extern R5BBoundsXZ *D_800DBE40;
extern s16 *D_800DBE44;
extern s8 D_800DBE63;
