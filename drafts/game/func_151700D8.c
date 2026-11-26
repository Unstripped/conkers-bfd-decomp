// func_151700D8 (src/game/game_19A8B0.c): stage 4: full=152 text=149 reloc=4 shape=85; frame 0x190 and callee-saved set now match (added pad7/pad8 after colors). Remaining (258 vs 266 insns): count colored s6 where target memory-homes it at 0x138 (sw in both arms, lw for blezl and per-iteration bnel), i in v0 where target keeps it in a1 with save/restore at 0x18C around the inner-loop calls, &colors.rgb[arg5] hoisted out of the outer loop where target recomputes it per outer iteration from reloaded arg5 (0x1A4). Moving color into the inner loop, for(k = 0...) and moving the count if/else did not change the score. No permuter run yet.
typedef struct S19A8B0Vertex {
    f32 x, y, z;
} S19A8B0Vertex;

typedef struct S19A8B0Scales {
    f32 v[3];
} S19A8B0Scales;

typedef struct S19A8B0Colors {
    u8 rgb[3][3];
} S19A8B0Colors;

extern S19A8B0Vertex D_8008CBF4;
extern S19A8B0Scales D_8008CC00;
extern S19A8B0Colors D_8008CC0C;
extern f32 D_800A6E84;

void func_151700D8(S19A8B0Vertex *arg0, f32 arg1, f32 arg2, u8 arg3, f32 arg4, s32 arg5, s32 arg6, s32 arg7, u8 arg8, s32 arg9) {
    s32 i;
    s32 j;
    s32 k;
    S19A8B0Vertex *cur;
    S19A8B0Vertex *next;
    u8 *color;
    s32 vx;
    s32 vz;
    f32 px;
    f32 py;
    f32 pz;
    s32 size;
    s32 life;
    f32 t;
    f32 pad;
    s32 spread;
    s32 pad2;
    s32 pad3;
    s32 pad4;
    s32 pad5;
    s32 pad6;
    s32 count;
    S19A8B0Vertex unused;
    S19A8B0Scales scales;
    S19A8B0Colors colors;
    s32 pad7;
    s32 pad8;

    unused = D_8008CBF4;
    scales = D_8008CC00;
    colors = D_8008CC0C;
    spread = scales.v[arg5] * arg4;
    cur = arg0;
    for (i = 0; i < 4; i++) {
        k = 0;
        if (i != 3) {
            j = i + 1;
        } else {
            j = 0;
        }
        if (i == 0 || i == 2) {
            count = arg6;
        } else {
            count = arg7;
        }
        next = &arg0[j];
        color = colors.rgb[arg5];
        vx = ((next->x + cur->x) * 0.5f - arg1) * 2.0f;
        vz = ((next->z + cur->z) * 0.5f - arg2) * 2.0f;
        for (; k < count; k++) {
            t = k * (1.0f / (count - 1));
            px = (next->x - cur->x) * t + cur->x;
            py = (next->y - cur->y) * t + cur->y;
            pz = (next->z - cur->z) * t + cur->z;
            size = (func_150ADA20() & 0x1F) + 0xF;
            life = (func_150ADA20() % (s32)(836.0f * arg4)) + (s32)(D_800A6E84 * arg4);
            func_1516D4E8(px, py, pz, 0xD, 0, color[0], color[1], color[2], 0, 0, 0, 0, 2,
                          (vx >> 8) & 0xFF, vx & 0xFF, (vz >> 8) & 0xFF, vz & 0xFF, 0, 0, arg3, 0, 0, 0,
                          life, life, size, (func_150ADA20() % spread) + (s32)(143.0f * arg4), 0, 0, arg8, arg9);
        }
        cur++;
    }
}
