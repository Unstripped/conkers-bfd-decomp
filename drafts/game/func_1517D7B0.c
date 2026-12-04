// func_1517D7B0 (src/game/game_1A89B0.c): stage 3 (regalloc-only, 1 insn short): full=20 text=18 reloc=0 shape=15; frame 0x50 + callee-saved set match. Remaining: billboardQuadsDrawn value a1 vs a0 at outer-loop head, loop-bottom &billboardQuadsDrawn not rematerialized into s3 (target lui/addiu s3 + lw a0 = the missing insn), gSPVertex andi/lui at order, mask|= scheduled earlier. Keys: D9N_VERTS s32-view (keeps base outside the j IV), count if(rem>=5) 16 else rem*4, j=0 before billboardQuadsDrawn test, pad above base, no k local, vertex=j copy moves uopt's 20-load cut after tri1 (tri1 _g t0 -> t1/t2/t3/t4 shift) - vertex is a cut steer, review. Notes .scratch/D9N/notes_func_1517D7B0.txt
extern s32 D_800DDD24;
extern s32 recordCount;
Gfx *func_1510CDB8(Gfx *, s32, s32, s32);
#define D9N_VERTS ((Vtx *)((s32 *)billboardVertexBuffers)[drawBufferIndex])

void func_1517D7B0(Gfx **gdlp, s32 texture) {
    s32 pad;
    u32 base;
    u32 j;
    u32 i;
    u32 count;
    u32 remaining;
    s32 mask;
    s32 currentTexture;
    s16 width;
    s16 height;
    u32 vertex;

    currentTexture = 0xFFFF;
    if (D9N_VERTS == NULL) {
        return;
    }
    *gdlp = (Gfx *)billboardQueueFlush((s32)*gdlp, D_800DDD24);
    if (recordCount == 0) {
        return;
    }
    j = 0;
    if (billboardQuadsDrawn == 0) {
        return;
    }
    gSPDisplayList((*gdlp)++, billboardSetupList);
    *gdlp = func_1510CDB8(*gdlp, 0xFF, 0xFF, 0);
    for (base = 0; base < billboardQuadsDrawn; base += 4) {
        mask = 0;
        remaining = billboardQuadsDrawn - base;
        if (remaining >= 5) {
            count = 16;
        } else {
            count = remaining * 4;
        }
        for (i = 0; i < count; i += 4) {
            if (texture != D9N_VERTS[base * 4 + i + 1].v.flag) {
                mask |= 1 << i;
            }
        }
        if (mask == 0x1111) {
            continue;
        }
        gSPVertex((*gdlp)++, &D9N_VERTS[base * 4], count, 0);
        for (i = 0; i < count; i += 4) {
            while (j < count && (currentTexture != D9N_VERTS[base * 4 + j].v.flag || ((1 << j) & mask))) {
                j += 4;
            }
            if (j >= count && mask != 0x1111) {
                j = 0;
                while ((1 << j) & mask) {
                    j += 4;
                }
                if (currentTexture != D9N_VERTS[base * 4 + j].v.flag && j < count) {
                    currentTexture = D9N_VERTS[base * 4 + j].v.flag;
                    width = (D9N_VERTS[base * 4 + j + 2].v.tc[0] + 1) >> 5;
                    height = (D9N_VERTS[base * 4 + j + 2].v.tc[1] + 1) >> 5;
                    gDPLoadTextureBlock((*gdlp)++, D_800DD478[currentTexture], G_IM_FMT_RGBA, G_IM_SIZ_16b, width,
                                        (height * 5 + 3) >> 2, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK,
                                        G_TX_NOLOD, G_TX_NOLOD);
                    gDPSetTile((*gdlp)++, G_IM_FMT_I, G_IM_SIZ_4b, ((width >> 1) + 7) >> 3, (width * height) >> 2, 1, 0,
                               G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);
                    gDPSetTileSize((*gdlp)++, 1, 0, 0, (width - 1) << G_TEXTURE_IMAGE_FRAC,
                                   (height - 1) << G_TEXTURE_IMAGE_FRAC);
                }
            }
            if (j < count && !((1 << j) & mask)) {
                D9N_VERTS[base * 4 + j + 3].v.flag = 0;
                mask |= 1 << j;
                D9N_VERTS[base * 4 + j].v.flag = D9N_VERTS[base * 4 + j + 1].v.flag =
                    D9N_VERTS[base * 4 + j + 2].v.flag = D9N_VERTS[base * 4 + j + 3].v.flag;
                vertex = j;
                gSP1Triangle((*gdlp)++, vertex, vertex + 2, vertex + 1, 0);
                gSP1Triangle((*gdlp)++, vertex, vertex + 3, vertex + 2, 0);
            }
        }
    }
    gSPSetGeometryMode((*gdlp)++, G_SHADING_SMOOTH);
    gDPPipeSync((*gdlp)++);
}
