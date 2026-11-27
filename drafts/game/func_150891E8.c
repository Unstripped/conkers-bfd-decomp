// func_150891E8 (src/game/game_B4080.c): stage 3: full=205 text=203 reloc=2 shape=62; 340 vs 322 insns, frame 0x78 OK (17 declared words + packed u8 word: farNode@0x48 best@0x50 dB@0x5C, obj@0x3C, sp44@0x44), all non-loop text close. Remaining: (1) neighbour loop for(j<5): IDO unrolls 1+4 only when the loop body ucode is small (pointer local assigned in 'if (0xFF != link)' + u8 link; s32/u32 link or no-link inline node[9+j] gives 2x) but target has addr CSE'd into v1 in copies C-E (lw/sll/addu once before bnez, link in a0) and recomputed in A,B; mine recomputes in all copies and has move v1,a0 in A,B (uopt sinks the pointer local into both arms; live-out p makes all five CSE'd, not just C-E); (2) sp44 u8 flag gets a3 and 3 extra sb stores (target keeps it memory-only, lbu a3,0x44(sp) at the calls); (3) section 1 first/far web: target t1 copy spilled sw t1,0x30, mine v0/v1; (4) farNode web in s3 vs v1 + spill 0x48; (5) 1000.0f literal duplicated lui at (limit local const-propagated). Tried: link types, pointer vs inline index, <<4, ixa row cast, p before/in-if/in-cond, 4 explicit blocks, j=1..4 loop, junk-candidate count (cliff at +70 stmts), see .scratch/B40A/*.md
/* B40A draft (stage 3): B40AWalker = 0x84-byte rail walker (arg0), B40AActor = arg1 (x/y/z at 0x14.., object pointer at 0x318).
 * Needs in the file: extern u8 *D_800D2350; extern s16 D_80087290; extern s8 D_800D23A8;
 * f32 sqrtf(f32) with #pragma intrinsic(sqrtf). */
extern u16 D_8008FDBC;
extern f32 D_8009DA08;
typedef struct {
    s32 f0;
    s32 f4;
    u8 pad8[0xC];
    f32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    f32 f24;
    f32 f28;
    f32 f2C;
    f32 f30;
    f32 f34;
} B40AFx;

typedef struct {
    u8 pad0[0x30];
    s8 state;
    u8 pad31[0x19];
    u8 near;
    u8 far;
    B40AFx fx;
} B40AWalker;

typedef struct {
    u8 pad0[0x14];
    f32 x;
    f32 y;
    f32 z;
    u8 pad20[0x2F8];
    u8 *obj;
} B40AActor;

u8 func_1508907C(u8, u8, u8, u8);
void func_1512D560(void *, s32, s32);

void func_150891E8(void *arg0, void *arg1) {
    f32 dx;
    f32 dz;
    f32 d2;
    f32 dy;
    f32 dist;
    f32 limit;
    f32 dB;
    s32 i;
    s32 j;
    f32 best;
    u8 link;
    u8 *farNode;
    u8 prev;
    u8 cur;
    u8 nxt;
    u8 sp44;
    u8 *node;
    u8 *obj;
    B40AFx *fx;
    s32 near;
    s32 far;

    if (((B40AActor *)arg1)->obj != NULL) {
        if (D_8008FDBC & 0x40) {
            sp44 = 1;
        } else {
            sp44 = 0;
        }
        obj = ((B40AActor *)arg1)->obj;
        if (((B40AWalker *)arg0)->state == 2) {
            for (i = 0; i < D_80087290; i++) {
                node = D_800D2350 + i * 0x10;
                if (node[0xE] == 5 && node[0xF] == 2) {
                    ((B40AWalker *)arg0)->near = i;
                    ((B40AWalker *)arg0)->far = i;
                    for (j = 0; j < 5; j++) {
                        link = node[9 + j];
                        if (0xFF != link) {
                            farNode = D_800D2350 + link * 0x10;
                            if ((D_800D23A8 == 0 && farNode[0xF] == 3) ||
                                (D_800D23A8 != 0 && farNode[0xF] != 3)) {
                                ((B40AWalker *)arg0)->far = link;
                            }
                        }
                    }
                    i = D_80087290;
                }
            }
            cur = ((B40AWalker *)arg0)->far;
            best = D_8009DA08;
            prev = ((B40AWalker *)arg0)->near;
            far = cur;
            do {
                node = D_800D2350 + cur * 0x10;
                nxt = func_1508907C(cur, 0xFF, prev, sp44);
                prev = cur;
                cur = nxt;
                dx = ((B40AActor *)arg1)->x - (f32)*(s16 *)(node + 0);
                dz = ((B40AActor *)arg1)->z - (f32)*(s16 *)(node + 4);
                d2 = dx * dx + dz * dz;
                if (d2 < best) {
                    best = d2;
                    ((B40AWalker *)arg0)->near = prev;
                    ((B40AWalker *)arg0)->far = nxt;
                }
            } while (far != cur);
            func_1512D560(((B40AActor *)arg1)->obj, 5, 0);
            ((B40AWalker *)arg0)->state = 3;
        }
        far = ((B40AWalker *)arg0)->far;
        farNode = D_800D2350 + far * 0x10;
        near = ((B40AWalker *)arg0)->near;
        node = D_800D2350 + near * 0x10;
        dx = ((B40AActor *)arg1)->x - (f32)*(s16 *)(farNode + 0);
        dz = ((B40AActor *)arg1)->z - (f32)*(s16 *)(farNode + 4);
        dB = dx * dx + dz * dz;
        dx = ((B40AActor *)arg1)->x - (f32)*(s16 *)(node + 0);
        dz = ((B40AActor *)arg1)->z - (f32)*(s16 *)(node + 4);
        d2 = dx * dx + dz * dz;
        cur = far;
        prev = near;
        if (dB < d2) {
            ((B40AWalker *)arg0)->near = far;
            node = farNode;
            ((B40AWalker *)arg0)->far = func_1508907C(cur, 0xFF, prev, sp44);
            d2 = dB;
            dx = ((B40AActor *)arg1)->x - (f32)*(s16 *)(node + 0);
            dz = ((B40AActor *)arg1)->z - (f32)*(s16 *)(node + 4);
        }
        fx = &((B40AWalker *)arg0)->fx;
        dy = ((B40AActor *)arg1)->y - (f32)*(s16 *)(node + 2);
        dist = sqrtf(dy * dy + d2);
        dx = dx / dist;
        dy = dy / dist;
        dz = dz / dist;
        limit = 1000.0f;
        if (dist > limit) {
            dist = limit;
        }
        fx->f0 = 0;
        fx->f20 = ((B40AActor *)arg1)->x;
        fx->f24 = ((B40AActor *)arg1)->y;
        fx->f28 = ((B40AActor *)arg1)->z;
        fx->f14 = ((B40AActor *)arg1)->x - dx * dist;
        fx->f18 = ((B40AActor *)arg1)->y - dy * dist;
        fx->f4 = 0;
        fx->f30 = 30.0f;
        fx->f34 = 30.0f;
        fx->f2C = 0.0f;
        fx->f1C = ((B40AActor *)arg1)->z - dz * dist;
        func_1512D560(((B40AActor *)arg1)->obj, 7, (s32)fx);
        *(f32 *)(obj + 0x19C) = 30.0f;
        *(f32 *)(obj + 0x1A4) = 30.0f;
        *(f32 *)(obj + 0x1A0) = 30.0f;
        *(f32 *)(obj + 0x1A8) = 30.0f;
    }
}
