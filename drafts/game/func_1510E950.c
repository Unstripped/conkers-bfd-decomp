// func_1510E950 (src/game/game_13BB20.c): stage 3: full=630 text=581 reloc=40 shape=224; frame 0x140 vs 0x148, text 4 insns short; callee-saved set matches; needs prototype (s32 *, s16 (*)[3], s16 (*)[3], f32 *, f32 *, s32 *, s16 *, f32 x4, u16, u8 *, f32, f32, s32) with wrapper casts; -10000.0f is a coloured literal (f12, per-branch pool words D_800A2D60..90 incl. 4 unreferenced, Q1807/Q2337) needing a const-prop'd 'lowest' local for the target's c.eq.s fa0,fa0; set-2 loop needs '/ 256.0f' (separate constant from '* 0.00390625f', coloured fs5); set-2 arm needs block locals (list/output/bestIdx memory) for its .endb; remaining: last loop's attrs-else arm ends with explicit 'b incr' (target has an extra jump block, cause unknown), bestIdx 'move t0,zero' piece, IV temp at -172 vs -184 (3 more block-local words), scheduling in main loop and the found block (outHeight/groundHits loads), final copy-loop guard beqz vs beqzl
typedef struct D10YPlacedObject {
    u8 pad0[0x40];
    s32 defaultAttr;
    s32 *attrs;
    u8 pad48[7];
    u8 flags;
    u8 pad50[8];
    u16 attrBase;
    u8 pad5A[0x46];
} D10YPlacedObject;

extern s32 placedObjects;
extern u32 *placedObjectActorMasks;
extern s32 collisionTriangles;
extern s32 *triangleAttributes;
extern s32 modelSupportTriangles[];
extern u8 collisionSetEnabled[];
extern u8 actors[];
extern f32 D_800DBE54;
extern f32 D_800DBE58;
extern u16 D_800DBE60;
extern f32 D_800DBE64;
extern f32 D_800DBE68;
extern f32 D_800DBE6C;
extern f32 D_800DBE70;
extern u8 D_800D37E0[];
extern u8 D_800D3830;
s32 func_150A6568(s16, s16, s32 *, u16, s32, s32, s32, s32);
s32 func_150A43E0(s32, s32, s32, void *);
void func_150A44F0(s32, void *, s32);
s32 func_150A4FA0(s32, s32);
s32 func_150A3A70(s32, s32);
void collisionSelectSet(s32);

#define D10Y_OBJECTS ((D10YPlacedObject *)placedObjects)

void func_1510E950(s32 *outTri, s16 (*outVerts)[3], s16 (*nearVerts)[3], f32 *outHeight, f32 *outNear, s32 *outAttr,
                   s16 *outSet, f32 x, f32 y, f32 z, f32 top, u16 mode, u8 *actor, f32 arg13, f32 arg14, s32 arg15) {
    f32 h;
    s32 bestHit;
    f32 floor;
    s32 first;
    f32 ceiling;
    s16 *v;
    s32 bestSet;
    Game13BB20Surface *hit;
    s32 total;
    s32 idx;
    f32 bestHeight;
    s32 pad5;
    u8 **tri;
    s32 pad6;
    s32 offset;
    s32 setCount;
    s32 iz;
    s32 found;
    f32 lowest;
    s32 pad7;
    s32 objId;
    s32 dummyAttr;
    s32 i;
    s32 candidate;
    s32 set;
    s32 attr;
    s32 count;
    s32 ix;
    s32 altHit;
    s32 altSet;
    s32 altFound;
    s32 checkFirst;
    s32 pad9;
    f32 margin;

    total = 0;
    tri = NULL;
    attr = 0;
    candidate = 0;
    if (outTri != NULL) {
        *outTri = 0;
    }
    if (actor != NULL) {
        margin = D_800DBE64;
    } else {
        margin = 50.0f;
    }
    D_800DBE68 = x;
    D_800DBE6C = y;
    altFound = 0;
    D_800DBE70 = z;
    *outHeight = -10000.0f;
    if (outAttr == NULL) {
        dummyAttr = 0;
        outAttr = &dummyAttr;
    }
    ceiling = 20000.0f;
    lowest = -10000.0f;
    D_800DBE54 = -10000.0f;
    objId = 0;
    D_800DBE60 = 0;
    if (actor != NULL) {
        *(s16 *)(actor + 0x19E) = 0;
    }
    setCount = 4;
    first = 1;
    checkFirst = 1;
    if (outNear != NULL) {
        *outNear = -10000.0f;
    }
    for (set = 0; set < setCount; set++) {
        if (collisionSetEnabled[set] != 1) {
            continue;
        }
        if (set == 3 && actor != NULL && (*(s32 *)(actor + 0xF8) & 0x200)) {
            continue;
        }
        ix = x;
        iz = z;
        i = 0;
        found = 0;
        collisionSelectSet(set);
        if (set == 2) {
            s32 list;
            s32 output;
            s32 bestIdx;
            f32 best;
            u8 **verts;
            s32 vofs;

            list = func_150A6568(ix, iz, &output, mode, ix, iz, arg13, arg14);
            func_150A44F0(list, D_800D37E0, 0);
            if (outNear != NULL) {
                bestIdx = 0;
                func_150A44F0(output, &D_800D3830, 0);
                count = func_150A43E0(ix, iz, output, &D_800D3830);
                if (count != 0) {
                    best = -10000.0f;
                    for (i = 0; i < count; i++) {
                        h = groundHits[i].height / 256.0f;
                        if (best < h && h < ceiling) {
                            bestIdx = i;
                            best = h;
                        }
                    }
                    *outNear = best;
                }
                if (*outNear != -10000.0f && nearVerts != NULL) {
                    verts = groundHits[bestIdx].vertices;
                    vofs = groundHits[bestIdx].offset;
                    for (i = 0; i < 3; i++) {
                        v = (s16 *)(verts[i] + vofs);
                        nearVerts[i][0] = v[0];
                        nearVerts[i][1] = v[1];
                        nearVerts[i][2] = v[2];
                    }
                }
            }
            count = func_150A43E0(ix, iz, list, D_800D37E0);
        } else if (set == 3) {
            count = func_150A4FA0(ix, iz);
        } else {
            count = func_150A3A70(ix, iz);
        }
        total += count;
        if (first != 0) {
            bestHeight = -10000.0f;
            bestHit = -1;
            bestSet = set;
            first = 0;
        }
        for (i = 0; i < count; i++) {
            h = groundHits[i].height * 0.00390625f;
            if (arg15 == 0 && checkFirst != 0 && *outHeight == -10000.0f && (lowest == -10000.0f || h < lowest)) {
                if (collisionHitFacesUp(i)) {
                    altFound = 1;
                    altHit = i;
                    altSet = set;
                }
            }
            if (D_800DBE54 < h) {
                D_800DBE54 = h;
            }
            if (y < top) {
                if (h < top + margin && bestHeight < h) {
                    candidate = 1;
                }
            } else if (h < y + margin) {
                if (h < top) {
                    if (bestHeight < h) {
                        candidate = 1;
                    }
                } else if (bestHeight < top) {
                    candidate = 1;
                } else if (h < bestHeight) {
                    candidate = 1;
                }
            }
            if (candidate != 0) {
                candidate = 0;
                if (collisionHitFacesUp(i)) {
                    bestSet = set;
                    found = 1;
                    bestHeight = h;
                    bestHit = i;
                }
            }
        }
        if (found != 0 || altFound != 0) {
            if (found == 0 && altFound != 0) {
                bestHit = altHit;
                bestSet = altSet;
            }
            altFound = 0;
            if (outSet != NULL) {
                *outSet = bestSet;
            }
            if (bestHit != -1) {
                hit = &groundHits[bestHit];
                checkFirst = 0;
                *outHeight = hit->height * 0.00390625f;
                if (*outHeight < -10000.0f) {
                    *outHeight = -10000.0f;
                }
                tri = hit->vertices;
                offset = hit->offset;
                if (set != 3) {
                    if (actor != NULL && offset == 0) {
                        *(s16 *)(actor + 0x19E) = ((s32)tri - collisionTriangles) / 12;
                    }
                } else if (actor != NULL) {
                    *(s16 *)(actor + 0x19E) = ((s32)tri - modelSupportTriangles[actors[hit->owner * 0x32C + 4]]) / 12;
                }
                if (offset == 0 && outTri != NULL) {
                    *outTri = (s32)hit->vertices;
                }
            } else {
                *outHeight = -10000.0f;
                offset = 0;
                if (outTri != NULL) {
                    *outTri = collisionTriangles;
                }
                tri = (u8 **)collisionTriangles;
            }
            idx = ((s32)tri - collisionTriangles) / 12;
            if (set == 0 && outAttr != NULL) {
                if (triangleAttributes != NULL) {
                    *outAttr = triangleAttributes[idx];
                } else {
                    *outAttr = 0;
                }
            } else if (set == 2 && outAttr != NULL) {
                D_800DBE60 = groundHits[bestHit].owner + 1;
                if (D10Y_OBJECTS[D_800DBE60 - 1].attrs != NULL) {
                    *outAttr = D10Y_OBJECTS[D_800DBE60 - 1].attrs[idx - D10Y_OBJECTS[D_800DBE60 - 1].attrBase];
                } else {
                    *outAttr = D10Y_OBJECTS[D_800DBE60 - 1].defaultAttr;
                }
            } else if (outAttr != NULL) {
                *outAttr = 0;
            }
            if (set == 3) {
                objId = groundHits[bestHit].owner + 1;
            }
        }
        if (count >= 2) {
            if (*outHeight < y) {
                floor = y;
            } else {
                floor = *outHeight;
            }
            for (i = 0; i < count; i++) {
                h = groundHits[i].height * 0.00390625f;
                if (floor < h && h < ceiling) {
                    if (!collisionHitFacesUp(i)) {
                        ceiling = h;
                        idx = ((s32)groundHits[i].vertices - collisionTriangles) / 12;
                        if (set == 0) {
                            if (triangleAttributes != NULL) {
                                attr = triangleAttributes[idx];
                            } else {
                                attr = 0;
                            }
                        } else {
                            attr = 0;
                            if (set == 2) {
                                s32 id;

                                id = groundHits[i].owner + 1;
                                if (D10Y_OBJECTS[id - 1].attrs != NULL) {
                                    attr = D10Y_OBJECTS[id - 1].attrs[idx - D10Y_OBJECTS[id - 1].attrBase];
                                } else {
                                    attr = D10Y_OBJECTS[id - 1].defaultAttr;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (outNear != NULL) {
        if (ceiling != 10000.0f && (attr & 0x1F) == 8) {
            *outNear = 10000.0f;
        }
        if (*outNear == -10000.0f && (*outAttr & 0x1F) == 8) {
            *outNear = *outHeight;
        }
    }
    if (tri != NULL && outVerts != NULL) {
        for (i = 0; i < 3; i++) {
            v = (s16 *)(tri[i] + offset);
            outVerts[i][0] = v[0];
            outVerts[i][1] = v[1];
            outVerts[i][2] = v[2];
        }
        if (outTri != NULL) {
            *outTri = 0;
        }
    }
    if (actor != NULL) {
        *(u16 *)(actor + 0x1A0) = D_800DBE60;
        if (D_800DBE60 != 0 && y - *outHeight < 10.0f) {
            D10Y_OBJECTS[D_800DBE60 - 1].flags |= 0x84;
            placedObjectActorMasks[D_800DBE60 - 1] |= 1 << ((actor - actors) / 0x32C);
        }
        if (objId != 0 && y - *outHeight < 10.0f) {
            actor[0x274] = objId;
        } else {
            actor[0x274] = 0;
        }
    }
    if (total == 0) {
        *outHeight = -10000.0f;
        if (outAttr != NULL) {
            *outAttr = 0;
        }
    }
    if (actor != NULL) {
        *(f32 *)(actor + 0x17C) = ceiling;
    }
    D_800DBE58 = ceiling;
}
