#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_3C740.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_scene_setup_emission_controller.md
 *
 * TODO: Implement these source-unit functions:
 * - func_1500F40C
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

void *func_1513C5B0(s32, s32, u8, u8, f32, f32, f32, f32, f32, u8, u8, s32, u8, s32);
s32 func_151EF610(void);

typedef struct {
    s32 flags;
    s16 duration;
    u8 type, mode;
    s32 field8, fieldC;
    u8 selector, alpha, red, green, blue, flag15, flag16, flag17;
    s32 field18, field1C;
    u8 field20;
    s16 field22, field24;
} Game3C740Packet;

s32 func_1500F290(f32 arg0, f32 arg1, f32 arg2) {
    Game3C740Packet packet;
    s32 rand;

    packet.type = 0x38;
    packet.field8 = 0;
    rand = func_151EF610();
    packet.fieldC = (rand % 4096) + 0x4000;
    packet.flags = 0x20014;
    packet.duration = 1;
    packet.selector = 0xFF;
    packet.alpha = 0xFF;
    packet.red = 0;
    packet.green = 0;
    packet.blue = 0;
    packet.flag15 = 0xFF;
    packet.field18 = 0x30001;
    return (s32)func_1513C5B0((s32)&packet, 0, 0, 0, arg0, arg1, arg2, 110.0f, 110.0f, 0, 0, 0, 0xFF, 0);
}
typedef struct {
    u8 pad0[0x28];
    s16 field_28;
    s16 field_2A;
    s16 field_2C;
    s16 field_2E;
    s8 field_30;
} Game3C740Object;


void func_1500F378(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    Game3C740Object *temp_v0;

    temp_v0 = effectTimedCreateNoDraw((s16)((func_150ADA20() & 0x7F) + 0xA), 1, -1, 1, 0, 0xA, 0xFF, 0);
    if (temp_v0 != 0) {
        temp_v0->field_28 = (s16)arg0;
        temp_v0->field_2A = (s16)arg1;
        temp_v0->field_2C = (s16)arg2;
        temp_v0->field_2E = (s16)arg3;
        temp_v0->field_30 = 1;
    }
}

typedef struct D3HPathSegment {
    s16 angle, field2, field4, field6;
    f32 x, y, z;
    f32 dx, dy, dz;
    f32 field20, field24, field28, field2C, field30, field34;
    s16 field38, field3A;
    f32 field3C, field40;
    s16 field44, field46;
    s32 field48, field4C;
} D3HPathSegment;

f32 func_150484A0(f32, f32);
void func_15189900(void *, u8);
extern s32 D_800D98D0[];

void func_1500F40C(void) {
    func_1500F378(0x1612, -0x553, -0x2DC, -0x69F);
    func_1500F378(0x1633, -0x553, -0x3C2, -0x69F);
    D_800D98D0[0] = func_1500F290(4054.0f, -1692.0f, 0.0f);
    D_800D98D0[1] = func_1500F290(3890.0f, -1692.0f, -78.0f);
    D_800D98D0[2] = func_1500F290(4380.0f, -1692.0f, -664.0f);
    D_800D98D0[3] = func_1500F290(4218.0f, -1692.0f, -740.0f);
    {
        D3HPathSegment seg;

        seg.field28 = 0;
        seg.field2C = 0.24000002f;
        seg.field30 = 2.0f;
        seg.field34 = 6.0f;
        seg.field20 = 7.0f;
        seg.field24 = 10.0f;
        seg.field3C = 0.497f;
        seg.field48 = 3;
        seg.field4C = 2;
        seg.field2 = 0x12;
        seg.field4 = -0x15;
        seg.field6 = 0xF;
        seg.field38 = 0x9B;
        seg.field3A = 0x64;
        seg.field44 = 0x29;
        seg.field46 = 0x29;
        seg.field40 = 0.31500003f;

        seg.x = 2686.0f;
        seg.y = -1667.0f;
        seg.z = 2063.0f;
        seg.dx = 2810.0f - seg.x;
        seg.dy = -1667.0f - seg.y;
        seg.dz = 1637.0f - seg.z;
        seg.angle = (s16)(func_150484A0(seg.dx, seg.dz) * 40.743664f) - 0x40;
        func_15189900(&seg, 1);

        seg.x = 2810.0f;
        seg.y = -1667.0f;
        seg.z = 1637.0f;
        seg.dx = 2667.0f - seg.x;
        seg.dy = -1668.0f - seg.y;
        seg.dz = 1236.0f - seg.z;
        seg.angle = (s16)(func_150484A0(seg.dx, seg.dz) * 40.743664f) - 0x40;
        func_15189900(&seg, 1);

        seg.x = 2667.0f;
        seg.y = -1668.0f;
        seg.z = 1236.0f;
        seg.dx = 2220.0f - seg.x;
        seg.dy = -1676.0f - seg.y;
        seg.dz = 1025.0f - seg.z;
        seg.angle = (s16)(func_150484A0(seg.dx, seg.dz) * 40.743664f) - 0x40;
        func_15189900(&seg, 1);

        seg.x = 1894.0f;
        seg.y = -1674.0f;
        seg.z = 788.0f;
        seg.dx = 1841.0f - seg.x;
        seg.dy = -1677.0f - seg.y;
        seg.dz = 557.0f - seg.z;
        seg.angle = (s16)(func_150484A0(seg.dx, seg.dz) * 40.743664f) - 0x40;
        func_15189900(&seg, 1);

        seg.x = 1841.0f;
        seg.y = -1677.0f;
        seg.z = 557.0f;
        seg.dx = 1594.0f - seg.x;
        seg.dy = -1678.0f - seg.y;
        seg.dz = 455.0f - seg.z;
        seg.angle = (s16)(func_150484A0(seg.dx, seg.dz) * 40.743664f) - 0x40;
        func_15189900(&seg, 1);

        seg.x = 1594.0f;
        seg.y = -1678.0f;
        seg.z = 455.0f;
        seg.dx = 1400.0f - seg.x;
        seg.dy = -1678.0f - seg.y;
        seg.dz = 613.0f - seg.z;
        seg.angle = (s16)(func_150484A0(seg.dx, seg.dz) * 40.743664f) - 0x40;
        func_15189900(&seg, 1);

        seg.x = 1253.0f;
        seg.y = -1673.0f;
        seg.z = 668.0f;
        seg.dx = 1075.0f - seg.x;
        seg.dy = -1682.0f - seg.y;
        seg.dz = 572.0f - seg.z;
        seg.angle = (s16)(func_150484A0(seg.dx, seg.dz) * 40.743664f) - 0x40;
        func_15189900(&seg, 1);

        seg.x = 1075.0f;
        seg.y = -1682.0f;
        seg.z = 572.0f;
        seg.dx = 872.0f - seg.x;
        seg.dy = -1680.0f - seg.y;
        seg.dz = 687.0f - seg.z;
        seg.angle = (s16)(func_150484A0(seg.dx, seg.dz) * 40.743664f) - 0x40;
        func_15189900(&seg, 1);

        seg.x = 872.0f;
        seg.y = -1680.0f;
        seg.z = 687.0f;
        seg.dx = 772.0f - seg.x;
        seg.dy = -1676.0f - seg.y;
        seg.dz = 931.0f - seg.z;
        seg.angle = (s16)(func_150484A0(seg.dx, seg.dz) * 40.743664f) - 0x40;
        func_15189900(&seg, 1);
    }
}
