// func_150C8DB8 (src/game/game_F5D80.c): stage 3: full=695 text=647 reloc=29 shape=150; frame 0x1B8 now matches (was 0x1D0), 762 vs 767 insns. D10W rule: sp+148 (-292) is the spill home of ring's split live range, not a declared next: 'if (ring + 1 == effect->angleCount) index = 0; else index = ring + 1; ... ring++;' gives the target's per-arm 'addiu; sw 148(sp)' and bottom reload; part-2 block = D10T's locals through blue + s32 pad4[2] (no next). Open: ring/gdl/flag registers (target ring s2 shared with flag2, gdl s3; ours still reads ring's declared home -28), part-1 vtx = &buffer[vtxIndex] unfolded in target (sll s7,4, buffer reloaded), 5 missing insns
/* needs (applied as levers in the D10W copy): #define F3DEX_GBI_2 + #include <PR/mbi.h> at the file top;
 * GameF5D80RadialEffect: pad24[4] -> s32 angleCount; after pending: Vtx *vertices[2]; u8 pad5C[0x304]; f32 (*angles)[2];
 * literals 10894295.0f, 0.03988662f, 0.03713737f, 110.230064f, 0.054123953f, -0.058144543f, 50.14429f (x2) are
 * the pool D_800A0538..D_800A056C. Frame 0x1B8 matches; 762 vs 767 insns. */
typedef struct D10TRingPoint {
    f32 u;
    f32 v;
} D10TRingPoint;

typedef struct D10TRingProfile {
    s32 count;
    D10TRingPoint *points;
} D10TRingProfile;

extern D10TRingProfile D_80088820;
extern s32 *D_80090E84;
extern s32 renderModePresets[][2];
extern u8 drawBufferIndex;
Gfx *effectGfxSetGeometryMode(Gfx *, s32, s32);
Gfx *effectGfxSetEnvColor(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *effectGfxSetPrimColor(Gfx *, s32, s32, s32, s32, s32, s32, u8 *);
Gfx *effectGfxSetCombine(Gfx *, u8, u8 *);
Gfx *effectGfxSetOtherMode(Gfx *, s32, s32, u8 *);
s32 textureResourceLoad(s32, s32 *, s32, s32);
void func_150CCD90(f32, f32 *, f32 *, f32 *);

Gfx *func_150C8DB8(Gfx *gdl, GameF5D80RadialEffect *arg1, s32 arg2) {
    GameF5D80RadialEffect *effect;
    s32 palette;
    u8 sync;
    s32 texture;
    s32 vtxIndex;
    s32 j;
    s32 ring;
    s32 pad[2];

    effect = arg1;
    sync = 1;
    vtxIndex = 0;
    gdl = effectGfxSetGeometryMode(gdl, 0x200205, 0x70400);
    gdl = effectGfxSetEnvColor(gdl, 0xFF, 0xFF, 0xFF, 0xFF, &sync);
    gdl = effectGfxSetPrimColor(gdl, 0xF2, 0, 0xFF, 0xFF, 0xFF, 0xFF, &sync);
    gdl = effectGfxSetCombine(gdl, 0x21, &sync);
    gdl = effectGfxSetOtherMode(gdl, 0x1DACA0, renderModePresets[14][1] | renderModePresets[14][0], &sync);
    texture = textureResourceLoad(*D_80090E84, &palette, 3, 0);
    gSPTexture(gdl++, 0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON);
    gDPSetTextureImage(gdl++, G_IM_FMT_CI, G_IM_SIZ_16b, 1, texture);
    gDPSetTile(gdl++, G_IM_FMT_CI, G_IM_SIZ_16b, 0, 0x000, G_TX_LOADTILE, 0, 0, 0, 0, 0, 0, 0);
    gDPLoadBlock(gdl++, G_TX_LOADTILE, 0, 0, 1007, 0);
    gDPSetTile(gdl++, G_IM_FMT_CI, G_IM_SIZ_4b, 2, 0x000, 1, 0, 0, 6, 0, 0, 5, 0);
    gDPSetTileSize(gdl++, 1, 0x402, 0x402, 0x47E, 0x4FE);
    gDPSetTile(gdl++, G_IM_FMT_CI, G_IM_SIZ_4b, 1, 0x080, 2, 0, 0, 5, 1, 0, 4, 1);
    gDPSetTileSize(gdl++, 2, 0x202, 0x202, 0x23E, 0x27E);
    gDPSetTile(gdl++, G_IM_FMT_CI, G_IM_SIZ_4b, 1, 0x0A0, 3, 0, 0, 4, 2, 0, 3, 2);
    gDPSetTileSize(gdl++, 3, 0x102, 0x102, 0x11E, 0x13E);
    gDPSetTile(gdl++, G_IM_FMT_CI, G_IM_SIZ_4b, 1, 0x0B0, 4, 0, 0, 3, 3, 0, 2, 3);
    gDPSetTileSize(gdl++, 4, 0x082, 0x082, 0x08E, 0x09E);
    gDPSetTile(gdl++, G_IM_FMT_CI, G_IM_SIZ_4b, 1, 0x0B8, 5, 0, 0, 2, 4, 0, 1, 4);
    gDPSetTileSize(gdl++, 5, 0x042, 0x042, 0x046, 0x04E);
    gDPSetTile(gdl++, G_IM_FMT_IA, G_IM_SIZ_4b, 2, 0x0BC, G_TX_RENDERTILE, 0, 0, 5, 15, 0, 5, 15);
    gDPSetTileSize(gdl++, G_TX_RENDERTILE, 0x802, 0x802, 0x87E, 0x87E);
    gDPSetTextureImage(gdl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, palette + texture - 0x20);
    gDPSetTile(gdl++, G_IM_FMT_IA, G_IM_SIZ_4b, 0, 0x100, 6, 0, 0, 0, 0, 0, 0, 0);
    gDPLoadSync(gdl++);
    gDPLoadTLUTCmd(gdl++, 6, 15);
    gSPTexture(gdl++, 0xFFFF, 0xFFFF, 4, G_TX_RENDERTILE, G_ON);
    {
        Vtx *buffer;
        s32 pad2[4];

        buffer = effect->vertices[drawBufferIndex];
        ring = 0;
        {
            Vtx *vtx;
            s32 flag;
            f32 cosine;
            f32 sine;
            f32 centerX;
            f32 centerZ;
            f32 u;
            f32 v;
            f32 x;
            f32 z;
            s32 pad3[2];
            f32 red;
            f32 green;
            f32 blue;

            cosine = effect->angles[0][0];
            sine = effect->angles[0][1];
            centerX = effect->x + effect->radius * cosine;
            centerZ = effect->z + effect->radius * sine;
            flag = 0;
            vtx = &buffer[vtxIndex];
            if (centerX * centerX + centerZ * centerZ < 10894295.0f) {
                flag = 1;
            }
            for (j = 0; j < D_80088820.count; j++) {
                u = (D_80088820.points + j)->u * effect->size;
                v = (D_80088820.points + j)->v * effect->size;
                x = centerX + u * cosine;
                z = centerZ + u * sine;
                vtx->v.ob[0] = x;
                vtx->v.ob[1] = (flag ? v : 0.0f) + effect->y;
                vtx->v.ob[2] = z;
                vtx->v.tc[0] = -((x * 0.03988662f + z * 0.03713737f + 110.230064f) * 32.0f);
                vtx->v.tc[1] = -((x * 0.054123953f + z * -0.058144543f + 50.14429f) * 32.0f);
                func_150CCD90(z, &red, &green, &blue);
                vtxIndex++;
                vtx->v.cn[0] = red;
                vtx->v.cn[1] = green;
                vtx->v.cn[2] = blue;
                vtx->v.cn[3] = flag ? 0xFF : 0;
                vtx++;
            }
        }
        while (ring < effect->angleCount) {
            Vtx *vtx;
            s32 flag;
            f32 cosine;
            f32 sine;
            f32 centerX;
            f32 centerZ;
            f32 u;
            f32 v;
            f32 x;
            f32 z;
            s32 index;
            s32 count;
            f32 red;
            f32 green;
            f32 blue;
            s32 pad4[2];

            if (ring + 1 == effect->angleCount) {
                index = 0;
            } else {
                index = ring + 1;
            }
            cosine = effect->angles[index][0];
            sine = effect->angles[index][1];
            centerX = effect->x + effect->radius * cosine;
            centerZ = effect->z + effect->radius * sine;
            flag = 0;
            vtx = &buffer[vtxIndex];
            if (centerX * centerX + centerZ * centerZ < 10894295.0f) {
                flag = 1;
            }
            for (j = 0; j < D_80088820.count; j++) {
                u = (D_80088820.points + j)->u * effect->size;
                v = (D_80088820.points + j)->v * effect->size;
                x = centerX + u * cosine;
                z = centerZ + u * sine;
                vtx->v.ob[0] = x;
                vtx->v.ob[1] = (flag ? v : 0.0f) + effect->y;
                vtx->v.ob[2] = z;
                vtx->v.tc[0] = -((x * 0.03988662f + z * 0.03713737f + 110.230064f) * 32.0f);
                vtx->v.tc[1] = -((x * 0.054123953f + z * -0.058144543f + 50.14429f) * 32.0f);
                func_150CCD90(z, &red, &green, &blue);
                vtxIndex++;
                vtx->v.cn[0] = red;
                vtx->v.cn[1] = green;
                vtx->v.cn[2] = blue;
                vtx->v.cn[3] = flag ? 0xFF : 0;
                vtx++;
            }
            count = D_80088820.count * 2;
            gSPVertex(gdl++, &effect->vertices[drawBufferIndex][vtxIndex - count], count, 0);
            for (j = 0; j < D_80088820.count - 1; j++) {
                gSP1Triangle(gdl++, j, j + 1, j + D_80088820.count + 1, 0);
                gSP1Triangle(gdl++, j, j + D_80088820.count + 1, j + D_80088820.count, 0);
            }
            ring++;
        }
    }
    return gdl;
}
