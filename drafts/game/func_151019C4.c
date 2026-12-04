// func_151019C4 (src/game/game_12E540.c): stage 3 (D9G re-score on base 5d7c2fdf, unchanged from D8AY): full=65 text=65 reloc=0 shape=17 (352 vs 355 objdump insns, frame 0xD0/s0 equal). The 3 missing insns are all colouring: (a) nz spill (sw/lw 60(sp), +2): target colours the lengthSq sum f14 BEFORE the cross products, so nx/ny take f16/f18 and nz finds no FP register and spills to a temp; uopt compute_save gives lengthSq units {def store, compare load (own block: varreflimit split), sqrt load} = 3/2 = 1.5 vs nx/ny/nz {2 loads+1 store, 1 load} = 4/2 = 2.0, so ours colours nx/ny/nz f14/f16/f18 and leaves lengthSq uncoloured; lengthSq needs adjsave >= 2.0 (bit 133 < 137 wins the tie). 'lengthSq +=' accumulation colours it for the whole range (f12, no 140 store/reload: worse). sideX's pre-call piece (arms+join) must also beat nz: its units give <=0 here. (b) reach split (+1): target colours reach f12 only in its def/then blocks (stored at the then-arm end, else-arm stores state->length straight to 104); ours colours the whole range through the join. Tried without effect: Vec3f side struct, zero-arm constant spellings (27 combos of 0.0f/0/0.0, chained assignments), 'if (D_800A2288 < state->length)' with reach assigned per arm (worse), deadsweep 1 round (no improving statement).
typedef struct D9GBeamState {
    u8 *owner;
    u8 pad4[0x1E];
    u8 slot;
    u8 flags;
    u8 pad24[0x14];
    f32 width;
    u8 pad3C[8];
    f32 length;
    f32 baseWidth;
    f32 waveWidth;
    f32 phase;
    u8 pad54[4];
    f32 u;
} D9GBeamState;
typedef struct D9GBeam {
    u8 pad0[0x34];
    Vec3f start;
    Vec3f end;
    u8 pad4C[0x74];
    u8 matrix[0x40];
    u8 *buffers[4];
    D9GBeamState state;
} D9GBeam;
typedef struct D9GVertex {
    s16 x, y, z, flag, u, v;
    u8 attributes[4];
} D9GVertex;

void *func_10022EC0(void *, const void *, u32);
void doubleBufferAcquire(void *, s16, s32, void **, u8 *);
s32 cameraGetPosition(s32);
void segmentClosestPoint(void *, void *, void *, void *, f32 *);
f32 func_15047D60(f32);
extern f32 D_800A2288;
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void *func_151019C4(D9GBeam *arg0, s16 arg1) {
    f32 wave;
    void *vertices;
    void *result;
    f32 *camera;
    Vec3f edge;
    Vec3f nearest;
    f32 dx, dy, dz;
    f32 sideZ;
    f32 sideY;
    f32 sideX;
    f32 lengthSq;
    s32 u0, u1;
    Vec3f start;
    Vec3f end;
    f32 reach;
    u8 fresh;
    D9GBeamState *state;

    state = &arg0->state;
    if (arg1 == arg0->state.slot) {
        if (arg0->state.owner == NULL || (*(u8 **)(arg0->state.owner + 0x31C))[0x197] != 0) {
            return NULL;
        }
    }
    if (state->flags & 1) {
        u8 *slot;

        doubleBufferAcquire(arg0->buffers, arg1, 0x40, &vertices, &fresh);
        result = vertices;
        if (vertices != NULL) {
            if (fresh != 0) {
                slot = (u8 *)arg0;
                slot += arg1 * 4;
                func_10022EC0(*(void **)(slot + 0x100), (u8 *)arg0 + 0xC0, 0x40);
                func_10022EC0(*(u8 **)(slot + 0x100) + 0x40, (u8 *)arg0 + 0xC0, 0x40);
            }
        } else {
            return NULL;
        }
        camera = (f32 *)cameraGetPosition(arg1);
        reach = D_800A2288;
        start = arg0->start;
        if (reach < state->length) {
            f32 scale = reach / state->length;
            edge.x = (arg0->end.x - start.x) * scale;
            edge.y = (arg0->end.y - start.y) * scale;
            edge.z = (arg0->end.z - start.z) * scale;
            end.x = start.x + edge.x;
            end.y = start.y + edge.y;
            end.z = start.z + edge.z;
        } else {
            end = arg0->end;
            edge.x = end.x - start.x;
            edge.y = end.y - start.y;
            edge.z = end.z - start.z;
            reach = state->length;
        }
        segmentClosestPoint(&start, &edge, camera, &nearest, 0);
        dx = nearest.x - camera[0];
        dy = nearest.y - camera[1];
        dz = nearest.z - camera[2];
        lengthSq = (edge.y * dz - dy * edge.z) * (edge.y * dz - dy * edge.z) +
                   (edge.z * dx - dz * edge.x) * (edge.z * dx - dz * edge.x) +
                   (edge.x * dy - dx * edge.y) * (edge.x * dy - dx * edge.y);
        if (lengthSq == 0) {
            sideX = 0.0f;
            sideY = 0.0f;
            sideZ = 0.0f;
        } else {
            f32 inv = state->width / sqrtf(lengthSq);
            sideX = (edge.y * dz - dy * edge.z) * inv;
            sideY = (edge.z * dx - dz * edge.x) * inv;
            sideZ = (edge.x * dy - dx * edge.y) * inv;
        }
        wave = func_15047D60(state->phase);
        {
            f32 width = state->baseWidth + state->waveWidth * wave;

            u0 = (s32)state->u;
            u1 = (s32)(state->u + reach * width);
        }
        if (u1 >= 0x8000 || u0 < -0x8000) {
            s32 t = u0;

            u1 -= u0;
            while (t > 0x2000) {
                t -= 0x2000;
            }
            while (t < 0) {
                t += 0x2000;
            }
            u0 = t - 0x8000;
            u1 += u0;
        }
        ((D9GVertex *)vertices)->x = (s32)(end.x + sideX);
        ((D9GVertex *)vertices)->y = (s32)(end.y + sideY);
        ((D9GVertex *)vertices)->z = (s32)(end.z + sideZ);
        ((D9GVertex *)vertices)->v = 0;
        ((D9GVertex *)vertices)->u = u1;
        ((D9GVertex *)vertices)->flag = 0;
        vertices = (D9GVertex *)vertices + 1;
        ((D9GVertex *)vertices)->x = (s32)(end.x - sideX);
        ((D9GVertex *)vertices)->y = (s32)(end.y - sideY);
        ((D9GVertex *)vertices)->z = (s32)(end.z - sideZ);
        ((D9GVertex *)vertices)->v = 0x7C0;
        ((D9GVertex *)vertices)->u = u1;
        ((D9GVertex *)vertices)->flag = 0;
        vertices = (D9GVertex *)vertices + 1;
        ((D9GVertex *)vertices)->x = (s32)(start.x - sideX);
        ((D9GVertex *)vertices)->y = (s32)(start.y - sideY);
        ((D9GVertex *)vertices)->z = (s32)(start.z - sideZ);
        ((D9GVertex *)vertices)->v = 0x7C0;
        ((D9GVertex *)vertices)->u = u0;
        ((D9GVertex *)vertices)->flag = 0;
        vertices = (D9GVertex *)vertices + 1;
        ((D9GVertex *)vertices)->x = (s32)(start.x + sideX);
        ((D9GVertex *)vertices)->y = (s32)(start.y + sideY);
        ((D9GVertex *)vertices)->z = (s32)(start.z + sideZ);
        ((D9GVertex *)vertices)->v = 0;
        ((D9GVertex *)vertices)->u = u0;
        ((D9GVertex *)vertices)->flag = 0;
        return result;
    }
    return NULL;
}
