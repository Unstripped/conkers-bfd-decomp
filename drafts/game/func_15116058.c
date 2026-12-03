// func_15116058 (src/game/game_142A70.c): stage 6: full=32 text=32 reloc=0 shape=0 (D8AZ, base dfa30278; D5J2 natural form kept). Target loads the 0x3C word once into ring temp t4 feeding both (s16) chains. Derived rule (uoptreg1 func_0045E5C4 isop case): an isop/ilod node gets a register live unit iff its block reference count > 1 (and it is not a PRE-deleted occurrence, unk4==2) and it is not 64-bit (Idt/Kdt: no live unit without dwopcode); every 32-bit spelling that reads 0x3C twice, or once into a local, is one count-2 node or a variable -> adjsave 3.0 -> coloured (v1/variable register); an uncoloured count-2 node is spilled by ugen to a frame temp (f22: s64 load used by two distinct cvts -> sw t7/t6 to 0/4(sp), frame 0x20). Partial lever: a 64-bit view dx=(s16)((s32)*(s64 *)(arg0+0x38) >> 16), dy=(s16)(s32)*(s64 *)(arg0+0x38) (f13, full=33) puts the lw in a ring temp (count-1 64-bit ilod) but the shared (s32) cvt becomes the coloured count-2 node (intermediates in v0/a1 plus a move a1,t2; loop ring shifted). A shared ring-temp load with no spill and no coloured parent needs a count-2 32-bit node that is neither coloured nor spilled: no C form found. Tried this pass: dy=W; dx/dy via chained/nested assignment (f1-f3,f7,f9), u32 local, union, (u32) shifts, in-loop inline W (reloaded per iteration: sh stores kill it), s64/u64 views (f11-f15, f22-f24), split-type loads (f20 narrows dy to lh 62). Variants .scratch/D8AZ/6058/.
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
