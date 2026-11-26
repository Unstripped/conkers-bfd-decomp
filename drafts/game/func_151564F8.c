// func_151564F8 (src/game/game_183640.c): stage 6: full=120 text=120 reloc=0 shape=12; same frame 0x98, same s0/s1 save set and instruction count, so the remaining diff is register choice and spill slots only. (1) Early integer temps are 2 registers off: target starts with t3 at &fresh and stays +2 through the whole function. (2) pos.x/y/z land in f0/f2/f12 where the target has f2/f12/f0: z must colour first, but all three tie at adjsave 3.0 and the tie goes to x's lower candidate bit. (3) x2 and pre-scale n.z spill slots: target 0x3C/0x40, ours 0x48/0x3C. (4) mode is copied into a1 before |5 in the target. Tried: an extra first local (len, which fixed the frame), D_800A4AC8 [0]|[1] order, separate n=0 statements (fixed the zero branch), all d1 orders, d2 first, mode as ternary/if-else/u32/late/early, func_151D5D60 prototype variants (no effect)
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

typedef struct M6A3D0Streak {
    u8 pad0[0x10];
    Vec3f pos;
    u8 pad1C[0xC];
    Vec3f tail;
    u8 pad34[0xC];
    u8 flags;
    u8 pad41;
    s16 timer;
    u16 look;
    u8 pad46[2];
    f32 width;
    u8 alpha;
    u8 pad4D[0xB];
    Vtx template[3];
    Vtx *buffers[1];
} M6A3D0Streak;

typedef struct M6A3D0Camera {
    u8 pad0[0x2F8];
    Vec3f position;
    u8 pad304[0x9A0 - 0x304];
} M6A3D0Camera;

void func_151D5D60(void **, s16, s32, void **, u8 *);
void *func_10022EC0(void *, const void *, u32);
Gfx *func_15142B7C(Gfx *, s32, s32);
Gfx *func_15142C10(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *func_15142CF0(Gfx *, s32, s32, s32, s32, s32, s32, u8 *);
Gfx *func_1513F4E4(Gfx *, u8, u8 *);
Gfx *func_15142FBC(Gfx *, s32, s32, u8 *);
extern M6A3D0Camera *D_800DBFF0;
extern s32 D_800A4AC8[][2];

Gfx *func_151564F8(Gfx *gdl, M6A3D0Streak *arg1, s16 arg2) {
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

    func_151D5D60((void **)arg1->buffers, arg2, 0x30, (void **)&vtx, &fresh);
    if (fresh) {
        func_10022EC0(arg1->buffers[arg2], arg1->template, 0x30);
        func_10022EC0((u8 *)arg1->buffers[arg2] + 0x30, arg1->template, 0x30);
    }
    cam = &D_800DBFF0[arg2].position;
    sync = 1;
    flags = arg1->flags & 6;
    mode = 0;
    combine = (arg1->look & 0xFF00) >> 8;
    preset = arg1->look;
    if (flags & 2) {
        mode = 0x200;
    }
    if (flags & 4) {
        mode |= 0x400;
    }
    gdl = func_15142B7C(gdl, mode | 5 | 0x200000, 0x1F0600);
    gdl = func_15142C10(gdl, 0, 0, 0, arg1->alpha, &sync);
    gdl = func_15142CF0(gdl, 0, 0, 0, 0, 0, 0, &sync);
    gdl = func_1513F4E4(gdl, combine, &sync);
    gdl = func_15142FBC(gdl, 0x82CA0, D_800A4AC8[preset][0] | D_800A4AC8[preset][1], &sync);
    d1.x = arg1->pos.x - arg1->tail.x;
    d1.y = arg1->pos.y - arg1->tail.y;
    d1.z = arg1->pos.z - arg1->tail.z;
    d2.x = arg1->pos.x - cam->x;
    d2.y = arg1->pos.y - cam->y;
    d2.z = arg1->pos.z - cam->z;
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
        scale = arg1->width / len;
        n.x *= scale;
        n.y *= scale;
        n.z *= scale;
    }
    vtx[0].v.ob[0] = arg1->tail.x;
    vtx[0].v.ob[1] = arg1->tail.y;
    vtx[0].v.ob[2] = arg1->tail.z;
    vtx[1].v.ob[0] = arg1->pos.x + n.x;
    vtx[1].v.ob[1] = arg1->pos.y + n.y;
    vtx[1].v.ob[2] = arg1->pos.z + n.z;
    vtx[2].v.ob[0] = arg1->pos.x - n.x;
    vtx[2].v.ob[1] = arg1->pos.y - n.y;
    vtx[2].v.ob[2] = arg1->pos.z - n.z;
    gSPVertex(gdl++, vtx, 3, 0);
    gSP1Triangle(gdl++, 0, 1, 2, 0);
    return gdl;
}
