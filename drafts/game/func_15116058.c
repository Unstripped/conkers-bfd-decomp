// func_15116058 (src/game/game_142A70.c): stage 6: full=32 text=32 reloc=0 shape=0; natural form dx=(s16)(W>>16), dy=(s16)(W&0xFFFF) (W = word at 0x3C read twice) + per-statement 'other = drawBufferIndex == 0' reaches the same 32 as the old permuter-shaped draft: dx v0/dy a1/loop colours match, but uopt colours the shared 0x3C load (v1) and as1 folds the dy 'and' into it (lw a1); target loads into ring temp t4 used by both chains, and the loop-entry ring queue must be the fresh ring rotated by 2 (10 block-1 allocations, 5 of them invisible). D5J2 grid (40 variants: dx forms (s16)(W>>16)/(s16)((W>>16)&0xFFFF)/(s16)((u32)W>>16)/(s16)(u16)(W>>16)/((W&0xFFFF0000)>>16) x dy forms (s16)(W&0xFFFF)/(s16)(u16)W/(W<<16)>>16/(s16)(u16)(W&0xFFFF), direct or via s32 w local, s16 vs s32 dx/dy, inline drawBufferIndex==0) all >= 32. Untried: a construct that puts the 0x3C load in a ring temp shared by two statements (ugen dup?)
extern u8 drawBufferIndex;

typedef struct {
    u8 pad0[8];
    s16 x;
    s16 y;
    u8 padC[4];
} D5J2Vtx;

void func_15116058(void *arg0) {
    s32 i;
    s32 dx;
    s32 dy;
    s32 other;

    dx = (s16)(*(s32 *)((u8 *)arg0 + 0x3C) >> 16);
    dy = (s16)(*(s32 *)((u8 *)arg0 + 0x3C) & 0xFFFF);
    for (i = 0; i < *(u16 *)((u8 *)arg0 + 0x16); i++) {
        other = drawBufferIndex == 0;
        ((D5J2Vtx **)((u8 *)arg0 + 0x20))[drawBufferIndex][i].x =
            ((D5J2Vtx **)((u8 *)arg0 + 0x20))[other][i].x + dx;
        other = drawBufferIndex == 0;
        ((D5J2Vtx **)((u8 *)arg0 + 0x20))[drawBufferIndex][i].y =
            ((D5J2Vtx **)((u8 *)arg0 + 0x20))[other][i].y + dy;
    }
}
