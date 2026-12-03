// func_150E63A0 (src/game/game_1136E0.c): stage 2: full=153 text=152 reloc=0 shape=53 (261 vs 260 insns); D8AQ (base 402c3ce0) on the D8AA draft: target frame = start(0x94) end(0x88) 12 floats lsq(0x54) scale(0x50) eye(0x4C) vertices result fresh, so NO len variable: arg0->length must be the CSE'd uilod (f0). Derived: (1) any memory-resident/aliased end (f32 end[3]) kills that uilod at each store (Q2014) -> 3 reloads; any len VARIABLE (function-level, dx reused, or block-scoped { f32 len }) raises FP pressure: 0.5f coloured + spills (275-278 lines). (2) Vec3f end unaliased (v1: eye first, no len, full=157, 251 lines): uopt copy-propagates dx..mz into usub expression candidates, then end.x/end.y (priority 1.0, live bb7 only) and the 0.5f constant (1.0) take f2/f12/f18; target has end and 0.5f UNcoloured, so in the original end's members must interfere with all six caller-saved FP regs (live across the cross-product block) or rank lower. (3) eye = &cameras[arg1].position placed before start + f32 end[3] (v3, full=161) matches the whole prologue/eye/start copy (first ~50 insns). deadsweep sweep --rounds 1: 'if (cameras == 0) {}' after 'vertices->x = end[0] - ox;' gives 127 (dead-read steer, not kept). Variants in .scratch/D8AQ/f63_*.c, notes .scratch/D8AQ/notes.md
typedef struct Game1136E0StripVertex {
    s16 x, y, z, flag;
    u8 pad8[7];
    u8 alpha;
} Game1136E0StripVertex;

typedef struct Game1136E0Strip {
    u8 pad0[0x2C];
    f32 width;
    f32 length;
    Vec3f position;
    Vec3f direction;
    u8 pad4C[0x10];
    u8 alpha;
    u8 pad5D[0x63];
    u8 vertexTemplate[0x40];
    u8 *buffers[1];
} Game1136E0Strip;

typedef struct Game1136E0Camera {
    u8 pad0[0x2F8];
    Vec3f position;
    u8 pad304[0x69C];
} Game1136E0Camera;

void *func_10022EC0(void *, const void *, u32);
void doubleBufferAcquire(void *, s16, s32, void **, u8 *);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
extern Game1136E0Camera *cameras;

void *func_150E63A0(Game1136E0Strip *arg0, s16 arg1) {
    Vec3f start;
    f32 end[3];
    f32 dx, dy, dz;
    f32 mx, my, mz;
    f32 nx, ny, nz;
    f32 ox, oy, oz;
    f32 len;
    f32 lengthSquared;
    f32 scale;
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
    start = arg0->position;
    len = arg0->length;
    end[0] = arg0->position.x - arg0->direction.x * len;
    end[1] = arg0->position.y - arg0->direction.y * len;
    end[2] = arg0->position.z - arg0->direction.z * len;
    dx = end[0] - start.x;
    mx = dx * 0.5f + start.x - cameras[arg1].position.x;
    dy = end[1] - start.y;
    my = dy * 0.5f + start.y - cameras[arg1].position.y;
    dz = end[2] - start.z;
    mz = dz * 0.5f + start.z - cameras[arg1].position.z;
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
    vertices->x = end[0] - ox;
    vertices->y = end[1] - oy;
    vertices->z = end[2] - oz;
    vertices->alpha = 0;
    vertices->flag = 0;
    vertices++;
    vertices->x = end[0] + ox;
    vertices->y = end[1] + oy;
    vertices->z = end[2] + oz;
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
