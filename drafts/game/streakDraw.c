// streakDraw (src/game/game_183640.c): stage 6: full=19 text=19 reloc=0 shape=5; D8AD: FAKE alias dropped (typed `streak = arg1;` first statement + no len local fixes FP colouring, full 18 with cast), `preset = look & 0xFF` (u32 and-candidate kills the look CSE: lhu into ring temp t6, Q0152/Q2041 class) and `mode = mode|5|0x200000; f(gdl, mode, ...)` (no (s16) FAKE, 268 insns). Rule: target colours mode v1 then copies into a1 at the join (`move a1,v1`); passing mode directly gives it the a1 argument hint (Q2039) so mode itself takes a1 and flags then takes v1 instead of a0 (forbidden set shifts). Remaining: mode in a1 (target v1 + join copy), flags v1 vs a0, `move a0,s1` delay fill. Tried s16/u16/u32 mode, block-scoped geom copy (hint lost, ring +1), mode init at decl (s2), permuter 600s (best `sync = flags; if (sync & 4)` = 18, a FAKE).
/* Shared streak struct (also used by matched func_15156190): */
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>

typedef struct R183640Streak {
    u8 pad0[0x10];
    Vec3f pos;
    Vec3f vel;
    Vec3f tail;
    Vec3f tailVel;
    u8 flags;
    u8 pad41;
    s16 timer;
    u16 look;
    u8 pad46[2];
    f32 width;
    u8 alpha;
    u8 pad4D;
    s16 fadeTime;
    s16 fadeRate;
    u8 pad52[6];
    Vtx template[3];
    Vtx *buffers[4];
} R183640Streak;

typedef struct R183640StreakDesc {
    Vec3f pos;
    Vec3f dir;
    f32 speed;
    f32 tailSpeed;
    u8 headColor[4];
    u8 tailColor[4];
    u8 flags;
    u8 pad29;
    s16 timer;
    u16 look;
    u8 pad2E[2];
    f32 width;
    u8 alpha;
    u8 pad35;
    s16 fadeTime;
    s16 fadeRate;
} R183640StreakDesc;

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

typedef struct R183640Camera {
    u8 pad0[0x2F8];
    Vec3f position;
    u8 pad304[0x9A0 - 0x304];
} R183640Camera;

void doubleBufferAcquire(void **, s16, s32, void **, u8 *);
void *func_10022EC0(void *, const void *, u32);
Gfx *effectGfxSetGeometryMode(Gfx *, s32, s32);
Gfx *effectGfxSetEnvColor(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *effectGfxSetPrimColor(Gfx *, s32, s32, s32, s32, s32, s32, u8 *);
Gfx *effectGfxSetCombine(Gfx *, u8, u8 *);
Gfx *effectGfxSetOtherMode(Gfx *, s32, s32, u8 *);
extern R183640Camera *cameras;
extern s32 renderModePresets[][2];

Gfx *streakDraw(Gfx *gdl, R183640Streak *arg1, s16 arg2) {
    R183640Streak *streak;
    Vec3f d1;
    Vec3f d2;
    Vec3f n;
    Vec3f *cam;
    f32 len2;
    u8 sync;
    s16 flags;
    s32 mode;
    Vtx *vtx;
    u8 preset;
    u8 combine;
    u8 fresh;
    f32 scale;

    streak = arg1;
    doubleBufferAcquire((void **)streak->buffers, arg2, 0x30, (void **)&vtx, &fresh);
    if (fresh) {
        func_10022EC0(streak->buffers[arg2], streak->template, 0x30);
        func_10022EC0((u8 *)streak->buffers[arg2] + 0x30, streak->template, 0x30);
    }
    cam = &cameras[arg2].position;
    sync = 1;
    flags = streak->flags & 6;
    mode = 0;
    combine = (streak->look & 0xFF00) >> 8;
    preset = streak->look & 0xFF;
    if (flags & 2) {
        mode = 0x200;
    }
    if (flags & 4) {
        mode |= 0x400;
    }
    mode = mode | 5 | 0x200000;
    gdl = effectGfxSetGeometryMode(gdl, mode, 0x1F0600);
    gdl = effectGfxSetEnvColor(gdl, 0, 0, 0, streak->alpha, &sync);
    gdl = effectGfxSetPrimColor(gdl, 0, 0, 0, 0, 0, 0, &sync);
    gdl = effectGfxSetCombine(gdl, combine, &sync);
    gdl = effectGfxSetOtherMode(gdl, 0x82CA0, renderModePresets[preset][0] | renderModePresets[preset][1], &sync);
    d1.x = streak->pos.x - streak->tail.x;
    d1.y = streak->pos.y - streak->tail.y;
    d1.z = streak->pos.z - streak->tail.z;
    d2.x = streak->pos.x - cam->x;
    d2.y = streak->pos.y - cam->y;
    d2.z = streak->pos.z - cam->z;
    n.x = d1.y * d2.z - d2.y * d1.z;
    n.y = d1.z * d2.x - d2.z * d1.x;
    n.z = d1.x * d2.y - d2.x * d1.y;
    len2 = n.x * n.x + n.y * n.y + n.z * n.z;
    if (len2 == 0.0f) {
        n.x = 0.0f;
        n.y = 0.0f;
        n.z = 0.0f;
    } else {
        scale = streak->width / sqrtf(len2);
        n.x *= scale;
        n.y *= scale;
        n.z *= scale;
    }
    vtx[0].v.ob[0] = streak->tail.x;
    vtx[0].v.ob[1] = streak->tail.y;
    vtx[0].v.ob[2] = streak->tail.z;
    vtx[1].v.ob[0] = streak->pos.x + n.x;
    vtx[1].v.ob[1] = streak->pos.y + n.y;
    vtx[1].v.ob[2] = streak->pos.z + n.z;
    vtx[2].v.ob[0] = streak->pos.x - n.x;
    vtx[2].v.ob[1] = streak->pos.y - n.y;
    vtx[2].v.ob[2] = streak->pos.z - n.z;
    gSPVertex(gdl++, vtx, 3, 0);
    gSP1Triangle(gdl++, 0, 1, 2, 0);
    return gdl;
}
