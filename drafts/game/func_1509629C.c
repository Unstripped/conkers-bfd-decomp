// func_1509629C (src/game/game_C2350.c): stage 3: full=233 text=233 reloc=0 shape=76 (426 vs 423 insns; frame 0x158 and callee-saved set match; was 250). Needs file-top #define F3DEX_GBI_2 (D9P lever). D9AQ (base 48407c34, variants in .scratch/D9AQ: L1 = this draft, L1p, t1/t2, x3, N2; trace files L1_tr5/L1p_tr5). (1) The target's tileH entry value in v1 (or v1,a2; addiu -2) that rows/lastH still read after the copy to ra (or ra,v1 in the flags&2 beqz delay slot; ra spilled to tileH's home 0x144) is lastH reused: lastH = texture->height; if (flags & 1) lastH -= 2; tileW = columnWidth; tileH = lastH; rows/lastH computed from lastH; lastH = height - (rows - 1) * lastH; (the redefinition stops copy propagation of tileH = lastH; a separate tileHeight local is propagated away, t1/t2). Entry int code now matches the target except texture/flags. (2) texture (106 refs/bucket 17 = 6.24) still outranks tileH (101/17 = 5.94) and splits early (entry piece -3, uncoloured, flags s0). +2 CFG nodes between tileH's definition and the loop end move texture's 64 blocks to bucket 18 (5.89) while tileH (62 -> 64 blocks) stays 17: tileH colours first and texture's entry piece takes s0, flags s1, as in the target (L1p, FAKE if (1) {} after the lastH redefinition; +4 nodes (L1q) ties again). No natural 2-node construct found yet (while-loop inner N2 unchanged). (3) In L1p the remaining entry diff is scaleX: its post-exhaustion entry piece grows into the outer-loop head blocks 13-15 (f12 free there: needreglod/needregsave at loop frequency, adjsave -3.6, uncoloured) where the target's piece stops at the preheader (swc1 f12,0x160); D9P rule (.scratch/D9P/notes_1509629C.txt) for the earlier texture analysis still applies.
Gfx *func_1509629C(Gfx *list, GameC2350Texture *texture, f32 scaleX, f32 scaleY, f32 x, f32 y, s32 width, s32 height, s32 flags, s32 offsetS, s32 extraW, s32 frame) {
    s32 columnWidth;
    s32 pad150;
    s32 tileW;
    s32 lastH;
    s32 tileH;
    s32 pad140;
    s32 originT;
    s32 i;
    s32 j;
    s32 s;
    s32 t;
    f32 rowH;
    f32 curY;
    s32 dtdy;
    s32 dsdx;
    s32 cols;
    s32 rows;
    f32 nextY;
    u32 data;
    s32 originS;
    s32 w;
    s32 h;
    s32 padF4;
    f32 nextX;
    s32 padEC[3];
    GameC2350Texture tile;

    columnWidth = texture->width;
    lastH = texture->height;
    if (flags & 1) {
        columnWidth -= 2;
        lastH -= 2;
    }
    tileW = columnWidth;
    tileH = lastH;
    if (flags & 2) {
        originS = (texture->width + 0xFF) << 5;
        dsdx = (s32)(-4194304.0f / scaleX) & 0xFFFF;
    } else {
        originS = 0x2000;
        dsdx = 4194304.0f / scaleX;
    }
    if (flags & 4) {
        originT = (texture->height + 0xFF) << 5;
        dtdy = (s32)(-4194304.0f / scaleY) & 0xFFFF;
    } else {
        originT = 0x2000;
        dtdy = 4194304.0f / scaleY;
    }
    cols = (width + columnWidth - 1) / columnWidth;
    rows = (height + lastH - 1) / lastH;
    data = texture->data;
    tile.data = data;
    tile.data = data + frame * cols * rows;
    x -= (f32)width * scaleX / 8192;
    y -= (f32)height * scaleY / 8192;
    tile.width = texture->width;
    tile.format = texture->format;
    tile.animated = 1;
    tile.texelSize = texture->texelSize;
    lastH = height - (rows - 1) * lastH;
    for (i = 0; i < cols; i++) {
        rowH = (f32)lastH * scaleY / 4096;
        tile.height = lastH;
        curY = y;
        if (i + 1U == cols) {
            columnWidth = width - (cols - 1) * tileW;
            tile.width = columnWidth;
            if (flags & 1) {
                tile.width += 2;
            }
        }
        s = originS;
        nextX = x + (f32)columnWidth * scaleX / 4096;
        if (flags & 1) {
            s += (s32)(32 - (x - (s32)x) * 32.0f * (4096 / scaleX));
        }
        s += offsetS;
        if (flags & 1) {
            tile.height += 2;
        }
        for (height = 0; height < rows; height++) {
            nextY = curY + rowH;
            t = originT;
            if (flags & 1) {
                t = originT + (s32)(32 - (curY - (s32)curY) * 32.0f * (4096 / scaleY));
            }
            list = spriteLoadTexture(list, (struct GameC2350Texture *)&tile, 0, NULL, 0, 0, 0, 2, 3);
            tile.data++;
            w = (s32)nextX - (s32)x;
            h = (s32)nextY - (s32)curY;
            gSPScisTextureRectangle(list++, (s32)x << 2, (s32)curY << 2, ((s32)x + w + extraW) << 2,
                                    ((s32)curY + h) << 2, 0, s, t, dsdx, dtdy);
            if (height == 0) {
                tile.height = texture->height;
                rowH = (f32)tileH * scaleY / 4096;
            }
            curY = nextY;
        }
        x = nextX;
    }
    return list;
}
