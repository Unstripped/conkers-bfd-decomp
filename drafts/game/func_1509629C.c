// func_1509629C (src/game/game_C2350.c): stage 3 (424 vs 423 insns, frame 0x158 and callee-saved set match): full=254 text=254 reloc=0 shape=85; loop bodies match at mnemonic level; left: params texture/flags/scaleX not kept in s0/s1/f12 at entry (stored to homes), x missing mov.s, early offsetS load/lastH+2 placement; levers used: height param as inner counter + columnWidth-first defs keep cols/rows/lastH unpropagated (Q2256), i+1U compare (Q2238), 32 int vs 32.0f split constants, tile.data via u32 data local, w/h locals keep x+(nx-x) association
/* This file includes the F3D gbi.h; the original was built with F3DEX2 opcodes. */
#undef G_RDPHALF_1
#define G_RDPHALF_1 0xE1
#undef G_RDPHALF_2
#define G_RDPHALF_2 0xF1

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
    s32 dsdx;
    s32 dtdy;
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
    tileH = texture->height;
    if (flags & 1) {
        columnWidth -= 2;
        tileH -= 2;
    }
    tileW = columnWidth;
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
    rows = (height + tileH - 1) / tileH;
    data = texture->data;
    tile.data = data;
    tile.data = data + frame * cols * rows;
    x -= (f32)width * scaleX / 8192;
    y -= (f32)height * scaleY / 8192;
    tile.width = texture->width;
    tile.format = texture->format;
    tile.animated = 1;
    tile.texelSize = texture->texelSize;
    lastH = height - (rows - 1) * tileH;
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
