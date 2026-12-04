// func_1519FE6C (src/game/game_1CC440.c): stage 3: full=267 text=265 reloc=2 shape=76; frame 0xF8 vs 0xF0 (extra s3) + spills: uopt colours the loop-invariant gbi words 0x05000608/0x05000802/0x0502080A (adjsave 2.5) into t4/t5/ra before base (2.125), &tex[first]/&tex[last] (~2.3) and curPhase (1.0), so base takes s2 and the 0x24 stride s3; target: curPhase t2, base t4 (home 0xE4 spills), &tex[first] t5, &tex[last] t1, config t1, 0x0100600C ra, 0x24 s2, triangle words inline. Named frame layout, fade loops, gfx calls, tex %= then copy, vertex/gbi order match. The loop's 20-load block cuts (Q0556/Q2146) set the constants' adjsave: chaining cn stores (permuter hint) drops it to 2.0 and fixes the s-set but adds lbu reloads; inline nx/nz breaks the 3rd vertex's no-reload. Next: emulate the cuts to find the natural vertex statement form. D_800A8D00 = 0.0001f literal (TU .rodata+0x10).
/* Uses D9HTrailEffect / D9HTrailPoint (defined with func_1519F7F0 in game_1CC440.c). */
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>

void doubleBufferAcquire(void **, s16, s32, void **, u8 *);
s32 effectGfxSetTexture(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
Gfx *effectGfxSetEnvColor(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *effectGfxSetPrimColor(Gfx *, s32, s32, s32, s32, s32, s32, u8 *);
Gfx *effectGfxSetCombine(Gfx *, u8, u8 *);
Gfx *effectGfxSetGeometryMode(Gfx *, s32, s32);
Gfx *effectGfxSetOtherMode(Gfx *, s32, s32, u8 *);
extern u8 D_80090E0C[];
extern s32 textureLutMode;

Gfx *func_1519FE6C(D9HTrailEffect *effect, Gfx *commands, s16 viewIndex) {
    Vtx_t *vtx;
    Game1CC440Config *config;
    D9HTrailPoint *base;
    Vec3f next;
    Vec3f cur;
    s32 index;
    s32 previous;
    s16 curPhase;
    s16 nextPhase;
    s32 curAlpha;
    s32 nextAlpha;
    f32 dx;
    f32 dz;
    f32 inv;
    f32 nextWidth;
    f32 curWidth;
    f32 nx;
    f32 nz;
    s16 tex[3];
    u8 first;
    u8 last;
    u8 flag;

    if (effect->count >= 2) {
        doubleBufferAcquire(effect->buffers, viewIndex, (effect->capacity * 3 + 18) * sizeof(Vtx_t), (void **)&vtx, NULL);
        if (vtx != NULL) {
            config = effect->config;
            base = effect->points;
            flag = 1;
            {
                s32 cursor;

                if (config->type & 2) {
                    s16 remaining;
                    u8 value;

                    value = 0;
                    remaining = config->field40;
                    cursor = effect->tail;
                    do {
                        base[cursor].alpha = value;
                        cursor++;
                        value += config->field41;
                        if (cursor == effect->capacity) {
                            cursor = 0;
                        }
                        remaining--;
                    } while (remaining != 0 && cursor != effect->head);
                }
                if (config->type & 4) {
                    s16 remaining;
                    u8 value;

                    value = 0;
                    remaining = config->field42;
                    cursor = effect->head - 1;
                    if (cursor < 0) {
                        cursor = effect->capacity - 1;
                    }
                    do {
                        base[cursor].alpha = (base[cursor].alpha * value) >> 8;
                        cursor--;
                        value += config->field43;
                        remaining--;
                        if (cursor < 0) {
                            cursor = effect->capacity - 1;
                        }
                    } while (remaining != 0 && cursor != effect->head);
                }
            }
            commands = (Gfx *)effectGfxSetTexture((s32)commands, (s32)D_80090E0C, 0, 0, 0, 0, 0x39, 0, 0, &flag, 0x3E);
            commands = effectGfxSetGeometryMode(commands, 1, 0x160600);
            commands = effectGfxSetEnvColor(commands, config->color[0], config->color[1], config->color[2], 0xFF, &flag);
            commands = effectGfxSetPrimColor(commands, 0, 0, 0xFF, 0xFF, 0xFF, 0, &flag);
            commands = effectGfxSetCombine(commands, 7, &flag);
            commands = effectGfxSetOtherMode(commands, textureLutMode | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20, 0x5049D8, &flag);
            if (effect->flags & 2) {
                index = effect->head - 1;
                if (index < 0) {
                    index = effect->capacity - 1;
                }
                cur = effect->position;
                curPhase = base[index].phase;
                curWidth = config->field38;
                curAlpha = (base[index].size * base[index].alpha) >> 8;
            } else {
                previous = effect->head - 1;
                if (previous < 0) {
                    previous = effect->capacity - 1;
                }
                index = previous - 1;
                if (index < 0) {
                    index = effect->capacity - 1;
                }
                cur.x = base[previous].x;
                cur.y = base[previous].y;
                cur.z = base[previous].z;
                curPhase = base[previous].phase;
                curWidth = base[previous].width;
                curAlpha = (base[previous].size * base[previous].alpha) >> 8;
            }
            next.x = base[index].x;
            next.y = base[index].y;
            next.z = base[index].z;
            dx = next.x - cur.x;
            dz = next.z - cur.z;
            nextPhase = base[index].phase;
            nextWidth = base[index].width;
            nextAlpha = (base[index].size * base[index].alpha) >> 8;
            if (0.0001f < fabsf(dx) || 0.0001f < fabsf(dz)) {
                inv = 1.0f / sqrtf(dx * dx + dz * dz);
            } else {
                inv = 1.0f;
            }
            tex[0] = config->field46;
            tex[2] = config->field46 + config->field4A;
            if (tex[2] < tex[0]) {
                tex[0] %= 1024;
                config->field46 = tex[0];
                tex[2] = config->field46 + config->field4A;
            }
            tex[1] = (tex[2] + tex[0]) >> 1;
            if (effect->mode == 6) {
                first = 0;
                last = 2;
            } else if (effect->mode == 7) {
                first = 2;
                last = 0;
            } else {
                first = 2;
                last = 0;
            }
            nx = -dz * inv * curWidth;
            nz = dx * inv * curWidth;
            vtx->ob[0] = cur.x + nx;
            vtx->ob[1] = cur.y;
            vtx->ob[2] = cur.z + nz;
            vtx->tc[0] = curPhase;
            vtx->tc[1] = tex[first];
            vtx->cn[0] = 0xFF;
            vtx->cn[1] = 0xFF;
            vtx->cn[2] = 0xFF;
            vtx->cn[3] = 0;
            vtx->flag = 0;
            vtx++;
            vtx->ob[0] = cur.x;
            vtx->ob[1] = cur.y;
            vtx->ob[2] = cur.z;
            vtx->tc[0] = curPhase;
            vtx->tc[1] = tex[1];
            vtx->cn[0] = 0xFF;
            vtx->cn[1] = 0xFF;
            vtx->cn[2] = 0xFF;
            vtx->cn[3] = curAlpha;
            vtx->flag = 0;
            vtx++;
            vtx->ob[0] = cur.x - nx;
            vtx->ob[1] = cur.y;
            vtx->ob[2] = cur.z - nz;
            vtx->tc[0] = curPhase;
            vtx->tc[1] = tex[last];
            vtx->cn[0] = 0xFF;
            vtx->cn[1] = 0xFF;
            vtx->cn[2] = 0xFF;
            vtx->cn[3] = 0;
            vtx->flag = 0;
            vtx++;
            do {
                nx = -dz * inv * nextWidth;
                nz = dx * inv * nextWidth;
                vtx->ob[0] = next.x + nx;
                vtx->ob[1] = next.y;
                vtx->ob[2] = next.z + nz;
                vtx->tc[0] = nextPhase;
                vtx->tc[1] = tex[first];
                vtx->cn[0] = 0xFF;
                vtx->cn[1] = 0xFF;
                vtx->cn[2] = 0xFF;
                vtx->cn[3] = 0;
                vtx->flag = 0;
                vtx++;
                vtx->ob[0] = next.x;
                vtx->ob[1] = next.y;
                vtx->ob[2] = next.z;
                vtx->tc[0] = nextPhase;
                vtx->tc[1] = tex[1];
                vtx->cn[0] = 0xFF;
                vtx->cn[1] = 0xFF;
                vtx->cn[2] = 0xFF;
                vtx->cn[3] = nextAlpha;
                vtx->flag = 0;
                vtx++;
                vtx->ob[0] = next.x - nx;
                vtx->ob[1] = next.y;
                vtx->ob[2] = next.z - nz;
                vtx->tc[0] = nextPhase;
                vtx->tc[1] = tex[last];
                vtx->cn[0] = 0xFF;
                vtx->cn[1] = 0xFF;
                vtx->cn[2] = 0xFF;
                vtx->cn[3] = 0;
                vtx->flag = 0;
                vtx++;
                gSPVertex(commands++, vtx - 6, 6, 0);
                gSP1Triangle(commands++, 0, 3, 4, 0);
                gSP1Triangle(commands++, 0, 4, 1, 0);
                gSP1Triangle(commands++, 1, 4, 5, 0);
                gSP1Triangle(commands++, 1, 5, 2, 0);
                previous = index;
                index--;
                if (index < 0) {
                    index = effect->capacity - 1;
                }
                if (previous != effect->tail) {
                    cur = next;
                    next.x = base[index].x;
                    next.y = base[index].y;
                    next.z = base[index].z;
                    dx = next.x - cur.x;
                    dz = next.z - cur.z;
                    nextPhase = base[index].phase;
                    nextAlpha = (base[index].size * base[index].alpha) >> 8;
                    if (next.x != cur.x || dz != 0.0f) {
                        inv = 1.0f / sqrtf(dx * dx + dz * dz);
                    } else {
                        inv = 1.0f;
                    }
                    nextWidth = base[index].width;
                }
            } while (previous != effect->tail);
        }
    }
    return commands;
}
