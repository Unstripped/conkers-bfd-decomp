// func_150130B4 (src/game/game_40490.c): stage 6: full=10 text=2 reloc=8 shape=10; D9M lever pass (base d8d17e39). Fixed (182->10): T1 ternary in its own holder (options var, v1) and the final OR stored straight to descriptor.options with case 19 'descriptor.options &= ~2' (the local-aggregate field is the uopt candidate that colours t1); D_800965D4 as C literal 0.003921569f (ROM 0x3B808081 = 1/255, loads with the node-start constants -> f2, 1.0f f0); index = *(u32 *)(scenePoint + 0x18) >> 24 without '& 0xFF' (the mask burned one ring temp); block-scoped 'f32 matrix[4][4]' from descriptor.position[0] through the target adds (.bgnb after kind's lw fixes the prologue order; .endb after the adds fixes the post-call block). reloc=8 = own .rodata/.data (jtbl_800965E4 19 entries, literal D_800965D4, $$222 states {C,D,E} -> D_80096580, ids u8 {2..7} -> D_80082E98). Remaining text=2: 'move a0,zero' for collisionSelectSet(0) is hoisted by as1 from the hasRegion arm to 0x1D4 (target keeps it before the jal at 0x340). as1probe: a .livereg with $4 live anywhere on the else path up to the switch 'j $15' (records 270-313) gives text=0; probes at case labels, labels/noops/alias in the arm, block scopes around the if and a block local in the arm do not. Next: find C that makes as1 see a0 live between the else arm and the jtbl dispatch.
#include "types.h"
#include "game_functions.h"

typedef struct D9MBeamDescriptor {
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
} D9MBeamDescriptor;

typedef struct D9MBeamParameters {
    /* 0x00 */ f32 values[9];
    /* 0x24 */ s32 handles[4];
    /* 0x34 */ s32 links[4];
    /* 0x44 */ s32 count;
    /* 0x48 */ f32 multiplier;
    /* 0x4C */ s16 angles[4];
    /* 0x54 */ u8 colors[4];
    /* 0x58 */ u8 state;
    /* 0x59 */ s8 mode;
} D9MBeamParameters;

typedef struct D9MBeamTarget {
    /* 0x00 */ f32 field0;
    /* 0x04 */ f32 field4;
    /* 0x08 */ u8 *object;
    /* 0x0C */ f32 position[3];
} D9MBeamTarget;

extern s32 D_8009658C[];
extern s32 D_800965A0[];
extern s32 D_800965B0[];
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
    D9MBeamParameters params;
    D9MBeamDescriptor descriptor;
    s32 kind;
    u32 options;
    u8 hasRegion;
    u8 index;

    scenePoint[0x16] |= 4;
    hasRegion = (*(u32 *)(scenePoint + 0x20) >> 24) & 0xFF;
    kind = *(s32 *)(scenePoint + 0x1C);
    {
        f32 matrix[4][4];

        descriptor.position[0] = *(s16 *)scenePoint;
        descriptor.position[1] = *(s16 *)(scenePoint + 2);
        descriptor.position[2] = *(s16 *)(scenePoint + 4);
        func_150A8050((f32 *)matrix, *(f32 *)(scenePoint + 0xC), *(f32 *)(scenePoint + 0x10), 0.0f);
        matrixTransformPoint(matrix, 0.0f, 0.0f, -500.0f, &descriptor.target[0], &descriptor.target[1],
                             &descriptor.target[2]);
        descriptor.target[0] += descriptor.position[0];
        descriptor.target[1] += descriptor.position[1];
        descriptor.target[2] += descriptor.position[2];
    }
    params.values[1] = *(s16 *)(scenePoint + 6);
    params.values[0] = params.values[1];
    params.values[3] = *(s16 *)(scenePoint + 8);
    params.values[2] = params.values[3];
    params.values[6] = ((*(u32 *)(scenePoint + 0x20) >> 8) & 0xFF) * 0.003921569f;
    params.values[7] = (*(u32 *)(scenePoint + 0x20) & 0xFF) * 0.003921569f;
    index = *(u32 *)(scenePoint + 0x18) >> 24;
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
    descriptor.options = (hasRegion ? 0x1000000 : 0) | 0x2006 | options | 0x40000 | 0x80000 | 0x10000 | 0x400000;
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
        D9MBeamTarget beamTarget;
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
        descriptor.options &= ~2;
        func_151407D0(&params, 0x60, &descriptor, 0, 0, 0, 0, -1, 0xFF, 1);
        break;
    default:
        func_151407D0(&params, 0x60, &descriptor, 0, 0, 0, 0, -1, 0xFF, 1);
        break;
    }
    return 1;
}
