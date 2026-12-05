#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_14D110.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 *
 * TODO: Implement these source-unit functions:
 * - func_1511FC60
 * - func_15120158
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct R4C14D110Link0 {
    u8 pad0[0x40];
    f32 f40;
    u8 pad44[0x36];
    u16 f7A;
} R4C14D110Link0;

typedef struct R4C14D110Link4 {
    u8 pad0[0x12];
    s16 f12;
    u8 pad14[0x158];
    f32 f16C;
} R4C14D110Link4;

typedef struct R4C14D110State {
    u8 pad0[0x20];
    f32 f20;
    f32 f24;
    f32 f28;
    f32 f2C;
    f32 f30;
    f32 f34;
    f32 f38;
    f32 f3C;
    u8 pad40[0x4];
    f32 f44;
    f32 f48;
    u8 f4C;
    u8 f4D;
    s8 f4E;
    u8 pad4F[0x1];
    f32 f50;
    f32 f54;
    f32 f58;
    u8 pad5C[0x8];
    s32 f64;
} R4C14D110State;

typedef struct R4C14D110Actor {
    u8 pad0[0x34];
    s32 f34;
    u8 pad38[0x4C];
    s32 f84;
    u8 pad88[0xAC];
    s32 f134;
    u8 pad138[0x54];
    f32 f18C;
    f32 f190;
    f32 f194;
    f32 f198;
    u8 pad19C[0xA0];
    u8 f23C;
    u8 pad23D[0x1];
    u8 f23E;
    u8 pad23F[0x7D];
    f32 f2BC;
    f32 f2C0;
    f32 f2C4;
    u8 pad2C8[0x30];
    f32 f2F8;
    u8 pad2FC[0x4];
    f32 f300;
    u8 pad304[0x40];
    f32 f344;
    f32 f348;
    u8 pad34C[0x8];
    f32 f354;
    u8 pad358[0x4];
    f32 f35C;
    u8 pad360[0x10];
    f32 f370;
    f32 f374;
    u8 pad378[0x4];
    f32 f37C;
    u8 pad380[0x1C];
    f32 f39C;
    u8 pad3A0[0x30];
    R4C14D110Link0 * f3D0;
    R4C14D110Link4 * f3D4;
    u8 pad3D8[0x218];
    s32 f5F0;
    u8 pad5F4[0x148];
    s16 f73C;
    u8 pad73E[0x10C];
    s16 f84A;
    u8 f84C;
    u8 pad84D[0xDF];
    u8 f92C;
} R4C14D110Actor;

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
void sightCreateForCameraMode(u8 *, s32);
void func_151216F8(void *);
void wrapDegreesInPlace(f32 *);
extern u8 dialogueMessageId;

void func_1511FC60(R4C14D110Actor *a) {
    R4C14D110State *s;
    s32 kind;

    s = (R4C14D110State *)((u8 *)a + 0x740);
    kind = a->f23E;
    a->f84A = 0x3C;
    if ((a->f5F0 & 2) || a->f23E == 9 || a->f23E == 0x38 || a->f23E == 0x39 || a->f23E == 0x37 || a->f23E == 0x3B) { // FAKE: re-reads f23E while kind holds it (one lbu at 0x10): the tests use the ilod copy in v0 and kind takes a1 by move; testing kind costs 10 lines
        *(volatile u8 *)&s->f4D = 0; // ORIG: the target stores f4D twice, sb zero at 0x1511FCB8 then sb 1 at 0x1511FCC4; a plain zero store is deleted as redundant
        s->f4D = 1;
    } else {
        s->f4D = 1;
    }
    a->f84C = 0;
    if (a->f34 == 0x40) {
        s->f34 = a->f37C;
    } else if (s->f4D != 0) {
        if (a->f23E == 9 || a->f23E == 0x38 || a->f23E == 0x39 || a->f23E == 0x37 || a->f23E == 0x3B || a->f23E == 0x15 || a->f23E == 0x26 || a->f23E == 0x3A) {
            s->f34 = (f32)(a->f3D0->f7A - a->f3D4->f12 + 0xC000) * 0.0054931640625f;
        } else if (dialogueMessageId == 0x42 && kind == 0x1A) {
            s->f34 = a->f3D0->f40;
        } else {
            s->f34 = a->f3D0->f40 - 180.0f;
        }
    } else {
        s->f34 = a->f37C;
        a->f84 &= ~0x280;
    }
    if (kind == 9 || kind == 0x38 || kind == 0x39 || kind == 0x37 || kind == 0x3B || kind == 0x15 || kind == 0x26 || kind == 0x3A) {
        s->f38 = 0.0f;
        s->f3C = 0.0f;
        sightCreateForCameraMode((u8 *)a, kind);
        a->f84C = 1;
    } else if (kind == 2 || kind == 0x13) {
        s->f38 = 0.0f;
        s->f3C = 0.0f;
    } else if (kind == 0x1C) {
    } else if (kind == 0x34) {
        s->f38 = 0.0f;
        s->f3C = 0.0f;
    } else if (kind == 0xF) {
        s->f38 = 27.0f;
        s->f3C = 27.0f;
        s->f34 = a->f3D0->f40 + 225.0f;
    } else {
        s->f38 = 0.0f;
        s->f3C = 0.0f;
    }
    func_151216F8(a);
    wrapDegreesInPlace(&s->f34);
    if (s->f4C != 0) {
        s->f38 = s->f50;
        s->f3C = s->f50;
        s->f44 = s->f58;
        s->f34 = s->f34 + s->f54;
    }
    s->f20 = a->f37C;
    s->f2C = (f32)a->f134;
    if (a->f92C != 0) {
        s->f24 = sqrtf((a->f2BC - a->f2F8) * (a->f2BC - a->f2F8) + (a->f2C4 - a->f300) * (a->f2C4 - a->f300));
        s->f28 = a->f344;
        s->f30 = a->f354;
    } else {
        s->f24 = a->f374;
        s->f28 = a->f348;
        s->f30 = a->f354;
    }
    a->f35C = a->f2C0;
    a->f354 = a->f2C0;
    s->f44 = 110.0f;
    a->f348 = 30.0f;
    a->f3D4->f16C = s->f34;
    if (kind == 0 || kind == 0xC || kind == 9 || kind == 0x38 || kind == 0x39 || kind == 0x37 || kind == 0x3B || kind == 0x15 || kind == 0x26 || kind == 0x3A) {
        a->f348 = a->f348 + 30.0f;
    }
    s->f64 = 0;
    a->f73C = 1;
    if (a->f23C != 0) {
        s->f34 = a->f3D0->f40 - 180.0f;
        a->f37C = s->f34;
        a->f39C = a->f37C * 0.017453292f;
        a->f194 = a->f198;
        a->f18C = a->f190;
    }
    if (s->f44 < a->f370) {
        s->f48 = s->f44 * 1.2f;
        s->f4E = -1;
    } else {
        s->f48 = s->f44 * 0.66666597f;
        s->f4E = 1;
    }
    if (kind == 0xA || kind == 2 || kind == 0x12 || kind == 3 || kind == 0x34) {
        s->f48 = a->f374;
        s->f4E = -1;
    }
    a->f84 &= ~0x280;
    a->f374 = s->f44;
}

#pragma GLOBAL_ASM("asm/nonmatchings/game_14D110/func_15120158.s")

typedef struct {
    u8 pad0[0x78];
    u8 kind;
    u8 pad79[0x9B];
    s16 height;
    u8 pad116[0x1A];
    Vec3f direction, origin, destination;
    u8 pad154[0x18];
    f32 pitch, yaw;
    u8 pad174[0x24];
    u8 active;
} Game14D110Aim;

typedef struct {
    u8 pad0[0x14];
    Vec3f position;
    u8 pad20[0x10];
    f32 groundY;
    u8 pad34[0xC];
    f32 angle;
    u8 pad44[0x2D8];
    Game14D110Aim *aim;
} Game14D110Actor;

f32 func_15047D60(f32);
f32 func_15047C00(f32);
extern f32 D_800A3408, D_800A340C, D_800A3410, D_800A3414, D_800A3418;

void func_15121490(Game14D110Actor *arg0, u16 *arg1) {
    Game14D110Aim *aim;
    s32 kind;
    Vec3f destination;
    Vec3f origin;
    f32 angle;
    Vec3f direction;
    f32 intermediate;

    arg0->aim->active = 0;
    if (*arg1 & 0x10) {
        kind = arg0->aim->kind;
        if (kind == 9 || kind == 0x38 || kind == 0x39 || kind == 0x37 ||
            kind == 0x3B || kind == 0x15 || kind == 0x26 || kind == 0x3A) {
            aim = arg0->aim;
            angle = (arg0->angle - 90.0f) * D_800A3408;
            destination.x = arg0->position.x;
            destination.y = arg0->position.y + (f32)aim->height * 0.75f;
            destination.z = arg0->position.z;
            origin = destination;
            destination.x = func_15047D60(angle) * 100.0f + origin.x;
            destination.y = origin.y;
            destination.z = func_15047C00(angle) * 100.0f + origin.z;
            origin.y += arg0->position.y - arg0->groundY;
            aim->origin = origin;
            aim->destination = destination;
            aim->active = 1;
            direction.x = 1.0f;
            intermediate = func_15047C00(aim->yaw * D_800A340C) * direction.x;
            direction.y = func_15047D60(aim->yaw * D_800A3410) * direction.x;
            direction.x = intermediate;
            intermediate = func_15047C00(aim->pitch * D_800A3414) * direction.x;
            direction.z = func_15047D60(aim->pitch * D_800A3418) * direction.x;
            direction.x = intermediate;
            aim->direction = direction;
        }
    }
}
extern s32 currentLevel;

void func_151216F8(void *arg0) {
    s32 temp_v0;

    temp_v0 = *(u8 *)((u8 *)arg0 + 0x23E);
    if (temp_v0 != 0) {
        if (temp_v0 == 0x34) {
            *(f32 *)((u8 *)arg0 + 0x190) = 80.0f;
            *(f32 *)((u8 *)arg0 + 0x784) = 350.0f;
            return;
        }
        if ((temp_v0 == 0x3B) && ((currentLevel == 0x41) || (currentLevel == 0x3C))) {
            *(f32 *)((u8 *)arg0 + 0x190) = -12.0f;
            *(f32 *)((u8 *)arg0 + 0x99C) = -28.0f;
            *(f32 *)((u8 *)arg0 + 0x784) = 106.0f;
            return;
        }
        if ((temp_v0 == 2) || (temp_v0 == 0xA) || (temp_v0 == 0x13)) {
            *(f32 *)((u8 *)arg0 + 0x190) = 10.0f;
            *(s32 *)((u8 *)arg0 + 0x84) = (s32) (*(s32 *)((u8 *)arg0 + 0x84) | 0x80);
            *(f32 *)((u8 *)arg0 + 0x784) = 135.0f;
            *(f32 *)((u8 *)arg0 + 0x99C) = 0.0f;
            return;
        }
        if ((temp_v0 == 0x12) && (currentLevel == 0x3C)) {
            *(f32 *)((u8 *)arg0 + 0x190) = 10.0f;
            *(f32 *)((u8 *)arg0 + 0x784) = 180.0f;
            *(f32 *)((u8 *)arg0 + 0x99C) = 0.0f;
            return;
        }
        if (temp_v0 == 0xF) {
            *(f32 *)((u8 *)arg0 + 0x190) = 10.0f;
            *(f32 *)((u8 *)arg0 + 0x784) = 480.0f;
            *(f32 *)((u8 *)arg0 + 0x99C) = 0.0f;
            return;
        }
        if (temp_v0 == 0x38) {
            *(f32 *)((u8 *)arg0 + 0x784) = 110.0f;
            *(f32 *)((u8 *)arg0 + 0x190) = 5.0f;
            *(f32 *)((u8 *)arg0 + 0x99C) = 0.0f;
            return;
        }
        if (temp_v0 == 0x15) {
            *(f32 *)((u8 *)arg0 + 0x784) = 110.0f;
            *(f32 *)((u8 *)arg0 + 0x190) = 25.0f;
            *(f32 *)((u8 *)arg0 + 0x99C) = 0.0f;
            return;
        }
        *(f32 *)((u8 *)arg0 + 0x190) = 5.0f;
        *(f32 *)((u8 *)arg0 + 0x784) = 75.0f;
        *(f32 *)((u8 *)arg0 + 0x99C) = 0.0f;
        return;
    }
    *(f32 *)((u8 *)arg0 + 0x784) = 90.0f;
    *(f32 *)((u8 *)arg0 + 0x190) = 25.0f;
    *(f32 *)((u8 *)arg0 + 0x99C) = 0.0f;
}
void func_1506160C(u8 *, u8, u8, u8, u8);
void sightDestroyForCamera(void *);

typedef struct {
    u8 pad0[0x2C];
    f32 field2C;
    u8 pad30[0x1C];
    s8 field4C;
} Game14D110State;

void func_151218C4(void *arg0) {
    Game14D110State *temp_v0 = (Game14D110State *)((u8 *)arg0 + 0x740);

    if (**(u16 **)((u8 *)arg0 + 0x36C) & 0x10) {
        return;
    }
    if (*(s32 *)((u8 *)arg0 + 0x34) == 0x40) {
        if (*(s32 *)((u8 *)arg0 + 0x6FC) == 0xF) {
            *(f32 *)((u8 *)arg0 + 0x898) = 0.0f;
            *(f32 *)((u8 *)arg0 + 0x89C) = 0.0f;
        }
        *(s8 *)(*(u8 **)((u8 *)arg0 + 0x3D4) + 0x198) = 0;
        *(s16 *)((u8 *)arg0 + 0x73C) = 0;
        *(s16 *)((u8 *)arg0 + 0x84A) = 0x3C;
    } else {
        *(s16 *)((u8 *)arg0 + 0x84A) = 0x3C;
        *(s16 *)((u8 *)arg0 + 0x73C) = 3;
    }
    *(f32 *)((u8 *)arg0 + 0x374) = 200.0f;
    *(f32 *)((u8 *)arg0 + 0x348) = 100.0f;
    *(s32 *)((u8 *)arg0 + 0x134) = (s32)temp_v0->field2C;
    temp_v0->field4C = 0;
    *(f32 *)((u8 *)arg0 + 0x190) = 0.0f;
    *(f32 *)((u8 *)arg0 + 0x99C) = 0.0f;
    *(f32 *)((u8 *)arg0 + 0x198) = 0.0f;
    func_1506160C(*(u8 **)((u8 *)arg0 + 0x3D0), 2, 0xFF, 0x20,
                  *(u8 *)((u8 *)arg0 + 0x23D));
    if (*(u8 *)((u8 *)arg0 + 0x84C) != 0) {
        sightDestroyForCamera(arg0);
        *(u8 *)((u8 *)arg0 + 0x84C) = 0;
    }
}
