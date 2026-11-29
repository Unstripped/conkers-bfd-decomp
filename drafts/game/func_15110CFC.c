// func_15110CFC (src/game/game_13D350.c): stage 3: full=508 text=513 reloc=2 shape=221; frame now 0x170 (matches) but 663 vs 666 insns. Centre sums written per switch case + default (after-switch form gives frame 0x168 and colours 3 coords); for-increments 'row += tileH, rowIdx++' / 'col += tileW, colIdx++'; flush gSPVertex w1 = vtx + first * 16 (int form, not CSE'd with the Vtx pointer); tc = (s32)(((f32)tileH + 0.5f) * 32.0f) into u16 (trunc+andi), tileH first. Remaining = regalloc: mine colours vcur (sp15C, adjsave 81) into s6 and shift (arg20) never gets ra; target keeps vcur in memory, s3=lastKind s4=16 s5=unext s6=rows s7=quads fp=incr ra=shift (reloaded after each call); count t1 vs t4. Own rodata 20000.0f = D_800A2F20.
typedef struct D3CEntry {
    u16 width;
    u16 height;
    s16 h4;
    s16 h6;
    s16 h8;
    s16 hA;
    s16 hC;
    s16 hE;
} D3CEntry;
typedef struct D3CQuad {
    s32 tex;
    s32 kind;
} D3CQuad;
typedef struct D3CBytes2 {
    u8 v[2];
} D3CBytes2;
typedef struct D3CHalves2 {
    s16 v[2];
} D3CHalves2;

typedef struct D3CVtx {
    s16 ob[3];
    u16 flag;
    s16 tc[2];
    u8 cn[4];
} D3CVtx;
extern u8 D_800DBEAB;
extern u8 D_800DBEAC;
extern u8 D_1673;
extern void *D_800DBE80;
s32 func_150A6210(f32 *, f32, f32, f32, f32, f32, f32);
s32 func_1510D0EC(s32, s32 *, s32, s32);

Game13D350Command *func_15110CFC(Game13D350Command *arg0, s32 *vtxp, s32 texBase, s32 arg3, s32 arg4, u32 width,
                                 u32 height, u32 tileW, u32 tileH, f32 x, f32 y, f32 z, u8 mode, f32 *mtx,
                                 s32 visible, s32 *countp, s32 *firstp, D3CQuad *quads, s32 *lastKindp,
                                 D3CBytes2 *incr, D3CBytes2 *shift, D3CHalves2 *palOffset, D3CBytes2 *tlutCount,
                                 D3CBytes2 *tile, s32 idx) {
    s32 vtx;
    u32 row;
    u32 col;
    s32 pad;
    s32 vcur;
    s32 u0;
    s32 v0;
    s32 x0;
    s32 y0;
    s32 z0;
    s32 x1;
    s32 y1;
    s32 z1;
    s32 x2;
    s32 y2;
    s32 z2;
    s32 x3;
    s32 y3;
    s32 z3;
    s32 u;
    s32 unext;
    s32 vnext;
    s32 fixed;
    f32 cx;
    f32 cy;
    f32 cz;
    u32 rows;
    s32 texId;
    s32 tex;
    s32 j;
    s32 kind;
    s32 colIdx;
    s32 rowIdx;
    s32 lrs;
    s32 lastKind;
    s32 stepU;
    s32 count;
    s32 first;
    D3CVtx *v;
    u16 tcU;
    u16 tcV;
    D3CQuad *quad;

    x *= 8.0f;
    y *= 8.0f;
    z *= 8.0f;
    vtx = *vtxp;
    count = *countp;
    first = *firstp;
    lastKind = *lastKindp;
    if (mode == 0x78) {
        u0 = z;
        v0 = y;
    } else if (mode == 0x79) {
        u0 = x;
        v0 = z;
    } else if (mode == 0x7A) {
        u0 = x;
        v0 = y;
    }
    rowIdx = 0;
    if (idx < 4) {
        if (visible > 320) {
            visible = 320;
        }
        visible = (s32)(visible * (height / tileH) + 319) / 320;
    } else {
        visible = 0x7FFF;
    }
    vcur = v0 - tileH * 8;
    for (row = 0; row < height; row += tileH, rowIdx++) {
        colIdx = 0;
        u = u0;
        for (col = 0; col < width; col += tileW, colIdx++) {
            switch (mode) {
            case 0x58:
            case 0x78:
                fixed = x;
                vnext = vcur + tileH * 8;
                unext = u + tileW * 8;
                x0 = fixed;
                y0 = vcur;
                z0 = u;
                x1 = fixed;
                y1 = vnext;
                z1 = unext;
                x2 = fixed;
                y2 = vcur;
                z2 = unext;
                x3 = fixed;
                y3 = vnext;
                z3 = u;
                cx = (x0 + x1) >> 1;
                cy = (y0 + y1) >> 1;
                cz = (z0 + z1) >> 1;
                break;
            case 0x59:
            case 0x79:
                fixed = y;
                vnext = vcur + tileH * 8;
                unext = u + tileW * 8;
                x0 = u;
                y0 = fixed;
                z0 = vcur;
                x1 = unext;
                y1 = fixed;
                z1 = vnext;
                x2 = unext;
                y2 = fixed;
                z2 = vcur;
                x3 = u;
                y3 = fixed;
                z3 = vnext;
                cx = (x0 + x1) >> 1;
                cy = (y0 + y1) >> 1;
                cz = (z0 + z1) >> 1;
                break;
            case 0x5A:
            case 0x7A:
                fixed = z;
                vnext = vcur + tileH * 8;
                unext = u + tileW * 8;
                x0 = u;
                y0 = vcur;
                z0 = fixed;
                x1 = unext;
                y1 = vnext;
                z1 = fixed;
                x2 = unext;
                y2 = vcur;
                z2 = fixed;
                x3 = u;
                y3 = vnext;
                z3 = fixed;
                cx = (x0 + x1) >> 1;
                cy = (y0 + y1) >> 1;
                cz = (z0 + z1) >> 1;
                break;
            default:
                cx = (x0 + x1) >> 1;
                cy = (y0 + y1) >> 1;
                cz = (z0 + z1) >> 1;
                break;
            }
            if (func_150A6210(mtx, cx, cy, cz, (s32)(tileW * 8), (s32)(tileH * 8), 20000.0f) != 0) {
                if (D_800DBEAB != 0 || rowIdx < visible) {
                    rows = height / tileH;
                    texId = texBase + colIdx * rows + rowIdx;
                    if (D_800DBEAC != 0 && ((u8 *)levelSettings)[9] == 1 && idx == 2 && rowIdx >= 4 &&
                        rowIdx < 7 && colIdx >= 2 && colIdx < 4) {
                        texId = (s32)&D_1673 + (colIdx - 2) * 3 + (rowIdx - 4);
                    }
                    tex = func_1510D0EC(texId, 0, 3, 0);
                    if (D_800DBEAB == 0 || rowIdx < visible) {
                        tcV = (s32)(((f32)tileH + 0.5f) * 32.0f);
                        tcU = (s32)(((f32)tileW + 0.5f) * 32.0f);
                        v = (D3CVtx *)vtx + first + count;
                        if (mode == 0x79 && (col == 0 || col == width - tileW)) {
                            x0 -= 3;
                            x3 -= 3;
                            x1 += 3;
                            x2 += 3;
                            z0 -= 3;
                            z1 += 3;
                            z2 -= 3;
                            z3 += 3;
                        }
                        v[0].ob[0] = x0;
                        v[0].ob[1] = y0;
                        v[0].ob[2] = z0;
                        v[0].flag = 0;
                        v[0].tc[0] = 16;
                        v[0].tc[1] = 16;
                        v[1].ob[0] = x2;
                        v[1].ob[1] = y2;
                        v[1].ob[2] = z2;
                        v[1].flag = 0;
                        v[1].tc[0] = tcU;
                        v[1].tc[1] = 16;
                        v[2].ob[0] = x1;
                        v[2].ob[1] = y1;
                        v[2].ob[2] = z1;
                        v[2].flag = 0;
                        v[2].tc[0] = tcU;
                        v[2].tc[1] = tcV;
                        v[3].ob[0] = x3;
                        v[3].ob[1] = y3;
                        v[3].ob[2] = z3;
                        v[3].flag = 0;
                        v[3].tc[0] = 16;
                        v[3].tc[1] = tcV;
                        quads[count >> 2].tex = tex;
                        quads[count >> 2].kind = ((u8 *)D_800DBE80)[colIdx * rows + rowIdx + idx * (width / tileW) * rows];
                        count += 4;
                        if (count == 16) {
                            { Game13D350Command *command = arg0++; command->w0 = _SHIFTL(1, 24, 8) | _SHIFTL(16, 12, 8) | _SHIFTL(16, 1, 7); command->w1 = vtx + first * 16; }
                            for (j = 0; j < 16; j += 4) {
                                quad = &quads[j >> 2];
                                kind = quad->kind;
                                { Game13D350Command *command = arg0++; command->w0 = 0xE7000000; command->w1 = 0; }
                                { Game13D350Command *command = arg0++; command->w0 = 0xFD100000; command->w1 = quad->tex; }
                                lrs = ((incr->v[kind] + 0x800) >> shift->v[kind]) - 1;
                                { Game13D350Command *command = arg0++; command->w0 = 0xF3000000; command->w1 = _SHIFTL(7, 24, 3) | _SHIFTL((lrs < 0x7FF) ? lrs : 0x7FF, 12, 12) | _SHIFTL(0, 0, 12); }
                                { Game13D350Command *command = arg0++; command->w0 = 0xFD100000; command->w1 = quad->tex + palOffset->v[kind]; }
                                { Game13D350Command *command = arg0++; command->w0 = 0xE6000000; command->w1 = 0; }
                                { Game13D350Command *command = arg0++; command->w0 = 0xF0000000; command->w1 = _SHIFTL(6, 24, 3) | _SHIFTL(tlutCount->v[kind], 14, 10); }
                                if (kind != lastKind) {
                                    lastKind = kind;
                                    { Game13D350Command *command = arg0++; command->w0 = _SHIFTL(0xD7, 24, 8) | _SHIFTL(0, 16, 8) | _SHIFTL(0, 11, 3) | _SHIFTL(tile->v[kind], 8, 3) | _SHIFTL(1, 1, 7); command->w1 = 0xFFFFFFFF; }
                                }
                                { Game13D350Command *command = arg0++; command->w0 = _SHIFTL(0x05, 24, 8) | (_SHIFTL((j + 2) * 2, 16, 8) | _SHIFTL(j * 2, 8, 8) | _SHIFTL((j + 1) * 2, 0, 8)); command->w1 = 0; }
                                { Game13D350Command *command = arg0++; command->w0 = _SHIFTL(0x05, 24, 8) | (_SHIFTL((j + 3) * 2, 16, 8) | _SHIFTL(j * 2, 8, 8) | _SHIFTL((j + 2) * 2, 0, 8)); command->w1 = 0; }
                            }
                            first += 16;
                            count = 0;
                        }
                    }
                }
            }
            u += tileW * 8;
        }
        vcur -= tileH * 8;
    }
    *countp = count;
    *firstp = first;
    *vtxp = vtx;
    return arg0;
}
