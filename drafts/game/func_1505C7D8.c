// func_1505C7D8 (src/game/game_83300.c): stage 6: full=213 text=211 reloc=2 shape=67; frame 0x180 + 1024 insns + callee-saved sets identical; remaining diff = FP caller-saved permutation in A/B/C blocks (vy/scale/hx/D2/ty regs), int ring t5/t6 phase shift from loop end, pre-loop ent in s0 vs s2, then-arm addu s2,v0,v1, actors vs D_800CC5FC reloc. Needs decls at game_83300.c 477/1365 changed void->s32 return. Generator+search tooling in .scratch/G83_C7D8 (gen.py/fit.py/hill.py)
typedef struct G83C7D8Vec3 {
    f32 x;
    f32 y;
    f32 z;
} G83C7D8Vec3;

typedef struct G83C7D8Aux {
    u8 pad0[0x114];
    s16 f114;
} G83C7D8Aux;

typedef struct G83C7D8Actor {
    s32 state;
    u8 pad4[0x10];
    f32 x;
    f32 y;
    f32 z;
    u8 pad20[0x20];
    f32 angle;
    u8 pad44[0x36];
    u16 f7A;
    u8 pad7C[0x54];
    u8 fD0;
    u8 padD1;
    s16 fD2;
    s16 fD4;
    s16 fD6;
    s16 fD8;
    s16 fDA;
    u8 padDC[0x1C];
    s32 flags;
    u8 padFC[0xC];
    u8 f108;
    u8 pad109[0xB];
    f32 f114;
    u8 pad118[0xC];
    u8 f124;
    u8 f125;
    u8 pad126[0x17];
    u8 f13D;
    u8 pad13E[0xE];
    f32 f14C;
    f32 f150;
    u8 pad154[0x76];
    u8 f1CA;
    u8 pad1CB[0x4D];
    s32 f218;
    s16 f21C;
    u8 pad21E[0x14];
    u8 f232;
    u8 pad233[0x21];
    u8 f254;
    u8 pad255[0x9F];
    G83C7D8Vec3 *f2F4;
    u8 pad2F8[0x24];
    G83C7D8Aux *f31C;
} G83C7D8Actor;

typedef struct G83C7D8Entry {
    u8 pad0[9];
    u8 f9;
    u8 fA;
    u8 padB;
    s16 fC;
    s8 fE;
    u8 padF[0x15];
    u16 f24;
    u8 pad26[2];
} G83C7D8Entry;

extern f32 D_8009951C;
extern s32 D_800B2CD0;
extern f32 D_800CC2C0;
extern f32 D_800CC2C4;
extern f32 D_800CC2C8;
extern u8 D_800C35EA;
extern f32 D_800D1550;
s32 func_1505C1E4(s32 *, void *, void *, s32, s32, s32, s32);
void func_1507C3E0(void *, s16 *, s16 *, s16 *);
f32 func_1505D34C(f32, f32, f32, f32, f32 *);
f32 func_15143E64(void *);
s32 func_150AC9C0(f32, f32, f32, f32, f32, f32, void *, s16 *,
                   f32 *, f32 *, f32 *, f32 *, s32 *, void *, f32);
void func_1505A184(u16, f32, f32, f32 *, f32 *, f32 *);
f32 func_150AD780(f32);
f32 func_150AD78C(f32);

s32 func_1505C7D8(s32 *arg0, s32 arg1) {
    G83C7D8Actor *self;
    s32 limit;
    G83C7D8Entry *rec;
    G83C7D8Entry *ent;
    s32 idx;
    s32 i;
    f32 dzB;
    s32 hit;
    f32 px;
    f32 py;
    f32 pz;
    f32 reach;
    u16 yaw;
    f32 dx;
    f32 dz;
    f32 cur;
    f32 lim;
    f32 sn;
    f32 cs;
    f32 ang;
    f32 rx;
    f32 vy;
    f32 a;
    f32 b;
    f32 c;
    f32 bt;


    self = (G83C7D8Actor *)arg0;
    arg1 = (arg1 & 0x7F) + 1;
    hit = 0;
    if (self->f114 < 254.0f) {
        self->f114 = self->f114 - D_800D1550;
    }
    if (self->f114 < 0.0f) {
        self->fD0 = 0;
        return 0;
    }
    if (D_800C35EA == 1) {
        return 0;
    }
    idx = self->fD0 - 1;
    rec = func_1505C1A4(self);
    ent = rec + idx;
    if (rec[idx].f24 & 0x80) {
        ent = rec + idx;
        py = self->y;
    } else {
        cur = (u32)ent->fA;
        yaw = (ent->f9 << 8) + self->f7A;
        cur *= self->f14C / 0.125f;
        func_1505A184(yaw, cur, 0, &px, &pz, &py);
        px += self->x;
        py += self->y;
        pz += self->z;
        reach = (u8)ent->fE;
        reach = self->f14C * 4.0f * reach;
    }
    cur = ent->fC;
    py += cur * (self->f150 / 0.25f);
    if (self->flags & 0x100) {
        limit = 4;
    } else {
        limit = 0x1A;
    }
    for (i = 1; i < limit; i++) {
        G83C7D8Actor *other;

        other = (G83C7D8Actor *)((u8 *)&actors + (i - 1) * 0x32C);
        if (other->state == 0) {
            continue;
        }
        if (i == arg1) {
            continue;
        }
        if (other->f1CA == 0) {
            continue;
        }
        if (other->f125 != 0) {
            continue;
        }
        ent = rec + idx;
        if (i == self->f124 && !(ent->f24 & 0x1000)) {
            continue;
        }
        if (ent->f24 & 0x80) {
            f32 rot;
    f32 pa0;
    f32 pa1;
    f32 pa2;
    f32 pa3;
            cur = 2.0f;
            lim = 1.0f;
            dx = other->x - self->x;
            dz = other->z - self->z;
            if (other->fD8 != 0 || other->fDA != 0) {
                dx += func_1505D34C(other->angle, other->fDA, other->fD8, 1.0f, &rot);
                dz += rot;
            }
            ang = (self->angle - 90.0f) * D_8009951C;
            sn = func_150AD780(-ang);
            cs = func_150AD78C(-ang);
            rx = dx * sn + dz * cs;
            a = (f32)(ent->f9 * 5);
            a *= self->f14C;
            b = (f32)(ent->fA * 5);
            a += other->fD2;
            b *= self->f14C;
            b += other->fD2;
            dz = -dx * cs + dz * sn;
            dx = rx - (f32)(s16)(ent->fE * 5) * self->f14C;
            vy = py - (other->y + other->fD6);
            c = other->fD4;
            c += 25.0f;
            if (-c < vy && vy < c && -a < dx && dx < a && -b < dz && dz < b) {
                cur = 0.0f;
            }
        } else {
            f32 rot;
            f32 bd;
            f32 bc;


            dx = px - other->x;
            dzB = pz - other->z;
            if (other->fD8 != 0 || other->fDA != 0) {
                dx -= func_1505D34C(other->angle, other->fDA, other->fD8, 1.0f, &rot);
                dzB -= rot;
            }
            bc = other->fD2;
            vy = py - (other->y + other->fD6);
            bd = other->fD4;
            if (bd == 0.0f) {
                continue;
            }
            lim = (bc + reach) * (bc + reach);
            bt = bd / (reach + bd);
            vy = vy * ((bc / bd) * bt + (1.0f - bt));
            cur = dx * dx + vy * vy + dzB * dzB;
        }
        if (cur < lim) {
            G83C7D8Vec3 eye;
            f32 hitPos[3];
            G83C7D8Vec3 dir;
            f32 ty;

            f32 hitDist;
            s32 rayHit;
            f32 dist;
            f32 pd0;
            s16 bboxH;

            if ((ent->f24 & 0x2000) && i != self->f13D) {
                if (self->f2F4 != NULL) {
                    eye = *self->f2F4;
                } else {
                    func_1507C3E0(self, &bboxH, 0, 0);
                    eye.x = self->x;
                    eye.y = self->y + (bboxH >> 1);
                    eye.z = self->z;
                }
                ty = (other->f31C != NULL ? other->f31C->f114 * 0.5f : 20.0f) + other->y;
                dir.x = other->x - eye.x;
                dir.y = ty - eye.y;
                dir.z = other->z - eye.z;
                rayHit = func_150AC9C0(eye.x, eye.y, eye.z, dir.x, dir.y, dir.z, 0, 0, &hitPos[0], &hitPos[1], &hitPos[2], &hitDist, 0, 0, 0.0f);
                if (rayHit != 0) {
                    dist = func_15143E64(&dir);
                    if (hitDist < dist) {
                        continue;
                    }
                }
            }
            D_800CC2C0 = px;
            D_800CC2C4 = py;
            D_800CC2C8 = pz;
            hit = func_1505C1E4(arg0, other, rec, idx, i, hit, 0xF);
            idx = self->fD0 - 1;
        }
    }
    if (hit != 0) {
        ent = rec + idx;
        if (*(s32 *)((u8 *)&D_800B2CD0 + self->f108 * 0x32C) == 1) {
            if (self->f254 != 0) {
                self->f232 = self->f254;
                self->f218 = 0;
            }
        }
        if (!(ent->f24 & 4)) {
            self->f21C = 0;
        }
        if (!(ent->f24 & 0x800)) {
            self->fD0 = 0;
        }
    }
    return hit;
}
