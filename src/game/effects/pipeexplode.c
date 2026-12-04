#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/effects/pipeexplode.c
 * Boundary evidence: docs/evidence/boundaries/effects/effects_pipeexplode.md
 *
 * TODO: Implement these source-unit functions:
 * - func_150B2740
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct PipeExplodeState {
    u8 pad0[0x1B];
    u8 unk1B;
} PipeExplodeState;

typedef struct PipeExplodeActor {
    u8 pad0[0x1C];
    s16 unk1C;
    u8 pad1E[0x7A];
    PipeExplodeState *state;
} PipeExplodeActor;

typedef struct D9ZPipeSite {
    Vec3f position;
    u8 angle;
    u8 pad[3];
} D9ZPipeSite;

typedef struct D9ZEmitter {
    s16 count;
    u8 pad2[2];
    Vec3f position;
    s16 field10;
    u8 pad12[2];
    f32 radius;
    s16 pitchBase, pitchRange;
    s16 yawBase, yawRange;
    f32 speedBase, speedRange;
    f32 upBase, upRange;
    Vec3f direction;
    f32 sizeBase, sizeRange;
    f32 spinBase, spinRange;
    f32 rollBase, rollRange;
    u8 spawn, alternate;
    s16 first, last;
} D9ZEmitter;

typedef struct D9ZStreakConfig {
    s16 countBase, countRange;
    Vec3f position;
    s16 yawBase, pitchBase, yawRange, pitchRange;
    f32 speedBase, speedRange, sizeBase, sizeRange;
    u8 firstColor[4], secondColor[4];
    u8 flags;
    s16 lifeBase, lifeRange;
    u16 variant;
    f32 scaleBase, scaleRange;
    u8 modeBase, modeRange;
    s16 fadeStart, fadeRate;
    u8 kind;
} D9ZStreakConfig;

typedef struct D9ZBurstConfig {
    Vec3f position;
    f32 sizeBase, sizeRange, growthBase, growthRange, speedBase, speedRange;
    s16 countBase, countRange, yawBase, yawRange, pitchBase, pitchRange;
    s16 fadeBase, fadeRange, lifeBase, lifeRange;
    u8 green, red, pad3A[2];
    s32 callbacks[6];
    u8 blue, alpha;
} D9ZBurstConfig;

typedef struct D9ZFlameDesc {
    Vec3f velocity;
    f32 fieldC;
    u8 field10;
    f32 field14, field18;
    u8 field1C;
    f32 field20;
    u8 field24;
    s16 field26;
    f32 field28, field2C;
    u8 field30, field31, field32, field33, field34, field35;
    s16 field36;
    u8 field38;
    f32 field3C;
} D9ZFlameDesc;

typedef struct { s32 values[3]; } D9ZTriple;
typedef struct { s8 value; u8 pad[3]; } D9ZMessage;

extern s32 D_800BE9E8;
extern void *cameras;
extern D9ZPipeSite D_8009F920[];
extern D9ZTriple D_8009F950, D_8009F95C;
extern f32 D_8009FB40, D_8009FB44, D_8009FB48, D_8009FB4C, D_8009FB50, D_8009FB54, D_8009FB58;
extern f32 D_8009FB60, D_8009FB64, D_8009FB68, D_8009FB6C, D_8009FB70;
extern f32 D_8009FB74, D_8009FB78, D_8009FB7C, D_8009FB80, D_8009FB84, D_8009FB88;
void func_1512D748(void *, s32, s32);
void func_151A6F00(void *, u8, u8, s32);
void func_1514C858(f32, f32, f32, f32, s16, s16, s16, s16, u8, s32, f32, s32, u8);
void func_151539B4(void *, u8);
void func_15152F70(void *, u8);
void *func_150B3F5C(u8 *, Vec3f *, s16);
s32 func_10010F88(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
f32 randomUnitFloat(void);

void func_150B2740(u8 arg0, u8 arg1) {
    D9ZEmitter emitter;
    s16 count;
    f32 size;
    D9ZStreakConfig streak;

    func_1512D748(D_800BE9E8 * 0x9A0 + (u8 *)cameras, 7, 1);
    emitter.count = (randomU32() & 1) + 3;
    emitter.position = D_8009F920[arg0].position;
    emitter.field10 = 0x12C;
    emitter.radius = 170.0f;
    emitter.pitchBase = D_8009F920[arg0].angle - 0x20;
    emitter.pitchRange = 0x41;
    emitter.yawBase = -0x28;
    emitter.yawRange = 0x50;
    emitter.speedBase = D_8009FB40;
    emitter.speedRange = D_8009FB44;
    emitter.upBase = D_8009FB48;
    emitter.upRange = D_8009FB4C;
    emitter.direction.x = 0.0f;
    emitter.direction.y = 0.0f;
    emitter.direction.z = 0.0f;
    emitter.sizeBase = D_8009FB50;
    emitter.sizeRange = D_8009FB54;
    emitter.spinBase = -1.0f;
    emitter.spinRange = D_8009FB58;
    emitter.rollBase = -5.0f;
    emitter.rollRange = 10.0f;
    emitter.spawn = 1;
    emitter.alternate = 0;
    emitter.first = 0x32;
    emitter.last = 0x19;
    func_151A6F00(&emitter, 0, arg1, 1);
    count = (randomU32() & 1) + 1;
    while (count--) {
        size = randomUnitFloat() * 73.0f + 31.0f;
        func_1514C858(D_8009F920[arg0].position.x, D_8009F920[arg0].position.y,
                      D_8009F920[arg0].position.z, size, D_8009F920[arg0].angle + 0x40, 0, 0xFF,
                      randomU32() % 3 + 4, 9, 0, 0.009615385f, 0, arg1);
    }
    streak.countBase = 0x1E;
    streak.countRange = 0xF;
    streak.position = D_8009F920[arg0].position;
    streak.yawBase = D_8009F920[arg0].angle - 0x40;
    streak.yawRange = 0x80;
    streak.pitchBase = -0x2D;
    streak.pitchRange = 0x5A;
    streak.speedBase = 6.0f;
    streak.speedRange = D_8009FB60;
    streak.sizeBase = D_8009FB64;
    streak.sizeRange = D_8009FB68;
    streak.firstColor[0] = 0xFF;
    streak.firstColor[1] = 0xFF;
    streak.firstColor[2] = 0xFF;
    streak.firstColor[3] = 0xFF;
    streak.secondColor[0] = 0xFF;
    streak.secondColor[1] = 0xFF;
    streak.secondColor[2] = 0xFF;
    streak.secondColor[3] = 0xFF;
    streak.flags = 9;
    streak.lifeBase = 0x10;
    streak.lifeRange = 0x16;
    streak.variant = 0x1601;
    streak.scaleBase = D_8009FB6C;
    streak.scaleRange = D_8009FB70;
    streak.modeBase = 0x7F;
    streak.modeRange = 0x7F;
    streak.fadeStart = 0xA;
    streak.fadeRate = 0x19;
    streak.kind = 0;
    func_151539B4(&streak, arg1);
    {
        D9ZBurstConfig burst;

        burst.position = D_8009F920[arg0].position;
        burst.speedBase = 20.0f;
        burst.speedRange = 40.0f;
        burst.sizeBase = 10.0f;
        burst.sizeRange = 30.0f;
        burst.growthBase = 1.5f;
        burst.countBase = 0xF;
        burst.countRange = 8;
        burst.yawBase = D_8009F920[arg0].angle - 0x19;
        burst.yawRange = 0x32;
        burst.pitchBase = -0x32;
        burst.pitchRange = 0x3C;
        burst.growthRange = 1.0f;
        burst.fadeBase = 3;
        burst.fadeRange = 2;
        burst.lifeBase = 0x3C;
        burst.lifeRange = 0x14;
        burst.green = 6;
        burst.red = 8;
        burst.callbacks[0] = 1;
        burst.callbacks[1] = 7;
        burst.callbacks[2] = 0;
        burst.callbacks[3] = 0;
        burst.callbacks[4] = 0;
        burst.callbacks[5] = 0;
        burst.blue = 0xFF;
        burst.alpha = 0xA0;
        func_15152F70(&burst, arg1);
        burst.countBase = 0xA;
        burst.countRange = 6;
        burst.lifeBase = 0x64;
        burst.lifeRange = 0;
        burst.red = 9;
        burst.callbacks[3] = 5;
        func_15152F70(&burst, arg1);
    }
    {
        f32 sine;
        f32 cosine;
        Vec3f position;
        D9ZFlameDesc desc;

        sine = byteAngleSin(D_8009F920[arg0].angle);
        cosine = byteAngleSin(D_8009F920[arg0].angle - 0x40);
        position.x = D_8009F920[arg0].position.x - 150.0f * cosine;
        position.y = D_8009F920[arg0].position.y;
        position.z = D_8009F920[arg0].position.z - 150.0f * sine;
        desc.velocity.x = 10.0f * cosine;
        desc.velocity.y = 3.0f;
        desc.velocity.z = 10.0f * sine;
        desc.fieldC = D_8009FB74;
        desc.field24 = 0x80;
        desc.field26 = 0xFF;
        desc.field20 = D_8009FB78;
        desc.field2C = 47.0f;
        desc.field28 = D_8009FB7C;
        desc.field14 = D_8009FB80;
        desc.field18 = D_8009FB84;
        desc.field30 = 2;
        desc.field31 = 5;
        desc.field10 = 4;
        desc.field38 = 0;
        desc.field36 = 0x1E;
        desc.field1C = 6;
        desc.field32 = 5;
        desc.field33 = 0x33;
        desc.field34 = 3;
        desc.field35 = 0x55;
        desc.field3C = D_8009FB88;
        {
            D9ZMessage message;
            D9ZTriple first;
            D9ZTriple second;

            first = D_8009F950;
            second = D_8009F95C;
            message.value = first.values[arg0];
            func_151494E0((void *)(s32)&message.value, 0x17); // FAKE: integer round trip makes &message a cvt candidate with an early bit, coloured s2 ahead of &second (s3); its spill temp is the frame's bottom two words
            message.value = second.values[arg0];
            func_151494E0((void *)(s32)&message.value, 0x17); // FAKE: integer round trip makes &message a cvt candidate with an early bit, coloured s2 ahead of &second (s3); its spill temp is the frame's bottom two words
        }
        func_150B3F5C((u8 *)&desc, &position, 0x14);
        func_10010F88(0xE7, 0x7FFF, 0, 2, 0, D_8009F920[arg0].position.x, D_8009F920[arg0].position.y,
                      D_8009F920[arg0].position.z, 0x3E8, 0xBB8);
        func_10010F88(0x22, 0x7FFF, 0, 0, 0, D_8009F920[arg0].position.x, D_8009F920[arg0].position.y,
                      D_8009F920[arg0].position.z, 0x3E8, 0xBB8);
    }
}
typedef struct {
    f32 field0, field4, field8, fieldC;
    f32 angle[3], scale[3], position[3], velocity[3], acceleration[3];
    f32 field4C;
    s32 flags;
    s16 duration, kind;
    u8 field58, pad59[3];
    s32 field5C;
    u8 color[9], pad69, field6A, pad6B;
    s32 field6C;
    u8 field70, pad71;
    s16 field72, field74;
    u8 pad76[6];
} PipeExplodePacket;

void *effectSpawn(void *, s32, s32, s32, u8, s32);
extern f32 D_8009FB8C, D_8009FB90, D_8009FB94, D_8009FB98;

s32 func_150B2EB4(s32 arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4,
                   s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9,
                   f32 arg10, s32 arg11, f32 arg12, s32 arg13, u8 arg14) {
    f32 cosYaw;
    f32 sinYaw;
    f32 sinTilt;
    f32 cosPitch;
    f32 sinPitch;
    f32 cosTilt;
    f32 size;
    f32 magnitude;
    PipeExplodePacket packet;

    cosYaw = byteAngleSin(arg8 - 0x40);
    sinYaw = byteAngleSin(arg8);
    packet.flags = 0x9E8;
    packet.angle[0] = 0.0f;
    packet.angle[1] = 0.0f;
    packet.angle[2] = 0.0f;
    packet.scale[0] = 1.0f;
    packet.scale[1] = 1.0f;
    packet.scale[2] = 1.0f;
    packet.position[0] = arg2;
    packet.position[1] = arg3;
    packet.position[2] = arg4;
    packet.field4 = D_8009FB8C;
    magnitude = randomUnitFloat() * 31.0f + 18.0f;
    cosPitch = byteAngleSin((s16)(arg9 - 0x40 + (s16)(60.0f * sinYaw * arg10 * arg12)) - 0x40);
    sinPitch = byteAngleSin((s16)(arg9 - 0x40 + (s16)(60.0f * sinYaw * arg10 * arg12)));
    cosTilt = byteAngleSin((s16)((s16)(48.0f * cosYaw) - 0x14) - 0x40);
    sinTilt = byteAngleSin((s16)((s16)(48.0f * cosYaw) - 0x14));
    packet.velocity[0] = magnitude * sinTilt * cosPitch;
    packet.velocity[1] = -magnitude * cosTilt;
    packet.velocity[2] = magnitude * sinTilt * sinPitch;
    packet.acceleration[0] = randomUnitFloat() * 80.0f + -40.0f;
    packet.acceleration[1] = 0.0f;
    packet.acceleration[2] = randomUnitFloat() * 80.0f + -40.0f;
    packet.duration = 100;
    packet.field4C = randomUnitFloat() * D_8009FB90 + D_8009FB94;
    packet.field0 = 1.0f;
    size = randomUnitFloat() * 72.5f + D_8009FB98;
    packet.kind = 0x1C;
    packet.field58 = 0;
    packet.field8 = size;
    packet.field5C = 0;
    packet.color[0] = 0xFF;
    packet.color[1] = 1;
    packet.color[2] = 0;
    packet.color[3] = 0;
    packet.color[4] = 0;
    packet.color[5] = 0;
    packet.color[6] = 0;
    packet.color[7] = 0;
    packet.color[8] = 0;
    packet.field6A = 2;
    packet.field6C = 0;
    packet.field70 = 0;
    packet.field72 = 1;
    packet.field74 = 0xFF;
    packet.fieldC = size;
    effectSpawn(&packet, 3, 0xFF, 0, arg14, 0);
    return 1;
}
extern u8 D_8009F968[], D_8009F970[], D_8009F998[], D_8009F9A4[], D_8009F9CC[], D_8009F9D8[];
extern u8 D_8009FA00[], D_8009FA0C[], D_8009FA34[], D_8009FA44[], D_8009FA6C[], D_8009FA78[];
extern u8 D_8009FAA0[], D_8009FAB0[], D_8009FAD8[], D_8009FAE4[], D_8009FB0C[], D_8009FB18[];
extern f32 D_8009FB9C, D_8009FBA0, D_8009FBA4, D_8009FBA8, D_8009FBAC, D_8009FBB0;
void *func_10022EC0(void *, const void *, u32);

s32 func_150B3188(s32 arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4,
                   s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9,
                   f32 arg10, s32 arg11, f32 arg12, s32 arg13, u8 arg14) {
    f32 cosYaw;
    f32 sinYaw;
    f32 sinTilt;
    f32 cosPitch;
    f32 sinPitch;
    f32 cosTilt;
    f32 size;
    f32 magnitude;
    s16 life;
    f32 rateBase;
    f32 rateRange;
    f32 speedBase;
    f32 speedRange;
    f32 sizeBase;
    f32 sizeRange;
    f32 spread;
    f32 tilt;
    PipeExplodePacket packet;
    void *result;
    f32 offset;

    cosYaw = byteAngleSin(arg8 - 0x40);
    sinYaw = byteAngleSin(arg8);
    life = tunableParamInt(6, D_8009F968, 1, 0x1F4, 0x12C, D_8009F970, 0x742);
    rateBase = tunableParamInt(7, D_8009F998, -0x1388, 0, 0, D_8009F9A4, 0x750) * D_8009FB9C;
    rateRange = tunableParamInt(8, D_8009F9CC, -0x1388, 0, 0, D_8009F9D8, 0x752) * D_8009FBA0;
    speedBase = tunableParamInt(9, D_8009FA00, 0, 0x1F4, 0, D_8009FA0C, 0x75A);
    speedRange = tunableParamInt(0xA, D_8009FA34, 0, 0x1F4, 0, D_8009FA44, 0x75C);
    sizeBase = tunableParamInt(0xB, D_8009FA6C, 0, 0x1388, 0x3E8, D_8009FA78, 0x761) * D_8009FBA4;
    sizeRange = tunableParamInt(0xC, D_8009FAA0, 0, 0x1388, 0, D_8009FAB0, 0x763) * D_8009FBA8;
    spread = tunableParamInt(0xD, D_8009FAD8, -0xFF, 0xFF, 0, D_8009FAE4, 0x769);
    tilt = tunableParamInt(0xE, D_8009FB0C, -0xFF, 0xFF, 0, D_8009FB18, 0x76F);
    packet.flags = 0x29E9;
    packet.scale[0] = 1.0f;
    packet.scale[1] = 1.0f;
    packet.scale[2] = 1.0f;
    packet.angle[0] = 0.0f;
    packet.angle[1] = 0.0f;
    packet.angle[2] = 0.0f;
    offset = -18.0f;
    packet.position[0] = arg2;
    packet.position[1] = arg3;
    packet.position[2] = arg4;
    packet.field4 = D_8009FBAC;
    magnitude = randomUnitFloat() * speedRange + speedBase;
    cosPitch = byteAngleSin((s16)(arg9 - 0x40 + (s16)(spread * sinYaw * arg10 * arg12)) - 0x40);
    sinPitch = byteAngleSin((s16)(arg9 - 0x40 + (s16)(spread * sinYaw * arg10 * arg12)));
    cosTilt = byteAngleSin((s16)((s16)(tilt * cosYaw) - 0x14) - 0x40);
    sinTilt = byteAngleSin((s16)((s16)(tilt * cosYaw) - 0x14));
    packet.velocity[0] = magnitude * sinTilt * cosPitch;
    packet.velocity[1] = -magnitude * cosTilt;
    packet.velocity[2] = magnitude * sinTilt * sinPitch;
    packet.acceleration[0] = randomUnitFloat() * 4.0f + -2.0f;
    packet.acceleration[1] = 0.0f;
    packet.acceleration[2] = randomUnitFloat() * 4.0f + -2.0f;
    packet.duration = life + 0x20;
    packet.field4C = randomUnitFloat() * rateRange + rateBase;
    size = randomUnitFloat() * sizeRange + sizeBase;
    packet.field8 = size;
    packet.field0 = size * D_8009FBB0;
    packet.kind = 0x1C;
    packet.field58 = 0;
    packet.field5C = 0;
    packet.color[0] = 0xFF;
    packet.color[1] = 1;
    packet.color[2] = 0;
    packet.color[3] = 5;
    packet.color[4] = 0;
    packet.color[5] = 0;
    packet.color[6] = 0;
    packet.color[7] = 0;
    packet.color[8] = 0;
    packet.field6A = 2;
    packet.field6C = 0;
    packet.field70 = 0;
    packet.field72 = 0x20;
    packet.field74 = 7;
    packet.fieldC = size;
    result = effectSpawn(&packet, 3, 0xFF, 4, arg14, 0);
    if (result != NULL) {
        func_10022EC0((u8 *)result + 0x170, &offset, 4);
    }
    return 1;
}
s32 func_150B36AC(void *arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4) {
    f32 scale;

    *(f32 *)((u8 *)arg0 + 0x3C) = *(f32 *)((u8 *)arg0 + 0x10) + arg4;
    if (*(f32 *)((u8 *)arg0 + 0x170) < *(f32 *)((u8 *)arg0 + 0x48)) {
        *(s32 *)((u8 *)arg0 + 0x60) &= ~7;
        *(s32 *)((u8 *)arg0 + 0x60) &= ~8;
        *(s32 *)((u8 *)arg0 + 0x60) &= ~0x40;
        *(s32 *)((u8 *)arg0 + 0x60) &= ~0x20;
        *(f32 *)((u8 *)arg0 + 0x44) = 0.0f;
        *(f32 *)((u8 *)arg0 + 0x48) = 0.0f;
        *(f32 *)((u8 *)arg0 + 0x4C) = 0.0f;
        if (*(s16 *)((u8 *)arg0 + 0x64) > 0x20) {
            *(s16 *)((u8 *)arg0 + 0x64) = 0x20;
        }
    } else {
        scale = *(f32 *)((u8 *)arg0 + 0x14);
        *(f32 *)((u8 *)arg0 + 0x44) *= scale;
        *(f32 *)((u8 *)arg0 + 0x48) = -*(f32 *)((u8 *)arg0 + 0x48) * scale;
        *(f32 *)((u8 *)arg0 + 0x4C) *= scale;
        *(f32 *)((u8 *)arg0 + 0x50) *= scale;
        *(f32 *)((u8 *)arg0 + 0x54) *= scale;
        *(f32 *)((u8 *)arg0 + 0x58) *= scale;
    }
    return 1;
}
s32 func_150B378C(PipeExplodeActor *arg0) {
    s32 var_v1;
    PipeExplodeState *temp_v0 = arg0->state;

    var_v1 = arg0->unk1C << 4;
    if (var_v1 >= 0x100) {
        var_v1 = 0xFF;
    }
    if (var_v1 < temp_v0->unk1B) {
        temp_v0->unk1B = var_v1;
    }
    return 1;
}
typedef struct {
    s32 flags;
    s16 life;
    u8 kind, reserved7;
    s32 frame, rate;
    u8 colors[6], reserved16[2];
    s32 renderMode;
    u8 inactiveOptions[12];
} PipeExplodeParticle;

typedef struct {
    f32 position[3];
    s16 life, flags;
    s32 mode;
    u8 reserved14, capacity, reserved16[2];
    u8 inactiveOptions[4];
} PipeExplodeTrail;

typedef struct {
    f32 width, velocityX, velocityY, velocityZ, acceleration;
    u8 reserved14[4];
    u8 flags, texture, color, alpha;
    u8 inactiveFade[4];
} PipeExplodeMotion;

typedef struct {
    s32 words[7];
    u8 colorMode, alphaMode, reserved1E[2];
} PipeExplodeRender;

typedef struct { s16 kind[3]; } PipeExplodeKinds;

extern PipeExplodeKinds D_80088700;

typedef struct PipeExplodeEntry {
    f32 x, y, z;
    u8 padC[8];
} PipeExplodeEntry;

s32 func_150B37C8(PipeExplodeActor *arg0, s32 arg1, s32 arg2, s32 arg3,
                   f32 arg4, s32 arg5) {
    u8 *state;
    PipeExplodeEntry *points;
    PipeExplodeParticle particle;
    f32 size;
    PipeExplodeKinds kinds;

    state = (u8 *)arg0->state;
    points = *(PipeExplodeEntry **)((u8 *)arg0 + 0x94);
    kinds = D_80088700;
    state[0x20] = 4;
    size = randomUnitFloat() * 50.0f + 50.0f;
    particle.kind = kinds.kind[randomU32() % 3U];
    particle.frame = 0;
    particle.rate = 0;
    particle.flags = 0x11;
    particle.life = 0x96;
    particle.colors[0] = state[0x1B];
    particle.colors[1] = state[0x1A];
    particle.colors[2] = 0;
    particle.colors[3] = 0;
    particle.colors[4] = 0;
    particle.colors[5] = 0xFF;
    particle.renderMode = 0x30002;
    /* The disabled option flags leave these copied bytes unused. */
    func_1513C73C((s32)&particle, 1, 0, arg5, points[*(s8 *)((u8 *)arg0 + 0x2D)].x, arg4,
                  points[*(s8 *)((u8 *)arg0 + 0x2D)].z, size, size, randomU32() & 0xFF,
                  (randomU32() & 1) + (randomU32() & 1), 0, ((u8 *)arg0)[0xC], ((u8 *)arg0)[1]);
    {
        PipeExplodeTrail trail;
        PipeExplodeMotion motion;
        PipeExplodeRender render;

        render.words[0] = 0;
        render.words[1] = 1;
        render.words[2] = 0x160600;
        render.words[3] = 3;
        render.words[4] = 0x10;
        render.words[5] = 0x80;
        render.words[6] = 0x20;
        render.colorMode = 0;
        render.alphaMode = 9;
        trail.mode = 1;
        trail.flags = 1;
        motion.texture = state[0x19];
        motion.color = state[0x1A];
        motion.flags = 8;
        motion.alpha = state[0x1B];
        trail.position[0] = points[*(s8 *)((u8 *)arg0 + 0x2D)].x;
        trail.position[1] = arg4;
        trail.position[2] = points[*(s8 *)((u8 *)arg0 + 0x2D)].z;
        trail.capacity = ((u8 *)arg0)[0x25];
        trail.life = 0x3C;
        motion.width = *(f32 *)state * 0.75f;
        motion.acceleration = *(f32 *)(state + 0x10);
        motion.velocityX = *(f32 *)(state + 4);
        motion.velocityY = randomUnitFloat() * 15.0f + 15.0f;
        motion.velocityZ = *(f32 *)(state + 0xC);
        func_15147DA0(&trail, &motion, 0, 1, 7, 0, 0, 0, 0, 0, 0, &render, 0,
                      ((u8 *)arg0)[0xC], ((u8 *)arg0)[1]);
    }
    return 1;
}
