#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1312F0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_directly_called_families.md
 */

/* 0x24-byte result: collisionHitFromState initializes through the pointer at 0x20. */
typedef struct Game1312F0Hit {
    f32 height;
    s16 vertices[3][3];
    u8 pad16[2];
    s32 owner;
    u8 flags;
    u8 kind;
    u8 pad1E[2];
    void *record;
} Game1312F0Hit;
s32 collisionFindGround(void *, u16, f32, void *);
void collisionHitFromState(void *, s32);
void func_15055A2C(s32, f32, f32, f32, s32);
f32 func_150ADA68(void);
void *func_150E7FEC(f32, u8, s32, f32 *, s16, u8, u8, u8, u8, u8, u8, s32);
void func_150E83AC(void *, s16, u8, s32);
void *func_151541B8(void *, f32, f32, f32, f32, u8, s32);
void func_151D40D4(void *, s32, s32, s32, s32, s32, s32, s32);
void func_151D5334(void *, f32, f32, f32, u8, u8, s32);
void func_151D5514(f32 *, u8, s32);

void func_15103E40(s32 arg0, s32 arg1, Vec3f *arg2, u8 arg3, s32 arg4, u8 arg5, s32 arg6) {
    Vec3f impact;
    u8 hit_valid;
    Vec3f top;
    Game1312F0Hit hit;
    s32 effect0;
    s32 effect1;

    if (arg0 != 0) {
        hit_valid = 0;
        func_151D3FF4(&arg2->x, arg5, arg6);
        top.x = arg2->x;
        top.y = arg2->y + 100.0f;
        top.z = arg2->z;
        collisionHitFromState(&hit, arg1);
        if ((collisionFindGround(&top, 0, arg2->y - 100.0f, &hit) != 0) && (hit.flags & 1)) {
            impact.x = top.x;
            hit_valid = 1;
            impact.y = hit.height;
            impact.z = top.z;
            func_150E7FEC((func_150ADA68() * 125.0f) + 204.0f, (func_150ADA20() % 101U) + 0x9B, (s32)hit.vertices, &impact.x, (func_150ADA20() % 302U) + 0x1F4, 0, 1, 0, 0, 0, arg5, 0);
        }
        func_150E83AC((hit_valid != 0) ? &impact : arg2, (s16)((func_150ADA20() % 62U) + 0x78), arg5, arg6);
        func_151D5404(arg2, 506.0f, 1013.0f, 0.0009871669f, 0xF, 0x14, arg5, arg6);
        func_151D5334(arg2, 506.0f, 1013.0f, 0.0009871669f, 5, arg5, arg6);
        func_151D5514(&arg2->x, arg5, arg6);
        if (arg3 != 0) {
            if (arg3 == 2) {
                effect0 = 0x42;
                effect1 = 0x41;
            } else {
                effect0 = 0x2B;
                effect1 = 0x2A;
            }
            func_151D40D4(arg2, 0, arg0, arg1, 0, effect0, effect1, arg4);
        }
        func_15055A2C(0, arg2->x, arg2->y, arg2->z, 1);
        func_151541B8(arg2, (func_150ADA68() * 4.0f) + 12.0f, 1.6409999f, (f32)((func_150ADA20() % 56U) + 0xC8), 0.0f, arg5, arg6);
    }
}
