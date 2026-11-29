#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_12A460.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 *
 * TODO: Implement these source-unit functions:
 * - func_150FCFD4
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

void func_150FCFB0(s32 arg0) {
    func_15103828();
}

typedef struct D2B2FxPacket {
    u8 field0;
    s8 field1;
    s16 field2;
    s16 field4;
    u8 pad6[2];
    s32 field8;
    s32 fieldC;
    u8 colour[4];
    f32 scale[2];
    Vec3f position;
    Vec3f rotation;
    Vec3f size;
    s32 field40;
    u8 field44;
    u8 field45;
    u8 field46;
    u8 field47;
    s32 field48;
    u8 field4C;
    u8 pad4D[3];
    s32 field50;
    s16 field54;
    s16 field56;
} D2B2FxPacket;

typedef struct D2B2FxSub {
    /* 0x00 */ u8 *target;
    /* 0x04 */ u8 targetUniqueId;
    /* 0x08 */ f32 peakScale;
    /* 0x0C */ f32 timeRemaining;
    /* 0x10 */ f32 pulsePhase;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ f32 unk20;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ u8 *companion;
    /* 0x2C */ f32 pendingSpawns;
    /* 0x30 */ Game71820Hit hit;
    /* 0x54 */ s16 soundHandle;
    /* 0x56 */ u8 pad56[2];
    /* 0x58 */ u8 endTriggered;
    /* 0x59 */ u8 unk59;
} D2B2FxSub;

typedef struct D2B2FxRing {
    u8 a;
    u8 b;
    s16 c;
    u8 d;
    u8 pad5[11];
} D2B2FxRing;

void *func_10022EC0(void *, const void *, u32);
void *func_1513D2F0(s32, s32, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);
void *func_1513D594(s32, s32, u8, u8, u8, u8, s16, f32, f32, s32, s32, s32, s32, u8, s32, u8, s32);
s32 func_1516284C(u8 *, s32 *, s32, s32, s32, u8, u8, s32, u8, u8, s32);
s32 collisionFindGround(Vec3f *, u16, f32, Game71820Hit *);
void collisionHitFromState(Game71820Hit *, void *);
s32 func_1505D024(void *, s32, u16, s32);
f32 func_150ADA68();
extern f32 D_800A1F30;
extern f32 D_800A1F34;
extern f32 D_800A1F38;
extern f32 D_800A1F3C;
extern Vec3f D_800A5480;
extern u8 D_800A1EEC;
extern u8 defaultVertexColors;

void func_150FCFD4(u8 *arg0, u8 arg1, s32 arg2) {
    Game71820Hit hit;
    Vec3f pos;
    u8 onGround;
    Vec3f ray;
    D2B2FxPacket packet;
    D2B2FxSub sub;
    D2B2FxRing ring;
    s32 center[3];
    D2B2FxPacket glow;
    D2B2FxSub *spawned;
    s32 grounded;

    if (arg0[7] < 0xFF) return;
    pos.x = *(f32 *)(arg0 + 0x14);
    ray.x = pos.x;
    ray.y = *(f32 *)(arg0 + 0x18) + 100.0f;
    pos.z = *(f32 *)(arg0 + 0x1C);
    ray.z = pos.z;
    collisionHitFromState(&hit, arg0);
    if (collisionFindGround(&ray, 0, -10000.0f, &hit) != 0) {
        onGround = 1;
        pos.y = hit.height;
    } else {
        pos.y = *(f32 *)(arg0 + 0x18);
        onGround = 0;
    }
    func_1505D024(arg0, 0x39, *(u16 *)(arg0 + 0x7A), -1);
    sub.target = arg0;
    sub.targetUniqueId = arg0[0x3B];
    sub.peakScale = 60.0f;
    sub.timeRemaining = 50.0f;
    sub.pulsePhase = func_150ADA68() * D_800A1F30;
    sub.endTriggered = 0;
    sub.unk14 = -2048.0f;
    sub.unk18 = -2048.0f;
    sub.unk1C = func_150ADA68() * D_800A1F34;
    sub.unk20 = func_150ADA68() * D_800A1F38;
    sub.unk24 = 0;
    sub.companion = NULL;
    sub.pendingSpawns = 0.0f;
    sub.hit = hit;
    sub.soundHandle = func_1000FA64(0x69E, pos.x, pos.y, pos.z, 0x7D00, 0xBB8, 0x1F4, 0, 0, 0, 0, 0);
    grounded = onGround ? 1 : 0;
    sub.unk59 = grounded;
    packet.field0 = 0x59;
    packet.field1 = 0xB;
    packet.field2 = 0x5B1A;
    packet.field4 = 0x12C;
    packet.field8 = 0;
    packet.fieldC = 0;
    packet.colour[0] = 0xFF;
    packet.colour[1] = 0;
    packet.colour[2] = 0;
    packet.colour[3] = 0xFF;
    packet.field44 = 0xFF;
    packet.scale[0] = 0.0f;
    packet.scale[1] = D_800A1F3C;
    packet.position = pos;
    packet.rotation = D_800A5480;
    packet.size.x = 1.0f;
    packet.size.y = 0.0f;
    packet.size.z = 1.0f;
    packet.field40 = 0x24EC0008;
    packet.field45 = 0xFF;
    packet.field46 = 0;
    packet.field47 = 6;
    packet.field48 = 0;
    packet.field4C = 0xFF;
    packet.field50 = 0;
    packet.field54 = 1;
    packet.field56 = 0xFF;
    spawned = func_1513D2F0((s32)&packet, (s32)&D_800A1EEC, 0, 0x2B, 0, 0x24, 0, 0, 0, 0x5C, arg1, arg2);
    if (spawned != NULL) {
        spawned = (D2B2FxSub *)((u8 *)spawned + 0x110);
        func_10022EC0(spawned, &sub, 0x5C);
        ring.a = 2;
        ring.b = 2;
        ring.c = 0x12C;
        ring.d = 6;
        center[0] = pos.x;
        center[1] = pos.y;
        center[2] = pos.z;
        spawned->unk24 = func_1516284C((u8 *)&ring, center, 0xFF, 0, 0, 0xFF, 0, 0, 0x17, arg1, arg2);
        {
            typedef s32 D2B2FxBarrierA; // FAKE: as1 barrier before the onGround test
        if (onGround != 0) {
            {
                typedef s32 D2B2FxBarrierB; // FAKE: as1 barrier at the start of the onGround arm
            glow.field0 = 3;
            glow.field1 = 0;
            glow.field2 = 0x3103;
            glow.field4 = 0x12C;
            glow.field8 = 0;
            glow.fieldC = 0;
            glow.colour[0] = 0xFF;
            glow.colour[1] = 0;
            glow.colour[2] = 0;
            glow.colour[3] = 0xFF;
            glow.field44 = 0xFF;
            glow.scale[0] = 1.0f;
            glow.scale[1] = 1.0f;
            glow.position.x = pos.x;
            glow.position.y = pos.y + 5.0f;
            glow.position.z = pos.z;
            glow.rotation = D_800A5480;
            glow.size.x = 1.0f;
            glow.size.y = 1.0f;
            glow.size.z = 1.0f;
            glow.field40 = 0x04EC0008;
            glow.field45 = 0xFF;
            glow.field46 = 0;
            glow.field47 = 6;
            glow.field48 = 0;
            glow.field4C = 0xFF;
            glow.field50 = 0;
            glow.field54 = 1;
            glow.field56 = 0xFF;
            spawned->companion = func_1513D594((s32)&glow, (s32)&defaultVertexColors, 0, 0, 0, 0, 0, 50.0f, 50.0f, 0, (s32)&hit.points[0], 0, 0, 0, 0, arg1, arg2);
            }
        }
        }
    }
}
typedef struct {
    /* 0x00 */ u8 *target;
    /* 0x04 */ u8 targetUniqueId;
    /* 0x08 */ f32 peakScale;
    /* 0x0C */ f32 timeRemaining;
    /* 0x10 */ f32 pulsePhase;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ f32 unk20;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ u8 *companion;
    /* 0x2C */ f32 pendingSpawns;
    /* 0x30 */ f32 unk30;
    /* 0x34 */ u8 unk34[0x24];
    /* 0x58 */ u8 endTriggered;
    /* 0x59 */ u8 unk59;
} Sub150FD514;

s32 func_10010F88(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
f32 func_15047D60(f32);
f32 func_150AD78C(f32);
void func_150E7FEC(f32, s32, void *, void *, s32, s32, s32, s32, s32, s32, s32, s32);
void func_150E83AC(void *, s16, u8, s32);
void func_15107B78(void *, s16, s16, u8, s32);
f32 wrapAngle(f32);
void func_151D5334(void *, f32, f32, f32, u8, u8, s32);
extern f32 D_800A1F40;
extern f32 D_800A1F44;
extern f32 D_800A1F48;
extern f32 D_800A1F4C;
extern f32 D_800A1F50;
extern f32 D_800A1F54;
extern f32 D_800A1F58;
extern f32 D_800A1F5C;
extern f32 D_800A1F60;
extern f32 D_800A1F64;
extern f32 D_800A1F68;
extern f32 frameDelta;

s32 func_150FD514(u8 *arg0) {
    u8 *obj;
    Sub150FD514 *sub;
    f32 z;
    f32 x;
    f32 pos[3];

    obj = *(u8 **)(arg0 + 0x110);
    if (obj != NULL) {
        sub = (Sub150FD514 *)(arg0 + 0x110);
        if (*(s32 *)obj == 0 || sub->targetUniqueId != obj[0x3B]) {
            sub->target = NULL;
            obj = NULL;
        }
        x = *(f32 *)(obj + 0x14);
        z = *(f32 *)(obj + 0x1C);
    } else {
        sub = (Sub150FD514 *)(arg0 + 0x110);
        x = *(f32 *)(arg0 + 0x34);
        z = *(f32 *)(arg0 + 0x3C);
    }
    if (obj != NULL) {
        func_1502EA98(obj, 0xFF, 0, 0, 0xFF, 0, 4);
        sub->pendingSpawns += (D_800A1F40 + func_150ADA68() * D_800A1F44) * frameDelta;
        while (sub->pendingSpawns > 1.0f) {
            func_15107B78(obj, func_150ADA20() & 0xFF, func_150ADA20() % 101 - 0x3F, arg0[0xC], arg0[1]);
            sub->pendingSpawns -= 1.0f;
        }
    }
    if (sub->timeRemaining > 20.0f) {
        *(f32 *)(arg0 + 0x2C) = (50.0f - sub->timeRemaining) * D_800A1F48 * sub->peakScale;
    } else if (sub->timeRemaining > 10.0f) {
        *(f32 *)(arg0 + 0x2C) = sub->peakScale;
    } else {
        *(f32 *)(arg0 + 0x2C) = sub->timeRemaining * D_800A1F4C * sub->peakScale;
        if (sub->endTriggered == 0) {
            if (obj != NULL) {
                func_1505D024(obj, 0x16, *(u16 *)(obj + 0x7A), -1);
                func_10010F88(0x69D, 0x7D00, 0, 0, 0, *(f32 *)(arg0 + 0x34), *(f32 *)(arg0 + 0x38), *(f32 *)(arg0 + 0x3C), 500, 3000);
            }
            sub->endTriggered = 1;
            func_151D5404(arg0 + 0x34, 506.0f, 1013.0f, 0.0009871669f, 0xF, 0x14, arg0[0xC], arg0[1]);
            func_151D5334(arg0 + 0x34, 506.0f, 1013.0f, 0.0009871669f, 5, arg0[0xC], arg0[1]);
            if (sub->unk59 & 1) {
                pos[0] = *(f32 *)(arg0 + 0x34);
                pos[1] = sub->unk30;
                pos[2] = *(f32 *)(arg0 + 0x3C);
                func_150E7FEC(func_150ADA68() * 78.0f + 125.0f, (func_150ADA20() % 76 + 0xB4) & 0xFF, sub->unk34, pos, func_150ADA20() % 207 + 0x12E, 0, 1, 0, 0, 0, arg0[0xC], 0);
                func_150E83AC(pos, func_150ADA20() % 80 + 0xF3, arg0[0xC], arg0[1]);
            }
        }
    }
    arg0[0x5C] = func_15047D60(sub->pulsePhase) * 57.0f + 198.0f;
    sub->pulsePhase += D_800A1F50 * frameDelta;
    sub->pulsePhase = wrapAngle(sub->pulsePhase);
    sub->unk1C += D_800A1F54 * frameDelta;
    sub->unk20 += D_800A1F58 * frameDelta;
    sub->unk1C = wrapAngle(sub->unk1C);
    sub->unk20 = wrapAngle(sub->unk20);
    sub->unk14 = func_150AD78C(sub->unk1C) * D_800A1F5C + D_800A1F60;
    sub->unk18 = func_150AD78C(sub->unk20) * 1192.0f + D_800A1F64;
    if (sub->companion != NULL) {
        *(f32 *)(sub->companion + 0x2C) = *(f32 *)(sub->companion + 0x30) = *(f32 *)(arg0 + 0x2C) * D_800A1F68;
        sub->companion[0x5C] = arg0[0x5C];
        *(f32 *)(sub->companion + 0x34) = x;
        *(f32 *)(sub->companion + 0x3C) = z;
    }
    *(f32 *)(arg0 + 0x34) = x;
    *(f32 *)(arg0 + 0x3C) = z;
    sub->timeRemaining -= frameDelta;
    if (sub->timeRemaining < 0.0f) {
        return 0;
    }
    return 1;
}
void func_150FDB0C(u8 *arg0, u8 *arg1, u8 arg2) {
    u8 *temp_v0;

    temp_v0 = arg0 + 0x110;
    if (arg2 == 0x2D) {
        if (*(s32 *)arg1 == *(s32 *)temp_v0) {
            *(s32 *)temp_v0 = *(s32 *)(arg1 + 4);
            *(u8 *)(temp_v0 + 4) = *(u8 *)(arg1 + 9);
        } else if (*(s32 *)(arg1 + 4) == *(s32 *)temp_v0) {
            u8 *dst = temp_v0;

            *(s32 *)dst = *(s32 *)arg1;
            *(u8 *)(dst + 4) = *(u8 *)(arg1 + 8);
        }
    } else if (arg2 == 0) {
        s32 temp_v1 = *(s32 *)arg1;

        if ((temp_v1 == *(s32 *)temp_v0) || (temp_v0[4] == arg1[4])) {
            *(s32 *)temp_v0 = 0;
        }
    }
}
