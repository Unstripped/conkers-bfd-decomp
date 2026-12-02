// func_150428D4 (src/game/game_6EA90.c): stage 3: full=113 text=108 reloc=6 shape=49; frame 0x90 vs 0x80, callee-saved s0-s8 vs s0-s6: target keeps flag in t0 with a home save at 0x68 around func_150415E0 and reloads glyphMetricTables (lui/lw) each use; mine colours flag (s4) and &glyphMetricTables (s7). Loop is 'while (str[i] != 0)' with p = str + i strength-reduced (entry test lbu 0(str), body *p). Tried flag u8/s8, glyph s32, loop forms; permuter run in .scratch/D8N/perm_28D4.
void func_150428D4(u8 *str, s32 *width, s32 *height, s32 *extra) {
    s32 tmp;
    s32 maxWidth;
    s32 lineHeight;
    u8 *metrics;
    u8 glyph;
    s32 flag;
    s32 glyphWidth;
    s32 glyphHeight;
    f32 baseline;
    s32 kerning;
    f32 scale;
    s32 i;
    u8 c;
    s32 pad[3];

    if (str != NULL) {
        *width = 0;
        *height = 0;
        *extra = 0;
        maxWidth = 0;
        lineHeight = 0;
        i = 0;
        if (str[0] == 0) {
            *height += 12;
        }
        while ((c = str[i]) != 0) {
            if (c == 0xBC) {
                i += 2;
                continue;
            }
            glyph = func_15042C40(c);
            flag = 0;
            if (glyph == 0x60) {
                *width += 4;
                if (lineHeight < 12) {
                    lineHeight = 12;
                }
            } else if (glyph < 0xA1 || glyph >= 0xA8) {
                if (glyph >= 0xA8 && glyph < 0x100) {
                    func_150415E0(glyph, &glyphWidth, &glyphHeight, &baseline, &kerning, &scale);
                    *width += glyphWidth * scale;
                    tmp = (s32)((s32)(glyphHeight * scale) - baseline) + 1;
                    if (lineHeight < tmp) {
                        lineHeight = tmp;
                    }
                    if (*extra < baseline) {
                        *extra = baseline;
                    }
                } else if (glyph < 0xA1) {
                    if (str[i] == '\n') {
                        if (maxWidth < *width) {
                            maxWidth = *width;
                        }
                        *width = 0;
                        if (lineHeight < 12) {
                            lineHeight = 12;
                        }
                        *height += lineHeight;
                        lineHeight = 0;
                    } else {
                        flag = 1;
                    }
                }
            }
            i++;
            if (flag) {
                metrics = (u8 *)glyphMetricTables + glyph * 4;
                *width = *width + metrics[0] + metrics[2] - 1;
                metrics = (u8 *)glyphMetricTables + glyph * 4;
                tmp = metrics[3] + metrics[1];
                if (tmp >= lineHeight) {
                    lineHeight = tmp;
                }
            }
        }
        if (*width < maxWidth) {
            *width = maxWidth;
        }
        *height += lineHeight;
        *width = *width * D_800380A0;
        *height = *height * D_800380A4;
        *extra = *extra * D_800380A0;
    }
}
