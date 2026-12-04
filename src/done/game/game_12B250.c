#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_12B250.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_slot_motion_attachment_groups.md
 */

void actorGetFacingBasis(void *, void *, void *, void *, f32);
f32 randomUnitFloat(void);
s32 func_151C229C(Vec3f *, Vec3f *, s32, Vec3f *, u8, s32, f32, f32, f32, f32, f32, u8, void *, u8, u8, u8, u8, u8, u8, s8, s32, f32, u8, s8, s32, u8, s32);
extern f32 D_800A1F94;
extern f32 D_800A1F98;
extern s32 currentLevel;

s32 func_150FDDA0(void *arg0, u8 arg1, s32 arg2) {
    u32 random;
    Vec3f up;
    Vec3f origin;
    Vec3f forward;
    Vec3f position;
    s32 pad[2];
    f32 speed;
    f32 size;

    if (arg0 == 0) {
        return 0;
    }
    actorGetFacingBasis(arg0, &forward, &up, 0, 0.0f);
    func_150FDF38(arg0, arg1, arg2, &origin, &position);
    size = randomUnitFloat();
    speed = randomUnitFloat();
    random = randomU32();
    return func_151C229C(&position, 0, (s32)&position, &forward,
                          0, 0, 300.0f, D_800A1F94,
                          (size * 10.0f) + 25.0f,
                          (speed * 201.0f) + D_800A1F98, 50.0f,
                          (random % 56U) + 0xC8, arg0, 1, 1, 0, 0xFF,
                          1, 1, 0, currentLevel == 0x2B ? 0x27 : 0x1A,
                          0.0f, 0xFF, -1, 0, arg1, arg2);
}

void matrixTransformOffsets(f32 **, f32 **, s32, s32);
void func_151D3E6C(void *, void *, void *, s32);
void func_150FE0B8(u8 *, Vec3f *, u8, s32);
void func_150FE288(void *);
extern Vec3f D_800A1F70;
extern Vec3f D_800A1F88;
extern u8 D_80088B80;

void func_150FDF38(void *arg0, u8 arg1, s32 arg2,
                   Vec3f *arg3, Vec3f *arg4) {
    Vec3f input;
    Vec3f output;
    f32 *sources[2];
    f32 *targets[2];

    if (arg0 == 0) {
        return;
    }
    if (*(s32 *)((u8 *)arg0 + 0x1D4) != 0) {
        sources[0] = &D_800A1F70.x;
        sources[1] = &D_800A1F88.x;
        targets[0] = &input.x;
        targets[1] = &output.x;
        matrixTransformOffsets(sources, targets,
                      *(s32 *)((u8 *)arg0 + 0x1D4) + (D_80088B80 << 6), 2);
    } else {
        input.x = *(f32 *)((u8 *)arg0 + 0x14);
        input.y = *(f32 *)((u8 *)arg0 + 0x18) + 56.0f;
        input.z = *(f32 *)((u8 *)arg0 + 0x1C);
        output = input;
    }
    func_151D3E6C(arg0, &input, &output,
                   currentLevel == 0x2B ? 0x28 : 0x1E);
    func_151D3F14(&input, arg1, arg2);
    func_150FE0B8(arg0, &input, arg1, arg2);
    func_150FE288(arg0);
    if (arg3 != 0) {
        *arg3 = input;
    }
    if (arg4 != 0) {
        *arg4 = output;
    }
}
void *func_15102B38(void *, u8, Vec3f *, Vec3f *, f32 *, s16, u8, f32, s32, u8, s32, s16, u8, s32);
extern Vec3f D_800A1F7C;
extern f32 D_800A1F9C;
extern f32 D_800A1FA0;
extern f32 D_800A1FA4;

void func_150FE0B8(u8 *arg0, Vec3f *arg1, u8 arg2, s32 arg3) {
    f32 values[2];
    u8 mask;
    u8 *object;
    u32 random1;
    u32 random0;

    if ((*(s32 *)(arg0 + 0x1D4) != 0) && ((arg0[0x74] & 0xF) != 0xF)) {
        values[1] = (randomUnitFloat() * 1.5f) + 2.0f;
        values[0] = (randomUnitFloat() * D_800A1F9C) + D_800A1FA0;
        object = *(u8 **)(arg0 + 0x31C);
        if ((object != 0) && (object[0x197] != 0) &&
            ((object = *(u8 **)(arg0 + 0x318)) != 0)) {
            mask = ~(1 << object[0x23D]) & 0xFF;
        } else {
            mask = 0xFF;
        }
        random0 = randomU32();
        random1 = randomU32();
        func_15102B38(arg0, D_80088B80, &D_800A1F70,
                       &D_800A1F7C, values,
                       (random0 % 5U) + 6, (random1 % 101U) + 0x9B,
                       (randomUnitFloat() * 199.0f) + D_800A1FA4,
                       (s32)arg1, mask, 0, -1, arg2, arg3);
    }
}
void actorBoneOffsetPosition(void *, f32 *, f32 *, u8, f32);

void func_150FE248(void *arg0, s32 arg1, f32 *arg2) {
    actorBoneOffsetPosition(arg0, arg2, &D_800A1F70.x, D_80088B80, 0.0f);
}
/* The 8-byte descriptor func_151D8868 takes (game_205C90.c Game205C90Descriptor). */
typedef struct Game12B250Descriptor {
    u8 flags;
    u8 pad1;
    s16 timer;
    u8 level;
    u8 playerMask;
    s8 updateIndex;
    u8 pad7;
} Game12B250Descriptor;

void *func_151D8868(Game12B250Descriptor *, s32, u8, s32);

void func_150FE288(void *arg0) {
    Game12B250Descriptor descriptor;

    if (*(void **)((u8 *)arg0 + 0x318) != 0) {
        descriptor.flags = 1;
        descriptor.timer = (randomU32() % 9U) + 0xF;
        descriptor.playerMask = 1 << *(u8 *)((u8 *)*(void **)((u8 *)arg0 + 0x318) + 0x23D);
        descriptor.level = (randomU32() & 3) + 3;
        descriptor.updateIndex = -1;
        func_151D8868(&descriptor, 0, 0xFF, 1);
    }
}
