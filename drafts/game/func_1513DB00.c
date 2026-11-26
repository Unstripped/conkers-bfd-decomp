// func_1513DB00 (src/game/game_169510.c): stage 5: full=7 text=7 reloc=0 shape=7; same insn count/frame 0x90; remaining: uopt spill temp for &owner->buffers[viewport] at 0x50 vs 0x54 (target has 2 extra unexplained words below the spill; one-word-fewer locals shrink frame to 0x88) and after func_15142E24 target reloads gdl 'lw a0,0x90(sp)' where C gives 'move a0,v0'. Keys found: renderMode = modes & 0xFF (t9 not v0), inline ?: args (v0), renderFlags = mode|0x80000 single-def var (OR grouping), s32 buffers[] with (void*) cast (v1->a0 copy). Next: frame/spill (try nested-block locals, hidden call temps)
typedef struct M169510Quad {
    u8 pad0[0x10];
    s32 active;
    u8 pad14[4];
    u8 texture;
    u8 pad19;
    u16 modes;
    u8 pad1C[4];
    s32 frame;
    u8 pad24[4];
    u8 red;
    u8 green;
    u8 blue;
    u8 intensity;
    u8 pad2C[8];
    f32 auxiliary[9];
    s32 flags;
    u8 alpha;
    u8 blend;
    u8 colorMode;
    u8 alphaMode;
    s16 *viewports;
    u8 viewportMask;
    u8 pad65[3];
    s32 transformMode;
    u8 pad6C[7];
    u8 vertexSource;
    u8 pad74[0x28];
    u8 transform[0x64];
    s32 buffers[4];
} M169510Quad;

extern void *(*D_80089E1C[])(M169510Quad *, s16);

Gfx *func_1513DB00(Gfx *gdl, M169510Quad *owner, s16 viewport) {
    s32 mode;
    u8 changed;
    s16 red, green, blue, alpha;
    s16 red2, green2, blue2, alpha2;
    u8 renderMode;
    u8 combineMode;
    s16 savedFlags;
    u8 texture;
    s32 geometry;
    void *vertices;
    s32 *blendMode;
    s32 renderFlags;

    if (owner->active & 1) {
        changed = 1;
        if ((owner->flags & 8) && !(owner->viewportMask & (1 << viewport))) {
            if (owner->buffers[viewport] != 0) {
                func_100043B4((void *)owner->buffers[viewport], 2);
                owner->buffers[viewport] = 0;
            }
            return gdl;
        }
        renderMode = owner->modes & 0xFF;
        combineMode = (owner->modes & 0xFF00) >> 8;
        savedFlags = owner->flags & 0xC000;
        if ((owner->flags & 0x01000000) && owner->viewports != NULL &&
            !(owner->viewports[1] & (1 << viewport))) {
            if (owner->buffers[viewport] != 0) {
                func_100043B4((void *)owner->buffers[viewport], 2);
                owner->buffers[viewport] = 0;
            }
            return gdl;
        }
        vertices = D_80089E1C[owner->vertexSource](owner, viewport);
        if (vertices == NULL) {
            if (owner->buffers[viewport] != 0) {
                func_100043B4((void *)owner->buffers[viewport], 2);
                owner->buffers[viewport] = 0;
            }
            return gdl;
        }
        gdl = (Gfx *)func_151462C8((s32)gdl, owner->transform, 0, 0, 0,
                                  viewport, owner->auxiliary, 2, (owner->flags & 0x04000000) ? owner->transformMode : 0);
        func_151441A4(&red, &green, &blue, &alpha, owner->red, owner->green,
                     owner->blue, owner->intensity, 255, 255, 255,
                     owner->alpha, owner->blend, (owner->flags & 0x40000) ? owner->colorMode : 4);
        func_151442FC(&red2, &green2, &blue2, &alpha2, owner->red, owner->green,
                     owner->blue, owner->intensity, 255, 255, 255,
                     owner->alpha, owner->blend, (owner->flags & 0x80000) ? owner->alphaMode : 5);
        geometry = 0;
        if (savedFlags & 0x4000) {
            geometry = 0x200;
        }
        if (savedFlags & 0x8000) {
            geometry |= 0x400;
        }
        if (owner->flags & 0x100000) {
            geometry |= 0x20000;
        }
        gdl = func_15142B7C(gdl, geometry | 1, 0x600);
        texture = owner->texture;
        if (texture != 255) {
            gdl = (Gfx *)func_15142E24((s32)gdl, (s32)&D_80090B60[texture],
                                     owner->frame, (owner->flags & 0x200000) ? 0 : 2, 0, 0, texture, 0, 0,
                                     &changed, (owner->flags & 0x40000000) ? 0x3E : 3);
        }
        gdl = func_15142C10(gdl, red2, green2, blue2, alpha2, &changed);
        gdl = func_15142CF0(gdl, 0xF2, 0, red, green, blue, alpha, &changed);
        gdl = func_1513F4E4(gdl, combineMode, &changed);
        mode = (owner->flags & 0x20000000) ? 0x100000 : 0;
        renderFlags = mode | 0x80000;
        gdl = func_15142FBC(gdl, ((owner->texture == 255) ? 0 : D_800D2C9C) | renderFlags | 0x2000 | 0xC00 | 0x80 | 0x20, D_800A4AC8[renderMode][0] | D_800A4AC8[renderMode][1], &changed);
        gSPVertex(gdl++, vertices, 4, 0);
        gSP2Triangles(gdl++, 0, 1, 2, 0, 0, 2, 3, 0);
    }
    return gdl;
}
