// func_150E63A0 (src/game/game_1136E0.c): stage 1: full=157 text=157 reloc=0 shape=103 (Conker candidate unchanged, CURRENT 9860; 251 vs 260 insns). Not reworked this pass. Analysis: vertices (0x48) and fresh (0x43) address-taken; result at 0x44 memory-resident; arg1 s16 ANSI re-read with lh 0xA6(sp); spill temps 0x34/0x38 around func_10022EC0; cross products nx/ny/nz at 0x38/0x34/0x30 and lengthSquared stored twice (0x54 named + 0x2C temp) before sqrt.s; per-vertex lw 0x48(sp) reload of vertices pointer each store (vertices++ via sw).
void *func_150E63A0(Game1136E0Strip *arg0, s16 arg1) {
    Vec3f start;
    Vec3f end;
    f32 dx, dy, dz;
    f32 mx, my, mz;
    f32 nx, ny, nz;
    f32 ox, oy, oz;
    f32 lengthSquared;
    f32 scale;
    Vec3f *eye;
    Game1136E0StripVertex *vertices;
    void *result;
    u8 fresh;

    doubleBufferAcquire(arg0->buffers, arg1, 0x40, (void **)&vertices, &fresh);
    result = vertices;
    if (vertices != NULL) {
        if (fresh != 0) {
            func_10022EC0(arg0->buffers[arg1], arg0->vertexTemplate, 0x40);
            func_10022EC0(arg0->buffers[arg1] + 0x40, arg0->vertexTemplate, 0x40);
        }
    } else {
        return NULL;
    }
    eye = &cameras[arg1].position;
    start = arg0->position;
    end.x = arg0->position.x - arg0->direction.x * arg0->length;
    end.y = arg0->position.y - arg0->direction.y * arg0->length;
    end.z = arg0->position.z - arg0->direction.z * arg0->length;
    dx = end.x - start.x;
    mx = dx * 0.5f + start.x - eye->x;
    dy = end.y - start.y;
    my = dy * 0.5f + start.y - eye->y;
    dz = end.z - start.z;
    mz = dz * 0.5f + start.z - eye->z;
    nx = dy * mz - my * dz;
    ny = dz * mx - mz * dx;
    nz = dx * my - mx * dy;
    lengthSquared = nx * nx + ny * ny + nz * nz;
    if (lengthSquared == 0.0f) {
        oz = 0.0f;
        ox = 0.0f;
        oy = 0.0f;
    } else {
        scale = arg0->width / sqrtf(lengthSquared);
        ox = nx * scale;
        oy = ny * scale;
        oz = nz * scale;
    }
    vertices->x = start.x - ox;
    vertices->y = start.y - oy;
    vertices->z = start.z - oz;
    vertices->alpha = arg0->alpha;
    vertices->flag = 0;
    vertices++;
    vertices->x = end.x - ox;
    vertices->y = end.y - oy;
    vertices->z = end.z - oz;
    vertices->alpha = 0;
    vertices->flag = 0;
    vertices++;
    vertices->x = end.x + ox;
    vertices->y = end.y + oy;
    vertices->z = end.z + oz;
    vertices->alpha = 0;
    vertices->flag = 0;
    vertices++;
    vertices->x = start.x + ox;
    vertices->y = start.y + oy;
    vertices->z = start.z + oz;
    vertices->alpha = arg0->alpha;
    vertices->flag = 0;
    return result;
}
