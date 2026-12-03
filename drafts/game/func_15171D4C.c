// func_15171D4C (src/game/game_19F150.c): stage 3 (one insn long: bnezl duplicates trunc.w.s because as1 cannot fill bnez from the else block; regalloc otherwise): full=55 text=55 reloc=0 shape=22 (D8BD lever pass, unchanged C, effectTextureResources name). Derived rule (uopt -l5/-l6 + priority-colouring simulation of uoptreg2: adjsave=refs/compressed live length, ties by bit, lowest free reg): ours cuts the &2 path after the first top store (20 var loads: quad 14 + arg0/arg2 2 each + arg1 + arg8; same-block locals are forwarded) and colours uv 6.0->v1, y->v1, left a0, right a1, bottom a2, &eTR[arg5] a0, top a3, 0x2000 t0. The target's y v1, left a1, right a2, bottom a3, top t0, 0x2000 a1, &eTR[arg5] v1, uv a0 is NOT reachable from this candidate set: simulated every placement of up to 4 block cuts x every def order of left/right/bottom/top x uv as one variable / two variables / A-bit-first, plus one ghost candidate of any range/priority/bit with up to 2 cuts: 0 configurations give all 8 registers. left=a1 needs an a0 holder coloured before it and live in its block, and &eTR[arg5]=v1 with uv=a0 needs &eTR coloured before uv (uv 6.0 always wins). So the original has a different candidate set (different variables/live ranges), not a different cut. Tried live (D8BD): separate uv2 variable (uv2 a1), 'u8 **tex = &effectTextureResources[arg5]' (no change), else-branch 'v = quad->vtx' pointer (one uopt block: uv v1, y a0, left..top a1..t0 = target's, &eTR t1, K t2), label 'cut1:;' after left's stores (K loads after left as in target but left/right share a0; as1 barrier wrong), xyz stores before all texture stores (eTR temp t1/lbu t8/sll t9/lw t2 = target's ring, regs unchanged), y reused for uv (no change). Earlier: dead if(0){} cuts (D7M). Next: a candidate set where uv (or a copy) is live from the top of the else block, e.g. tc values computed into named locals before the xyz stores, combined with the 'v = quad->vtx' form.
#include "types.h"
#include "game_functions.h"

typedef struct Game19F150Object {
    u8 pad0[0x16];
    s16 field_16;
    u8 pad18[0x0E];
    s16 field_26;
    u8 pad28[0x0E];
    s16 field_36;
    u8 pad38[0x0E];
    s16 field_46;
    u8 pad48[8];
    s16 field_50;
    s16 field_52;
    s16 field_54;
    u16 field_56;
    u8 field_58;
    s8 field_59;
} Game19F150Object;

Game19F150Object *func_15171CA0(s16, u16, u8, s32, s32, s32, u8, s32);
s32 func_15172B20(s32, f32, f32, f32, f32, s32, s32, u8);
extern u8 *effectTextureResources[];

typedef struct Game19F150Vertex1D4C {
    s16 ob[3];
    u16 flag;
    s16 tc[2];
    u8 cn[4];
} Game19F150Vertex1D4C;

typedef struct Game19F150Quad1D4C {
    u8 pad00[0x10];
    Game19F150Vertex1D4C vtx[4];
} Game19F150Quad1D4C;

void func_15171D4C(f32 arg0, f32 arg1, f32 arg2, s16 arg3, u16 arg4, u8 arg5, f32 arg6, s32 arg7,
                   s32 arg8, s32 arg9, s32 arg10, s32 arg11, u8 arg12, s32 arg13) {
    Game19F150Quad1D4C *quad;
    f32 radius;
    s16 y;
    s16 left;
    s16 right;
    s16 bottom;
    s16 top;
    s16 uv;

    quad = (Game19F150Quad1D4C *)func_15171CA0(arg3, arg4, arg5, arg9, arg10, arg11, arg12, arg13);
    if (quad != NULL) {
        if (!(arg9 & 2)) {
            if (func_15172B20((s32)quad->vtx, arg0, arg1, arg2, arg6, arg7, arg8,
                              *(u16 *)(effectTextureResources[((Game19F150Object *)quad)->field_58] + 6)) == 0) {
                effectNodeDestroy(quad);
            }
        } else {
            radius = arg8;
            y = arg1;
            quad->vtx[3].ob[1] = y;
            quad->vtx[2].ob[1] = y;
            quad->vtx[1].ob[1] = y;
            quad->vtx[0].ob[1] = y;
            left = arg0 - radius;
            quad->vtx[3].ob[0] = left;
            quad->vtx[0].ob[0] = left;
            right = radius + arg0;
            bottom = arg2 - radius;
            top = radius + arg2;
            quad->vtx[3].tc[0] = 0x2000;
            quad->vtx[2].ob[0] = right;
            quad->vtx[1].ob[0] = right;
            quad->vtx[0].tc[0] = quad->vtx[3].tc[0];
            quad->vtx[1].ob[2] = bottom;
            quad->vtx[0].ob[2] = bottom;
            quad->vtx[3].ob[2] = top;
            quad->vtx[2].ob[2] = top;
            quad->vtx[1].tc[1] = 0x2000;
            uv = (*(u16 *)(effectTextureResources[arg5] + 6) + 0x100) << 5;
            quad->vtx[2].tc[0] = uv;
            quad->vtx[1].tc[0] = uv;
            quad->vtx[0].tc[1] = quad->vtx[1].tc[1];
            uv = (*(u16 *)(effectTextureResources[arg5] + 8) + 0x100) << 5;
            quad->vtx[3].tc[1] = uv;
            quad->vtx[2].tc[1] = uv;
        }
    }
}
