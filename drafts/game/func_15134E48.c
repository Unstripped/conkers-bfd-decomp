// func_15134E48 (src/game/effects/blood.c): stage 3 (D4R re-check): full=190, frame 0x110 vs 0x128; named homes match target (owner..matrix). uopt_trace: dec (-72) wins f24 (adjsave 3.67 tied with the 6 hoisted products, lower bit) where target leaves dec in memory (0xE0 reload in loop) and gives products fs2-fs5 + f2/f12; target colours dx/dy (f16/f18) and leaves dz/ex/ey/ez in homes, inv in f14. Next: lower dec's priority / product order, then the 0x68/0x78-0x84 spill words | stage 3: full=190 text=190 reloc=0 shape=109; frame 0x110 vs 0x128, 305 vs 297 insns; named step locals sx..sc (6 fp, homes at 0x84/0x80 spills), pp/pq pointer locals (homes 0x7C/0x78), dx..ez named (B0-C4), 4 idx locals + matrix between ex and sb; see report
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
                            pos.x += dx * inv;
                            pos.y += dy * inv;
                            pos.z += dz * inv;
                            vel.x += ex * inv;
                            vel.y += ey * inv;
                            vel.z += ez * inv;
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
        func_1516972C(arg0);
    }
}
