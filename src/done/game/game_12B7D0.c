#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_12B7D0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_slot_motion_attachment_groups.md
 */

f32 randomUnitFloat();
void actorGetFacingBasis(void *, void *, void *, void *, f32);
s32 func_151C229C(Vec3f *, Vec3f *, s32, s32, u8, s32, f32, f32, f32, f32, f32, u8, void *, u8, u8, u8, u8, u8, u8, s8, s32, f32, u8, s8, s32, u8, s32);
extern f32 D_800A1FEC;

s32 func_150FE320(void *arg0, u8 arg1, s32 arg2) {
    u32 random;
    Vec3f up;
    Vec3f origin;
    Vec3f position;
    Vec3f forward;
    s32 pad;
    f32 speed;
    f32 size;

    if (arg0 == 0) {
        return 0;
    }
    actorGetFacingBasis(arg0, &forward, &up, 0, 0.0f);
    func_150FE49C(arg0, arg1, arg2, &origin, &position);
    size = randomUnitFloat();
    speed = randomUnitFloat();
    random = randomU32();
    return func_151C229C(&position, &forward, 0, 0, 0, 0, 300.0f, D_800A1FEC,
                          (size * 10.0f) + 25.0f, (speed * 200.0f) + 600.0f,
                          50.0f, (random % 56U) + 0xC8, arg0,
                          1, 1, 0, 0xFF, 1, 1, 0, 0x23, 0.0f, 0xFF, -1,
                          0, arg1, arg2);
}

void matrixTransformOffsets(f32 **, f32 **, s32, s32);
void func_151D3E6C(void *, void *, void *, s32);
void func_150FE604(void *, Vec3f *, u8, s32);
void func_150FE7D4(void *);
extern Vec3f D_800A1FC8;
extern Vec3f D_800A1FD4;
extern u8 D_80088B94;

void func_150FE49C(void *arg0, u8 arg1, s32 arg2,
                   Vec3f *arg3, Vec3f *arg4) {
    Vec3f input;
    Vec3f output;
    f32 *sources[2];
    f32 *targets[2];

    if (arg0 == 0) {
        return;
    }
    if (*(s32 *)((u8 *)arg0 + 0x1D4) != 0) {
        sources[0] = &D_800A1FC8.x;
        sources[1] = &D_800A1FD4.x;
        targets[0] = &input.x;
        targets[1] = &output.x;
        matrixTransformOffsets(sources, targets,
                      *(s32 *)((u8 *)arg0 + 0x1D4) + (D_80088B94 << 6), 2);
    } else {
        input.x = *(f32 *)((u8 *)arg0 + 0x14);
        input.y = *(f32 *)((u8 *)arg0 + 0x18) + 70.0f;
        input.z = *(f32 *)((u8 *)arg0 + 0x1C);
        output = input;
    }
    func_151D3E6C(arg0, &input, &output, 0x23);
    func_151D3F14(&input, arg1, arg2);
    func_150FE604(arg0, &input, arg1, arg2);
    func_150FE7D4(arg0);
    if (arg3 != 0) {
        *arg3 = input;
    }
    if (arg4 != 0) {
        *arg4 = output;
    }
}
void *func_15102B38(void *, u8, Vec3f *, Vec3f *, f32 *, s16, u8, f32, s32, u8, s32, s16, u8, s32);
extern Vec3f D_800A1FE0;

void func_150FE604(void *arg0, Vec3f *arg1, u8 arg2, s32 arg3) {
    f32 values[2];
    u8 mask;
    u8 *object;
    u32 random1;
    u32 random0;

    if ((*(s32 *)((u8 *)arg0 + 0x1D4) != 0) && ((((u8 *)arg0)[0x74] & 0xF) != 0xF)) {
        values[1] = (randomUnitFloat() * 2) + 3.7099998f;
        values[0] = (randomUnitFloat() * 15.0f) + 35.0f;
        object = *(u8 **)((u8 *)arg0 + 0x31C);
        if ((object != 0) && (object[0x197] != 0) &&
            ((object = *(u8 **)((u8 *)arg0 + 0x318)) != 0)) {
            mask = ~(1 << object[0x23D]) & 0xFF;
        } else {
            mask = 0xFF;
        }
        random0 = randomU32();
        random1 = randomU32();
        func_15102B38(arg0, D_80088B94, &D_800A1FC8,
                       &D_800A1FE0, values,
                       (random0 % 3U) + 4, (random1 % 56U) + 0xC8,
                       (randomUnitFloat() * 301.0f) + 500.0f,
                       (s32)arg1, mask, 0, -1, arg2, arg3);
    }
}
void actorBoneOffsetPosition(void *, f32 *, f32 *, u8, f32);

void func_150FE794(void *arg0, s32 arg1, f32 *arg2) {
    actorBoneOffsetPosition(arg0, arg2, &D_800A1FC8.x, D_80088B94, 0.0f);
}
/* The 8-byte descriptor func_151D8868 takes (game_205C90.c Game205C90Descriptor). */
typedef struct Game12B7D0Descriptor {
    u8 flags;
    u8 pad1;
    s16 timer;
    u8 level;
    u8 playerMask;
    s8 updateIndex;
    u8 pad7;
} Game12B7D0Descriptor;

void *func_151D8868(Game12B7D0Descriptor *, s32, u8, s32);

void func_150FE7D4(void *arg0) {
    Game12B7D0Descriptor descriptor;

    if (*(void **)((u8 *)arg0 + 0x318) != 0) {
        descriptor.flags = 1;
        descriptor.timer = (randomU32() % 13U) + 0x14;
        descriptor.playerMask = 1 << *(u8 *)((u8 *)*(void **)((u8 *)arg0 + 0x318) + 0x23D);
        randomU32();
        descriptor.level = 8;
        descriptor.updateIndex = -1;
        func_151D8868(&descriptor, 0, 0xFF, 1);
    }
}
