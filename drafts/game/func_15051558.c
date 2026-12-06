// func_15051558 (src/game/game_79F10.c): stage 3: full=378 text=384 reloc=2 shape=61 (827 vs 818 insns, frame 0x98 and s0/ra match); remaining: the early 0.0f constant piece (target f12 from entry through L15051838 + AD path, 4E==2 piece f0) is not coloured (uopt split(): first piece from bb0 grows into the dx block where f0-f18 are taken and fails) -> ~9 extra mtc1; vel-block/as1 hoist schedule; zero classes: early+speed+164..170 = 0.0f, 16C/170/late sp88<=0/aSA args/height/sp90 = int 0 (matches target pattern in late part); 0.15f literal = D_80099310
#include "types.h"
#include "game_functions.h"

void func_1510F820(void *, void *, f32 *, f32 *, f32 *, f32 *, f32 *);
f32 func_1505210C(void *, f32, f32, f32 *, f32);
void func_1505A250(f32, f32, f32, f32 *, f32 *);
f32 fabsf(f32);
f32 sqrtf(f32);
#pragma intrinsic(fabsf, sqrtf)

typedef struct D10SActorSub {
    f32 unk0;
    s32 unk4;
    u8 pad8[0xF];
    u8 unk17;
    u8 pad18[0xC];
    s16 unk24;
    u8 pad26[0x18];
    u16 unk3E;
    u8 pad40[4];
    s8 unk44;
    u8 pad45[9];
    u8 unk4E;
    u8 unk4F;
    u8 pad50[0x34];
    u8 unk84;
    u8 pad85[0x95];
    u8 unk11A;
    u8 pad11B[5];
    u8 unk120;
    u8 pad121[0x7A];
    u8 unk19B;
} D10SActorSub;

typedef struct D10SActor {
    u8 pad00[0x14];
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    f32 unk20;
    u8 pad24[4];
    f32 height;
    f32 unk2C;
    f32 unk30;
    f32 unk34;
    u8 pad38[4];
    f32 speed;
    u8 pad40[4];
    f32 unk44;
    u8 pad48[0xC];
    f32 unk54;
    u8 pad58[0x1E];
    u16 unk76;
    u8 pad78[2];
    u16 unk7A;
    u8 pad7C[7];
    u8 unk83;
    u16 unk84;
    u8 pad86[3];
    u8 unk89;
    u8 unk8A;
    u8 pad8B[0x22];
    u8 unkAD;
    u8 padAE[0xA];
    f32 unkB8;
    u8 padBC[8];
    f32 unkC4;
    u8 padC8[0x38];
    u8 unk100;
    u8 pad101[3];
    u8 unk104;
    u8 pad105[0xB];
    u8 unk110;
    u8 pad111;
    u16 unk112;
    u8 pad114[4];
    f32 unk118;
    u8 pad11C[0x20];
    u8 unk13C;
    u8 pad13D[0x25];
    u8 unk162;
    u8 pad163;
    f32 unk164;
    f32 unk168;
    f32 unk16C;
    f32 unk170;
    u8 pad174[0x10];
    u32 unk184;
    void *unk188;
    f32 unk18C[3];
    u8 pad198[0x32];
    u8 unk1CA;
    u8 pad1CB[0xA9];
    u8 unk274;
    u8 pad275[0xA7];
    D10SActorSub *unk31C;
} D10SActor;

s32 yawFromXZDelta(f32, f32, s32);
void pathProgressSteerToCenter(s32, u8 *);
void actorStartAnimation(void *, u16, f32, f32, f32, f32, s32);
void func_1506E8D8(void);
extern u8 currentActorIndex;
extern u8 D_800CC27C;
extern u8 D_800BE9A0;
extern u8 D_800CBFA8[];
extern s32 D_800CC250;
extern s32 commandArg;
extern f32 frameDeltaInverse;
extern u8 multiplayerActive;
extern f32 D_800990C0[];
extern f32 D_800990E0[];
extern f32 D_80099304, D_80099308, D_8009930C, D_80099310, D_80099314;
extern f32 D_80099318, D_8009931C, D_80099320, D_80099324, D_80099328;
extern f32 D_8009932C;

void func_15051558(D10SActor *arg0, f32 arg1, f32 arg2, u16 arg3) {
    f32 sp94;
    f32 sp90;
    f32 sp8C;
    f32 sp88;
    u8 sp87;

    sp94 = 0.0f;
    sp87 = 0;
    sp8C = D_80099304;
    sp88 = arg0->height;
    sp90 = 0.0f;
    if (arg0->unkAD == 0) {
        s32 sp80;
        f32 dx;
        f32 dy;
        f32 dz;
        f32 speed;
        f32 sp6C;
        f32 sp68;
        f32 sp64;
        s32 yaw;
        f32 sp5C;
        s32 kind;
        f32 extra;
        u16 target;
        u16 anim;
        f32 vel;
        s8 count;
        s16 dir;
        s16 pad;

        sp6C = 0.0f;
        sp68 = 0.0f;
        sp80 = arg0->unk162;
        sp64 = 3.0f;
        if (arg0->unk31C->unk4E == 2) {
            func_1510F820(arg0->unk188, arg0->unk18C, &sp6C, &sp68, &sp64, &sp94, &sp90);
            if (D_80099308 < sp94 * sp94 + sp90 * sp90 && sp94 * sp94 + sp90 * sp90 < 1000.0f) {
                arg0->unk8A = 6;
                if (sp88 < 80.0f && arg0->unk89 == 0) {
                    pathProgressSteerToCenter(currentActorIndex, (u8 *)arg0);
                }
            }
            if (sp88 >= 0.0f) {
                sp6C = 0.0f;
                sp68 = 0.0f;
                sp94 = 0.0f;
                sp90 = 0.0f;
                sp64 = 3.0f;
            }
        } else if ((sp88 <= 0.0f || arg0->unk110 != 0) && arg0->unk31C->unk4F == 0) {
            func_1510F820(NULL, arg0->unk18C, &sp6C, &sp68, &sp64, &sp94, &sp90);
        }
        if (arg0->unk31C->unk4E == 0 && arg0->unk31C->unk84 == 0) {
            if (((D_800CC27C == 0 && (sp94 * sp94 + sp90 * sp90 > 1.0f || ((arg0->unk184 >> 12) & 0xF) == 4)) ||
                 (D_800CC27C != 0 && arg0->unk31C->unk17 != 0)) &&
                ((arg0->unk184 >> 12) & 0xF) != 3) {
                D_800CC27C = 1;
                sp87 = 1;
            }
        }
        kind = (arg0->unk274 != 0) ? D_800CBFA8[arg0->unk274 * 0x32C] : -1;
        if (D_800CC27C == 0) {
            sp6C = 0.0f;
            sp68 = 0.0f;
            sp64 = 3.0f;
        }
        switch (kind) {
            case 8:
                sp87 = 0;
                break;
            case 0x49:
                sp87 = 0;
                break;
        }
        if (D_800CC27C != 0 && arg0->height < 5.0f && arg0->unk110 != 0) {
            arg0->unk162 = 1;
            if (arg0->unk89 != 0xFE) {
                arg0->unk89 = D_800BE9A0 + 1;
            }
        } else {
            arg0->unk162 = 0;
        }
        dx = arg1 - arg0->unk2C;
        dy = arg0->unk18 - arg0->unk30;
        dz = arg2 - arg0->unk34;
        speed = 2.0f * sqrtf(dx * dx + dy * dy + dz * dz) * frameDeltaInverse;
        if (sp80 != arg0->unk162) {
            if (arg0->unk162 != 0) {
                arg0->unk164 = dx * frameDeltaInverse;
                arg0->speed = 0.0f;
                arg0->unk168 = dz * frameDeltaInverse;
            } else {
                arg0->speed = speed;
                if (speed < 22.0f) {
                    arg0->speed = 22.0f;
                }
                if (arg0->unk110 == 3) {
                    arg0->unk110 = 0;
                    if (arg0->unk89 != 0xFE) {
                        arg0->unk89 = 0;
                    }
                    arg0->speed = D_8009930C;
                }
                arg0->unk76 = yawFromXZDelta(arg1 - arg0->unk2C, arg0->unk34 - arg2, 0);
                arg0->unk164 = 0.0f;
                arg0->unk168 = 0.0f;
                arg0->unk16C = 0.0f;
                arg0->unk170 = 0.0f;
            }
        }
        if (D_800CC27C != 0 && arg0->height < 5.0f) {
            sp5C = 1.0f;
            arg0->unk8A = D_800BE9A0 + 8;
            arg0->unk112 = yawFromXZDelta(-sp6C, sp68, 0);
            yaw = yawFromXZDelta(arg0->unk14 - arg0->unk2C, arg0->unk34 - arg0->unk1C, 0);
            D_800CC27C = 1;
            if (arg0->unk110 == 0) {
                sp64 = D_800990C0[D_800CC27C];
                if ((u8)(((s32)(arg0->unk112 - yaw) >> 8) + 0x30) < 0x60) {
                    anim = 0x28E;
                    if (arg0->unk44 > 8.0f) {
                        target = arg3;
                    } else {
                        target = arg0->unk7A;
                    }
                    if (sp87 != 0) {
                        arg0->unk110 = 3;
                        sp5C = 2.0f;
                    } else {
                        anim = 0xD0;
                        if ((u8)(((s32)(arg0->unk112 - target) >> 8) + 0x58) < 0xB0) {
                            arg0->unk110 = 1;
                            anim = 0x101;
                        } else {
                            arg0->unk110 = 2;
                        }
                    }
                    if (arg0->unk104 == 0 && arg0->unk13C == 0 && arg0->unk89 != 0xFF && arg0->unk83 < 0xFA &&
                        arg0->unk31C->unk11A != 1 && arg0->unk31C->unk11A != 3 && arg0->unk31C->unk120 == 0 &&
                        arg0->unk31C->unk19B == 0) {
                        actorStartAnimation(arg0, anim, sp5C, 6.0f, 0, 0, 0);
                    }
                }
            } else {
                sp64 = D_800990E0[D_800CC27C];
            }
        }
        func_1505A250(-sp6C, -sp68, sp64, &arg0->unk164, &arg0->unk168);
        arg0->unk16C = arg0->unk16C + (0 - arg0->unk16C) * 0.15f;
        arg0->unk170 = arg0->unk170 + (0 - arg0->unk170) * 0.15f;
        if (arg0->unk110 != 0) {
            arg0->unk31C->unk3E = yawFromXZDelta(arg0->unk14 - arg0->unk2C, arg0->unk34 - arg0->unk1C, 0);
            if (arg0->unk84 == 0x28E || arg0->unk84 == 0x101 || arg0->unk84 == 0xD0) {
                if (arg0->unk31C->unk11A != 1 && arg0->unk31C->unk11A != 3) {
                    arg0->unk83 = D_800BE9A0 + 1;
                }
            }
            if (D_800CC27C == 0) {
                if (arg0->unk110 == 2) {
                    arg0->unk76 = arg0->unk112;
                    arg0->unk31C->unk3E = arg0->unk112;
                    if (arg0->speed < 2.0f && arg0->height == 0) {
                        if (arg0->unk104 == 0) {
                            actorStartAnimation(arg0, 0xA5, 1.4f, 5.0f, 0, 0, 0);
                            arg0->unk83 = 0x3C;
                            arg0->unk89 = 0x3C;
                            arg0->unk8A = 0x1E;
                            arg0->unk76 ^= 0x8000;
                            arg0->unk7A = arg0->unk76;
                            arg0->unk100 |= 0x20;
                        }
                        arg0->unk110 = 0;
                    }
                } else if (arg0->speed < 12.0f) {
                    arg0->unk110 = 0;
                }
            }
        }
        if (sp88 <= 0) {
            sp94 = func_1505210C(arg0, sp94, sp90, &sp90, 50.0f);
            if (arg0->unk31C->unk4E != 2) {
                if (arg0->unk31C->unk4 == 0 && arg0->unk110 == 0 && (arg0->unk31C->unk4E & 0xF) != 1) {
                    sp94 *= arg0->unk31C->unk0 * D_80099314 + D_80099318;
                    sp90 *= arg0->unk31C->unk0 * D_8009931C + D_80099320;
                } else {
                    sp94 *= D_80099324;
                    sp90 *= D_80099324;
                    if ((arg0->unk31C->unk4E & 0xF) == 1) {
                        sp94 *= 0.5f;
                        sp90 = 0;
                    }
                }
            }
        }
        if (arg0->unk31C->unk4E == 2) {
            vel = arg0->unk20;
            extra = arg0->unk54 * 6.0f;
            if (vel < -30.0f) {
                sp90 -= -30.0f;
            } else {
                sp90 -= vel;
            }
            sp8C = D_80099328;
            count = arg0->unk31C->unk44;
            if (count > 0) {
                sp8C = 0.25f;
                dir = (D_800CC250 & 4) - 2;
                dir *= count << 1;
                extra += dir;
            }
            if (fabsf(arg0->unkC4) > 70.0f && multiplayerActive == 0 && arg0->unk1CA != 0 &&
                arg0->unk31C->unk24 == 0) {
                commandArg = 0xFF020146;
                func_1506E8D8();
                arg0->unk31C->unk24 = 1;
            }
            if (fabsf(arg0->unkC4) < 20.0f) {
                arg0->unk31C->unk24 = 0;
            }
            sp94 += extra;
        }
        arg0->unkB8 = arg0->unkB8 + (sp90 - arg0->unkB8) * sp8C;
    } else {
        f32 rise;

        rise = (arg0->unk118 - 30.0f) - arg0->unk18 + arg0->speed * 6.0f;
        if (rise > 250.0f) {
            rise = 2.5f;
        } else {
            rise *= D_8009932C;
        }
        if (fabsf(arg0->unkB8) < 35.0f && rise > sp94) {
            sp94 += arg0->unk54 * rise;
        }
        func_1505A250(0.0f, 0.0f, 0.3f, &arg0->unk164, &arg0->unk168);
    }
    arg0->unkC4 = arg0->unkC4 + (sp94 - arg0->unkC4) * sp8C;
}
