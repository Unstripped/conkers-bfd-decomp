// func_150E63A0 (src/game/game_1136E0.c): stage 2: full=153 text=152 reloc=0 shape=53 (261 vs 260 insns); D8AA rework of the Conker candidate: end as f32 end[3] (target stores end.x/y/z and reloads them for dx/dy/dz; a Vec3f end gets its members coloured/forwarded) plus len = arg0->length (array stores kill the length load; target loads 0x30(s0) once into f0). Remaining: eye must be a pointer variable (target addiu v0,v0,0x2F8 then 0/4/8(v0)), but adding it (w13: len+eye, nx reused for ox/oy/oz, pad[2]) colours the 0.5f constant and spills (277 insns); target FP colouring is dx f0 dy f2 dz f12 mx f14 my f16 mz f18 with len also f0 (no interference with dx), 0.5f/end/nx-ny-nz uncoloured (nx/ny/nz to temps 0x38/0x34/0x30, lsq to home 0x54 and temp 0x2C), ox/oy/oz f12/f14/f16, scale f2. Hypothesis to test next: Vec3f end with end.* uncoloured by priority (they live into the vertex block) instead of an array, and length CSE'd without a len variable; uopt_trace -l 5 shows len (vreg -64) forbids f0 for dx in ours. Tried: (&end)->x (folds, no change), Vec3f *pend = &end (kills length CSE), scale reused for length (277), eye moved after end (275).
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
