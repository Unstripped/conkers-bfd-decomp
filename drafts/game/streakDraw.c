// func_151564F8 (src/game/game_183640.c): stage 6: full=26 text=26 reloc=0 shape=10 (269 vs 268 insns, from 120); permuter x2. FAKE streak=arg1 alias fixes pos.x/y/z FP colouring and spill slots; FAKE (s16)mode cast realigns ugen t-ring start (+2) but emits sll/sra where target has move a1,v1 (+1 insn). Without the cast: full=110 text=110, 268 insns. Remaining: look (lhu 0x44) coloured v0 where target keeps it in ring t6; target colours a no-code copy of mode in a1 at the join (likely mode live-range split). Tried s16/u16/u32 mode, (u32)/(s32)/(u16)/(s8) casts, flags reuse, renderMode local, ternary/if-else mode, look local, combine/preset order.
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

void func_151D5D60(void **, s16, s32, void **, u8 *);
void *func_10022EC0(void *, const void *, u32);
Gfx *func_15142B7C(Gfx *, s32, s32);
Gfx *func_15142C10(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *func_15142CF0(Gfx *, s32, s32, s32, s32, s32, s32, u8 *);
Gfx *func_1513F4E4(Gfx *, u8, u8 *);
Gfx *func_15142FBC(Gfx *, s32, s32, u8 *);
extern R183640Camera *D_800DBFF0;
extern s32 D_800A4AC8[][2];

Gfx *func_151564F8(Gfx *gdl, R183640Streak *arg1, s16 arg2) {
    f32 len;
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
    R183640Streak *streak;

    func_151D5D60((void **)arg1->buffers, arg2, 0x30, (void **)&vtx, &fresh);
    streak = arg1; // FAKE: alias renumbers pos/tail ilods so FP colouring matches (z f0, x f2, y f12) and spill slots match
    if (fresh) {
        func_10022EC0(streak->buffers[arg2], streak->template, 0x30);
        func_10022EC0((u8 *)streak->buffers[arg2] + 0x30, streak->template, 0x30);
    }
    cam = &D_800DBFF0[arg2].position;
    sync = 1;
    flags = streak->flags & 6;
    mode = 0;
    combine = (streak->look & 0xFF00) >> 8;
    preset = streak->look;
    if (flags & 2) {
        mode = 0x200;
    }
    if (flags & 4) {
        mode |= 0x400;
    }
    gdl = func_15142B7C(gdl, (s16)mode | 5 | 0x200000, 0x1F0600); // FAKE: (s16) cvt candidate realigns the ugen t-ring start (+1 insn: sll/sra where target has move a1,v1)
    gdl = func_15142C10(gdl, 0, 0, 0, streak->alpha, &sync);
    gdl = func_15142CF0(gdl, 0, 0, 0, 0, 0, 0, &sync);
    gdl = func_1513F4E4(gdl, combine, &sync);
    gdl = func_15142FBC(gdl, 0x82CA0, D_800A4AC8[preset][0] | D_800A4AC8[preset][1], &sync);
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
        len = sqrtf(len2);
        scale = streak->width / len;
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
