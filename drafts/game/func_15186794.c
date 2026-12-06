// func_15186794 (src/game/game_1B1600.c): stage 4: full=621 text=454 reloc=4 shape=169; frame 0x138 and callee-saved set (s0-s7,fp,fs0,fs1) match with a named actor = &actors[i] local; CFG/ops match (GBI F3DEX2 macros, explicit gSPVertex words on one line, tri4 custom 0x10 command, overflow if/else). Remaining = regalloc: target keeps the IV (0x74) and i uncoloured in the actor filter (view piece in a1, field_74 load CSE'd in a0, AND recomputed), &D_8008D3E0 coloured in fp in the pass loop, triCount uncoloured (here ra -> tri loop registers shift by one), tris in s5 in the pass loop; overflow v0=0 hoisted (target beql copy). Needs Game184DF0Actor fields split (field_0/5/65/66/74/84/124/2C8/31C) and func_15184FA4 returning Game1B1600Command * (text-identical).
/* D11F draft. Needs, in game_1B1600.c: Game184DF0Actor pads split into fields
 * field_0 (s32 @0), field_5 (u8), field_65, field_66, field_74 (u8), field_84 (u16),
 * field_124 (u8), field_2C8 (u8), struct D11FShadowLink *field_31C (@0x31C);
 * func_15184FA4 returning Game1B1600Command * (arg0 = func_1510B7B4(arg0, arg3); ... return arg0;),
 * text-identical for func_15184FA4; placed after the D_800DE01C..D_800DE030 externs. */
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_render_view.h"

typedef struct D11FShadowLink {
    u8 pad0[0x95];
    u8 field_95;
    u8 pad96[2];
    u8 field_98;
} D11FShadowLink;

typedef struct D11FLevelSettings {
    u8 pad0[0x1E];
    u16 field_1E;
} D11FLevelSettings;

void *func_10003C40(s32, s32, s32, s32);
void func_10004074(void *);
void *func_10022EC0(void *, const void *, u32);
u8 actorGetOverrideOrLastAutomaticModel(void *, s32 *);
s32 func_1503DA9C(void *, s32, s32, s32);
s32 func_15185F24(Game1B1600Record *, s32, s32, Vtx *, s32 *, s32);
s32 func_151873E4(s32, s32, s32, s32, s32, s32, s32);
extern s32 D_8008D3E0;
extern u8 D_8008D410[];
extern f32 D_800A737C;
extern f32 D_800A7380;
extern void *levelSettings;
extern u32 *modelAlternateDisplayLists[];
extern s32 renderPlayerIndex;
extern s32 gfxListBuffers[];
extern s32 gfxListCommandLimit;
extern Vp D_800DF090[];
extern u8 D_800DF0E0;

Game1B1600Command *func_15186794(Game1B1600Command *gdl, s32 view) {
    Game1B1600Record *tris;
    u32 triCount;
    Vtx *vtx;
    u32 used;
    s32 batch;
    s32 flag;
    u32 pass;
    s32 k;
    Game1B1600Command *vtxCmd;
    Game184150Matrix *mtx;
    s32 counts[5];
    s32 i;
    s32 shadowCount;
    s32 n;
    s32 base;
    Game1B1600Command *saved;
    s32 last;
    s32 variant;
    s32 model;
    f32 sx;
    f32 sy;
    f32 sz;
    f32 minDist;
    Game1B1600Command *start;
    s32 j;
    s32 first;
    s32 overflow;
    Game184DF0Actor *actor;

    shadowCount = 0;
    start = gdl;
    if (view != 0) {
        return gdl;
    }
    if (D_8008D3E0 > D_800DE01C) {
        D_8008D3E0 = D_800DE01C;
        D_800DE028 *= D_800A737C;
    } else {
        if (((D11FLevelSettings *)levelSettings)->field_1E == 0) {
            ((D11FLevelSettings *)levelSettings)->field_1E = 400;
        }
        if (D_8008D3E0 < D_800DE020) {
            D_800DE028 += ((f32)(u32)((D11FLevelSettings *)levelSettings)->field_1E - D_800DE028) * D_800A7380;
        }
        if (D_8008D3E0 < D_800DE024) {
            D_8008D3E0 = D_800DE024;
        }
    }
    vtx = func_10003C40((D_8008D3E0 + 28) * sizeof(Vtx), 3, 1, 1);
    if (vtx == NULL) {
        return gdl;
    }
    tris = func_10003C40(D_8008D3E0 * sizeof(Game1B1600Record), 2, 1, 1);
    if (tris == NULL) {
        func_10004074(vtx);
        return gdl;
    }
    func_10022EC0(&D_800DF090[view], &renderViews[renderPlayerIndex].viewports[drawBufferIndex], sizeof(Vp));
    D_800DF090[view].vp.vtrans[2] = (D_800DF090[view].vp.vtrans[2] * D_800DE030) >> 10;
    saved = gdl;
    used = 0;
    for (i = 0; i < 25; i++) {
        actor = &actors[i];
        if (actor->field_0 == 0 || actor->matrices == NULL || (actor->field_74 & (1 << view)) ||
            actor->field_5 != 0 || (actor->field_66 & 0x10) != 0x10 ||
            (actor->field_74 & (1 << view)) == (1 << view) || actor->field_84 == 0x2D8 ||
            (actor->field_31C != NULL &&
             (actor->field_31C->field_95 != 0 || actor->field_31C->field_98 != 0)) ||
            (D_800DF0E0 & (1 << i))) {
            continue;
        }
        if (actor->field_65 != 0 && actor->model != 0x62) {
            continue;
        }
        if (actor->field_2C8 != 0) {
            model = actorGetOverrideOrLastAutomaticModel(actor, &variant);
            func_1503DA9C(actor, model, variant, 0);
        } else {
            model = actor->model;
            variant = 0;
        }
        if (modelAlternateDisplayLists[model] == NULL) {
            continue;
        }
        if (func_15184DF0(i, view, &sx, &sy, &sz) == 0) {
            continue;
        }
        minDist = 0.0f;
        for (pass = 0; pass < D_800DE038 && shadowCount < 8 && used < D_8008D3E0; pass++) {
            minDist = func_15184368(i, shadowCount, sx, sy, sz, minDist);
            if (minDist == 0.0f) {
                break;
            }
            mtx = &D_800DF0F8[shadowCount];
            triCount = func_151873E4((s32)actor->x, (s32)actor->z, 230, (s32)tris, (s32)mtx,
                                     (s32)&tris[D_8008D3E0 - 2],
                                     func_1518652C((s32)actor->x, (s32)actor->z, 230, (s32)tris, (s32)mtx,
                                                   (s32)&tris[D_8008D3E0 - 2]));
            if (triCount != 0) {
                batch = 0;
                k = 0;
                gdl = func_15184FA4(gdl, i, shadowCount, view);
                if (actor->field_127 != 0xFF && actor->field_1C8 < 2) {
                    flag = 1;
                } else if (i + 1 == actors[actor->field_124].field_65 &&
                           actors[actor->field_124].field_127 != 0xFF && actor->model == 0x53) {
                    flag = 1;
                } else {
                    flag = 0;
                }
                gSPDisplayList(gdl++, D_8008D410);
                gSPViewport(gdl++, &D_800DF090[view]);
                gDPSetOtherMode(gdl++, 0x082C3F, 0x5049D8);
                gDPLoadTextureBlock(gdl++, D_800DF088, G_IM_FMT_I, G_IM_SIZ_8b, 64, 64, 0, G_TX_CLAMP, G_TX_CLAMP,
                                    G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
                vtxCmd = gdl++;
                for (k = 0; k < triCount && used < D_8008D3E0; k++) {
                    if (k % 3 == 2) {
                        func_15185F24(&tris[k - 2], 3, 0x1A, vtx, counts, flag);
                        for (j = 0; j < 4; j++) {
                            n = counts[j + 1] - counts[j];
                            batch += n;
                            vtx += n;
                            used += n;
                            if (batch > 16) {
                                first = batch - n;
                                vtxCmd->w0 = _SHIFTL(G_VTX, 24, 8) | _SHIFTL(first, 12, 8) | _SHIFTL(first, 1, 7); vtxCmd->w1 = (u32)&vtx[-batch];
                                vtxCmd = gdl++;
                                batch = n;
                            }
                            base = batch - n;
                            n -= 2;
                            last = base + n;
                            while (n > 0) {
                                if (n >= 4) {
                                    { Game1B1600Command *command = gdl++; command->w0 = 0x10000000 | ((base & 0x1F) << 23) | (((last - 3) & 0x1F) << 18) | ((((last - 2) >> 2) & 7) << 15) | ((base & 0x1F) << 10) | (((last - 2) & 0x1F) << 5) | ((last - 1) & 0x1F); command->w1 = ((last - 2) << 30) | ((base & 0x1F) << 25) | ((last & 0x1F) << 20) | (((last + 1) & 0x1F) << 15) | ((base & 0x1F) << 10) | (((last - 1) & 0x1F) << 5) | (last & 0x1F); }
                                    n -= 4;
                                    last -= 4;
                                } else if (n >= 2) {
                                    gSP2Triangles(gdl++, base, last, last + 1, 0, base, last - 1, last, 0);
                                    n -= 2;
                                    last -= 2;
                                } else {
                                    gSP1Triangle(gdl++, base, last, last + 1, 0);
                                    n -= 1;
                                    last -= 1;
                                }
                            }
                        }
                    }
                }
                if (batch != 0) {
                    vtxCmd->w0 = _SHIFTL(G_VTX, 24, 8) | _SHIFTL(batch, 12, 8) | _SHIFTL(batch, 1, 7); vtxCmd->w1 = (u32)&vtx[-batch];
                } else {
                    gdl = vtxCmd;
                }
                gDPPipeSync(gdl++);
                shadowCount++;
            }
        }
    }
    if (shadowCount != 0) {
        gdl = func_1510B7B4(gdl, view);
        gSPViewport(gdl++, &renderViews[renderPlayerIndex].viewports[drawBufferIndex]);
    } else {
        gdl = saved;
    }
    if (used >= D_8008D3E0) {
        D_8008D3E0 = used + 48;
    } else {
        D_8008D3E0 = used;
    }
    D_800DF0E0 = 0;
    D_800DF0E1 = 0;
    func_10004074(tris);
    if (gfxListCommandLimit < (((s32)gdl - gfxListBuffers[drawBufferIndex]) >> 3)) {
        overflow = 1;
    } else {
        overflow = 0;
    }
    if (overflow != 0) {
        return start;
    }
    return gdl;
}
