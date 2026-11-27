// func_150D54C8 (src/game/game_1028F0.c): stage 5: full=27 text=7 reloc=20 shape=20; parked NON_MATCHING; only vel f2-vs-f14 (arm1 sum dest) + own-literal relocs differ; 2 FAKE (if (sc == 0) {} steers obj/state s1/s2; '* 1' int literal keeps mul.s by 1.0f); literals 42.714f 118.763f 497.0f 9.900001f -3.0000002f 1.016f 30.4f 3.99f 8.11f 0.60200006f (0x800A0A3C..60)
f32 func_150ADA68();
extern f32 frameDelta;
extern f32 D_800A0A3C;
extern f32 D_800A0A40;
extern f32 D_800A0A44;
extern f32 D_800A0A48;
extern f32 D_800A0A4C;
extern f32 D_800A0A50;
extern f32 D_800A0A54;
extern f32 D_800A0A58;
extern f32 D_800A0A5C;
extern f32 D_800A0A60;
extern Vec3f D_800A5480;
void func_1514373C(f32, f32, f32 *, f32 *);

typedef struct T2BState {
    u8 *target;
    u8 type;
    u8 pad5[3];
    f32 pending;
} T2BState;

typedef struct T2BParticle {
    s32 flags, field4;
    s16 kind, duration;
    s32 fieldC, field10;
    u8 color0[4], color1[4];
    u8 field1C, field1D;
    s16 field1E, field20, field22;
    f32 field24, size0, size1;
    Vec3f position;
    Vec3f field3C;
    Vec3f field48;
    f32 field54;
    s32 flags58;
    s32 field5C;
    u8 field60, field61;
    s8 field62, field63, field64;
    u8 field65, field66;
    u8 pad67;
} T2BParticle;

void func_150D54C8(void *arg0) {
    T2BState *state;
    u8 *obj;
    u8 bit;
    f32 side;
    T2BParticle packet;
    f32 sc[2];
    f32 dist;
    f32 rnd;
    Vec3f *ground;
    f32 vel;
    f32 tx;
    f32 tz;
    s32 flip1;
    s32 flip2;
    obj = *(u8 **)((u8 *)arg0 + 0x28);
    state = (T2BState *)((u8 *)arg0 + 0x28);
    if ((*(s32 *)obj == 0) || (state->type != obj[0x3B])) {
        *(s16 *)((u8 *)arg0 + 0xE) = -1;
        return;
    }
    if ((*(f32 *)(obj + 0x28) < 8.0f) && ((*(s32 *)(obj + 0x184) & 0x1F) == 0xE)) {
        state->pending += (42.714f + func_150ADA68() * 1) * frameDelta;
        if (state->pending > 1.0f) {
            if (func_1515C0F8((void *)obj, (u8 **)&ground) == 0) {
                ground = &D_800A5480;
            }
            func_1514373C(*(f32 *)(obj + 0x40) * 118.763f, 1.0f, &sc[0], &sc[1]);
            tx = sc[1];
            tz = -sc[0];
            packet.field1D = 0x28;
            packet.kind = 0x2203;
            packet.flags = 0x200005;
            packet.color0[0] = 0xFF;
            packet.color0[1] = 0xFF;
            packet.color0[2] = 0xFF;
            packet.color0[3] = 0xFF;
            packet.color1[0] = 0xFF;
            packet.color1[1] = 0xFF;
            packet.color1[2] = 0xFF;
            packet.field4 = 0;
            packet.fieldC = 0;
            packet.field10 = 0;
            packet.field1C = 0xFF;
            packet.field1E = 5;
            packet.field20 = 0x33;
            packet.field22 = 1;
            packet.field24 = 1.0f;
            packet.flags58 = 0x84C207;
            packet.field60 = 6;
            packet.field61 = 8;
            packet.field62 = -1;
            packet.field63 = -1;
            packet.field64 = -1;
            packet.field65 = 0;
            packet.field5C = 0;
            packet.field66 = 0xFF;
            packet.field3C.x = 0.0f;
            packet.field3C.y = 0.0f;
            packet.field3C.z = 0.0f;
            do {
                bit = func_150ADA20() & 1;
                dist = func_150ADA68();
                rnd = func_150ADA68();
                side = bit ? 35.0f : -35.0f;
                packet.position.x = (sc[0] * 180.0f) * dist + ((*(f32 *)(obj + 0x14) + tx * side) - (sc[0] * 180.0f) * 0.5f);
                packet.position.y = *(f32 *)(obj + 0x180);
                packet.position.z = (sc[1] * 180.0f) * dist + ((*(f32 *)(obj + 0x1C) + tz * side) - (sc[1] * 180.0f) * 0.5f);
                packet.field48.x = (bit ? (vel = rnd * 497.0f + 9.900001f) : -(vel = rnd * 497.0f + -3.0000002f)) * tx - ground->x * 1.016f;
                if (sc == 0) {}  // FAKE: deadsweep dead statement (steers uopt; replace with natural C)
                packet.field48.y = 30.4f * vel;
                packet.field48.z = (bit ? vel : -vel) * tz - ground->z * 3.99f;
                packet.duration = (func_150ADA20() % 10U) + 0x1F;
                packet.color1[3] = (func_150ADA20() % 76U) + 0xB4;
                packet.size0 = packet.size1 = func_150ADA68() * 364.0f + 111.0f;
                packet.field54 = func_150ADA68() * 8.11f + 0.60200006f;
                packet.flags58 &= ~0xC0;
                flip1 = (func_150ADA20() & 1) ? 0x80 : 0;
                if (func_150ADA20() & 1) {
                    flip2 = 0x40;
                } else {
                    flip2 = 0;
                }
                packet.flags58 = (u32)packet.flags58 | (u32)(flip2 | flip1);
                func_15130280(&packet, 1, 0, 0, *(u8 *)((u8 *)arg0 + 0xC), *(u8 *)((u8 *)arg0 + 1));
                state->pending -= 1.0f;
            } while (state->pending > 1.0f);
        }
    }
}
