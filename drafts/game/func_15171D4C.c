// func_15171D4C (src/game/game_19F150.c): stage 6: full=55 text=55 reloc=0 shape=22 (D7M lever pass, unchanged C). Derived rule: the &2 path is two uopt blocks in this C (bb7/bb8 cut by the 20-variable-load varreflimit, Q0556), and every value in one block interferes; the target shares a1 (left, then 0x2000) and v1 (y, then &D_8008CA4C[arg5]) and loads 0x2000 right before its first store, so its uopt blocks are cut differently (left's stores and the 0x2000 def in different blocks, y and &D[arg5] in different blocks). Tried: dead if(0){} cuts after y/left/tc0/bottom/top stores (no gain or worse). Next: count varreflimit loads per statement to place the natural 20-load cut after left's stores (e.g. extra variable reads like quad/radius re-reads), then the bnezl/trunc duplicate (as1 fills bnez from the else block's first insn; target's first is lw arg8 (radius))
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
extern u8 *D_8008CA4C[];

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
                              *(u16 *)(D_8008CA4C[((Game19F150Object *)quad)->field_58] + 6)) == 0) {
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
            uv = (*(u16 *)(D_8008CA4C[arg5] + 6) + 0x100) << 5;
            quad->vtx[2].tc[0] = uv;
            quad->vtx[1].tc[0] = uv;
            quad->vtx[0].tc[1] = quad->vtx[1].tc[1];
            uv = (*(u16 *)(D_8008CA4C[arg5] + 8) + 0x100) << 5;
            quad->vtx[3].tc[1] = uv;
            quad->vtx[2].tc[1] = uv;
        }
    }
}
