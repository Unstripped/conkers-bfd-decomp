#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1DEF60.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_table_runs.md
 */

void *func_10022EC0(void *, const void *, u32);
typedef struct Game1DEF60B1AB0Packet {
    void *owner;
    u8 type;
    u8 pad5[3];
    f32 value;
} Game1DEF60B1AB0Packet;

void func_151B1AB0(void *arg0) {
    u8 *temp_v0;
    Game1DEF60B1AB0Packet packet;

    if ((s32)arg0 != 0) {
        packet.owner = arg0;
        packet.type = *(u8 *)((u8 *)packet.owner + 0x3B);
        packet.value = 0.0f;
        temp_v0 = func_151491F4(0x3C, -1, 0x15, 1, 0x11, 0xC, 0xFF, 1);
        if (temp_v0 != 0) {
            func_10022EC0((void *)(temp_v0 + 0x28), &packet, 0xC);
        }
    }
}
typedef struct T1DEmitter {
    s32 flags;
    s32 field04;
    s16 effect;
    s16 lifetime;
    s32 field0C;
    s32 field10;
    u8 red, green, blue, alpha;
    u8 field18, field19, field1A, field1B;
    u8 field1C, kind;
    s16 field1E, field20, field22;
    f32 field24, field28, field2C;
    f32 x, y, z;
    u8 pad3C[0xC];
    f32 velocityX, velocityY, velocityZ;
    f32 field54;
    s32 soundFlags;
    u8 pad5C[4];
    u8 field60, field61, field62;
    s8 field63;
} T1DEmitter;

void *func_15130374(void *, u8, s32, u8, s32);
void func_15143134(f32 *, f32 *, s32);
f32 func_150ADA68(void);
extern Vec3f D_8008FAD0, D_8008FADC;
extern f32 frameDelta;

/* Own .rodata of this TU: D_800AA300..D_800AA318 = 697.0f 0.001f 1.0270001f 0.924f 1497.0f 995.0f 0.01f (first-use order). */
void func_151B1B34(void *arg0) {
    void *spawned;
    f32 *pa, *pb;
    f32 *src;
    T1DEmitter emitter;
    u8 *data;
    f32 extra;
    Vec3f out[2];

    data = (u8 *)arg0 + 0x28;
    *(f32 *)(data + 8) += (697.0f + func_150ADA68() * 342.0f) * 0.001f * frameDelta;
    if (*(f32 *)(data + 8) > 1.0f) {
        if (*(s32 *)(*(u8 **)data + 0x1D4) != 0) {
            {
                Vec3f in1 = D_8008FAD0;
                pa = (f32 *)&out[1];
                func_15143134((f32 *)&in1, pa, *(s32 *)(*(u8 **)data + 0x1D4) + 0x800);
            }
            {
                Vec3f in0 = D_8008FADC;
                pb = (f32 *)&out[0];
                func_15143134((f32 *)&in0, pb, *(s32 *)(*(u8 **)data + 0x1D4) + 0x640);
            }
            {
                u8 base;
                s16 angle;
                emitter.kind = 0x29;
                emitter.effect = 0xE03;
                emitter.flags = 0x200005;
                emitter.field18 = 0xB0;
                emitter.field19 = 0xA0;
                emitter.field1A = 0x2A;
                emitter.red = 0x40;
                emitter.green = 0xB;
                emitter.blue = 0x6A;
                emitter.field04 = 0;
                emitter.field0C = 0;
                emitter.field10 = 0;
                emitter.alpha = 0xFF;
                emitter.field1C = 0xFF;
                emitter.field60 = 3;
                emitter.field61 = 3;
                emitter.field54 = 0.0f;
                emitter.soundFlags = 0xE05;
                emitter.field62 = 0xA;
                emitter.field63 = -1;
                emitter.field1E = 0x1E;
                emitter.field20 = 8;
                emitter.field22 = 0x32;
                emitter.field24 = 1.0270001f;
                extra = 0.924f;
                do {
                    emitter.lifetime = (func_150ADA20() % 41U) + 0x1E;
                    emitter.field1B = (func_150ADA20() % 156U) + 0x64;
                    emitter.field28 = emitter.field2C = func_150ADA68() * 104.0f + 199.0f;
                    if (func_150ADA20() & 1) {
                        src = pa;
                    } else {
                        src = pb;
                    }
                    base = (*(u16 *)(*(u8 **)data + 0x7A) >> 8) + 0x40;
                    angle = (func_150ADA20() % 100U) + base - 0x31;
                    func_15143874(angle, 36.0f, &emitter.x, &emitter.z);
                    emitter.y = 0.0f;
                    emitter.x += src[0];
                    emitter.y = src[1];
                    emitter.z += src[2];
                    func_15143874(angle, (func_150ADA68() * 1497.0f + 995.0f) * 0.01f,
                                  &emitter.velocityX, &emitter.velocityZ);
                    emitter.velocityY = 0.0f;
                    {
                        s32 flagsTmp; // FAKE: as1 barrier keeps velocityY store ahead of the soundFlags load
                        emitter.soundFlags &= ~0xC0;
                        if (func_150ADA20() & 1) {
                            emitter.soundFlags |= 0x40;
                        }
                        if (func_150ADA20() & 1) {
                            emitter.soundFlags |= 0x80;
                        }
                    }
                    spawned = func_15130374(&emitter, 1, 4, ((u8 *)arg0)[0xC], ((u8 *)arg0)[1]);
                    if (spawned != 0) {
                        func_10022EC0((u8 *)spawned + 0xA8, &extra, 4);
                    }
                    *(f32 *)(data + 8) -= 1.0f;
                } while (*(f32 *)(data + 8) > 1.0f);
            }
        } else if (*(f32 *)(data + 8) > 1.0f) {
            do {
                *(f32 *)(data + 8) -= 1.0f;
            } while (*(f32 *)(data + 8) > 1.0f);
        }
    }
}

void func_151B1FAC(void *arg0, void *arg1, u8 arg2) {
    s32 temp_t6;
    u8 *temp_v0;

    temp_t6 = arg2;
    temp_v0 = (u8 *)arg0 + 0x28;
    if (temp_t6 == 0x2D) {
        if (*(s32 *)arg1 == *(s32 *)temp_v0) {
            *(s32 *)temp_v0 = *(s32 *)((u8 *)arg1 + 4);
            *(u8 *)(temp_v0 + 4) = *(u8 *)((u8 *)arg1 + 9);
        } else if (*(s32 *)((u8 *)arg1 + 4) == *(s32 *)temp_v0) {
            u8 *dst = temp_v0;

            *(s32 *)dst = *(s32 *)arg1;
            *(u8 *)(dst + 4) = *(u8 *)((u8 *)arg1 + 8);
        }
    } else if (temp_t6 == 0) {
        s32 temp_v1 = *(s32 *)arg1;

        if ((temp_v1 == *(s32 *)temp_v0) ||
            (temp_v0[4] == *(u8 *)((u8 *)arg1 + 4))) {
            effectNodeDestroy(arg0);
        }
    }
}
