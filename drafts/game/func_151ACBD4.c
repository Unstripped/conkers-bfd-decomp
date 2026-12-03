// func_151ACBD4 (src/game/game_1D9F10.c): stage 3: full=191 text=191 reloc=0 shape=26 (368 vs 366 lines: +4 insns); point loop now 2x-unrolled with the dead peel like the target: the bound must be a local 'count = 20' defined in an EARLIER uopt block than the loop (before a call: here after the NULL check / before func_10022EC0), so the unroller sees a variable trip and copy propagation later folds the guards (def right before the loop = constant trip, no unroll; literal bound = no unroll at this body size; count = line->count gives live guards). Explicit 4 vertices per row (no k loop), height = texture->height - 1 local (target hoists height-1 into ra). Residual: count var keeps its own s-reg (li s2 before the call) while the points loop/store use a separate propagated constant 20 (target: one s2 = 20 after the call shared by store, points loop and row loop); 0x2000 tc[0] and 0xFF alpha are materialised inside the buffer loop instead of once (s0/a2); regalloc of quarter/height (target s4/ra).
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
        for (row = 0; row < count; row++) {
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
