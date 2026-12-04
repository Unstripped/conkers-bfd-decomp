// func_151ACBD4 (src/game/game_1D9F10.c): stage 3: full=117 text=117 reloc=0 shape=26 (358 vs 360 insns; frame 0x40 match). D9AD (base fe1e0167): row loop bound as literal 20 (191->117) - a score hint, not the target form. Derived rules: (1) the point-loop 2x unroll needs 'count = 20' in an earlier uopt block than the loop guard (Q2158; re-checked: def after the points call / do-while = no unroll, n=287); (2) uopt copy propagation (uoptcopy find_replacements) never substitutes into an fjp/tjp whose successor is a loop-first block, so the ROW loop's bottom test keeps the variable count (li s2,20 at its def before func_10022EC0) while the store and the unrolled point-loop tests get the propagated constant 20 (t4); the target has ONE s2=20 materialised after the points call shared by the sb, both point-loop tests and the row-loop test, and its row loop is not LFTR'd (counter t2 vs s2) - a literal row bound is LFTR'd (a3+=4 vs 80); (3) target 'li s0,8192' (vertex-0 tc[0]) and 'li a2,255' (alpha) are as1 XBB hoists from the buffer-loop preheader into the post-vertices-call block's load stall/delay slot (same weight); the draft materialises them in the row-loop preheader (deeper weight, never hoisted) because they are not coloured across the buffer loop. Remaining also: i t2 / x a3 / 19 a1 / top-bottom a2 (draft a0/t2/a2/a3) and top/z FP load temps swapped. Tried: count def at top of function / after memcpy / after points call / before store (only before-call gives the unroll), do-while point loop (no unroll), row bound line->count (216).
/*
 * func_151ACBD4 draft (D9AD, 2026-12-03 unit, base fe1e0167; from D8Z's draft).
 * Uses the file's Game1D9F10Line / Game1D9F10LineVertex / Game1D9F10LineTexture, func_10022EC0,
 * func_10003C40, effectTextureDescriptors, currentLevel declarations.
 * D9AD change: row loop bound written as the literal 20 (full 191 -> 117). NOT the target's form: the
 * target's row loop compares a plain row counter with s2 (= count, no LFTR); see the drafts.py note.
 */
Game1D9F10Line *func_151ACBD4(void *arg0, s32 arg1) {
    Game1D9F10Line *line;
    s32 count;
    s32 i;
    s32 x;
    s32 top;
    s32 z;
    s32 bottom;
    s32 shift;
    s32 r;
    s32 g;
    s32 b;
    Game1D9F10LineTexture *texture;
    s32 quarter;
    s32 buffer;
    s32 row;
    s32 t;
    s32 height;

    line = func_15167A68(currentLevel == 0x2C ? 0x4E : 0x2F, 0, arg1 + 0x58, 1, 0xFF, 1);
    if (line == NULL) {
        return NULL;
    }
    count = 20;
    func_10022EC0((u8 *)line + 0x10, arg0, 0x24);
    line->inverseLength = 1.0f / line->length;
    line->field44 = 0;
    line->field52 = 0;
    line->points = func_10003C40(0x1E0, 1, 0, 0);
    x = line->x;
    top = line->top;
    z = line->z;
    bottom = line->bottom;
    line->count = count;
    for (i = 0; i < count; i++) {
        line->points[i].x = x;
        line->points[i].y = (top - bottom) * i / (count - 1) + bottom;
        line->points[i].z = z;
        line->points[i].vx = 0.0f;
        line->points[i].vy = 0.0f;
        line->points[i].vz = 0.0f;
    }
    line->step = (f32)(top - bottom) / (count - 1);
    line->vertices = func_10003C40(0xA00, 1, 2, 0);
    if (currentLevel == 0xB) {
        line->texture = 0x37;
        shift = 4;
    } else {
        line->texture = 0x36;
        shift = 5;
    }
    r = 0xFF;
    g = 0xFF;
    if (currentLevel == 0x39) {
        r = 0x58;
        g = 0x4B;
        b = 0x2C;
    } else {
        b = 0xFF;
    }
    texture = &effectTextureDescriptors[line->texture];
    quarter = texture->width >> 2;
    height = texture->height - 1;
    for (buffer = 0; buffer < 2; buffer++) {
        t = 0x100;
        for (row = 0; row < 20; row++) {
            line->vertices[buffer * 80 + row * 4 + 0].flag = 0;
            line->vertices[buffer * 80 + row * 4 + 0].tc[0] = (0 * quarter + 0x100) << 5;
            line->vertices[buffer * 80 + row * 4 + 0].tc[1] = t << shift;
            line->vertices[buffer * 80 + row * 4 + 0].color[0] = r;
            line->vertices[buffer * 80 + row * 4 + 0].color[1] = g;
            line->vertices[buffer * 80 + row * 4 + 0].color[2] = b;
            line->vertices[buffer * 80 + row * 4 + 0].color[3] = 0xFF;
            line->vertices[buffer * 80 + row * 4 + 1].flag = 0;
            line->vertices[buffer * 80 + row * 4 + 1].tc[0] = (quarter + 0x100) << 5;
            line->vertices[buffer * 80 + row * 4 + 1].tc[1] = t << shift;
            line->vertices[buffer * 80 + row * 4 + 1].color[0] = r;
            line->vertices[buffer * 80 + row * 4 + 1].color[1] = g;
            line->vertices[buffer * 80 + row * 4 + 1].color[2] = b;
            line->vertices[buffer * 80 + row * 4 + 1].color[3] = 0xFF;
            line->vertices[buffer * 80 + row * 4 + 2].flag = 0;
            line->vertices[buffer * 80 + row * 4 + 2].tc[0] = (2 * quarter + 0x100) << 5;
            line->vertices[buffer * 80 + row * 4 + 2].tc[1] = t << shift;
            line->vertices[buffer * 80 + row * 4 + 2].color[0] = r;
            line->vertices[buffer * 80 + row * 4 + 2].color[1] = g;
            line->vertices[buffer * 80 + row * 4 + 2].color[2] = b;
            line->vertices[buffer * 80 + row * 4 + 2].color[3] = 0xFF;
            line->vertices[buffer * 80 + row * 4 + 3].flag = 0;
            line->vertices[buffer * 80 + row * 4 + 3].tc[0] = (3 * quarter + 0x100) << 5;
            line->vertices[buffer * 80 + row * 4 + 3].tc[1] = t << shift;
            line->vertices[buffer * 80 + row * 4 + 3].color[0] = r;
            line->vertices[buffer * 80 + row * 4 + 3].color[1] = g;
            line->vertices[buffer * 80 + row * 4 + 3].color[2] = b;
            line->vertices[buffer * 80 + row * 4 + 3].color[3] = 0xFF;
            t += height;
        }
    }
    line->field4C = 0.0f;
    return line;
}
