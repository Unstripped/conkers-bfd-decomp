// func_15130A9C (src/game/game_15D730.c): stage 6: full=2 text=0 reloc=2 shape=2; TEXT-identical (fdiff CURRENT 0); only diffs are the C literal 16.949001f (0x4187978E = ROM D_800A37FC) landing in the object's own .rodata (needs .game_rodata_15d730 start 0x800A3800 -> 0x800A37FC) and the shifted jtbl %lo addends; needs Game15D730Spawn.renderFlags u16; 1 FAKE label before final return
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_render_view.h"

typedef struct D9ARTextureInfo {
    u8 pad0[6];
    u16 width;
    u16 height;
    u8 padA[2];
} D9ARTextureInfo;

extern D9ARTextureInfo effectTextureDescriptors[];
extern s32 renderModePresets[][2];
extern s32 textureLutMode;
extern u8 drawBufferIndex;
extern s32 (*D_80089804[])(Game15D730Particle *, s32);
s32 func_15144CEC(f32 *, f32 *, f32 *, f32 *, f32 *, u8);
void func_1515E888(s32, s32, s32, s32, s32, u8 *, u32, s32);
Gfx *effectGfxSetGeometryMode(Gfx *, s32, s32);
Gfx *effectGfxSetEnvColor(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *effectGfxSetPrimColor(Gfx *, s32, s32, s32, s32, s32, s32, u8 *);
s32 effectGfxSetTexture(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
Gfx *effectGfxSetCombine(Gfx *, u8, u8 *);
Gfx *effectGfxSetOtherMode(Gfx *, s32, s32, u8 *);
void func_1513137C(s16 *, s16 *, s16 *, s16 *, Game15D730Particle *);
void func_1513164C(s16 *, s16 *, s16 *, s16 *, s16 *, s16 *, s16 *, s16 *, Game15D730Particle *);

Gfx *func_15130A9C(Gfx *gfx, Game15D730Particle *particle, s16 view) {
    GameRenderView *rv;
    Vec3f position;
    u8 sync;
    u8 renderMode;
    u8 combine;
    s16 primR, primG, primB, primA;
    s16 envR, envG, envB, envA;
    f32 screen[2];
    f32 extra;
    f32 depth;
    f32 invDepth;

    if ((particle->spawn.behavior & 0x40000) && !(particle->spawn.visibility & (1 << view))) {
        return gfx;
    }
    sync = 1;
    renderMode = particle->spawn.renderFlags & 0xFF;
    combine = (particle->spawn.renderFlags & 0xFF00) >> 8;
    if (particle->spawn.behavior & 0x8000) {
        if ((particle->spawn.render != -1) && (D_80089804[particle->spawn.render](particle, view) == 0)) {
            return gfx;
        }
    }
    if (particle->spawn.behavior & 0x20000) {
        if ((particle->spawn.attachment != 0) &&
            !(((s16 *)particle->spawn.attachment)[1] & (1 << view))) {
            return gfx;
        }
    }
    if (particle->spawn.behavior & 0x1000) {
        position.x = particle->spawn.position.x + particle->spawn.offset.x;
        position.y = particle->spawn.position.y + particle->spawn.offset.y;
        position.z = particle->spawn.position.z + particle->spawn.offset.z;
    } else {
        position = particle->spawn.position;
    }
    if (func_15144CEC(&position.x, screen, &extra, &depth, &invDepth, view) != 0) {
        f32 halfWidth, halfHeight;
        f32 xl, yl, xh, yh;
        f32 textureWidth, textureHeight;
        f32 dx, dy;
        s32 pad1;

        rv = &renderViews[view];
        halfWidth = particle->spawn.width * invDepth * rv->unknown1C * 16.949001f;
        halfHeight = particle->spawn.height * invDepth * rv->unknown20 * 16.949001f;
        if (particle->spawn.behavior & 0x200000) {
            if (particle->spawn.maximumSize < halfWidth) {
                halfWidth = particle->spawn.maximumSize;
            }
            if (particle->spawn.maximumSize < halfHeight) {
                halfHeight = particle->spawn.maximumSize;
            }
        }
        if (particle->spawn.behavior & 0x400000) {
            if (halfWidth < particle->spawn.minimumSize) {
                halfWidth = particle->spawn.minimumSize;
            }
            if (halfHeight < particle->spawn.minimumSize) {
                halfHeight = particle->spawn.minimumSize;
            }
        }
        xl = screen[0] - halfWidth;
        yl = screen[1] - halfHeight;
        xh = screen[0] + halfWidth;
        yh = screen[1] + halfHeight;
        if (rv->left <= xh) {
            if (xl <= rv->right) {
                if (rv->top <= yh) {
                    if (yl <= rv->bottom) {
                        s32 s, t;
                        s32 dsdx, dtdy;

                        xl *= 4.0f;
                        yl *= 4.0f;
                        xh *= 4.0f;
                        yh *= 4.0f;
                        if (sync) {
                            gDPPipeSync(gfx++);
                            sync = 0;
                        }
                        gDPSetPrimDepth(gfx++,
                            (s32)((extra * invDepth * (f32)renderViews[view].viewports[drawBufferIndex].vp.vscale[2] +
                                   (f32)renderViews[view].viewports[drawBufferIndex].vp.vtrans[2]) * 32.0f),
                            0);
                        textureWidth = (u32)effectTextureDescriptors[particle->spawn.effect].width;
                        textureHeight = (u32)effectTextureDescriptors[particle->spawn.effect].height;
                        dx = xh - xl;
                        dy = yh - yl;
                        if (dx > 0.0f) {
                            dsdx = 4096.0f * textureWidth / dx;
                        } else {
                            dsdx = 0;
                        }
                        if (dy > 0.0f) {
                            dtdy = 4096.0f * textureHeight / dy;
                        } else {
                            dtdy = 0;
                        }
                        s = 0;
                        t = 0;
                        if (particle->spawn.behavior & 0x40) {
                            s = (effectTextureDescriptors[particle->spawn.effect].width - 1) << 5;
                            dsdx = -dsdx & 0xFFFF;
                        }
                        if (particle->spawn.behavior & 0x80) {
                            t = (effectTextureDescriptors[particle->spawn.effect].height - 1) << 5;
                            dtdy = -dtdy & 0xFFFF;
                        }
                        if (particle->spawn.behavior & 0x10000) {
                            u8 color[4];

                            func_1513137C(&primR, &primG, &primB, &primA, particle);
                            func_1515E888(view, position.x, position.y, position.z, 0xFF, color, 0, 0);
                            envR = color[0];
                            envG = color[1];
                            envB = color[2];
                            envA = particle->spawn.secondaryA;
                        } else {
                            func_1513164C(&primR, &primG, &primB, &primA, &envR, &envG, &envB, &envA, particle);
                        }
                        gfx = effectGfxSetCombine(gfx, combine, &sync);
                        gfx = effectGfxSetGeometryMode(gfx, particle->spawn.flags,
                                                       particle->spawn.resource | 0x10000 | 0x100000);
                        gfx = effectGfxSetPrimColor(gfx, 0, 0, primR, primG, primB, primA, &sync);
                        gfx = effectGfxSetEnvColor(gfx, envR, envG, envB, envA, &sync);
                        gfx = (Gfx *)effectGfxSetTexture((s32)gfx, (s32)&effectTextureDescriptors[particle->spawn.effect],
                            particle->spawn.frame, 2, 0, 0, particle->spawn.effect, 0, 0, &sync,
                            (particle->spawn.behavior & 0x800000) ? 0x3E : 3);
                        gfx = effectGfxSetOtherMode(gfx,
                            ((particle->spawn.behavior & 0x100) ? 0x100000 : 0) | textureLutMode | 0x2000 | 0xC00 | 0x80 | 0x20,
                            renderModePresets[renderMode][0] | renderModePresets[renderMode][1] | 4, &sync);
                        gSPScisTextureRectangle(gfx++, (s32)xl, (s32)yl, (s32)xh, (s32)yh, 0, s, t, dsdx, dtdy);
                    }
                }
            }
        }
    }
end: // FAKE: block boundary keeps the return-block reload apart from `move v0` (lw t2; move v0,t2)
    return gfx;
}
