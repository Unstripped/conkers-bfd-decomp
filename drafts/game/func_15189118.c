// func_15189118 (src/game/game_1B5CC0.c): stage 3 (D2A3): full=112 text=112 reloc=0 shape=78 (227 vs 294 insns). NEW: cx..nz sum order is lx + (hx << 16) (target addu lx,hx<<16): 187 -> 112. Peeled last-iteration copy (addiu k,1; beq k,n,TAIL) appears only for some statement orders of the 6 loop loads (always when the LAST of the 6 is an x load; never for natural cx,cy,cz,nx,ny,nz order): order search over 720 perms in .scratch/D2A3/so_all.jsonl, best peeled 101/294 insns with order cx,ny,cz,cy,nx,nz (not natural). Peeled variants keep head/IV regs but dist-block FP colours differ (cx..nz f18/f20/f22 vs target f2/f12/f14, nx.. f2 vs f16): loop uses same vars as dist block so priorities change; target loop uses separate values (cur values fs4/fs3/fs0, next ft5/ft4/fa1). Not UNROLLING message (never printed); cur[k] indexing, countdown loop and no/2 zero stores also peel. Next: find loop spelling with separate loop vars that peels in cx.. natural order (tried px..qz separate vars: peel only in odd orders). || D8AU (2026-12-02): rescored unchanged at full=112 text=112 (227 vs 294 insns, no peel). Tried separate loop-only f32 locals ax..bz declared before dx with body load orders: natural 120, ax,by,az,ay,bx,bz 114 (no peel), ay,az,by,bz,ax,bx / ay,az,ax,by,bz,bx / by,bz,bx,ay,az,ax peel (298 lines vs 294) but 218-219 (load order and FP colours off). Not tried: permuter from a peeled order; dx/dy/dz reuse as the loop's cur values (target loop cx=f28 cy=f26 cz=f20 = dist-block dz/dy/nz registers)
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

typedef struct D8AUTrailOwner {
    u8 pad0[4];
    u8 type;
    u8 pad5[0x1CF];
    u8 *matrices;
} D8AUTrailOwner;
typedef struct D8AUTrailNode {
    u8 pad0;
    u8 count;
    u8 filled;
    u8 pad3;
    u8 maxDist;
    u8 pad5[3];
    u8 *buffer;
    struct D8AUTrailNode *next;
    D8AUTrailOwner *owner;
} D8AUTrailNode;
typedef struct D8AUTrailPoint {
    u8 pad0[0x18];
    s16 hx;
    s16 hy;
    s16 hz;
    u8 pad1E[0x1A];
    s16 lx;
    s16 ly;
    s16 lz;
    u8 pad3E[2];
} D8AUTrailPoint;

void func_15189118(s32 arg0) {
    D8AUTrailNode *node;
    D8AUTrailPoint *cur;
    D8AUTrailPoint *next;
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

    node = ((D8AUTrailNode **)&D_800DF7C8)[arg0];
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
            cur = (D8AUTrailPoint *)(node->buffer + (off << 6));
            if (i + 1 == node->filled) {
                matrices = node->owner->matrices;
                if (matrices == 0) {
                    node->filled = 0;
                    break;
                }
                next = (D8AUTrailPoint *)matrices;
            } else {
                next = (D8AUTrailPoint *)(node->buffer + (((i + 1) * n + base) << 6));
            }
            cx = (f32)(cur->lx + (cur->hx << 16)) * 1.52587890625e-05f;
            cy = (f32)(cur->ly + (cur->hy << 16)) * 1.52587890625e-05f;
            cz = (f32)(cur->lz + (cur->hz << 16)) * 1.52587890625e-05f;
            nx = (f32)(next->lx + (next->hx << 16)) * 1.52587890625e-05f;
            ny = (f32)(next->ly + (next->hy << 16)) * 1.52587890625e-05f;
            nz = (f32)(next->lz + (next->hz << 16)) * 1.52587890625e-05f;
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
                    cx = (f32)(cur->lx + (cur->hx << 16)) * 1.52587890625e-05f;
                    cy = (f32)(cur->ly + (cur->hy << 16)) * 1.52587890625e-05f;
                    cz = (f32)(cur->lz + (cur->hz << 16)) * 1.52587890625e-05f;
                    nx = (f32)(next->lx + (next->hx << 16)) * 1.52587890625e-05f;
                    ny = (f32)(next->ly + (next->hy << 16)) * 1.52587890625e-05f;
                    nz = (f32)(next->lz + (next->hz << 16)) * 1.52587890625e-05f;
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
