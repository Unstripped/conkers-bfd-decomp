#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/gbi.h>
#include "game_render_view.h"

/*
 * Reviewed source unit: src/game/game_C2350.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_render_effect_lifecycles.md
 *
 * Billboard sprite rendering: loads a texture into TMEM (spriteEmitTextureLoad), projects a sprite
 * position to the screen (spriteProjectPoint) and emits the display list commands for it.
 */

void func_150A7A48(void *, void *, void *);
void func_151EFEB8(void *, s32);
extern u8 drawBufferIndex;
extern u8 *viewFixedMatrices[];
extern u8 spriteViewProjections[];

void spriteBuildViewProjection(s32 viewIndex) {
    u8 bufferMatrix[0x40];
    u8 viewMatrix[0x40];

    func_151EFEB8(bufferMatrix, (s32)(viewFixedMatrices[drawBufferIndex] + (viewIndex << 6)));
    func_151EFEB8(viewMatrix, (s32)&renderViews[viewIndex].matrices[drawBufferIndex]);
    func_150A7A48(bufferMatrix, viewMatrix, spriteViewProjections + viewIndex * 0x40);
}
extern Gfx D_800873D0[];
extern u32 spriteTextureAddress;

Gfx *spriteBeginDraw(Gfx *list) {
    { Gfx *command = list++; command->words.w0 = 0xDE000000; command->words.w1 = (u32)D_800873D0; }
    spriteTextureAddress = 0;
    return list;
}
struct GameC2350Texture;
struct GameC2350TextureState;
struct GameC2350Sprite;

void spriteSelectTexture(struct GameC2350Texture *, s32, struct GameC2350Sprite *);
Gfx *spriteEmitTextureLoad(Gfx *, struct GameC2350TextureState *, s32, s32, s32, s32, s32, s32, s32, s32);
extern struct GameC2350TextureState spriteTextureState;

Gfx *spriteLoadTexture(Gfx *list, struct GameC2350Texture *texture, s32 packedFrame, struct GameC2350Sprite *sprite, s32 tmem, s32 tile, s32 offsetS, s32 clampMode, s32 arg8) {
    spriteSelectTexture(texture, packedFrame, sprite);
    return spriteEmitTextureLoad(list, &spriteTextureState, tmem, tile, 0, offsetS, clampMode, 0x100, 0x100, arg8);
}
Gfx *spriteLoadTextureRegion(Gfx *list, struct GameC2350Texture *texture, s32 packedFrame, struct GameC2350Sprite *sprite, s32 tmem, s32 tile, s32 offsetS, s32 clampMode, s32 originS, s32 originT, s32 arg10) {
    spriteSelectTexture(texture, packedFrame, sprite);
    return spriteEmitTextureLoad(list, &spriteTextureState, tmem, tile, 0, offsetS, clampMode, originS, originT, arg10);
}

/* Texture header as stored in the game data. */
typedef struct GameC2350Texture {
    u32 data;
    u8 animated;
    u8 pad5;
    u16 width;
    u16 height;
    u8 format;
    u8 texelSize;
} GameC2350Texture;

/* The texture currently being drawn, copied out of the header by spriteSelectTexture. */
typedef struct GameC2350TextureState {
    u32 data;
    u16 width;
    u16 height;
    u8 format;
    u8 texelSize;
    u8 animated;
} GameC2350TextureState;

/* A world-space sprite: s16 position, size factors and the texture it was last drawn with. */
typedef struct GameC2350Sprite {
    s16 position[3];
    s16 scaleX;
    s16 scaleY;
    u8 alpha;
    u8 scrollSpeed;
    u8 scroll;
    u8 flip;
    u8 pad0E[2];
    GameC2350TextureState *texture;
} GameC2350Sprite;

extern GameC2350TextureState spriteTextureState;

void spriteSelectTexture(GameC2350Texture *texture, s32 packedFrame, GameC2350Sprite *sprite) {
    u32 data;

    if (sprite != 0) {
        sprite->texture = &spriteTextureState;
    }
    data = texture->data;
    if (data < 0x10000000U) {
        spriteTextureState.data = data;
    } else {
        spriteTextureState.data = ((u32 *)data)[packedFrame >> 8];
    }
    spriteTextureState.width = texture->width;
    spriteTextureState.height = texture->height;
    spriteTextureState.format = texture->format;
    spriteTextureState.texelSize = texture->texelSize;
    spriteTextureState.animated = texture->animated;
}
#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
#undef MIN
#define MIN(a, b) (((a) < (b)) ? (a) : (b))
s32 textureResourceLoad(s32, s32 *, s32, s32);
extern u8 texelSizeBias[];
extern u8 texelSizeShift[];
extern u8 texelSizeBits[];
extern u8 texelSizeLoadType[];
extern s32 textureLutMode;

Gfx *spriteEmitTextureLoad(Gfx *list, GameC2350TextureState *texture, s32 tmem, s32 tile, s32 frame, s32 offsetS, s32 clampMode, s32 originS, s32 originT, s32 arg9) {
    s32 width;
    s32 size;
    s32 masks;
    s32 maskt;
    s32 i;
    s32 fmt;

    if (texture->animated == 0) {
        frame = 0;
    }
    size = texelSizeBias[texture->texelSize] + texture->width * texture->height;
    if (texture->format == 5) {
        size += (texture->width * texture->height) / 4;
    }
    size >>= texelSizeShift[texture->texelSize];
    spriteTextureAddress = texture->data;
    if (spriteTextureAddress < 0x10000000U) {
        spriteTextureAddress = textureResourceLoad(spriteTextureAddress, NULL, arg9, 0);
    }
    if (spriteTextureAddress != 0x80000000) {
        spriteTextureAddress += (size + size) * frame;
    }
    if (texture->texelSize == 0) {
        width = texture->width >> 1;
    } else {
        width = texture->width;
    }
    masks = 1;
    for (i = 2; i < texture->width; i *= 2) {
        masks++;
    }
    maskt = 1;
    for (i = 2; i < texture->height; i *= 2) {
        maskt++;
    }
    if (texture->format != 5) {
        fmt = texture->format;
    } else {
        fmt = 0;
    }
    gDPPipeSync(list++);
    gDPSetTextureImage(list++, fmt, texelSizeLoadType[texture->texelSize], 1, spriteTextureAddress);
    gDPSetTile(list++, fmt, texelSizeLoadType[texture->texelSize], 0, tmem, G_TX_LOADTILE, 0, 0, 0, 0, 0, 0, 0);
    gDPLoadBlock(list++, G_TX_LOADTILE, 0, 0, size - 1, 0);
    gDPSetTile(list++, fmt, texture->texelSize, ((texelSizeBits[texture->texelSize] * width) + 7) >> 3, tmem, tile, 0, clampMode, maskt, 0, clampMode, masks, 0);
    gDPSetTileSize(list++, tile, (originS << 2) + offsetS, originT << 2, ((texture->width + originS - 1) << 2) + offsetS, (texture->height + originT - 1) << 2);
    if (texture->format == 5) {
        gDPSetTile(list++, G_IM_FMT_I, G_IM_SIZ_4b, ((texelSizeBits[G_IM_SIZ_4b] * (width >> 1)) + 7) >> 3, tmem + (width * texture->height) / 4, tile + 1, 0, clampMode, maskt, 0, clampMode, masks, 0);
        gDPSetTileSize(list++, tile + 1, (originS << 2) + offsetS, originT, ((texture->width + originS - 1) << 2) + offsetS, (texture->height + originT - 1) << 2);
    }
    if (texture->format == 2) {
        s32 bits;
        s32 count;

        if (texture->texelSize == 0) {
            bits = 4;
            count = 0xF;
        } else {
            bits = 8;
            count = 0xFF;
        }
        gDPSetTextureImage(list++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, spriteTextureAddress + (texture->width * texture->height * bits) / 8);
        gDPLoadSync(list++);
        gDPLoadTLUTCmd(list++, G_TX_LOADTILE - 1, count);
        textureLutMode = 0x8000;
    } else {
        textureLutMode = 0;
    }
    return list;
}
void func_150A7A00(void *, f32, f32, f32, f32 *, f32 *, f32 *, f32 *);
extern s32 renderPlayerIndex;
extern f32 nearClipDistance;

s32 spriteProjectPoint(f32 worldX, f32 worldY, f32 worldZ, f32 *outX, f32 *outY, f32 *outZ, f32 *outW, f32 farLimit) {
    GameRenderView *view;
    f32 w;
    f32 invW;
    f32 screenX;
    f32 screenY;

    func_150A7A00(spriteViewProjections + (renderPlayerIndex << 6), worldX, worldY, worldZ,
                  outX, outY, outZ, outW);
    w = *outW;
    if ((farLimit <= w) || (w <= nearClipDistance)) {
        return 0;
    }
    invW = 1.0f / w;
    screenX = *outX;
    screenY = *outY;
    view = (GameRenderView *)((u32)renderViews + (u32)renderPlayerIndex * 0x180U); // FAKE: respelling of the renderViews index (the plain &renderViews[renderPlayerIndex] changes the load order and registers)
    screenX = (view->field0C + 5.0f) * screenX * invW;
    screenY = (view->field10 + 5.0f) * screenY * invW;
    screenX += view->center_x;
    screenY = view->center_y - screenY;
    *outX = screenX;
    *outY = screenY;
    return 1;
}
#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
s32 spriteProjectPoint(f32, f32, f32, f32 *, f32 *, f32 *, f32 *, f32);
Gfx *spriteDrawIfVisible(Gfx *, GameC2350Sprite *, f32, f32, f32, s32, s32, s32, s32);

Gfx *spriteDrawWorld(Gfx *list, GameC2350Sprite *sprite) {
    f32 screenX;
    f32 screenY;
    f32 clipZ;
    f32 w;

    if (spriteProjectPoint((f32)sprite->position[0], (f32)sprite->position[1], (f32)sprite->position[2],
                      &screenX, &screenY, &clipZ, &w, 4000.0f) == 0) {
        return list;
    }
    gDPPipeSync(list++);
    gDPSetPrimDepth(list++, (s32)((clipZ / w * renderViews[renderPlayerIndex].viewports[drawBufferIndex].vp.vscale[2] + renderViews[renderPlayerIndex].viewports[drawBufferIndex].vp.vtrans[2]) * 32.0f), 0);
    return spriteDrawIfVisible(list, sprite, screenX, screenY, w, 1, 0, 0, 0);
}
void spriteComputeScreenRect(GameC2350Sprite *, f32, f32, f32, s32, s32 *);

Gfx *spritePrepareWorld(Gfx *list, GameC2350Sprite *sprite, s32 *visible) {
    f32 screenX;
    f32 screenY;
    f32 clipZ;
    f32 w;

    if (spriteProjectPoint((f32)sprite->position[0], (f32)sprite->position[1], (f32)sprite->position[2], &screenX, &screenY, &clipZ, &w, 4000.0f) == 0) {
        *visible = 0;
        return list;
    }
    spriteComputeScreenRect(sprite, screenX, screenY, w, 1, visible);
    if (*visible != 0) {
        gDPPipeSync(list++);
        gDPSetPrimDepth(list++, clipZ / w * 16352.0f + 16352.0f, 0);
    }
    return list;
}
Gfx *spriteDrawScreen(Gfx *list, GameC2350Sprite *sprite, f32 screenX, f32 screenY) {
    return spriteDrawIfVisible(list, sprite, screenX, screenY, 4096.0f, 0, 0, 0, 0);
}
Gfx *func_15095D34(Gfx *, GameC2350Sprite *, s32, s32, s32);      /* extern */

Gfx *spriteDrawIfVisible(Gfx *list, GameC2350Sprite *sprite, f32 screenX, f32 screenY, f32 depth, s32 perspective, s32 arg6, s32 arg7, s32 arg8) {
    s32 visible;

    spriteComputeScreenRect(sprite, screenX, screenY, depth, perspective, &visible);
    if (visible != 0) {
        list = func_15095D34(list, sprite, arg6, arg7, arg8);
    }
    return list;
}
extern f32 D_800380A0;
extern f32 D_800380A4;
extern f32 D_800D2C70;
extern f32 D_800D2C74;
extern f32 D_800D2C78;
extern f32 D_800D2C7C;
extern f32 D_800D2C80;
extern f32 D_800D2C84;
extern f32 D_800D2C88;

void spriteComputeScreenRect(GameC2350Sprite *sprite, f32 screenX, f32 screenY, f32 depth, s32 perspective, s32 *visible) {
    f32 scaleX;
    f32 scaleY;
    f32 inv;
    f32 w;
    f32 h;
    GameRenderView *view;
    GameC2350TextureState *texture;

    *visible = 0;
    if (sprite->scaleX != 0 && sprite->scaleY != 0) {
        scaleX = sprite->scaleX;
        scaleY = sprite->scaleY;
    } else {
        return;
    }
    scaleX *= D_800380A0;
    scaleY *= D_800380A4;
    if (perspective != 0) {
        view = (GameRenderView *)((u8 *)renderViews + (renderPlayerIndex * 0x180)); // FAKE: respelling of the renderViews index (the plain &renderViews[renderPlayerIndex] changes the load order and registers)
        scaleX *= view->unknown1C;
        scaleY *= view->unknown20;
    } else {
        view = (GameRenderView *)((u8 *)renderViews + (renderPlayerIndex * 0x180)); // FAKE: respelling of the renderViews index (the plain &renderViews[renderPlayerIndex] changes the load order and registers)
        scaleX *= view->relativeWidth;
        scaleY *= view->relativeHeight;
    }
    texture = sprite->texture;
    inv = 1.0f / depth;
    w = (u32)texture->width * scaleX * inv;
    h = (u32)texture->height * scaleY * inv;
    screenX -= w * 0.5f;
    screenY -= h * 0.5f;
    if (view->left <= screenX + w && screenX < view->right && view->top <= screenY + h && screenY < view->bottom) {
        *visible = 1;
    }
    D_800D2C70 = scaleX;
    D_800D2C74 = scaleY;
    D_800D2C78 = screenX;
    D_800D2C7C = screenY;
    D_800D2C80 = depth;
    D_800D2C84 = w;
    D_800D2C88 = h;
}
void func_15095D0C(Gfx *list, GameC2350Sprite *sprite) {
    func_15095D34(list, sprite, 0, 0, 0);
}
extern s8 D_800D2DAB;
extern u8 D_800BE9A0;
extern u8 D_800D2DA8;
extern u8 D_800D2DA9;
extern u8 D_800D2DAA;

Gfx *func_15095D34(Gfx *list, GameC2350Sprite *sprite, s32 offsetS, s32 offsetT, s32 extraW) {
    f32 x;
    f32 y;
    f32 w;
    f32 h;
    f32 depth;
    s32 scaleX;
    s32 scaleY;
    s32 num;
    s32 dsdx;
    s32 dtdy;
    s32 px;
    s32 py;
    s32 s;
    s32 t;
    s32 step;
    s32 flip;

    scaleX = D_800D2C70;
    scaleY = D_800D2C74;
    x = D_800D2C78;
    y = D_800D2C7C;
    depth = D_800D2C80;
    if (offsetT != 0) {
        D_800D2C84 -= (2.0f * D_800D2C70) / D_800D2C80;
        D_800D2C88 -= (2.0f * D_800D2C74) / D_800D2C80;
        x += D_800D2C70 / D_800D2C80;
        y += D_800D2C74 / D_800D2C80;
    }
    w = D_800D2C84;
    h = D_800D2C88;
    if (w < 2.0f) {
        w = 2.0f;
    }
    px = x;
    py = y;
    num = (s32)depth << 10;
    dsdx = num / scaleX;
    dtdy = num / scaleY;
    if ((u8)D_800D2DAB == 0) {
        gDPSetPrimColor(list++, 1, 0, D_800D2DA8, D_800D2DA9, D_800D2DAA, sprite->alpha);
    }
    s = (s32)(((32.0f - (x - (s32)x) * 32) * depth) / scaleX) + offsetS + 0x2000;
    t = (s32)(((32.0f - (y - (s32)y) * 32) * depth) / scaleY) + offsetT + 0x2000;
    if (sprite->flip != 0) {
        flip = sprite->flip;
        if (flip & 1) {
            s = (sprite->texture->width + 0xFF) << 5;
            dsdx = -dsdx & 0xFFFF;
        }
        if (flip & 2) {
            t = ((sprite->texture->height + 0xFF) << 5) - (s32)(((32.0f - (y - (s32)y) * 32) * depth) / scaleY);
            dtdy = -dtdy & 0xFFFF;
        }
    }
    gSPScisTextureRectangle(list++, px << 2, py << 2, ((s32)(extraW + w - 1.0f) + px) << 2, ((s32)(h - 1.0f) + py) << 2, 0, s, t, dsdx, dtdy);
    if (sprite->texture->animated != 0) {
        step = sprite->scrollSpeed * D_800BE9A0;
        if (sprite->texture->animated & 0x80) {
            if (sprite->scroll & 0x80) {
                sprite->scroll -= step;
                if (!(sprite->scroll & 0x80)) {
                    sprite->scroll = (sprite->scroll + step) & 0x7F;
                }
            } else {
                sprite->scroll += step;
                if (sprite->scroll >= (sprite->texture->animated & 0x7F) * 8) {
                    sprite->scroll = (sprite->scroll - step) | 0x80;
                }
            }
        } else {
            sprite->scroll += step;
            if (sprite->scroll >= sprite->texture->animated * 8) {
                sprite->scroll -= sprite->texture->animated * 8;
            }
        }
    }
    return list;
}

#pragma GLOBAL_ASM("asm/nonmatchings/game_C2350/func_1509629C.s")
extern Gfx D_80087408[];

Gfx *func_15096934(Gfx *list) {
    { Gfx *command = list++; command->words.w0 = 0xDE000000; command->words.w1 = (u32)D_80087408; }
    D_800D2DAB = 0;
    return list;
}
