// func_151019C4 (src/game/game_12E540.c): stage 3: full=307 text=307 reloc=0 shape=42; frame 0xD0 and .text size 3776 equal to target, s0 only; remaining: int ring phase (sll t3 vs t2), move v0,zero hoisted into flags beqz delay (target keeps tail block, L38 needs 2nd predecessor), FP colours f12/f2 swapped, zero consts (target 4 separate mtc1 zero), lengthSq reload; state/slot/source are word-less pointer locals
typedef struct D2H2BeamState {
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
} D2H2BeamState;
typedef struct D2H2Beam {
    u8 pad0[0x34];
    Vec3f start;
    Vec3f end;
    u8 pad4C[0x74];
    u8 matrix[0x40];
    u8 *buffers[4];
    D2H2BeamState state;
} D2H2Beam;
typedef struct D2H2Vertex {
    s16 x, y, z, flag, u, v;
    u8 attributes[4];
} D2H2Vertex;

void *func_10022EC0(void *, const void *, u32);
void func_151D5D60(void *, s16, s32, void **, u8 *);
s32 func_15144B34(s32);
void func_15145548(void *, void *, void *, void *, s32);
f32 func_15047D60(f32);
extern f32 D_800A2288;
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void *func_151019C4(D2H2Beam *arg0, s16 arg1) {
    f32 wave;
    void *vertices;
    void *result;
    f32 *camera;
    Vec3f edge;
    Vec3f nearest;
    f32 dx, dy, dz;
    Vec3f side;
    f32 lengthSq;
    s32 u0, u1;
    Vec3f start;
    Vec3f end;
    f32 reach;
    u8 fresh;
    D2H2BeamState *state;
    u8 *slot;
    u8 *source;

    state = &arg0->state;
    if (arg1 == arg0->state.slot) {
        if (arg0->state.owner == NULL || (*(u8 **)(arg0->state.owner + 0x31C))[0x197] != 0) {
            return NULL;
        }
    }
    if (state->flags & 1) {
        func_151D5D60(arg0->buffers, arg1, 0x40, &vertices, &fresh);
        result = vertices;
        if (vertices != NULL) {
            if (fresh != 0) {
                slot = (u8 *)arg0;
                slot += arg1 * 4;
                source = (u8 *)arg0 + 0xC0;
                func_10022EC0(*(void **)(slot + 0x100), source, 0x40);
                func_10022EC0(*(u8 **)(slot + 0x100) + 0x40, source, 0x40);
            }
        } else {
            return NULL;
        }
        camera = (f32 *)func_15144B34(arg1);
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
        func_15145548(&start, &edge, camera, &nearest, 0);
        dx = nearest.x - camera[0];
        dy = nearest.y - camera[1];
        dz = nearest.z - camera[2];
        lengthSq = (edge.y * dz - dy * edge.z) * (edge.y * dz - dy * edge.z) +
                   (edge.z * dx - dz * edge.x) * (edge.z * dx - dz * edge.x) +
                   (edge.x * dy - dx * edge.y) * (edge.x * dy - dx * edge.y);
        if (lengthSq == 0) {
            side.y = 0.0f;
            side.z = 0.0f;
            side.x = 0.0f;
        } else {
            f32 inv = state->width / sqrtf(lengthSq);
            side.x = (edge.y * dz - dy * edge.z) * inv;
            side.y = (edge.z * dx - dz * edge.x) * inv;
            side.z = (edge.x * dy - dx * edge.y) * inv;
        }
        wave = func_15047D60(state->phase);
        u0 = (s32)state->u;
        u1 = (s32)(state->u + reach * (state->baseWidth + state->waveWidth * wave));
        if (u1 >= 0x8000 || u0 < -0x8000) {
            s32 t = u0;
            while (t > 0x2000) {
                t -= 0x2000;
            }
            while (t < 0) {
                t += 0x2000;
            }
            u1 = t + (u1 - u0) - 0x8000;
            u0 = t - 0x8000;
        }
        ((D2H2Vertex *)vertices)->x = (s32)(end.x + side.x);
        ((D2H2Vertex *)vertices)->y = (s32)(end.y + side.y);
        ((D2H2Vertex *)vertices)->z = (s32)(end.z + side.z);
        ((D2H2Vertex *)vertices)->v = 0;
        ((D2H2Vertex *)vertices)->u = u1;
        ((D2H2Vertex *)vertices)->flag = 0;
        vertices = (D2H2Vertex *)vertices + 1;
        ((D2H2Vertex *)vertices)->x = (s32)(end.x - side.x);
        ((D2H2Vertex *)vertices)->y = (s32)(end.y - side.y);
        ((D2H2Vertex *)vertices)->z = (s32)(end.z - side.z);
        ((D2H2Vertex *)vertices)->v = 0x7C0;
        ((D2H2Vertex *)vertices)->u = u1;
        ((D2H2Vertex *)vertices)->flag = 0;
        vertices = (D2H2Vertex *)vertices + 1;
        ((D2H2Vertex *)vertices)->x = (s32)(start.x - side.x);
        ((D2H2Vertex *)vertices)->y = (s32)(start.y - side.y);
        ((D2H2Vertex *)vertices)->z = (s32)(start.z - side.z);
        ((D2H2Vertex *)vertices)->v = 0x7C0;
        ((D2H2Vertex *)vertices)->u = u0;
        ((D2H2Vertex *)vertices)->flag = 0;
        vertices = (D2H2Vertex *)vertices + 1;
        ((D2H2Vertex *)vertices)->x = (s32)(start.x + side.x);
        ((D2H2Vertex *)vertices)->y = (s32)(start.y + side.y);
        ((D2H2Vertex *)vertices)->z = (s32)(start.z + side.z);
        ((D2H2Vertex *)vertices)->v = 0;
        ((D2H2Vertex *)vertices)->u = u0;
        ((D2H2Vertex *)vertices)->flag = 0;
        return result;
    }
    return NULL;
}
