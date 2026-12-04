// func_150130B4 (src/game/game_40490.c): stage 5: full=192 text=184 reloc=8 shape=33; D9E first pass (base 2839ff87). Size/frame(0x190)/s0 match; switch -> jtbl_800965E4_game (19 entries, cases 1-19, source order 8;1-4;9-12;5-7;13-18;19;default); local arrays {0xC,0xD,0xE} (D_80096580) and u8 {2..7} (D_80082E98) are aggregate initializers (own .data/.rodata). Ring analysis proved: colors[n] = (x>>8n)&0xFF (as1 deletes the and, renaming the producer), hasRegion=(f20>>24)&0xFF, index var computed once (kind then flags then lifetime). Remaining: options must be uopt-coloured t1 (target excludes t1 from the ring; mine colours options v0 so every ring temp shifts and as1 reschedules: prologue lw t0, li 0x12C, lwc1 D_800965E0, move a0,zero hoisted into a stall); target T1 ternary in v1, T2 in v0, OR order (T2|0x2006)|T1|0x40000|0x80000|0x10000|0x400000 (needs T1 in a separate holder, see o5/x1 forms); 1.0f/D_800965D4 f0/f2 swapped. q1 form (colors without &0xFF) scores full=182.
#include "types.h"
#include "game_functions.h"

typedef struct D9EBeamDescriptor {
    /* 0x00 */ u8 kind;
    /* 0x01 */ u8 mode;
    /* 0x02 */ u16 flags;
    /* 0x04 */ s16 lifetime;
    /* 0x06 */ u8 pad6[2];
    /* 0x08 */ s32 callback0;
    /* 0x0C */ s32 callback1;
    /* 0x10 */ u8 colors[4];
    /* 0x14 */ f32 field14;
    /* 0x18 */ f32 field18;
    /* 0x1C */ f32 position[3];
    /* 0x28 */ f32 target[3];
    /* 0x34 */ f32 scales[3];
    /* 0x40 */ u32 options;
    /* 0x44 */ u8 channels[4];
    /* 0x48 */ s32 region;
    /* 0x4C */ u8 pad4C[0xC];
} D9EBeamDescriptor;

typedef struct D9EBeamParameters {
    /* 0x00 */ f32 values[9];
    /* 0x24 */ s32 handles[4];
    /* 0x34 */ s32 links[4];
    /* 0x44 */ s32 count;
    /* 0x48 */ f32 multiplier;
    /* 0x4C */ s16 angles[4];
    /* 0x54 */ u8 colors[4];
    /* 0x58 */ u8 state;
    /* 0x59 */ s8 mode;
} D9EBeamParameters;

typedef struct D9EBeamTarget {
    /* 0x00 */ f32 field0;
    /* 0x04 */ f32 field4;
    /* 0x08 */ u8 *object;
    /* 0x0C */ f32 position[3];
} D9EBeamTarget;

extern s32 D_8009658C[];
extern s32 D_800965A0[];
extern s32 D_800965B0[];
extern f32 D_800965D4;
extern f32 D_800965D8;
extern f32 D_800965DC;
extern f32 D_800965E0;
extern f32 D_80096630;
extern f32 D_80096634;
extern f32 D_80096638;
extern f32 D_8009663C;
void *func_10022EC0(void *, const void *, u32);
void matrixTransformPoint(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void func_150A8050(f32 *, f32, f32, f32);
void collisionSelectSet(s32);
s32 collisionLeafAt();
s32 func_151407D0(void *, u32, void *, u8, u8, u8, u8, s8, u8, s32);
f32 fabsf(f32);
#pragma intrinsic(fabsf)

s32 func_150130B4(u8 *scenePoint) {
    D9EBeamParameters params;
    D9EBeamDescriptor descriptor;
    s32 kind;
    u32 options;
    u8 hasRegion;
    u8 index;
    f32 matrix[4][4];

    scenePoint[0x16] |= 4;
    hasRegion = (*(u32 *)(scenePoint + 0x20) >> 24) & 0xFF;
    kind = *(s32 *)(scenePoint + 0x1C);
    descriptor.position[0] = *(s16 *)scenePoint;
    descriptor.position[1] = *(s16 *)(scenePoint + 2);
    descriptor.position[2] = *(s16 *)(scenePoint + 4);
    func_150A8050((f32 *)matrix, *(f32 *)(scenePoint + 0xC), *(f32 *)(scenePoint + 0x10), 0.0f);
    matrixTransformPoint(matrix, 0.0f, 0.0f, -500.0f, &descriptor.target[0], &descriptor.target[1],
                         &descriptor.target[2]);
    descriptor.target[0] += descriptor.position[0];
    descriptor.target[1] += descriptor.position[1];
    descriptor.target[2] += descriptor.position[2];
    params.values[1] = *(s16 *)(scenePoint + 6);
    params.values[0] = params.values[1];
    params.values[3] = *(s16 *)(scenePoint + 8);
    params.values[2] = params.values[3];
    params.values[6] = ((*(u32 *)(scenePoint + 0x20) >> 8) & 0xFF) * D_800965D4;
    params.values[7] = (*(u32 *)(scenePoint + 0x20) & 0xFF) * D_800965D4;
    index = (*(u32 *)(scenePoint + 0x18) >> 24) & 0xFF;
    descriptor.kind = D_8009658C[index];
    descriptor.flags = D_800965A0[index] + 3;
    descriptor.lifetime = 0x12C;
    descriptor.callback0 = 0;
    descriptor.callback1 = 0;
    descriptor.colors[0] = *(u32 *)(scenePoint + 0x18) & 0xFF;
    descriptor.colors[1] = (*(u32 *)(scenePoint + 0x18) >> 8) & 0xFF;
    descriptor.colors[2] = (*(u32 *)(scenePoint + 0x18) >> 16) & 0xFF;
    descriptor.colors[3] = 0xFF;
    descriptor.field14 = 0.0f;
    descriptor.field18 = 0.0f;
    descriptor.scales[0] = 1.0f;
    descriptor.scales[1] = 1.0f;
    descriptor.scales[2] = 1.0f;
    descriptor.channels[1] = 0xFF;
    descriptor.channels[0] = 0xFF;
    descriptor.channels[2] = 0;
    descriptor.channels[3] = 6;
    descriptor.mode = 3;
    params.colors[0] = 0;
    params.colors[1] = 0;
    params.colors[2] = 0;
    params.colors[3] = 0;
    params.multiplier = 1.0f;
    params.values[4] = D_800965D8;
    params.values[5] = D_800965DC;
    params.values[8] = D_800965E0;
    if (hasRegion) {
        collisionSelectSet(0);
        descriptor.region = collisionLeafAt((s32)descriptor.position[0], (s32)descriptor.position[2]);
    } else {
        descriptor.region = 0;
        hasRegion = 0;
    }
    params.state = 0;
    options = (*(u32 *)(scenePoint + 0x20) >> 16) & 0xFF ? 0x10 : 0;
    options = (hasRegion ? 0x1000000 : 0) | 0x2006 | options | 0x40000 | 0x80000 | 0x10000 | 0x400000;
    descriptor.options = options;
    switch (kind) {
    case 8: {
        f32 extra[4];
        s32 result;
        s32 pad8[2];

        extra[0] = D_80096630;
        extra[1] = D_80096634;
        extra[2] = 0.0f;
        extra[3] = D_80096638;
        result = func_151407D0(&params, 0x70, &descriptor, 0, 0x29, 0, 0, -1, 0xFF, 1);
        if (result != 0) {
            func_10022EC0((u8 *)result + 0x170, extra, 0x10);
        }
        break;
    }
    case 1:
    case 2:
    case 3:
    case 4:
        params.state = D_800965B0[kind];
        func_151407D0(&params, 0x60, &descriptor, 0, 0, 0, 0, -1, 0xFF, 1);
        break;
    case 9:
    case 10:
    case 11:
    case 12:
        params.state = D_800965A0[kind];
        func_151407D0(&params, 0x60, &descriptor, 0, 0, 0, 0, -1, 0xFF, 1);
        break;
    case 5:
    case 6:
    case 7: {
        s32 states[3] = { 0xC, 0xD, 0xE };

        params.state = states[kind - 5];
        func_151407D0(&params, 0x60, &descriptor, 0, 0, 0, 0, -1, 0xFF, 1);
        break;
    }
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18: {
        s32 result;
        D9EBeamTarget beamTarget;
        u8 ids[6] = { 2, 3, 4, 5, 6, 7 };

        beamTarget.object = placedObjectFindById(ids[kind - 13]);
        if (beamTarget.object == NULL) {
            return 1;
        }
        beamTarget.field0 = -80.0f;
        beamTarget.field4 = fabsf(D_8009663C);
        beamTarget.position[0] = *(s16 *)(beamTarget.object + 0x10);
        beamTarget.position[1] = *(s16 *)(beamTarget.object + 0x12);
        beamTarget.position[2] = *(s16 *)(beamTarget.object + 0x14);
        params.state = 0;
        result = func_151407D0(&params, 0x78, &descriptor, 0x25, 0, 0, 0, -1, 0xFF, 1);
        if (result != 0) {
            func_10022EC0((u8 *)result + 0x170, &beamTarget, 0x18);
        }
        break;
    }
    case 19:
        params.state = 0x11;
        descriptor.options = options & ~2;
        func_151407D0(&params, 0x60, &descriptor, 0, 0, 0, 0, -1, 0xFF, 1);
        break;
    default:
        func_151407D0(&params, 0x60, &descriptor, 0, 0, 0, 0, -1, 0xFF, 1);
        break;
    }
    return 1;
}
