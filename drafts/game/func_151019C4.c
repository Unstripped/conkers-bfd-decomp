// func_151019C4 (src/game/game_12E540.c): stage 3 (D8AY): full=65 text=65 reloc=0 shape=17 (360 vs 363 insns, frame 0xD0/s0 equal). D8AY fixed the return-NULL delay slot: target's final return-NULL label had 2 predecessors at as1 (as1probe noop-before-label probe 68->65); a scope ending right after 'return result;' supplies it: 'u8 *slot;' declared at the top of the 'if (state->flags & 1) {' block (its .endb after the b $ret is a fall-through predecessor), so as1 no longer hoists 'move v0,zero' into the beqz delay. Rejected: goto end (uopt threads the jump-only else block away), restructured single if/|| (as1 turns early exits into branch-likely), else{return NULL} tail. Remaining (all uopt colouring): target colours sideX f14 in BOTH arms (zero arm 'mtc1 zero,f14', separate mtc1 zero for sideY/sideZ stored per arm) with priority above the nz cross item, so nz (adj 2.0 here, f18) spills to temp 60(sp) and nx/ny take f16/f18; here nz/ny/nx take f18/f16/f14, the sides are uncoloured in the arms (one 0.0 candidate in f0) and lengthSq/sides lose; reach: target splits reach's range so the else arm 'reach = state->length' goes straight to its home (lwc1 f8; swc1 f8,104) and the then-arm stores f12 at its end, here reach stays f12 through the join (store in the call delay slot); u0/u1 v1/a0 swap. Next: get sideX's range coloured before nz (uopt_trace -l 5: sides are split 152->311.. with adj 0.6; nz 146 adj 2.0).
typedef struct D8AYBeamState {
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
} D8AYBeamState;
typedef struct D8AYBeam {
    u8 pad0[0x34];
    Vec3f start;
    Vec3f end;
    u8 pad4C[0x74];
    u8 matrix[0x40];
    u8 *buffers[4];
    D8AYBeamState state;
} D8AYBeam;
typedef struct D8AYVertex {
    s16 x, y, z, flag, u, v;
    u8 attributes[4];
} D8AYVertex;

void *func_10022EC0(void *, const void *, u32);
void doubleBufferAcquire(void *, s16, s32, void **, u8 *);
s32 cameraGetPosition(s32);
void segmentClosestPoint(void *, void *, void *, void *, f32 *);
f32 func_15047D60(f32);
extern f32 D_800A2288;
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void *func_151019C4(D8AYBeam *arg0, s16 arg1) {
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
    D8AYBeamState *state;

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
        ((D8AYVertex *)vertices)->x = (s32)(end.x + sideX);
        ((D8AYVertex *)vertices)->y = (s32)(end.y + sideY);
        ((D8AYVertex *)vertices)->z = (s32)(end.z + sideZ);
        ((D8AYVertex *)vertices)->v = 0;
        ((D8AYVertex *)vertices)->u = u1;
        ((D8AYVertex *)vertices)->flag = 0;
        vertices = (D8AYVertex *)vertices + 1;
        ((D8AYVertex *)vertices)->x = (s32)(end.x - sideX);
        ((D8AYVertex *)vertices)->y = (s32)(end.y - sideY);
        ((D8AYVertex *)vertices)->z = (s32)(end.z - sideZ);
        ((D8AYVertex *)vertices)->v = 0x7C0;
        ((D8AYVertex *)vertices)->u = u1;
        ((D8AYVertex *)vertices)->flag = 0;
        vertices = (D8AYVertex *)vertices + 1;
        ((D8AYVertex *)vertices)->x = (s32)(start.x - sideX);
        ((D8AYVertex *)vertices)->y = (s32)(start.y - sideY);
        ((D8AYVertex *)vertices)->z = (s32)(start.z - sideZ);
        ((D8AYVertex *)vertices)->v = 0x7C0;
        ((D8AYVertex *)vertices)->u = u0;
        ((D8AYVertex *)vertices)->flag = 0;
        vertices = (D8AYVertex *)vertices + 1;
        ((D8AYVertex *)vertices)->x = (s32)(start.x + sideX);
        ((D8AYVertex *)vertices)->y = (s32)(start.y + sideY);
        ((D8AYVertex *)vertices)->z = (s32)(start.z + sideZ);
        ((D8AYVertex *)vertices)->v = 0;
        ((D8AYVertex *)vertices)->u = u0;
        ((D8AYVertex *)vertices)->flag = 0;
        return result;
    }
    return NULL;
}
