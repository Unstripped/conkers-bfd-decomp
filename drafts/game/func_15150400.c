// func_15150400 (src/game/game_17CAF0.c): stage 3: full=109 text=109 reloc=0 shape=73 (278 vs 278 lines); frame 0xF8 vs 0xF0 (ours has 2 spill/hidden words more below the packet; removing the memcpy block or the field54 line makes it 0x100), missing move t8,a1 before ori (target skips t0-t2 ring regs: 3 invisible temps), size reload v1 vs a2; (sum)*arg0->scales[index] gives load-first mul like target; stale-object caveat: earlier g/h variants unreliable
typedef struct T1BPacket {
    f32 field00, field04, field08, field0C;
    Vec3f angles;
    Vec3f scale;
    Vec3f position;
    Vec3f velocity;
    f32 field40, field44, field48, field4C;
    s32 field50;
    s16 field54, field56;
    u8 field58;
    s32 field5C;
    u8 field60, field61, field62, field63;
    u8 field64, field65, field66, field67;
    u8 field68; s8 pad69; u8 field6A, pad6B;
    s32 field6C;
    u8 field70;
    s16 field72, field74;
    s16 pad76;
    s32 field78;
} T1BPacket;

typedef struct T1BConfig {
    s32 countBase, countRange;
    Vec3f position;
    f32 speedBase, speedRange, durationBase, durationRange;
    s16 lifeBase, lifeRange;
    f32 sizeBase, sizeRange, jitter;
    s32 field34;
    f32 variantChance, field3C, field40, field44;
    s32 *indices;
    f32 *scales;
    u32 indexCount;
    f32 radius;
    u8 flags, variant;
    u8 pad5A[2];
    s32 size;
    void *data;
} T1BConfig;

void *func_1513264C(void *, s32, s32, s32, s32, u8, s32);
void *func_10022EC0(void *, const void *, u32);

void func_15150400(T1BConfig *arg0, s16 *arg1, u8 arg2, s32 arg3) {
    s32 flags;
    T1BPacket packet;
    s16 yaw;
    s16 pitch;
    s32 count;
    void *result;

    packet.scale.x = 1.0f;
    packet.scale.y = 1.0f;
    packet.scale.z = 1.0f;
    packet.field44 = 0.0f;
    if (arg0->flags & 1) {
        flags = 0x800;
    } else {
        flags = 0;
    }
    packet.field50 = flags | 0x21E9 | 0x10000;
    packet.field58 = 0;
    packet.field5C = 0;
    packet.field60 = 0xFF;
    packet.field62 = 0;
    packet.field64 = 0;
    packet.field65 = 0;
    packet.field66 = 0;
    packet.field67 = 0;
    packet.field68 = 2;
    packet.pad69 = -1;
    packet.field6A = 0;
    packet.field6C = 0;
    packet.field70 = 0;
    packet.field72 = 12;
    packet.field74 = 21;
    packet.field78 = 0;
    count = func_150ADA20() % (u32)(arg0->countRange + 1) + arg0->countBase;
    if (count != 0) {
        do {
            yaw = func_150ADA20() % (u32)(arg1[1] + 1) + arg1[0];
            pitch = func_150ADA20() % (u32)(arg1[3] + 1) + arg1[2];
            if (func_150ADA68() < arg0->variantChance) {
                packet.field61 = 0xD;
                packet.field63 = arg0->variant;
            } else {
                packet.field61 = 8;
                packet.field63 = 0;
            }
            packet.field04 = func_150ADA68() * arg0->field40 + arg0->field3C;
            packet.angles.x = func_150ADA68() * 360.0f;
            packet.angles.y = func_150ADA68() * 360.0f;
            packet.angles.z = func_150ADA68() * 360.0f;
            func_15143794(yaw, pitch, func_150ADA68() * arg0->speedRange + arg0->speedBase,
                          &packet.velocity);
            packet.field40 = func_150ADA68() * (2.0f * arg0->jitter) - arg0->jitter;
            packet.field48 = func_150ADA68() * (2.0f * arg0->jitter) - arg0->jitter;
            packet.field4C = func_150ADA68() * arg0->durationRange + arg0->durationBase;
            packet.field54 = func_150ADA20() % (u32)(arg0->lifeRange + 1) + arg0->lifeBase;
            func_15143794(yaw, pitch, arg0->radius, &packet.position);
            packet.position.x += arg0->position.x;
            packet.position.y += arg0->position.y;
            packet.position.z += arg0->position.z;
            {
                u32 index;

                index = func_150ADA20() % arg0->indexCount;
                packet.field56 = arg0->indices[index];
                packet.field0C = (arg0->sizeBase + func_150ADA68() * arg0->sizeRange) * arg0->scales[index];
                packet.field08 = packet.field0C;
                packet.field00 = arg0->field44 * packet.field0C;
            }
            flags = 0;
            if (arg0->flags & 1) {
                flags = 3;
            } else {
                flags = 0;
            }
            result = func_1513264C(&packet, flags, 0xFF, arg0->field34, arg0->size, arg2, arg3);
            if (arg0->size > 0 && result != NULL) {
                func_10022EC0((u8 *)result + 0x170, arg0->data, arg0->size);
            }
            count--;
        } while (count != 0);
    }
}
