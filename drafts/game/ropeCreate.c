// func_151ACBD4 (src/game/game_1D9F10.c): stage 3: full=117 text=117 reloc=0 shape=26 (358 vs 360 insns; frame 0x40 match; body = D9AD's literal-20 hint). D10D (base d3cbd16c) RULES: (1) uoptloop check_loop_inequality (uoptloop.c ~637, the documented BUG): a variable bound assigned in the loop guard's own node is folded into the guard by local propagation, the guard fjp vanishes and the walk back hits the points-call node -> no 2x unroll; any control flow between the def and the guard (if (1) {}, do {} while (0), if (count) {}) restores the unroll. So 'line->points = func_10003C40(...); count = 20; <boundary>' gives the target's unroll AND 'li s2,20' right after the points call (def before the call puts li s2 before the call). (2) with 'row < count' the row loop keeps the target's counter + v0+=64 IV (not LFTR'd; a literal 20 is LFTR'd). (3) remaining blocker: uopt still has count as a variable in the sb, guard, unrolled tests and count-1 at REMOVAL OF REDUNDANT STORES, but a later phase folds count -> a separately coloured constant 20 (t4) in the sb and the unrolled point-loop tests (and count-1 -> coloured 19, the target's li a1,19) while only the row-loop bottom test (loop-first fjp, uoptcopy refusal) keeps s2; the target keeps s2 in all four. Q3 form (boundary FAKE + row < count) = 191, u8/s16 count worse (253/238), literal 19 divisors strength-reduced (292). Untried: which late phase (code motion / IV elim) folds the sb/point-loop uses.
/*
 * func_151ACBD4 draft (D10D, 2026-12-05 unit, base d3cbd16c; body unchanged from D9AD's 117 draft).
 * Uses the file's Game1D9F10Line / Game1D9F10LineVertex / Game1D9F10LineTexture, func_10022EC0,
 * func_10003C40, effectTextureDescriptors, currentLevel declarations.
 * The row loop bound is the literal 20 (score hint only, LFTR'd unlike the target). Structural form found
 * by D10D (scores 191, see the drafts.py note): `line->points = func_10003C40(...); count = 20;` + a block
 * boundary (`if (1) {}` / `do {} while (0)`, FAKE) before `x = line->x;`, and `row < count`.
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
