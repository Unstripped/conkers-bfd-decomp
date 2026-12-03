// func_150428D4 (src/game/game_6EA90.c): stage 3: full=113 text=108 reloc=6 shape=49 (D8N draft, re-diagnosed by D8AB, unchanged): uopt_trace shows flag (adjsave 4.29, forbidden v0-a3+s0-s3, t0-t5 free) takes NEW s4 and &glyphMetricTables (const cand, adjsave 2.22) NEW s7, pushing height/maxWidth/extra to s5/s6/s8. Rule (ido-uopt-coloring-rules#4, Q2070/Q1962): a new callee-saved register costs clamp(0.25*CFG nodes,4,60); the target (flag in t0 with save/restore at its 0x68 home around func_150415E0, glyphMetricTables lui/lw per use) needs that first-use cost above both savings, i.e. more CFG nodes than this draft (target's continue/'b' + unreachable 'addiu t0,1' after the else-arm show a different if/else/continue shape); next: rebuild the loop's branch structure (continue arm, else flag=1 arm) to raise the node count, not spellings. D8N permuter hit 2822 only via 'if (c == (flag = 0xBC))' (flag range extension, FAKE).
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
