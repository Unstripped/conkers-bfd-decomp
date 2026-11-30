// func_15110CFC (src/game/game_13D350.c): stage 4: full=572 text=566 reloc=2 shape=264 (D4J; was stage 3 full=508): frame 0x170, callee-saved set s0-s8/ra/f20-f30 and 650 insns now match. Fix: inner-loop latch 'u = unext;' (target 'bnez at; or a0,s5,zero') instead of 'u += tileW * 8', and 'unext = u + tileW * 8;' added to the default case after the centre sums (target default: addu s5,a0,tileW8); shift->ra and incr->fp now as target. Remaining regalloc: target s5=unext s6=rows s7=quads, vcur uncolored (a1 piece in dispatch+cases); mine (adjsave) lastKind 117.7, 16 107, vcur 81.4 (s5), quads 78.6 (s6), rows udiv 75 (s7), incr 71.4, shift 71.4; unext split/uncolored (needsplit after the 9 s-regs went). Spill temps: target 0x98 mode/0x9C tileH*8/0xA0 tileW*8, mine 0x9C/0x94/0x90. Tried no-change: for-init vcur, vcur = vcur - tileH*8; default unext before sums 573. Own rodata 20000.0f = D_800A2F20 (fdiff: nonzero object alignment bytes = own .rodata).
typedef struct D4JEntry {
    u16 width;
    u16 height;
    s16 h4;
    s16 h6;
    s16 h8;
    s16 hA;
    s16 hC;
    s16 hE;
} D4JEntry;
typedef struct D4JQuad {
    s32 tex;
    s32 kind;
} D4JQuad;
typedef struct D4JBytes2 {
    u8 v[2];
} D4JBytes2;
typedef struct D4JHalves2 {
    s16 v[2];
} D4JHalves2;

typedef struct D4JVtx {
    s16 ob[3];
    u16 flag;
    s16 tc[2];
    u8 cn[4];
} D4JVtx;
extern u8 D_800DBEAB;
extern u8 D_800DBEAC;
extern u8 D_1673;
extern void *D_800DBE80;
s32 func_150A6210(f32 *, f32, f32, f32, f32, f32, f32);
s32 func_1510D0EC(s32, s32 *, s32, s32);

Game13D350Command *func_15110CFC(Game13D350Command *arg0, s32 *vtxp, s32 texBase, s32 arg3, s32 arg4, u32 width,
                                 u32 height, u32 tileW, u32 tileH, f32 x, f32 y, f32 z, u8 mode, f32 *mtx,
                                 s32 visible, s32 *countp, s32 *firstp, D4JQuad *quads, s32 *lastKindp,
                                 D4JBytes2 *incr, D4JBytes2 *shift, D4JHalves2 *palOffset, D4JBytes2 *tlutCount,
                                 D4JBytes2 *tile, s32 idx) {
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
    D4JVtx *v;
    u16 tcU;
    u16 tcV;
    D4JQuad *quad;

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
                unext = u + tileW * 8;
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
                        v = (D4JVtx *)vtx + first + count;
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
            u = unext;
        }
        vcur -= tileH * 8;
    }
    *countp = count;
    *firstp = first;
    *vtxp = vtx;
    return arg0;
}
