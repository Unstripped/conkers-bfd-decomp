// func_151700D8 (src/game/game_19A8B0.c): stage 3: full=111 text=109 reloc=2 shape=49 (frame 0x198 vs 0x190, 279 vs 278 lines). D8BV (base c1ad25a8), derived rules: (1) count priority: savings 140 = 2 arm stores x10 + guard/preheader uses x10 + inner latch x100 over a 9-block range (compute_save length 3) = 46.7 > the float->int invariants' 110/3 = 36.7; ONE more CFG node in count's range (no-code label in the inner loop, FAKE) gives length 4 = 35 and count stays in memory exactly like the target (lw t1 in bb9, t5=count-1); a dead use after the loop adds a use (+10 -> 37.5) and does not. (2) the invariants 731/836/143 * arg4 as s32 locals assigned before the inner loop (propagated, rebuilt chains) give the target's s6=731/s7=836/fp=143 and preheader order (731, 836, 143 first); assigned in the outer body after the j arms their spill-slot reservations fall below the i+1 PRE temp like the target (0x100-0xF8). (3) the target's a1 lw/sw of i at 0x18C in the inner loop's first block = i live (no-code use) inside that block (dead if (i) after pz reproduces it exactly; after the loop it does not). Remaining: 2 extra temp slots (ours reserve slots for color/count-1/step between the invariants and the vx bytes; target has only arg3 (0xF4, ahead of the bytes) and one slot after them: arg3's chain precedes the vx bytes and color/count-1 have none), next/color s0/s1 swap with the dead i use, ugen ring renames. Not tried: why color is not a hoisted PRE temp in the target (block-scoped color, &rgb[][0], byte-offset spellings all still hoist). D_800A6E84 = 731.0f literal (ROM 0x4436C000). Variants: .scratch/D8BV/v/
typedef struct D8BLVertex {
    f32 x, y, z;
} D8BLVertex;

typedef struct D8BLScales {
    f32 v[3];
} D8BLScales;

typedef struct D8BLColors {
    u8 rgb[3][3];
} D8BLColors;

extern D8BLVertex D_8008CBF4;
extern D8BLScales D_8008CC00;
extern D8BLColors D_8008CC0C;

void func_151700D8(D8BLVertex *arg0, f32 arg1, f32 arg2, u8 arg3, f32 arg4, s32 arg5, s32 arg6, s32 arg7, u8 arg8, s32 arg9) {
    s32 i;
    s32 j;
    s32 k;
    D8BLVertex *cur;
    D8BLVertex *next;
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
    s32 lifeMin;
    s32 lifeRange;
    s32 riseMin;
    s32 pad5;
    s32 pad6;
    s32 count;
    D8BLVertex unused;
    D8BLScales scales;
    D8BLColors colors;
    s32 pad7;
    s32 pad8;

    unused = D_8008CBF4;
    scales = D_8008CC00;
    colors = D_8008CC0C;
    spread = scales.v[arg5] * arg4;
    cur = arg0;
    for (i = 0; i < 4; i++) {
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
        lifeMin = 731.0f * arg4;
        lifeRange = 836.0f * arg4;
        riseMin = 143.0f * arg4;
        for (k = 0; k < count; k++) {
            t = k * (1.0f / (count - 1));
            px = (next->x - cur->x) * t + cur->x;
            py = (next->y - cur->y) * t + cur->y;
            pz = (next->z - cur->z) * t + cur->z;
            if (i) {} // FAKE: target keeps i live in the inner loop's first block (a1 reload/store at 0x18C)
            size = (randomU32() & 0x1F) + 0xF;
        lbl1:; // FAKE: no-code CFG node in the inner loop: count's live range reaches 10 blocks (priority 140/4=35 < invariants' 110/3=36.7), so count stays in memory like the target
            life = (randomU32() % lifeRange) + lifeMin;
            func_1516D4E8(px, py, pz, 0xD, 0, color[0], color[1], color[2], 0, 0, 0, 0, 2,
                          (vx >> 8) & 0xFF, vx & 0xFF, (vz >> 8) & 0xFF, vz & 0xFF, 0, 0, arg3 & 0xFF, 0, 0, 0,
                          life, life, size, (randomU32() % spread) + riseMin, 0, 0, arg8, arg9);
        }
        cur++;
    }
}
