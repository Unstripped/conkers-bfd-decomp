// func_15116058 (src/game/game_142A70.c): stage 6: full=32 text=32 reloc=0 shape=0; loop body/colours v1 a2 a3 t0 t1 match (other = per-statement 'drawBufferIndex == 0' local, multi-def dx/dy keep defs before the guard); remaining: target loads 0x3C into ring temp t4 shared by both sext chains (dx v0, dy a1), every spelling makes the load a coloured web (v0/v1) and colours dy before other; ringfifo shows the target's loop entry queue is the fresh ring rotated by 2 (t8 t9 t2..t7), unreachable with block-1 temps t4/t7/t8/t9/t5 under the FIFO model - suspect a missing construct (chained/forwarded load shared by two statements); permuter 600s best 275 (other = dy = load; dx = other; ...)
extern u8 drawBufferIndex;

typedef struct {
    u8 pad0[8];
    s16 x;
    s16 y;
    u8 padC[4];
} D5JVtx;

void func_15116058(void *arg0) {
    s32 i;
    s32 dx;
    s32 dy;
    s32 other;
    
    other = dy = *(s32 *)((u8 *)arg0 + 0x3C);
    dx = other;
    dx = (s16)(dx >> 16);
    dy = (s16)dy;
    for (i = 0; i < *(u16 *)((u8 *)arg0 + 0x16); i++) {
        other = drawBufferIndex == 0;
        ((D5JVtx **)((u8 *)arg0 + 0x20))[drawBufferIndex][i].x =
            ((D5JVtx **)((u8 *)arg0 + 0x20))[other][i].x + dx;
        other = drawBufferIndex == 0;
        ((D5JVtx **)((u8 *)arg0 + 0x20))[drawBufferIndex][i].y =
            ((D5JVtx **)((u8 *)arg0 + 0x20))[other][i].y + dy;
    }
}
