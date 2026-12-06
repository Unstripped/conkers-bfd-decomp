// func_1512C490 (src/game/game_159940.c): stage 4: full=43 text=25 reloc=16 shape=43 (854/854 lines, frame 0x198, s0/ra match). D11D fixes vs D10S: all 8 pool words 0x800A36A0-BC are this function's C literals (1.1f,1.1f,1.5707964f x2,0.08f x2,57.29578f,0.017453292f; extern spellings add int address candidates); pitch split 'pitch = -f(..)*57.29578f; arg = pitch - unk858*spC4' (inline nested call adds a cfe temp word); shake arm needs block-scoped 'u8 *table = (u8 *)D_800DC280[i]; shake = (f32 *)(table + i2*0x18)' (.endb gives swc1;b;nop, uncast u8* gives offset-first addu, v1 base); index local removed (arg0->matrixIndex inline); C/D adds operand order reversed ((unk5EC + D320*0.5f) + cOO[i][5], D2C0 + cOO[i][k]). Remaining: (A) uopt temps 4 low (a1/v1 spills 68/64 vs 72/68, float temp 72 vs 76): dropping one function-scope word below sp60 or the block local fixes them, a function-scope table (no block) fixes them but loses swc1;b;nop; (B) func_15047B80 arg schedule (as1 order of mtc1 zero/lui v0/lbu; as1probe not yet rerun on this form).
#include "types.h"
#include "game_functions.h"


typedef struct Game159940Object {
    u8 pad0[0x84D];
    u8 field_84D;
    u8 field_84E;
    u8 pad84F;
    s32 field_850;
} Game159940Object;

typedef struct Game159940Resource Game159940Resource;

extern s32 frameTicks;
extern Game159940Resource *D_800DC280[];
extern u32 D_800DC290[];

typedef struct D11DVec3 {
    f32 x;
    f32 y;
    f32 z;
} D11DVec3;

typedef struct D11DCameraTarget {
    u8 pad0[0x120];
    u8 unk120;
    u8 pad121[0xF];
    D11DVec3 unk130;
    D11DVec3 unk13C;
    D11DVec3 unk148;
    u8 pad154[0x43];
    u8 unk197;
} D11DCameraTarget;

typedef struct D11DCameraSubject {
    u8 pad0[0xC4];
    f32 unkC4;
    u8 padC8[0x3A];
    u8 unk102;
} D11DCameraSubject;

typedef struct D11DCamera {
    u8 pad0[0x2C];
    s32 mode;
    u8 pad30[0x15C];
    f32 unk18C;
    f32 unk190;
    f32 unk194;
    f32 unk198;
    u8 pad19C[0xA0];
    u8 unk23C;
    u8 matrixIndex;
    u8 unk23E;
    u8 pad23F[0x25];
    f32 unk264;
    u8 pad268[0x30];
    s16 variant;
    u8 pad29A[0xA];
    D11DVec3 unk2A4;
    u8 pad2B0[0xC];
    D11DVec3 unk2BC;
    u8 pad2C8[0x18];
    D11DVec3 unk2E0;
    D11DVec3 unk2EC;
    D11DVec3 unk2F8;
    u8 pad304[0x84];
    f32 unk388;
    f32 unk38C;
    u8 pad390[8];
    f32 unk398;
    u8 pad39C[4];
    f32 unk3A0;
    u8 pad3A4[4];
    f32 unk3A8;
    u8 pad3AC[0x24];
    D11DCameraSubject *unk3D0;
    D11DCameraTarget *unk3D4;
    u8 pad3D8[0x1F8];
    f32 unk5D0;
    u8 pad5D4[0x14];
    f32 unk5E8;
    f32 unk5EC;
    s32 flags;
    u8 pad5F4[0x158];
    f32 unk74C;
    u8 pad750[4];
    f32 unk754;
    u8 pad758[0x5C];
    f32 rate;
    u8 pad7B8[0x18];
    f32 unk7D0;
    f32 unk7D4;
    u8 pad7D8[0x75];
    u8 unk84D;
    u8 unk84E;
    u8 pad84F;
    s32 unk850;
    f32 unk854;
    f32 unk858;
    f32 unk85C;
    f32 unk860;
    f32 unk864;
    f32 unk868;
} D11DCamera;

struct Game159940Motion;
void func_1512D070(struct Game159940Motion *);
void func_1512D2F8(Game159940Object *);
void func_1512D368(s32);
void springApproach(f32 *, f32, f32 *, f32, f32, f32);
void func_151F00E0(void *, void *, void *);
void cameraUpdatePitch(void *);
void cameraUpdateOrientation(void *);
void vec3UnitDirection(void *, void *, void *);
void func_15047B80(s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, f32);
f32 func_15047C00(f32);
f32 func_15047D60(f32);
f32 func_150484A0(f32, f32);
f32 func_15048FC8(f32 *);
void func_150A7D00(volatile s64 *, f32, f32, f32);
void func_150A7DF0(void *, f32, f32, f32);
void func_150A8050(void *, f32, f32, f32);
void func_151F0140(void *, f32, f32, f32, f32 *, f32 *, f32 *);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
extern s32 renderViews;
extern u8 drawBufferIndex;
extern u8 *viewFixedMatrices[];
extern u8 D_800D9B90[][0x20];
extern f32 cameraOscillationOffsets[][6];
extern u8 D_800DC2C0[];
extern u8 D_800DC320[];

void func_1512C490(D11DCamera *arg0) {
    f32 sp158[16];
    f32 sp118[16];
    u8 *dst;
    f32 sp110;
    f32 sp10C;
    f32 sp108;
    f32 sp104;
    f32 pitch;
    f32 roll;
    f32 spF8;
    D11DVec3 eye;
    D11DVec3 at;
    D11DVec3 savedEye;
    D11DVec3 savedAt;
    f32 spC4;
    D11DVec3 dir;
    f32 *offsets;
    f32 *shake;
    f32 spAC;
    f32 spA8;
    f32 spA4;
    f32 sp64[16];
    f32 sp60;
    f32 target;
    f32 stiffness;
    f32 damping;

    spC4 = *(f32 *)((u8 *)renderViews + arg0->matrixIndex * 0x180 + 0x84);
    spC4 = (1.0f - spC4) * 0.5f + spC4;
    if (arg0->unk3D4->unk120 != 0) {
        arg0->unk198 = 0.0f;
        arg0->unk190 = 0.0f;
        arg0->unk74C = 0.0f;
        arg0->unk754 = 0.0f;
    }
    if (arg0->unk23C != 0) {
        arg0->unk7D0 = 0.0f;
        arg0->unk7D4 = 0.0f;
        arg0->unk194 = arg0->unk198;
        arg0->unk18C = arg0->unk190;
    } else if (arg0->mode == 0x100 || arg0->unk23E != 0) {
        springApproach(&arg0->unk194, arg0->unk198, &arg0->unk7D0, 4.0f, 6.0f, arg0->rate);
        springApproach(&arg0->unk18C, arg0->unk190, &arg0->unk7D4, 4.0f, 6.0f, arg0->rate);
    } else {
        springApproach(&arg0->unk194, arg0->unk198, &arg0->unk7D0, 0.75f, 1.1f, arg0->rate);
        springApproach(&arg0->unk18C, arg0->unk190, &arg0->unk7D4, 0.75f, 1.1f, arg0->rate);
    }
    arg0->unk2E0 = arg0->unk2BC;
    arg0->unk2EC = arg0->unk2F8;
    if ((arg0->mode & 0x40000) || (arg0->mode & 0x20)) {
        eye = arg0->unk2F8;
        at = arg0->unk2A4;
    } else if (arg0->unk3D4->unk197 != 0) {
        eye = arg0->unk2F8;
        at = arg0->unk2BC;
        cameraUpdatePitch(arg0);
        cameraUpdateOrientation(arg0);
    } else {
        sp110 = arg0->unk194;
        sp10C = arg0->unk18C;
        sp108 = arg0->unk74C;
        sp104 = arg0->unk754;
        spF8 = func_15047D60(arg0->unk3A0 - 1.5707964f) * sp110;
        roll = func_15047C00(arg0->unk3A0 - 1.5707964f) * sp110;
        eye.x = arg0->unk2F8.x + sp108 + spF8;
        eye.y = arg0->unk2F8.y + sp10C;
        eye.z = arg0->unk2F8.z + sp104 + roll;
        at.x = arg0->unk2BC.x + sp108 + spF8;
        at.y = arg0->unk2BC.y + sp10C;
        at.z = arg0->unk2BC.z + sp104 + roll;
        savedEye = arg0->unk2F8;
        savedAt = arg0->unk2BC;
        arg0->unk2F8 = eye;
        arg0->unk2BC = at;
        cameraUpdatePitch(arg0);
        cameraUpdateOrientation(arg0);
    }
    vec3UnitDirection(&eye, &at, &dir);
    arg0->unk3D4->unk148 = at;
    arg0->unk3D4->unk13C = eye;
    arg0->unk3D4->unk130 = dir;
    func_15047B80((s32)(viewFixedMatrices[drawBufferIndex] + (arg0->matrixIndex << 6)),
                  (s32)D_800D9B90[drawBufferIndex], eye.x, eye.y, eye.z, at.x, at.y, at.z, 0.0f, 1.0f,
                  0.0f);
    if (arg0->mode & 0x80000) {
        func_1512D070((struct Game159940Motion *)arg0);
        func_1512D368((s32)arg0);
        return;
    }
    if (arg0->mode == 0x40000) {
        func_150A7DF0(sp158, 0.0f, 0.0f, arg0->unk5EC);
        dst = viewFixedMatrices[drawBufferIndex] + (arg0->matrixIndex << 6);
        func_151F00E0(dst, sp158, dst);
        func_1512D070((struct Game159940Motion *)arg0);
        return;
    }
    if (arg0->unk3D4->unk197 != 0) {
        if (arg0->unk84D == 2) {
            u8 *table = (u8 *)D_800DC280[arg0->unk850];

            shake = (f32 *)(table + arg0->unk84E * 0x18);
            arg0->unk854 += shake[3];
            arg0->unk858 += shake[4];
            arg0->unk85C += shake[5];
            arg0->unk860 += shake[0];
            arg0->unk864 += shake[1];
            arg0->unk868 += shake[2];
        } else {
            arg0->unk854 -= arg0->unk854 * 0.08f;
            arg0->unk858 -= arg0->unk858 * 0.08f;
            arg0->unk85C -= arg0->unk85C * 0.08f;
            arg0->unk860 -= arg0->unk860 * 0.08f;
            arg0->unk864 -= arg0->unk864 * 0.08f;
            arg0->unk868 -= arg0->unk868 * 0.08f;
        }
        func_1512D2F8((Game159940Object *)arg0);
    } else {
        arg0->unk854 -= arg0->unk854 * 0.08f;
        arg0->unk858 -= arg0->unk858 * 0.08f;
        arg0->unk85C -= arg0->unk85C * 0.08f;
        arg0->unk860 -= arg0->unk860 * 0.08f;
        arg0->unk864 -= arg0->unk864 * 0.08f;
        arg0->unk868 -= arg0->unk868 * 0.08f;
    }
    roll = arg0->unk854 * spC4;
    arg0->unk5EC += roll;
    func_150A7DF0(sp158, -arg0->unk858 * spC4, arg0->unk85C * spC4, roll);
    dst = viewFixedMatrices[drawBufferIndex] + (arg0->matrixIndex << 6);
    func_151F00E0(dst, sp158, dst);
    if (arg0->unk3D4 != NULL) {
        sp60 = func_15048FC8(&arg0->unk3D4->unk130.x) - 180.0f;
        pitch = -func_150484A0(arg0->unk3D4->unk130.y,
                               sqrtf(arg0->unk3D4->unk130.x * arg0->unk3D4->unk130.x +
                                     arg0->unk3D4->unk130.z * arg0->unk3D4->unk130.z)) *
                57.29578f;
        func_150A8050(sp64, pitch - arg0->unk858 * spC4, sp60 - arg0->unk85C * spC4, 0.0f);
        func_151F0140(sp64, 0.0f, 0.0f, 1.0f, &spA4, &spA8, &spAC);
        arg0->unk3D4->unk130.x = spA4;
        arg0->unk3D4->unk130.y = spA8;
        arg0->unk3D4->unk130.z = spAC;
    }
    if (arg0->unk3D4->unk197 != 0) {
        func_150A7DF0(sp158, cameraOscillationOffsets[arg0->matrixIndex][3],
                      cameraOscillationOffsets[arg0->matrixIndex][4],
                      cameraOscillationOffsets[arg0->matrixIndex][5]);
        func_150A7D00((volatile s64 *)sp118, cameraOscillationOffsets[arg0->matrixIndex][0],
                      cameraOscillationOffsets[arg0->matrixIndex][1],
                      cameraOscillationOffsets[arg0->matrixIndex][2]);
        func_151F00E0(sp158, sp118, sp158);
        dst = viewFixedMatrices[drawBufferIndex] + (arg0->matrixIndex << 6);
        func_151F00E0(dst, sp158, dst);
        return;
    }
    if (((arg0->mode & 0x80) || arg0->unk3D0->unk102 != 0) && arg0->variant != 0) {
        target = arg0->unk3D0->unkC4 * 0.25f;
    } else if ((arg0->flags & 0x80) && arg0->mode != 0x40) {
        target = arg0->unk3D0->unkC4 * 0.5f;
    } else {
        target = 0.0f;
    }
    if (!(arg0->mode & 0x40000)) {
        if ((arg0->flags & 0x80) || arg0->unk3D0->unk102 != 0) {
            stiffness = 2.0f;
            damping = 4.0f;
        } else {
            stiffness = 4.0f;
            damping = 8.0f;
        }
        springApproach(&arg0->unk5EC, target, &arg0->unk264, stiffness, damping, arg0->rate);
    }
    func_1512D368((s32)arg0);
    if (arg0->mode != 0x8000) {
        if (arg0->mode == 1) {
            arg0->unk388 -= arg0->unk5D0;
            arg0->unk398 = arg0->unk388 * 0.017453292f;
        }
        func_150A7DF0(sp158, cameraOscillationOffsets[arg0->matrixIndex][3] + (arg0->unk5D0 + arg0->unk3A8 + arg0->unk38C),
                      cameraOscillationOffsets[arg0->matrixIndex][4] + arg0->unk5E8,
                      (arg0->unk5EC + *(f32 *)(D_800DC320 + arg0->matrixIndex * 0x68) * 0.5f) +
                          cameraOscillationOffsets[arg0->matrixIndex][5]);
        if (arg0->mode == 0x40000) {
            func_150A7DF0(sp158, 0.0f, 0.0f, arg0->unk5EC);
        }
    }
    dst = viewFixedMatrices[drawBufferIndex] + (arg0->matrixIndex << 6);
    func_151F00E0(dst, sp158, dst);
    func_1512D070((struct Game159940Motion *)arg0);
    if (!(arg0->mode & 0x40000)) {
        func_150A7D00((volatile s64 *)sp118,
                      *(f32 *)(D_800DC2C0 + arg0->matrixIndex * 0x68 + 0x54) + cameraOscillationOffsets[arg0->matrixIndex][0],
                      *(f32 *)(D_800DC2C0 + arg0->matrixIndex * 0x68 + 0x58) + cameraOscillationOffsets[arg0->matrixIndex][1],
                      *(f32 *)(D_800DC2C0 + arg0->matrixIndex * 0x68 + 0x5C) + cameraOscillationOffsets[arg0->matrixIndex][2]);
        dst = viewFixedMatrices[drawBufferIndex] + (arg0->matrixIndex << 6);
        func_151F00E0(dst, sp118, dst);
    }
}
