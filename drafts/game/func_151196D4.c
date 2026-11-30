// func_151196D4 (src/game/game_144C70.c): stage 6: full=36 text=36 reloc=0 shape=0; frame/callee-saved/schedule match (natural for loops, loop1 reuses sumZ/sumX for z and x/dist); remaining: v0/v1 swap - target colours sumX v0 and the arg0->count CSE v1, ours count (adjsave 72.4) before sumX (70.0) -> count v0, plus loop3 ring t7/t8 shift. Tried separate dist/dz locals, count local with explicit reloads (worse), sumX += vs =, dead-free initialisations.
typedef struct {
    s16 x, y, z;
    u16 group;
    u8 pad8[8];
} Game144C70Vertex;

typedef struct {
    u8 pad0[4];
    f32 unk4;
    u8 pad8[8];
    s16 x, y, z;
    u16 count;
    u8 pad18[8];
    Game144C70Vertex *outputs[2];
    Game144C70Vertex *vertices;
    f32 scaleX, scaleY, scaleZ;
    u8 pad38[0x1C];
    u16 kind;
    u8 pad56[0x26];
    s32 timer;
    f32 phase;
    s32 active;
} Game144C70VertexState;

void func_151194D4(void *, void *, s32, s32);
f32 func_150484A0(f32, f32);
extern f32 D_800A315C;

void func_151196D4(Game144C70VertexState *arg0) {
    Game144C70Vertex *vertex;
    Game144C70Vertex *base;
    s32 threshold;
    s32 group;
    s32 i;
    s32 sumX;
    s32 sumZ;
    s32 angle;
    u8 inverse;
    f32 scale;
    f32 cosine;
    f32 sine;
    f32 x;
    f32 z;

    vertex = arg0->vertices;
    threshold = 100;
    if (arg0->kind == 0x21 || arg0->kind == 0x22) {
        threshold = 400;
    }
    arg0->active = 1;
    group = 0;
    for (i = 0; i < arg0->count; i++, vertex++) {
        if (vertex->group == 0) {
            sumZ = vertex->z;
            sumX = vertex->x;
            sumX = sumZ * sumZ + sumX * sumX;
            if (threshold < sumX) {
                group++;
                vertex->group = group;
                func_151194D4(arg0, vertex, threshold, group);
            }
        }
    }
    if (group != 0) {
        scale = D_800A315C;
        do {
            base = arg0->vertices;
            sumX = 0;
            sumZ = 0;
            vertex = base;
            for (i = 0; i < arg0->count; i++, vertex++) {
                if (group == vertex->group) {
                    sumX += vertex->x;
                    sumZ += vertex->z;
                }
            }
            if (sumX != 0 || sumZ != 0) {
                vertex = base;
                angle = (s32)(func_150484A0(sumX, sumZ) * scale) & 0xFF;
                if (group < angle) {
                    inverse = -angle;
                    cosine = func_15048A40(inverse);
                    sine = func_150489B0(inverse);
                    for (i = 0; i < arg0->count; i++, vertex++) {
                        if (group == vertex->group) {
                            z = vertex->z;
                            x = vertex->x;
                            vertex->group = (((group - 1) & 3) << 8) | angle;
                            vertex->x = z * cosine + x * sine;
                            vertex->z = z * sine - x * cosine;
                        }
                    }
                }
            }
        } while (--group != 0);
    }
}
