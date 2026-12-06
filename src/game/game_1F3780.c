#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1F3780.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_model_anchor_owner_cores.md
 *
 * TODO: Implement these source-unit functions:
 * - func_151C62D0
 * - func_151C6A28
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
f32 fabsf(f32);
#pragma intrinsic(fabsf)
void actorGetFacingBasis(void *, void *, void *, void *, f32);
s32 func_1514654C(void *, s32, s32, void **, void **, s32);
void *func_151C229C(Vec3f *, Vec3f *, s32, Vec3f *, u8, s32, f32, f32, f32, f32, f32, u8, u8 *, u8, u8, u8, u8, u8, u8, s8, s32, f32, u8, s8, s32, u8, s32);
void func_151D5174(void *, void *, void *, void *, void *, void *, void *, Vec3f **, Vec3f **, void *);
s32 func_15142A5C(void *);
void matrixTransformOffsets(s32 *, s32 *, s32, s32);
void func_151D4408(void *, void *, s32, void *, f32, s32, s32);
void func_151D5148(void *);
void func_151C6D70(s32, u8, s32, s16, u8, s32);
f32 randomUnitFloat(void);

typedef struct D9NDescriptor {
    u8 flags;
    u8 pad1;
    s16 timer;
    u8 level;
    u8 playerMask;
    s8 updateIndex;
    u8 pad7;
} D9NDescriptor;

void *func_151D8868(D9NDescriptor *, s32, u8, s32);
extern s32 D_800AAB00[];
extern f32 D_800AAB08[];
extern u8 D_800AAB20[];
extern Vec3f D_800AAB38[], D_800AAB50[];
extern Vec3f D_800AAB68[];
extern f32 D_800AABF8;
extern f32 D_800AABFC;
extern f32 D_800AAC00;
extern s32 maxPlayerIndex;
extern u8 splitScreenEffectShift;

void *func_151C62D0(struct127 *actor, u8 arg1, u8 arg2, s32 arg3, s16 arg4, u8 arg5, s32 arg6) {
    Vec3f position;
    Vec3f direction;
    Vec3f target;
    Vec3f resultPosition;
    Vec3f resultDirection;
    Vec3f side;
    Vec3f first;
    Vec3f second;
    s32 transform;
    s32 matrix;
    Vec3f *positionPtr;
    Vec3f *directionPtr;
    Vec3f up;

    if (actor == NULL) {
        return NULL;
    }
    if (arg1 >= 2) {
        return NULL;
    }
    if (func_15142A5C(actor) != 0) {
        return NULL;
    }
    func_151D5148(actor);
    if (!arg2) {
        actorGetFacingBasis(actor, &direction, &side, &up, D_800AABF8);
    }
    matrix = (s32)actor->matrices;
    if (matrix != 0) {
        s32 inputs[5];
        f32 *outputs[5];

        transform = D_800AAB00[arg1] + matrix;
        outputs[0] = &position.x;
        outputs[1] = &first.x;
        outputs[2] = &second.x;
        outputs[3] = &target.x;
        outputs[4] = &direction.x;
        inputs[0] = (s32)&(*(Vec3f (*)[])D_800AAB08)[arg1];
        inputs[1] = (s32)&D_800AAB38[arg1];
        inputs[2] = (s32)&D_800AAB50[arg1];
        inputs[3] = (s32)&D_800AAB68[arg1];
        inputs[4] = (s32)&(*(Vec3f (*)[])D_800AAB20)[arg1];
        if (arg3 != 0) {
            if (func_1514654C(actor, arg3, 0, (void **)inputs, (void **)outputs, arg2 ? 5 : 4) == 0) {
                return NULL;
            }
        } else {
            matrixTransformOffsets(inputs, (s32 *)outputs, transform, arg2 ? 5 : 4);
        }
        second.x -= first.x;
        second.y -= first.y;
        second.z -= first.z;
        if (arg2) {
            direction.x -= position.x;
            direction.y -= position.y;
            direction.z -= position.z;
        }
    } else {
        f32 sideZ;
        f32 sideX;
        f32 offset;

        if (arg2) {
            return NULL;
        }
        if (D_800AABFC < fabsf(direction.x) || D_800AABFC < fabsf(direction.z)) {
            f32 scale;

            scale = 1.0f / sqrtf(direction.x * direction.x + direction.z * direction.z);
            sideZ = direction.z * scale;
            sideX = -direction.x * scale;
        } else {
            sideZ = 1.0f;
            sideX = 0.0f;
        }
        if (arg1) {
            offset = 34.0f;
        } else {
            offset = -34.0f;
        }
        position.x = actor->x_position + offset * sideX;
        position.y = actor->y_position + 49.0f;
        position.z = actor->z_position + offset * sideZ;
        target = position;
    }
    func_151D5174(actor, &position, &direction, &side, &up, &resultPosition, &resultDirection,
                  &positionPtr, &directionPtr, &target);
    if (actor->camera != NULL) {
        D9NDescriptor descriptor;

        descriptor.flags = 1;
        descriptor.timer = (randomU32() % 11U) + 11;
        descriptor.playerMask = 1 << actor->camera->playerIndex;
        descriptor.level = (randomU32() % 1U) + 8;
        descriptor.updateIndex = -1;
        func_151D8868(&descriptor, 0, 0xFF, 1);
    }
    if (actor->matrices != NULL && (actor->hiddenFromPlayerMask & 0xF) != 0xF) {
        s32 mask;
        u32 shift;

        if (arg2 || (maxPlayerIndex < 2 && (randomU32() & 1))) {
            func_151D3F14(&position, arg5, arg6);
        }
        if ((arg2 || maxPlayerIndex < 2) && (randomU32() & 1)) {
            func_151D4408(&first, &second, transform, actor, 1.0f, arg5, arg6);
        }
        mask = 1;
        for (shift = splitScreenEffectShift; shift > 0; shift--) {
            mask |= 1 << shift;
        }
        if (arg2 || !(randomU32() & mask)) {
            func_151C6D70((s32)actor, arg1, (s32)&position, arg4, arg5, arg6);
        }
    }
    return func_151C229C(&target, &direction, (s32)positionPtr, directionPtr, 1, 0, 300.0f,
                         D_800AAC00, randomUnitFloat() * 10.0f + 25.0f,
                         randomUnitFloat() * 150.0f + 400.0f, 50.0f,
                         randomU32() % 156U + 100, (u8 *)actor, arg2 ? 0 : 1, arg2 ? 0 : 1,
                         arg2 ? 0 : 1, 8, arg2 ? 0 : 1, 1, 0, 0x1A, 0.0f, 0xFF, -1, 0, arg5,
                         arg6);
}
void func_151C69CC();

void func_151C6974(s32 arg0, s32 arg1, s32 arg2) {
    func_151C69CC(arg0, arg2, 0, arg2);
}
void func_151C69A0(s32 arg0, s32 arg1, s32 arg2) {
    func_151C69CC(arg0, arg2, 1, arg2);
}
void matrixTransformOffset(f32 *, f32 *, s32);
void *func_15102B38(s32, u8, s32, s32, f32 *, s16, u8, f32, s32, u8, s32, s16, u8, s32);
extern f32 D_800AAC10;
extern f32 D_800AAC14;
extern f32 D_800AAC18;
extern f32 D_800AAC1C;
extern f32 D_800AAC20;

void func_151C69CC(arg0, arg1, arg2)
s32 arg0;
s32 arg1;
u8 arg2;
{
    s32 matrixAddress;

    matrixAddress = *(s32 *)((u8 *)arg0 + 0x1D4) + D_800AAB00[arg2];
    matrixTransformOffset((f32 *)((u8 *)D_800AAB08 + (arg2 * 0xC)), (f32 *)arg1,
                   matrixAddress);
}

typedef struct Game1F3780EffectPacket {
    u8 pad0[8];
    Vec3f position;
    u8 pad14[0x18];
    Vec3f end;
    u8 pad38[0x21];
    u8 count;
    u8 pad5A[0xA];
} Game1F3780EffectPacket;

void func_150F7470(Vec3f *, Vec3f *, s32, Vec3f *, u8, s32, f32, f32, f32, u8 *, u8, u8, u8, u8, s32, s8, s32, u8, u8, s32);
s32 effectListFindByKind(void *, s16, void **);
extern f32 D_800AAC08, D_800AAC0C;

void func_151C6A28(void *arg0, u8 arg1, u8 arg2, s32 arg3) {
    Vec3f first;
    Vec3f second;
    Vec3f third;
    s32 transform;
    s32 inputs[3];
    f32 *outputs[3];
    s32 matrix;

    if (arg0 == NULL) {
        return;
    }
    if (arg1 >= 2) {
        return;
    }
    if (func_15142A5C(arg0) != 0) {
        return;
    }
    func_151D5148(arg0);
    matrix = *(s32 *)((u8 *)arg0 + 0x1D4);
    if (matrix != 0) {
        transform = D_800AAB00[arg1] + matrix;
        inputs[0] = (s32)&((Vec3f *)D_800AAB08)[arg1];
        inputs[1] = (s32)&D_800AAB38[arg1];
        inputs[2] = (s32)&D_800AAB50[arg1];
        outputs[0] = &first.x;
        outputs[1] = &second.x;
        outputs[2] = &third.x;
        matrixTransformOffsets(inputs, (s32 *)outputs, transform, 3);
        third.x -= second.x;
        third.y -= second.y;
        third.z -= second.z;
    } else {
        return;
    }
    {
        Vec3f position;
        void *entry;
        u8 *object;
        u8 *state;
        Game1F3780EffectPacket *original;
        s32 mode;
        f32 deltaZ; /* beside packet, not deltaX/deltaY: the frame has one more word above packet than below it */
        Game1F3780EffectPacket packet;

        func_151D3F14(&first, arg2, arg3);
        func_151D4408(&second, &third, transform, arg0, 1.0f, arg2, arg3);
        func_151C6D70((s32)arg0, arg1, (s32)&first, -1, arg2, arg3);
        if (effectListFindByKind(*(void **)((u8 *)arg0 + 0x2F4), 0x1B, &entry) == 0) {
            return;
        }
        object = *(u8 **)((u8 *)entry + 0x10);
        state = *(u8 **)((u8 *)entry + 0x10) + 0x28; // FAKE: re-reads entry+0x10 (one lw at 0x151C6BBC feeds object and, via addiu at 0x151C6BC4, state); state = object + 0x28 grows the frame 0x130 -> 0x138
        if (!(object[0x9C] & 1)) {
            return;
        }
        original = (Game1F3780EffectPacket *)(state + 0x10);
        if (state[0x69] == 0) {
            return;
        }
        if (original->count >= 2) {
            f32 deltaX, deltaY;

            deltaX = original->position.x - first.x;
            deltaY = original->position.y - first.y;
            deltaZ = original->position.z - first.z;
            position.x = deltaX * 1.1f + first.x;
            position.y = deltaY * 1.1f + first.y;
            position.z = deltaZ * 1.1f + first.z;
        } else {
            position = original->position;
        }
        packet = *original;
        packet.end = position;
        if (original->count >= 2) {
            mode = 0;
        } else {
            mode = 1;
        }
        func_150F7470(&first, NULL, 0, NULL, 0, (s32)&packet,
                      D_800AAC08, D_800AAC0C, 500.0f, arg0,
                      0, mode, 1, 0, 0x1A, -1, 0, 1, arg2, arg3);
    }
}

void func_151C6D70(s32 arg0, u8 arg1, s32 arg2, s16 arg3, u8 arg4,
                   s32 arg5) {
    f32 values[2];
    f32 angle;
    u32 random1;
    u32 random0;

    values[1] = (randomUnitFloat() * D_800AAC10) + D_800AAC14;
    values[0] = (randomUnitFloat() * D_800AAC18) + D_800AAC1C;
    random0 = randomU32();
    /* Range form shared with the other func_15102B38 callers; here lo == hi == 0xFF. */
    random1 = randomU32();
    angle = randomUnitFloat();
    func_15102B38(arg0, (u32)D_800AAB00[arg1] >> 6,
                  (s32)((u8 *)D_800AAB08 + arg1 * 0xC), (s32)(D_800AAB20 + arg1 * 0xC), values,
                  (random0 % 4U) + 6,
                  (random1 % 1U) + 0xFF, (angle * 270.0f) + D_800AAC20,
                  arg2, 0xFF, 0, arg3, arg4, arg5);
}
