// func_1515080C (src/game/game_17CAF0.c): stage 4 (parked, unchanged C; frame 0x120 + s0-s8 match): full=109 text=111 reloc=0 shape=6. Ring rotated +3 from the or-chain: target = t6,t7,t8 (u8 param tests), t9 (ori v0,0x68), THREE dead ring temps held until after the first or (t0-t2), then t3..t6 chain (derived by FIFO model from target asm; reproduces all later regs). A 64-bit operand burns 3 per op: 'modeC | 0x68LL | ...' scores 890->250 but burns BEFORE the first ori and propagates down the chain (ori t3, or t7, ori t9, or t1, or t5); (long long)(modeC|0x68) burns 5 after the ori; u8/s16/u16 casts emit sll/sra/andi. Need non-propagating no-code conversion at the modeB operand (modeB lives in a0; same aN-register pattern as func_15150400 move t8,a1). Also: move a0,zero placement above lui at, sh 0xF4(sp) before bnez, s0/s1 init order. See .scratch/D2A2/NOTES.md
typedef struct R5BPacket {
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
    u8 field68;
    s8 field69;
    u8 field6A, pad6B;
    s32 field6C;
    u8 field70;
    s16 field72, field74;
    s16 pad76;
    s32 field78;
} R5BPacket;

void *func_10003C40(s32, s32, s32, s32);
void *func_1513264C(void *, s32, s32, s32, s32, u8, s32);
void *func_10022EC0(void *, const void *, u32);

typedef struct R5BSpawnConfig {
    s32 countBase, countRange;
    Vec3f position;
    s16 yawBase, yawRange, pitchBase, pitchRange;
    f32 speedBase, speedRange;
    f32 durationBase, durationRange;
    s16 lifeBase, lifeRange;
    f32 sizeBase, sizeRange, jitter, variantChance;
    u8 variant;
} R5BSpawnConfig;

extern f32 D_800A5FF8;

void func_1515080C(R5BSpawnConfig *arg0, s32 *arg1, f32 *arg2, s32 arg3, void *arg4, s32 arg5,
                   u8 arg6, u8 arg7, s8 arg8, s32 arg9, f32 arg10, u8 arg11, u8 arg12,
                   u8 arg13, s32 arg14) {
    u8 *used;
    R5BPacket packet;
    s32 count;
    s16 yaw;
    s16 pitch;
    s32 modeA;
    s32 modeB;
    s32 modeC;
    s32 i;
    void *result;

    used = func_10003C40(arg3, 2, 2, 1);
    if (used != NULL) {
        for (i = 0; i < arg3; i++) {
            used[i] = 0;
        }
        { // block scope: .bgnb as1 barrier keeps `move s8,s5` ahead of the loads
        s32 remaining;
        remaining = arg3;
        packet.field00 = 1.0f;
        packet.scale.x = 1.0f;
        packet.scale.y = 1.0f;
        packet.scale.z = 1.0f;
        packet.field04 = D_800A5FF8;
        packet.field44 = 0.0f;
        if (arg11 != 0) {
            modeA = 0x4000;
        } else {
            modeA = 0;
        }
        if (arg7 != 0) {
            modeB = 0x80;
        } else {
            modeB = 0;
        }
        if (arg12 != 0) {
            modeC = 0x100000;
        } else {
            modeC = 0;
        }
        packet.field50 = modeC | 0x68 | modeB | 0x3900 | 0x10000 | modeA;
        count = func_150ADA20() % (u32)(arg0->countRange + 1) + arg0->countBase;
        if (arg3 < count) {
            count = arg3;
        }
        packet.field58 = arg6;
        packet.field5C = 0;
        packet.field60 = 0xFF;
        packet.field62 = 0;
        packet.field64 = 0;
        packet.field65 = 0;
        packet.field66 = 0;
        packet.field67 = 0;
        packet.field68 = 2;
        packet.field6A = 0;
        packet.field6C = 0;
        packet.field70 = 0;
        packet.field72 = 12;
        packet.field74 = 21;
        packet.field69 = arg8;
        if (count != 0) {
            do {
              { // block scope: .bgnb/.endb as1 barrier keeps the target's jal nop slot
                s32 slot;
                s32 found;
                u32 skip;

                slot = 0;
                found = 0;
                yaw = func_150ADA20() % (u32)(arg0->yawRange + 1) + arg0->yawBase;
                pitch = func_150ADA20() % (u32)(arg0->pitchRange + 1) + arg0->pitchBase;
                func_15143794(yaw, pitch, func_150ADA68() * arg0->speedRange + arg0->speedBase,
                              &packet.velocity);
                func_15143794(yaw, pitch, arg10, &packet.position);
                packet.position.x += arg0->position.x;
                packet.position.y += arg0->position.y;
                packet.position.z += arg0->position.z;
                packet.angles.x = func_150ADA68() * 360.0f;
                packet.angles.y = func_150ADA68() * 360.0f;
                packet.angles.z = func_150ADA68() * 360.0f;
                packet.field40 = func_150ADA68() * (2.0f * arg0->jitter) - arg0->jitter;
                packet.field48 = func_150ADA68() * (2.0f * arg0->jitter) - arg0->jitter;
                packet.field4C = func_150ADA68() * arg0->durationRange + arg0->durationBase;
                packet.field54 = func_150ADA20() % (u32)(arg0->lifeRange + 1) + arg0->lifeBase;
                skip = func_150ADA20() % (u32)remaining;
                slot = 0; // FAKE: constant-propagates slot into the IV init
                do {
                    while (used[slot] != 0) {
                        slot++;
                    }
                    if (skip != 0) {
                        skip--;
                        slot++;
                        if (slot >= arg3) {
                            slot = 0;
                        }
                    } else {
                        found = 1;
                    }
                } while (found == 0);
                packet.field56 = arg1[slot];
                packet.field0C = (arg0->sizeBase + func_150ADA68() * arg0->sizeRange) * arg2[slot];
                packet.field08 = packet.field0C;
                used[slot] = 1;
                remaining--;
              }
                if (func_150ADA68() < arg0->variantChance) {
                    packet.field50 |= 1;
                    packet.field63 = arg0->variant;
                    packet.field61 = 0xD;
                } else {
                    packet.field50 &= ~1;
                    packet.field63 = 0;
                    packet.field61 = 8;
                }
                result = func_1513264C(&packet, 3, 0xFF, arg9, arg5, arg13, arg14);
                if (arg4 != NULL && result != NULL) {
                    func_10022EC0((u8 *)result + 0x170, arg4, arg5);
                }
                count--;
            } while (count != 0);
        }
        }
    }
}
