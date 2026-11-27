// func_15189118 (src/game/game_1B5CC0.c): stage 3: full=187 text=187 reloc=0 shape=79 (227 vs 294 insns): head, IV t0/t1/t2, base, matrices var and k-loop body are register-exact but IDO does not unroll+peel the k-loop; function-scope f32 cx..nz needed (block scope .bgnb blocks unrolling); unroll flips only with variants that shift outer regs (hoisted buffer var, separate p/q pointers, cur[k] indexing, no zero stores)
extern void *D_800DF7C8;
extern u8 drawBufferIndex;
s32 func_1502DB20(s32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

typedef struct T2ATrailOwner {
    u8 pad0[4];
    u8 type;
    u8 pad5[0x1CF];
    u8 *matrices;
} T2ATrailOwner;
typedef struct T2ATrailNode {
    u8 pad0;
    u8 count;
    u8 filled;
    u8 pad3;
    u8 maxDist;
    u8 pad5[3];
    u8 *buffer;
    struct T2ATrailNode *next;
    T2ATrailOwner *owner;
} T2ATrailNode;
typedef struct T2ATrailPoint {
    u8 pad0[0x18];
    s16 hx;
    s16 hy;
    s16 hz;
    u8 pad1E[0x1A];
    s16 lx;
    s16 ly;
    s16 lz;
    u8 pad3E[2];
} T2ATrailPoint;

void func_15189118(s32 arg0) {
    T2ATrailNode *node;
    T2ATrailPoint *cur;
    T2ATrailPoint *next;
    f32 maxDist;
    f32 dist;
    f32 ratio;
    f32 cx;
    f32 cy;
    f32 cz;
    f32 nx;
    f32 ny;
    f32 nz;
    f32 dx;
    f32 dy;
    f32 dz;
    s32 n;
    s32 count;
    s32 base;
    s32 i;
    s32 k;
    u8 *matrices;
    s32 off;

    node = ((T2ATrailNode **)&D_800DF7C8)[arg0];
    for (; node != 0; node = node->next) {
        if (node->maxDist == 0) {
            continue;
        }
        count = node->count;
        n = func_1502DB20(node->owner->type);
        base = drawBufferIndex * n * count;
        maxDist = (u32)node->maxDist;
        i = node->filled - 1;
        for (; i >= 0; i--) {
            off = i * n + base;
            cur = (T2ATrailPoint *)(node->buffer + (off << 6));
            if (i + 1 == node->filled) {
                matrices = node->owner->matrices;
                if (matrices == 0) {
                    node->filled = 0;
                    break;
                }
                next = (T2ATrailPoint *)matrices;
            } else {
                next = (T2ATrailPoint *)(node->buffer + (((i + 1) * n + base) << 6));
            }
            cx = (f32)((cur->hx << 16) + cur->lx) * 1.52587890625e-05f;
            cy = (f32)((cur->hy << 16) + cur->ly) * 1.52587890625e-05f;
            cz = (f32)((cur->hz << 16) + cur->lz) * 1.52587890625e-05f;
            nx = (f32)((next->hx << 16) + next->lx) * 1.52587890625e-05f;
            ny = (f32)((next->hy << 16) + next->ly) * 1.52587890625e-05f;
            nz = (f32)((next->hz << 16) + next->lz) * 1.52587890625e-05f;
            dx = cx - nx;
            dy = cy - ny;
            dz = cz - nz;
            dist = sqrtf(dx * dx + dy * dy + dz * dz);
            if (maxDist < dist) {
                if (dist == 0.0f) {
                    continue;
                }
                ratio = maxDist / dist;
                for (k = 0; k < n; k++) {
                    cx = (f32)((cur->hx << 16) + cur->lx) * 1.52587890625e-05f;
                    cy = (f32)((cur->hy << 16) + cur->ly) * 1.52587890625e-05f;
                    cz = (f32)((cur->hz << 16) + cur->lz) * 1.52587890625e-05f;
                    nx = (f32)((next->hx << 16) + next->lx) * 1.52587890625e-05f;
                    ny = (f32)((next->hy << 16) + next->ly) * 1.52587890625e-05f;
                    nz = (f32)((next->hz << 16) + next->lz) * 1.52587890625e-05f;
                    cur->lx = 0;
                    cur->ly = 0;
                    cur->lz = 0;
                    cur->hx = (cx - nx) * ratio + nx;
                    cur->hy = (cy - ny) * ratio + ny;
                    cur->hz = (cz - nz) * ratio + nz;
                    cur++;
                    next++;
                }
            }
        }
    }
}
