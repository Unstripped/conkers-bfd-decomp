// func_15185F24 (src/game/game_1B1600.c): stage 2: full=550 (unchanged; D8BS lever pass, base 9b59b897, read only: the unit's budget went to 1510CE60/textureResourceLoad/1513FAB4). Next steps unchanged from D8BP's note below; also apply the 1510CE60 rules: a loop test against a bound whose +1 image is kept in a register comes from a trep/LFTR of 'i != n' (keep the bound expression un-distributed, '<< 1' not '* 2'), and an init after the loop pre-test needs an explicit 'if (n != 0) { init; do {} while (); }'. | stage 2: full=550 text=527 reloc=8 shape=386 (D8BP first pass, base f74181a2; 587 vs 396 lines). Decoded structure: copy arg1 source vertices {f32 x,y,z; s16 *ob; s32} into buffer[2][26] of 20-byte clip vertices {f32 x,y,z; s16 ob[3]} (struct copy via at + three lh/sh through the ob pointer; target walks the source with TWO IVs, a2 for the copy and a0 for the ob pointer: mixed address forms), six func_15185DD4 passes ping-ponging buffer[plane & 1] / buffer[(plane & 1) ^ 1] with count = ((u32)ret - (u32)buffer[out]) / 20 (divu; 20 and 0x208 are uopt constants in fp/v1, hence multu and the break 7 checks), then if arg5 two split passes (planes 6,7) into split[3] at sp+0x64 and a 4-pass loop (planes (i >> 1) + 8, source split[i & 1], count split[(i&1)+1]-split[i&1], dest arg4[i], arg4[i+1] = result; unrolled by 2), else arg4[1..4] = count; final loop writes 16-byte Vtx {ob[3], flag, tc[2], cn[4]} with scale = 1020.0f / z (literals 0x447F0000/0x44800000 via lui/mtc1, no rodata), tc = 1024 - x*scale / y*scale + 1024, cn[3] = (u8)(D_800DE02C - ((z - D_800D368C)/(clipNearZ - D_800D368C)) * D_800DE02C), x/y scaled in place in the buffer. arg2 (26, buffer capacity) is unused. Frame 0x498 (buffer at 0x88, split at 0x64), s0-s7+fp saved. Not yet tuned: loop shapes, local order, the copy loop's double IV.
Game1B1600Record *func_15185DD4(Game1B1600Record *arg0, s32 arg1, s32 arg2, Game1B1600Record *arg3);
extern f32 clipNearZ;
extern f32 D_800D368C;
typedef struct D8BPSourceVertex {
    f32 x;
    f32 y;
    f32 z;
    s16 *ob;
    s32 unk10;
} D8BPSourceVertex;

typedef struct D8BPClipVertex {
    f32 x;
    f32 y;
    f32 z;
    s16 ob[3];
} D8BPClipVertex;

typedef struct D8BPVtx {
    s16 ob[3];
    u16 flag;
    s16 tc[2];
    u8 cn[4];
} D8BPVtx;

extern f32 D_800DE02C;

s32 func_15185F24(D8BPSourceVertex *arg0, s32 arg1, s32 arg2, D8BPVtx *arg3, s32 *arg4, s32 arg5) {
    D8BPClipVertex buffer[2][26];
    s32 plane;
    s32 in;
    s32 out;
    s32 i;
    D8BPClipVertex *vertex;
    D8BPVtx *vtx;
    s32 split[3];
    f32 scale;

    for (plane = 0; plane < arg1; plane++) {
        buffer[0][plane] = *(D8BPClipVertex *)&arg0[plane];
        buffer[0][plane].ob[0] = arg0[plane].ob[0];
        buffer[0][plane].ob[1] = arg0[plane].ob[1];
        buffer[0][plane].ob[2] = arg0[plane].ob[2];
    }
    for (plane = 0; plane != 6; plane++) {
        in = plane & 1;
        out = in ^ 1;
        arg1 = ((u32)func_15185DD4((Game1B1600Record *)buffer[in], arg1, plane, (Game1B1600Record *)buffer[out]) - (u32)buffer[out]) / 20;
    }
    split[0] = 0;
    arg4[0] = 0;
    if (arg5 != 0) {
        in = plane & 1;
        out = in ^ 1;
        for (i = 0; i < 2; i++) {
            split[i + 1] = ((u32)func_15185DD4((Game1B1600Record *)buffer[in], arg1, i + 6, (Game1B1600Record *)&buffer[out][split[i]]) - (u32)buffer[out]) / 20;
        }
        plane++;
        in = plane & 1;
        out = in ^ 1;
        for (i = 0; i < 4; i++) {
            arg1 = split[(i & 1) + 1] - split[i & 1];
            arg1 = arg4[i + 1] = ((u32)func_15185DD4((Game1B1600Record *)&buffer[in][split[i & 1]], arg1, (i >> 1) + 8, (Game1B1600Record *)&buffer[out][arg4[i]]) - (u32)buffer[out]) / 20;
        }
        plane++;
    } else {
        arg4[4] = arg1;
        arg4[3] = arg1;
        arg4[2] = arg1;
        arg4[1] = arg1;
    }
    vertex = buffer[plane & 1];
    vtx = arg3;
    for (i = 0; i < arg1; i++) {
        vtx->ob[0] = vertex->ob[0];
        vtx->ob[1] = vertex->ob[1];
        vtx->ob[2] = vertex->ob[2];
        scale = 1020.0f / vertex->z;
        vertex->x *= scale;
        vertex->y *= scale;
        vtx->tc[0] = 1024.0f - vertex->x;
        vtx->cn[0] = 0;
        vtx->cn[1] = 0;
        vtx->cn[2] = 0;
        vtx->tc[1] = vertex->y + 1024.0f;
        vtx->cn[3] = D_800DE02C - ((vertex->z - D_800D368C) / (clipNearZ - D_800D368C)) * D_800DE02C;
        vtx->flag = 0;
        vertex++;
        vtx++;
    }
    return arg1;
}
