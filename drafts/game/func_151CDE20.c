// func_151CDE20 (src/game/game_1FA770.c): stage 3 (insn count +12, everything else matches): full=38 text=38 reloc=0 shape=23 (reduced TU); whole-file fdiff: only loop vertex B differs. Frame 0xC0, callee-saved set, regalloc and all other code match. Remaining: target keeps vtx cached in a register after 'vtx++' for the loop's second vertex (no lw 0xBC(sp) reloads, stores via t2, final vtx = t2+16), while the pre-loop second vertex reloads. That is ugen's leftover tree-node Mtype (Q2187/Q1661): with func_151CD7BC compiled as its #if 0 candidate C, K empty statements at its start (K=4..8) toggled the caching; ';' in this function, in func_151CDB94, and blank lines before the CD7BC pragma did not. Likely matches only once func_151CD7BC is C (merge them together). Key spellings: points[i].f indexing (base-first addu), 'last = index' in flags branch, plain if(points[last].t < points[index].t) with last = index AFTER the if (gives the target's materialized compare + delay slot).
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>

typedef struct D9FTrailPoint {
    Vec3f position;
    f32 unkC;
    f32 width;
    s16 alpha;
    u8 pad16[2];
    f32 t;
} D9FTrailPoint;

typedef struct D9FTrailState {
    u8 pad0[0x4C];
    u8 texture;
} D9FTrailState;

typedef struct D9FTrail {
    u8 pad0[0x10];
    Vec3f position;
    u8 pad1C[2];
    u16 flags;
    u8 pad20[5];
    u8 capacity;
    u8 pad26[6];
    s8 count;
    s8 start;
    s8 end;
    u8 pad2F[0x55];
    void *buffer;
    u8 pad88[0xC];
    D9FTrailPoint *points;
    D9FTrailState *state;
} D9FTrail;

typedef struct D9FTrailVertex {
    s16 x, y, z;
    s16 flag;
    s16 s, t;
    u8 r, g, b, a;
} D9FTrailVertex;

void doubleBufferAcquire(void **, s16, s32, void **, u8 *);
s32 effectGfxSetTexture(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
Gfx *effectGfxSetCombine(Gfx *, u8, u8 *);
Gfx *effectGfxSetGeometryMode(Gfx *, s32, s32);
Gfx *effectGfxSetOtherMode(Gfx *, s32, s32, u8 *);
extern s32 D_800AAEE0[];
extern s32 effectTextureDescriptors[][3];
extern s32 renderModePresets[][2];
extern s32 textureLutMode;
extern f32 cameraAngleSine[];
extern f32 cameraAngleCosine[];

Gfx *func_151CDE20(D9FTrail *trail, Gfx *gdl, s16 viewIndex) {
    D9FTrailVertex *vtx;
    s32 index;
    s32 last;
    u8 flag;
    f32 xOffset;
    f32 zOffset;
    Vec3f next;
    Vec3f previous;
    D9FTrailState *state;
    D9FTrailPoint *points;

    if (trail->count >= 2) {
        doubleBufferAcquire(&trail->buffer, viewIndex, (trail->capacity * 2 + 10) * sizeof(D9FTrailVertex),
                            (void **)&vtx, NULL);
        if (vtx != NULL) {
            state = trail->state;
            points = trail->points;
            flag = 1;
            gdl = (Gfx *)effectGfxSetTexture((s32)gdl, (s32)effectTextureDescriptors[D_800AAEE0[state->texture]],
                                             0, 0, 0, 0, D_800AAEE0[state->texture], 0, 0, &flag, 3);
            gdl = effectGfxSetCombine(gdl, 0x4E, &flag);
            gdl = effectGfxSetGeometryMode(gdl, 0x200005, 0x1F0600);
            gdl = effectGfxSetOtherMode(gdl, textureLutMode | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20,
                                        renderModePresets[3][0] | renderModePresets[3][1], &flag);
            if (trail->flags & 2) {
                index = trail->end - 1;
                if (index < 0) {
                    index = trail->capacity - 1;
                }
                previous = trail->position;
                last = index;
            } else {
                last = trail->end - 1;
                if (last < 0) {
                    last = trail->capacity - 1;
                }
                index = last - 1;
                if (index < 0) {
                    index = trail->capacity - 1;
                }
                previous = points[last].position;
            }
            next = points[index].position;
            zOffset = cameraAngleSine[viewIndex] * points[last].width;
            xOffset = cameraAngleCosine[viewIndex] * points[last].width;
            vtx->x = previous.x + xOffset;
            vtx->y = previous.y;
            vtx->z = previous.z - zOffset;
            vtx->s = 0;
            vtx->t = points[last].t;
            vtx->r = 0xFF;
            vtx->g = 0xFF;
            vtx->b = 0xFF;
            vtx->a = points[last].alpha;
            vtx->flag = 0;
            vtx++;
            vtx->x = previous.x - xOffset;
            vtx->y = previous.y;
            vtx->z = previous.z + zOffset;
            vtx->s = 0x7FF;
            vtx->t = points[last].t;
            vtx->r = 0xFF;
            vtx->g = 0xFF;
            vtx->b = 0xFF;
            vtx->a = points[last].alpha;
            vtx->flag = 0;
            vtx++;
            do {
                zOffset = cameraAngleSine[viewIndex] * points[index].width;
                xOffset = cameraAngleCosine[viewIndex] * points[index].width;
                vtx->x = next.x + xOffset;
                vtx->y = next.y;
                vtx->z = next.z - zOffset;
                vtx->s = 0;
                vtx->t = points[index].t;
                vtx->r = 0xFF;
                vtx->g = 0xFF;
                vtx->b = 0xFF;
                vtx->a = points[index].alpha;
                vtx->flag = 0;
                vtx++;
                vtx->x = next.x - xOffset;
                vtx->y = next.y;
                vtx->z = next.z + zOffset;
                vtx->s = 0x7FF;
                vtx->t = points[index].t;
                vtx->r = 0xFF;
                vtx->g = 0xFF;
                vtx->b = 0xFF;
                vtx->a = points[index].alpha;
                vtx->flag = 0;
                vtx++;
                gSPVertex(gdl++, vtx - 4, 4, 0);
                gSP1Triangle(gdl++, 0, 1, 2, 0);
                gSP1Triangle(gdl++, 1, 3, 2, 0);
                if (points[last].t < points[index].t) {
                    func_10022EC0(vtx, vtx - 2, 0x20);
                    vtx[-2].t -= 0x4000;
                    vtx++;
                    vtx[-2].t -= 0x4000;
                    vtx++;
                }
                last = index;
                index--;
                if (index < 0) {
                    index = trail->capacity - 1;
                }
                previous = points[last].position;
                next = points[index].position;
            } while (last != trail->start);
        }
    }
    return gdl;
}
