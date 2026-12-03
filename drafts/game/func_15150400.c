// func_15150400 (src/game/game_17CAF0.c): stage 6: full=1 text=1 reloc=0 shape=1 (D8BE addendum): the target 'move t8,a1' with one burned ring temp matches as1 turning a redundant ugen mask into a copy whose fold failed (Q1797 'deletes the first mask as a copy', Q0374/Q2150 ring burn): look for a narrowing of the shared ternary temp that as1 can prove redundant (demanded bits or bounded value) instead of a no-op cast; the (u16) andi here is not proven redundant because t8 feeds ori/or/sw (all 32 bits demanded). | stage 6: full=1 text=1 reloc=0 shape=1 (D8BE, base ffea265c; was 5). LEVER applied in the copy: R5BBurstConfig.size u32 + '(s32)arg0->size > 0' (equivalently K&R 'void *func_10022EC0();' at game_17CAF0.c:360) removes ucvt(size) so the post-call size web colours a2. Remaining: target 'move t8,a1' (ours 'andi t8,a1,0xffff' from the (u16) cast). Rule: a1 is the cfe temp shared by BOTH ternaries (the loop's '?3:0' is arg 2, so uopt colours the shared temp a1); the target's move is ONE ugen ring temp holding a no-op copy of it. Toy .scratch/D8BE/toy (ugen.py prints ugen+objdump): no 32-bit cast/unary op emits it (u32/s32/void*/+/neg-neg/not-not/*1/<<0/&~0/comma/ixa fold away; u16/u8/s16 give cvtl/andi/sll-sra); (s32)(s64)/(u64) emit move+sra+move (3 ring temps) which as1 deletes; 64-bit ternary arms spill to the stack; named/reused locals (count, result, block index moved out) are copy-propagated or grow the frame 0xF0->0xF8 (every named word counts, the function has spill temps; Q2048).
typedef struct R5BBurstConfig {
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
    u32 size;
    void *data;
} R5BBurstConfig;

void func_15150400(R5BBurstConfig *arg0, s16 *arg1, u8 arg2, s32 arg3) {
    s32 count;
    R5BPacket packet;
    s16 yaw;
    s16 pitch;
    void *result;

    packet.scale.x = 1.0f;
    packet.scale.y = 1.0f;
    packet.scale.z = 1.0f;
    packet.field44 = 0.0f;
    packet.field50 = (u16)((arg0->flags & 1) ? 0x800 : 0) | 0x21E9 | 0x10000;
    packet.field58 = 0;
    packet.field5C = 0;
    packet.field60 = 0xFF;
    packet.field62 = 0;
    packet.field64 = 0;
    packet.field65 = 0;
    packet.field66 = 0;
    packet.field67 = 0;
    packet.field68 = 2;
    packet.field69 = -1;
    packet.field6A = 0;
    packet.field6C = 0;
    packet.field70 = 0;
    packet.field72 = 12;
    packet.field74 = 21;
    packet.field78 = 0;
    count = randomU32() % (u32)(arg0->countRange + 1) + arg0->countBase;
    if (count != 0) {
        do {
            yaw = arg1[0] + randomU32() % (u32)(arg1[1] + 1);
            pitch = arg1[2] + randomU32() % (u32)(arg1[3] + 1);
            if (randomUnitFloat() < arg0->variantChance) {
                packet.field61 = 0xD;
                packet.field63 = arg0->variant;
            } else {
                packet.field61 = 8;
                packet.field63 = 0;
            }
            packet.field04 = randomUnitFloat() * arg0->field40 + arg0->field3C;
            packet.angles.x = randomUnitFloat() * 360.0f;
            packet.angles.y = randomUnitFloat() * 360.0f;
            packet.angles.z = randomUnitFloat() * 360.0f;
            yawPitchRadiusToVector(yaw, pitch, randomUnitFloat() * arg0->speedRange + arg0->speedBase,
                          &packet.velocity);
            packet.field40 = randomUnitFloat() * (2.0f * arg0->jitter) - arg0->jitter;
            packet.field48 = randomUnitFloat() * (2.0f * arg0->jitter) - arg0->jitter;
            packet.field4C = randomUnitFloat() * arg0->durationRange + arg0->durationBase;
            packet.field54 = randomU32() % (u32)(arg0->lifeRange + 1) + arg0->lifeBase;
            yawPitchRadiusToVector(yaw, pitch, arg0->radius, &packet.position);
            packet.position.x += arg0->position.x;
            packet.position.y += arg0->position.y;
            packet.position.z += arg0->position.z;
            {
                u32 index;

                index = randomU32() % arg0->indexCount;
                packet.field56 = arg0->indices[index];
                packet.field0C = (arg0->sizeBase + randomUnitFloat() * arg0->sizeRange) * arg0->scales[index];
                packet.field08 = packet.field0C;
                packet.field00 = arg0->field44 * packet.field0C;
            }
            result = effectSpawnWithParams(&packet, (arg0->flags & 1) ? 3 : 0, 0xFF, arg0->field34, arg0->size, arg2, arg3);
            if ((s32)arg0->size > 0 && result != NULL) {
                func_10022EC0((u8 *)result + 0x170, arg0->data, arg0->size);
            }
            count--;
        } while (count != 0);
    }
}
