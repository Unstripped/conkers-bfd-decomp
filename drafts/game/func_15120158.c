// func_15120158 (src/game/game_14D110.c): stage 3: full=298 text=317 reloc=0 shape=68 (scored on the goto form; this saved form: 1228 vs 1230 insns, objdump difflines 799 -> see qm); frame 0xB0 and s0/ra match; mode dispatch is an if/else-if chain on f73C; mode 1's f4D==0 arm sets f198/f73C and the past/spring code sits under a second if (s->f4D != 0) (no goto; better than goto and switch); the empty fabsf(angleDelta) < D_800A33A0 if keeps its branch with a dead past = 1; f3D4->f198 typed u8 restores the target's separate li 1; s = a + 0x740 is sunk into arms unless kept a variable (copy-then-modify s = a; s = s + 0x740 gives the single addiu t0 but spills t0 to its home 0x60, target spills to temp 0x54 and the && temp to 0x60); free = !a->f3E8 before the f4D test reproduces the hoisted lbu/sltiu; remaining: draft PREs the tail's a->f37C load into predecessor delay slots (target nops, tail loads D_800A33FC first); 3.91f/4.3f/10.0f/5.0f/9.0f are lui-immediate literals, D_800A338C..D_800A3404 externs
#include "types.h"
#include "game_functions.h"

/* D11J first pass. File-local struct changes vs base: R4C14D110Link0/Link4/State/Actor gained named fields (same layout); new D11JCameraOwner, D11JPad. */
typedef struct D11JCameraOwner {
    u8 pad0[0x1A2];
    u16 f1A2;
} D11JCameraOwner;

typedef struct R4C14D110Link0 {
    u8 pad0[0x40];
    f32 f40;
    u8 pad44[0x36];
    u16 f7A;
    u8 pad7C[0x104];
    f32 f180;
    u8 pad184[0x198];
    D11JCameraOwner *f31C;
} R4C14D110Link0;

typedef struct R4C14D110Link4 {
    u8 pad0[0x12];
    s16 f12;
    u8 pad14[0x11C];
    Vec3f f130;
    Vec3f f13C;
    Vec3f f148;
    u8 pad154[0x18];
    f32 f16C;
    f32 f170;
    u8 pad174[0x24];
    u8 f198;
} R4C14D110Link4;

typedef struct R4C14D110State {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    f32 f24;
    f32 f28;
    f32 f2C;
    f32 f30;
    f32 f34;
    f32 f38;
    f32 f3C;
    f32 f40;
    f32 f44;
    f32 f48;
    u8 f4C;
    u8 f4D;
    s8 f4E;
    u8 pad4F[0x1];
    f32 f50;
    f32 f54;
    f32 f58;
    f32 f5C;
    f32 f60;
    s32 f64;
} R4C14D110State;

typedef struct D11JPad {
    u16 buttons;
    s8 stickX;
    s8 stickY;
} D11JPad;

typedef struct R4C14D110Actor {
    u8 pad0[0x34];
    s32 f34;
    u8 pad38[0x4C];
    s32 f84;
    u8 pad88[0xAC];
    s32 f134;
    u8 pad138[0x4];
    s32 f13C;
    u8 pad140[0x4C];
    f32 f18C;
    f32 f190;
    f32 f194;
    f32 f198;
    u8 pad19C[0xA0];
    u8 f23C;
    u8 f23D;
    u8 f23E;
    u8 pad23F[0x7D];
    f32 f2BC;
    f32 f2C0;
    f32 f2C4;
    u8 pad2C8[0x30];
    f32 f2F8;
    f32 f2FC;
    f32 f300;
    f32 f304;
    f32 f308;
    f32 f30C;
    u8 pad310[0x34];
    f32 f344;
    f32 f348;
    u8 pad34C[0x8];
    f32 f354;
    u8 pad358[0x4];
    f32 f35C;
    f32 f360;
    u8 pad364[0x8];
    D11JPad *f36C;
    f32 f370;
    f32 f374;
    u8 pad378[0x4];
    f32 f37C;
    u8 pad380[0x1C];
    f32 f39C;
    u8 pad3A0[0x30];
    R4C14D110Link0 * f3D0;
    R4C14D110Link4 * f3D4;
    u8 pad3D8[0x10];
    u8 f3E8;
    u8 pad3E9[0x207];
    s32 f5F0;
    u8 pad5F4[0xC];
    u8 f600;
    u8 pad601[0x3];
    f32 f604;
    u8 pad608[0x134];
    s16 f73C;
    u8 pad73E[0x32];
    f32 f770;
    u8 pad774[0x40];
    f32 f7B4;
    u8 pad7B8[0x18];
    f32 f7D0;
    f32 f7D4;
    u8 pad7D8[0x72];
    s16 f84A;
    u8 f84C;
    u8 pad84D[0x67];
    f32 f8B4;
    u8 pad8B8[0x74];
    u8 f92C;
} R4C14D110Actor;

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
void sightCreateForCameraMode(u8 *, s32);
void func_151216F8(void *);
void wrapDegreesInPlace(f32 *);
extern u8 dialogueMessageId;

extern s32 frameTicks;
extern u8 multiplayerActive;
extern f32 D_800A338C;
extern f32 D_800A3390;
extern f32 D_800A3394;
extern f32 D_800A3398;
extern f32 D_800A339C;
extern f32 D_800A33A0;
extern f32 D_800A33A4;
extern f32 D_800A33A8;
extern f32 D_800A33AC;
extern f32 D_800A33B0;
extern f32 D_800A33B4;
extern f32 D_800A33B8;
extern f32 D_800A33BC;
extern f32 D_800A33C0;
extern f32 D_800A33C4;
extern f32 D_800A33C8;
extern f32 D_800A33CC;
extern f32 D_800A33D0;
extern f32 D_800A33D4;
extern f32 D_800A33D8;
extern f32 D_800A33DC;
extern f32 D_800A33E0;
extern f32 D_800A33E4;
extern f32 D_800A33E8;
extern f32 D_800A33EC;
extern f32 D_800A33F0;
extern f32 D_800A33F4;
extern f32 D_800A33F8;
extern f32 D_800A33FC;
extern f32 D_800A3400;
extern f32 D_800A3404;
f32 fabsf(f32);
#pragma intrinsic(fabsf)
f32 func_15047D60(f32);
f32 func_15047C00(f32);
f32 angleDeltaDegrees(f32, f32);
void func_1510E7A4(s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, u16, s32, f32, f32);
void func_1506160C(u8 *, u8, u8, u8, u8);
void sightDestroyForCamera(void *);
void springApproach(f32 *, f32, f32 *, f32, f32, f32);
void springApproachAngle(f32 *, f32, f32 *, f32, f32, f32);
void vec3UnitDirection(void *, void *, void *);
void func_151218C4(void *);
void func_15123A54(u8 *);
void func_1512E140(void *);
void cameraUpdateOrientation(void *);

void func_15120158(R4C14D110Actor *a) {
    s32 unused;
    f32 ground;
    f32 radius;
    s32 kind;
    s32 special;
    f32 sine;
    s32 depth;
    s32 past;
    f32 lift;
    f32 forward;
    s32 free;
    f32 scale;
    f32 adjust;
    s32 dir;
    D11JPad *pad;
    f32 sideZ;
    f32 delta;
    f32 sideX;
    f32 distance;
    R4C14D110State *s;

    s = (R4C14D110State *)a;
    kind = a->f23E;
    special = dialogueMessageId == 0x42 && kind == 0x1A;
    func_1510E7A4(0, 0, (s32)&ground, (s32)&a->f360, 0, 0, a->f2F8, a->f2FC, a->f300, a->f2FC, 0, 0, D_800A338C,
                  a->f2FC);
    a->f3D4->f198 = a->f73C;
    a->f370 = sqrtf((a->f2F8 - a->f2BC) * (a->f2F8 - a->f2BC) + (a->f300 - a->f2C4) * (a->f300 - a->f2C4));
    if (a->f23C != 0) {
        a->f770 = ground;
    }
    s = (R4C14D110State *)((u8 *)s + 0x740);
    if (kind != 0x2A && a->f73C != 3) {
        if (kind == 0xD) {
            a->f190 = 100.0f;
        } else if (kind == 3) {
            s->f38 = 15.0f;
            a->f198 = 0.0f;
            s->f44 = 350.0f;
            if (a->f600 != 0) {
                s->f3C *= a->f604 * D_800A3390;
                s->f3C = (s->f3C < 0.0f) ? 0.0f : s->f3C;
            }
        } else if (special) {
            a->f190 = 18.0f;
            a->f198 = 60.0f;
            s->f44 = 250.0f;
            s->f34 = a->f3D0->f40;
        } else if (kind == 0x1A) {
            a->f190 = 35.0f;
            a->f198 = 100.0f;
            s->f44 = 250.0f;
        } else {
            a->f190 = 20.0f;
            a->f198 = 0.0f;
            func_151216F8(a);
        }
    }
    a->f354 = a->f2C0;
    a->f35C = a->f2C0;
    func_1506160C((u8 *)a->f3D0, 2, 0xFF, 0x20, a->f23D);
    radius = s->f44;
    if (a->f73C == 1) {
        if (a->f84A != 0) {
            a->f84A -= frameTicks;
            if (a->f84A <= 0) {
                a->f3D4->f198 = 1;
                a->f73C = 2;
                s->f34 = a->f37C;
                return;
            }
        }
        a->f134 = 1;
        depth = func_15047C00(s->f3C * D_800A3394) * radius;
        sine = func_15047D60(s->f3C * D_800A3398);
        a->f374 = depth;
        a->f348 = (s32)(sine * radius);
        if (a->f23C != 0) {
            if (special) {
                s->f34 = a->f3D0->f40;
            } else {
                s->f34 = a->f3D0->f40 - 180.0f;
            }
            a->f37C = s->f34;
            a->f39C = a->f37C * D_800A339C;
            a->f194 = a->f198;
            a->f18C = a->f190;
        }
        if (s->f4D != 0) {
            if (fabsf(angleDeltaDegrees(a->f37C, s->f34)) < D_800A33A0) {
                past = 1;
            }
        } else {
            a->f3D4->f198 = 1;
            a->f73C = 2;
        }
        if (s->f4D != 0) {
        if (s->f4E == -1) {
                past = a->f370 < s->f48;
            } else {
                past = s->f48 < a->f370;
            }
            if (past || s->f4C != 0) {
                if (a->f600 != 0) {
                    springApproachAngle(&a->f37C, s->f34, &s->f18, 10.0f, 18.0f, a->f7B4);
                } else {
                    springApproachAngle(&a->f37C, s->f34, &s->f18, 5.0f, 9.0f, a->f7B4);
                }
                springApproach(&a->f194, a->f198, &a->f7D0, 5.0f, 9.0f, a->f7B4);
                springApproach(&a->f18C, a->f190, &a->f7D4, 5.0f, 9.0f, a->f7B4);
                a->f39C = a->f37C * D_800A33A4;
            }
        }
    } else if (a->f73C == 2) {
        if (kind != 0) {
            scale = D_800A33A8;
        } else {
            scale = D_800A33AC;
        }
        if (a->f23C != 0) {
            if (special) {
                s->f34 = a->f3D0->f40;
            } else {
                s->f34 = a->f3D0->f40 - 180.0f;
            }
            a->f37C = s->f34;
            a->f39C = a->f37C * D_800A33B0;
            a->f194 = a->f198;
            a->f18C = a->f190;
        }
        if (kind == 9 || kind == 0x38 || kind == 0x39 || kind == 0x37 || kind == 0x3B || kind == 0x15 || kind == 0x26 ||
            kind == 0x3A) {
            if (a->f84C == 0) {
                sightCreateForCameraMode((u8 *)a, kind);
                a->f84C = 1;
            }
        } else if (a->f84C != 0) {
            sightDestroyForCamera(a);
            a->f84C = 0;
        }
        if (kind != 0xD) {
            free = !a->f3E8;
            if (s->f4D == 0) {
                if (!free) {
                    s->f64 = 0;
                } else {
                    if (s->f64 == 0) {
                        s->f64 |= (a->f36C->stickX > 0) ? 1 : ((a->f36C->stickX < 0) ? 2 : 0);
                    }
                    *(Vec3f *)&a->f2F8 = *(Vec3f *)&a->f304;
                    if (s->f64 & 1) {
                        pad = a->f36C;
                        pad->stickX = (pad->stickX > 0) ? 0 : pad->stickX;
                    } else if (s->f64 & 2) {
                        pad = a->f36C;
                        pad->stickX = (pad->stickX < 0) ? 0 : pad->stickX;
                    }
                }
            }
            if (kind == 9 || kind == 0x38 || kind == 0x39 || kind == 0x37 || kind == 0x3B || kind == 0x15 ||
                kind == 0x26 || kind == 0x3A) {
                s->f34 = (f32)(a->f3D0->f7A - a->f3D4->f12 + 0xC000) * 0.005493164f;
            } else if (special) {
                s->f34 = a->f3D0->f40;
            } else if (kind != 0xF) {
                if (a->f5F0 & 2) {
                    s->f34 = ((f32)a->f3D0->f7A - a->f3D4->f12 * D_800A33B4 + 49152.0f) * 0.005493164f;
                } else {
                    if (kind == 0x34) {
                        s->f34 -= a->f36C->stickX * scale * frameTicks;
                    }
                    s->f34 -= a->f36C->stickX * scale * frameTicks;
                }
            }
            if (kind != 3 && kind != 0x1A && !special && kind != 0xF) {
                s->f38 += a->f36C->stickY * scale * frameTicks;
            }
            if (kind == 0x38) {
                if (a->f36C->buttons & 0x2000) {
                    adjust = a->f8B4 - (a->f3D0->f31C->f1A2 >> 8) * D_800A33B8;
                } else {
                    adjust = 0.0f;
                }
                s->f38 += adjust;
                a->f8B4 = (a->f3D0->f31C->f1A2 >> 8) * D_800A33BC;
            }
            wrapDegreesInPlace(&s->f34);
            if (kind == 0x34) {
                s->f38 = (s->f38 < -5.0f) ? -5.0f : ((s->f38 > 15.0f) ? 15.0f : s->f38);
            } else if (kind == 0x12) {
                s->f38 = (s->f38 < -40.0f) ? -40.0f : ((s->f38 > 15.0f) ? 15.0f : s->f38);
            } else if (kind == 2 || kind == 0xA || kind == 0x13) {
                s->f38 = (s->f38 < -37.0f) ? -37.0f : ((s->f38 > 30.0f) ? 30.0f : s->f38);
            } else {
                s->f38 = (s->f38 < -45.0f) ? -45.0f : ((s->f38 > 80.0f) ? 80.0f : s->f38);
            }
            if (!multiplayerActive && (kind == 9 || kind == 0x38 || kind == 0x39 || kind == 0x37 || kind == 0x3B ||
                                       kind == 0x15 || kind == 0x26 || kind == 0x3A)) {
                s->f38 = (s->f38 < -20.0f) ? -20.0f : s->f38;
            }
            if (a->f23C != 0) {
                a->f37C = s->f34;
                s->f3C = s->f38;
                a->f194 = a->f198;
                a->f18C = a->f190;
            } else if (kind != 0 || special) {
                springApproachAngle(&a->f37C, s->f34, &s->f18, 3.91f, D_800A33C0, a->f7B4);
                springApproachAngle(&s->f3C, s->f38, &s->f1C, 3.91f, D_800A33C4, a->f7B4);
                springApproach(&a->f194, a->f198, &a->f7D0, 3.91f, D_800A33C8, a->f7B4);
                springApproach(&a->f18C, a->f190, &a->f7D4, 3.91f, D_800A33CC, a->f7B4);
            } else {
                springApproachAngle(&a->f37C, s->f34, &s->f18, 4.3f, D_800A33D0, a->f7B4);
                springApproachAngle(&s->f3C, s->f38, &s->f1C, 4.3f, D_800A33D4, a->f7B4);
            }
        }
        a->f3D4->f16C = a->f37C;
        a->f3D4->f170 = s->f3C;
        a->f3D4->f148 = *(Vec3f *)&a->f2BC;
        a->f3D4->f13C = *(Vec3f *)&a->f2F8;
        while (a->f3D4->f170 > 180.0f) {
            a->f3D4->f170 -= 360.0f;
        }
        while (a->f3D4->f170 < -180.0f) {
            a->f3D4->f170 += 360.0f;
        }
        forward = func_15047C00(s->f3C * D_800A33D8) * radius;
        lift = func_15047D60(s->f3C * D_800A33DC);
        a->f374 = forward;
        a->f348 = lift * radius;
        s->f0 = func_15047D60(a->f37C * D_800A33E0 + D_800A33E4) * radius + a->f2BC;
        s->f4 = func_15047D60(s->f3C * D_800A33E8 + D_800A33EC) * radius + a->f2C0;
        s->f8 = func_15047C00(a->f37C * D_800A33F0 + D_800A33F4) * radius + a->f2C4;
        if (s->f3C >= 180.0f) {
            s->f40 = s->f3C - 360.0f;
        } else {
            s->f40 = s->f3C;
        }
        func_151218C4(a);
    } else if (a->f73C == 3) {
        delta = fabsf(angleDeltaDegrees(a->f37C, s->f20));
        a->f134 = a->f13C;
        if (a->f84A != 0) {
            a->f84A -= frameTicks;
            if (a->f84A <= 0) {
                a->f3D4->f198 = 0;
                a->f73C = 0;
                return;
            }
        }
        if ((a->f84 & 0x200000) || a->f23E == 9 || a->f23E == 0x38 || a->f23E == 0x39 || a->f23E == 0x37 ||
            a->f23E == 0x3B || a->f23E == 0x15 || a->f23E == 0x26 || a->f23E == 0x3A) {
            s->f4D = 0;
        }
        if (s->f4D == 0 || delta < 45.0f) {
            a->f374 = s->f24;
            a->f348 = s->f28;
            if ((a->f5F0 & 0x40) || a->f360 != 0.0f) {
                a->f35C = s->f30;
                a->f354 = s->f30;
            } else {
                a->f35C = a->f3D0->f180;
                a->f354 = a->f3D0->f180;
            }
        }
        if (s->f4D == 0 || delta < D_800A33F8) {
            a->f3D4->f198 = 0;
            a->f73C = 0;
        } else {
            springApproachAngle(&a->f37C, s->f20, &s->f18, 5.0f, 9.0f, a->f7B4);
        }
    }
    a->f39C = a->f37C * D_800A33FC;
    if ((kind == 2 || kind == 0x13 || kind == 0x12 || kind == 0xA || kind == 0x34) && kind != 0xD) {
        if (a->f5F0 & 2) {
            distance = s->f34 * -3.0f;
        } else {
            distance = -35.0f;
        }
        sideX = func_15047D60(a->f39C - D_800A3400) * distance;
        sideZ = func_15047C00(a->f39C - D_800A3404) * distance;
        if (a->f23C != 0) {
            s->fC = sideX;
            s->f14 = sideZ;
            s->f5C = 0.0f;
        } else {
            springApproach(&s->fC, sideX, &s->f5C, 4.0f, 9.0f, a->f7B4);
            springApproach(&s->f14, sideZ, &s->f60, 4.0f, 9.0f, a->f7B4);
        }
    } else {
        springApproach(&s->fC, 0.0f, &s->f5C, 4.0f, 9.0f, a->f7B4);
        springApproach(&s->f14, 0.0f, &s->f60, 4.0f, 9.0f, a->f7B4);
    }
    a->f3D4->f148.x += s->fC;
    a->f3D4->f148.z += s->f14;
    a->f3D4->f13C.x += s->fC;
    a->f3D4->f13C.z += s->f14;
    vec3UnitDirection(&a->f3D4->f13C, &a->f3D4->f148, &a->f3D4->f130);
    func_15123A54((u8 *)a);
    func_1512E140(a);
    cameraUpdateOrientation(a);
}
