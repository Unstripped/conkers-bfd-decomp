// func_150028BC (src/game/game_2DF70.c): from .scratch/D9I/func_150028BC_best.c
/* needs: ConkerGfx {s32 w0; s32 w1;}, s32 func_10003C40(s32, s32, s32, s32); void func_10004074(s32); (file declarations) */
typedef struct {
    u32 start;
    s32 count;
    s32 index;
} D9IVtxSeg;

typedef struct {
    s32 offset[3];
} D9ISupportTri;

extern u32 *modelDisplayLists[];
extern D9IVtxSeg *modelVertexSegments[];
extern D9ISupportTri *modelSupportTriangles[];
extern s32 modelStreamBase[];
extern s16 D_800C5918[];
extern u16 D_800C5EF8[];

s32 func_150028BC(s32 index) {
    s32 n;
    s32 nsegs;
    s32 layers;
    s32 mtx;
    s32 i;
    s32 ntri;
    s32 num;
    s32 start;
    s32 addr;
    u32 vi;
    s32 k;
    s32 m;
    ConkerGfx *gfx;
    s32 base;
    s32 vtx[32];
    s32 pad[3];
    s32 idx[3];
    D9IVtxSeg tmp;

    mtx = 0;
    if (modelVertexSegments[index] != 0) {
        return 0;
    }
    layers = 1;
    nsegs = 0;
    for (i = 0; i < layers; i++) {
        gfx = (ConkerGfx *)modelDisplayLists[index][i];
        for (n = 0; *(s8 *)(gfx + n) != -0x21; n++) {
            if (*(s8 *)(gfx + n) == 1) {
                nsegs++;
            }
        }
    }
    modelVertexSegments[index] = (D9IVtxSeg *)func_10003C40(nsegs * 12, 1, 0, 2);
    if (modelVertexSegments[index] == 0) {
        return 1;
    }
    modelSupportTriangles[index] = (D9ISupportTri *)func_10003C40((u16)D_800C5918[index] * sizeof(D9ISupportTri), 1, 0, 2);
    if (modelSupportTriangles[index] == 0) {
        func_10004074((s32)modelVertexSegments[index]);
        modelVertexSegments[index] = 0;
        return 1;
    }
    nsegs = 0;
    ntri = 0;
    base = modelStreamBase[index];
    for (i = 0; i < layers; i++) {
        gfx = (ConkerGfx *)modelDisplayLists[index][i];
        for (n = 0; *(s8 *)(gfx + n) != -0x21; n++) {
            if (*(u8 *)(gfx + n) == 1) {
                num = ((gfx + n)->w0 >> 12) & 0xFF;
                start = (((gfx + n)->w0 >> 1) & 0x7F) - num;
                addr = ((u32)(gfx + n)->w1 & 0xFFFFFF) - 0x38;
                vi = ((u32)((gfx + n)->w1 - 0x38) & 0xFFFFFF) >> 4;
                for (k = 0; k < num; k++) {
                    vtx[k + start] = (k << 4) + addr;
                }
                if (nsegs != 0 &&
                    base + vi * 16 == modelVertexSegments[index][nsegs - 1].start + modelVertexSegments[index][nsegs - 1].count * 16 &&
                    mtx == modelVertexSegments[index][nsegs - 1].index) {
                    modelVertexSegments[index][nsegs - 1].count += num;
                } else {
                    modelVertexSegments[index][nsegs].start = base + vi * 16;
                    modelVertexSegments[index][nsegs].index = mtx;
                    modelVertexSegments[index][nsegs].count = num;
                    nsegs++;
                }
            } else if (*(u8 *)(gfx + n) == 0xDA) {
                mtx = (u32)((gfx + n)->w1 & 0xFFFFFF) >> 6;
            } else if (*(u8 *)(gfx + n) == 5) {
                for (k = 0; k < 3; k++) {
                    modelSupportTriangles[index][ntri].offset[k] = vtx[((u8 *)(gfx + n))[k + 1] >> 1];
                }
                ntri++;
            } else if (*(u8 *)(gfx + n) == 6) {
                for (m = 0; m < 2; m++) {
                    for (k = 0; k < 3; k++) {
                        modelSupportTriangles[index][ntri].offset[k] = vtx[((u8 *)(gfx + n))[m * 4 + k + 1] >> 1];
                    }
                    ntri++;
                }
            } else if ((*(u8 *)(gfx + n) >> 4) == 1) {
                for (m = 0; m < 4; m++) {
                    if (m == 0) {
                        idx[0] = ((gfx + n)->w1 >> 25) & 0x1F;
                        idx[1] = ((gfx + n)->w1 >> 20) & 0x1F;
                        idx[2] = ((gfx + n)->w1 >> 15) & 0x1F;
                    } else if (m == 1) {
                        idx[0] = ((gfx + n)->w1 >> 10) & 0x1F;
                        idx[1] = ((gfx + n)->w1 >> 5) & 0x1F;
                        idx[2] = (gfx + n)->w1 & 0x1F;
                    } else if (m == 2) {
                        idx[0] = ((gfx + n)->w0 >> 10) & 0x1F;
                        idx[1] = ((gfx + n)->w0 >> 5) & 0x1F;
                        idx[2] = (gfx + n)->w0 & 0x1F;
                    } else {
                        idx[0] = ((gfx + n)->w0 >> 23) & 0x1F;
                        idx[1] = ((gfx + n)->w0 >> 18) & 0x1F;
                        idx[2] = (((gfx + n)->w1 >> 30) & 3) | (((gfx + n)->w0 >> 13) & 0x1C);
                    }
                    for (k = 0; k < 3; k++) {
                        modelSupportTriangles[index][ntri].offset[k] = vtx[idx[k]];
                    }
                    ntri++;
                }
            }
        }
    }
    D_800C5EF8[index] = nsegs;
    n = 1;
    for (;;) {
        if (n >= D_800C5EF8[index]) {
            break;
        }
        if (modelVertexSegments[index][n].start < modelVertexSegments[index][n - 1].start) {
            tmp = modelVertexSegments[index][n];
            modelVertexSegments[index][n] = modelVertexSegments[index][n - 1];
            modelVertexSegments[index][n - 1] = tmp;
            if (n >= 2) {
                n--;
            }
        } else {
            n++;
        }
    }
    return 0;
}
