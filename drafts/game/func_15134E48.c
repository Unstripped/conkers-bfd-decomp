// func_15134E48 (src/game/effects/blood.c): stage 3: full=72 text=72 reloc=0 shape=73 (was 190); D5D: an in-loop copy 'step = inv;' (permuter hint, FAKE) fixes FP colouring to the target's (products f24-f30 + f2/f12 spilled at jalr, inv f14 spilled to its home, dx/dy f16/f18, dec memory 0xE0), instruction count now 316=316. Remaining: frame 0x118 vs 0x128 (+4 words) and uopt temp-slot order (target: 9 unknown words below matrix 0xAC, then f2/f12 product spills 0x84/0x80, then &arg0->pos/&arg0->vel spills 0x7C/0x78, 3 words, ugen dz spill 0x68; mine: step 0x98, v0/v1 spills 0x94/0x90, 5 words, f2/f12 0x78/0x74, 2 words, dz 0x68), the integer ring phase in the entry blocks (t5/t3 vs t4/t1), and &pos/&vel (s2/s3) set in block 18 in the target (as1 hoist from the then-block start). Tried: dec placement after the call/before the loop, named step products, Vec3f* pointer locals, goto loop, decrement in the while condition, compare order, while(1)/break (all worse or equal); 2x600 s permuter (best hints only add pad locals).
void func_15135424(s32, s32, s32, s32, s32);
extern s32 (*D_80089B1C[])(void *);
extern f32 (*D_80089B5C[])(void *);
extern void (*D_80089B38[])(void *, void *, void *, void *, f32, void *);
extern s32 (*D_80089B6C[])(void *);
extern f32 frameDeltaInverse;

typedef struct T2BEmitter {
    u8 pad0[0x10];
    s32 flags;
    u8 pad14[4];
    u8 type;
    u8 pad19[3];
    u8 *owner;
    u8 bone;
    u8 pad21[3];
    Vec3f offsetA;
    Vec3f offsetB;
    u8 flags2;
    u8 pad3D;
    s16 reload;
    s16 threshold;
    s16 life;
    u16 pad44;
    s8 cb46;
    s8 cb47;
    s8 cb48;
    u8 pad49[3];
    f32 rate;
    u8 pad50;
    s8 cb51;
    u8 pad52[2];
    s16 timer;
    u8 pad56[2];
    Vec3f pos;
    Vec3f vel;
    f32 count;
    f32 field74;
    f32 frac;
} T2BEmitter;

void func_15134E48(T2BEmitter *arg0) {
    u8 *owner;
    u8 done;
    u8 *bones;
    Vec3f A;
    Vec3f B;
    Vec3f vA;
    Vec3f vB;
    f32 inv;
    f32 fs;
    f32 dec;
    Vec3f pos;
    Vec3f vel;
    f32 dz;
    f32 dy;
    f32 dx;
    f32 ez;
    f32 ey;
    f32 ex;
    u8 *matrix;
    f32 step;

    done = 0;
    owner = arg0->owner;
    if ((*(s32 *)owner == 0) || (arg0->type != owner[0x3B])) {
        done = 1;
    }
    if (arg0->flags & 1) {
        if (done == 0) {
            bones = *(u8 **)(owner + 0x1D4);
            if ((bones != 0) && ((owner[0x74] & 0xF) != 0xF)) {
                arg0->timer -= frameTicks;
                matrix = bones + (arg0->bone << 6);
                if (arg0->timer < -arg0->threshold) {
                    arg0->timer = arg0->reload;
                    func_15135424((s32)matrix, (s32)&arg0->offsetA, (s32)&arg0->offsetB, (s32)&arg0->pos, (s32)&arg0->vel);
                    if ((arg0->cb46 != -1) && (D_80089B1C[arg0->cb46](arg0) == 0)) {
                        done = 1;
                        arg0->timer = -1;
                    }
                }
                if (arg0->timer > 0) {
                    if (arg0->cb48 != -1) {
                        arg0->field74 = D_80089B5C[arg0->cb48](arg0);
                    }
                    arg0->count += arg0->rate * frameDelta;
                    if (arg0->count > 1.0f) {
                        inv = 1.0f / arg0->count;
                        fs = arg0->frac + frameDelta;
                        dec = fs * inv;
                        pos = arg0->pos;
                        vel = arg0->vel;
                        func_15135424((s32)matrix, (s32)&arg0->offsetA, (s32)&arg0->offsetB, (s32)&A, (s32)&B);
                        dx = A.x - arg0->pos.x;
                        dy = A.y - arg0->pos.y;
                        dz = A.z - arg0->pos.z;
                        ex = B.x - arg0->vel.x;
                        ey = B.y - arg0->vel.y;
                        ez = B.z - arg0->vel.z;
                        vA.x = dx * frameDeltaInverse;
                        vA.y = dy * frameDeltaInverse;
                        vA.z = dz * frameDeltaInverse;
                        vB.x = ex * frameDeltaInverse;
                        vB.y = ey * frameDeltaInverse;
                        vB.z = ez * frameDeltaInverse;
                        do {
                            if (arg0->cb47 != -1) {
                                D_80089B38[arg0->cb47](&pos, &vel, &vA, &vB, fs, arg0);
                            }
                            step = inv; // FAKE: an in-loop copy of inv lowers inv/dec colouring priority below the hoisted products (target: products f24-f30/f2/f12, inv f14, dec in memory)
                            pos.x += dx * step;
                            pos.y += dy * step;
                            pos.z += dz * step;
                            vel.x += ex * step;
                            vel.y += ey * step;
                            vel.z += ez * step;
                            fs -= dec;
                            arg0->count -= 1.0f;
                        } while (arg0->count > 1.0f);
                        arg0->pos = pos;
                        arg0->vel = vel;
                        arg0->frac = fs;
                    }
                }
            }
        }
        if ((arg0->cb51 != -1) && (D_80089B6C[arg0->cb51](arg0) == 0)) {
            done = 1;
        }
        if (arg0->flags2 & 2) {
            arg0->life -= frameTicks;
            if (arg0->life < 0) {
                done = 1;
            }
        }
    }
    if (done != 0) {
        effectNodeDestroy(arg0);
    }
}
