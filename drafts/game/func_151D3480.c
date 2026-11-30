// func_151D3480 (src/game/game_200930.c): stage 3: full=71 text=67 reloc=4 shape=59 (was 474/score=none); D5D rewrite of the old Conker candidate: u8 arg3/arg4 ANSI params, real switch (cases 4,2,3,0,1, case 5+default; owns jtbl_800AB170 0x18), common code after it (no goto), locals reordered to the target homes (temp_v0 between emitter and packet, scale f32 at 0x78, no var_v1: v1 is uopt's arg3 copy), block-scoped s32 hit in the arg2==0 arm (its .endb gives the else-arm b its target-copied delay slot), u8 emitter/packet fields for the 0xFF stores, arg1 read inline (f0/f2/f16 CSEs), field4C before field50/61, 0.65f literal for D_800AB18C (Q1825 inverted FPR order; the function's floats 0x800AB188..0x800AB1C8 are likely all its literals). Remaining: 638 vs 635 insns: 0.0f not one coloured constant for packet.field34/38/3C/4C in the aux arm (target mtc1 zero,f2 shared), emitter-block li/ring order (target t6=5,t2=4,t5=0xFF,t8=0xC,t4=0xA first) and 1.0f/0.0f in f0/f2. Frame 0x1C0 matches.
void func_151D3480(void *arg0, f32 *arg1, void *arg2, u8 arg3, u8 arg4, s32 arg5) {
    typedef struct { f32 x, y, z; } Vec3;
    typedef struct { s16 words[9]; } Surface;
    typedef struct {
        s32 field00;
        s32 field04;
        Vec3 position;
        f32 field14;
        f32 field18;
        f32 field1C;
        f32 field20;
        f32 field24;
        f32 field28;
        s16 field2C;
        s16 field2E;
        s16 field30;
        s16 field32;
        s32 field34;
        s32 field38;
        s16 field3C;
        s16 field3E;
        s16 field40;
        u8 field42;
        u8 field43;
        u8 field44;
        u8 field45;
        u8 field46;
        u8 field47;
        u8 field48;
        u8 field49;
        u8 field4A;
        u8 field4B;
        u8 field4C;
        u8 field4D;
        u8 field4E;
        u8 field4F;
        u8 field50;
        u8 field51;
        u8 field52;
        u8 field53;
        u8 field54;
        u8 field55;
        u8 field56;
        u8 field57;
        u8 field58;
        u8 pad59[0x3];
        s32 field5C;
        s32 field60;
        s16 field64;
        s16 field66;
        s16 field68;
        s8 field6A;
        u8 pad6B[0x1];
        f32 field6C;
        s8 field70;
        s8 field71;
        s8 field72;
        s8 field73;
    } Emitter;
    typedef struct {
        f32 field00;
        f32 field04;
        f32 field08;
        f32 field0C;
        Vec3 transform;
        f32 field1C;
        f32 field20;
        f32 field24;
        Vec3 position;
        f32 field34;
        f32 field38;
        f32 field3C;
        Vec3 rotation;
        f32 field4C;
        s32 field50;
        s16 field54;
        s16 field56;
        s8 field58;
        u8 pad59[0x3];
        s32 field5C;
        u8 field60;
        u8 field61;
        u8 field62;
        u8 field63;
        u8 field64;
        u8 field65;
        u8 field66;
        u8 field67;
        u8 field68;
        u8 pad69[0x1];
        s8 field6A;
        u8 pad6B[0x1];
        s32 field6C;
        s8 field70;
        u8 pad71[0x1];
        s16 field72;
        s16 field74;
        u8 pad76[0x2];
    } ImpactPacket;
    typedef struct { s16 timer; u8 pad2[2]; f32 angle, rate, amplitude; } Motion;
    Vec3 position;
    Surface surface;
    u8 sp19F;
    s32 sp198;
    u8 sp197;
    s32 sp190;
    s32 sp18C;
    void *sp188;
    f32 sp184;
    s32 sp180;
    Emitter emitter;
    void *temp_v0;
    ImpactPacket packet;
    Vec3 normal;
    f32 sp80;
    f32 sp7C;
    f32 temp_fv1_2;
    Motion aux;

    if (arg3 >= 6) {
        return;
    }
    switch (arg3) {
    case 4:
        sp190 = 0xC;
        break;
    case 2:
        sp190 = 0x57;
        break;
    case 3:
        sp190 = 0x58;
        break;
    case 0:
        sp190 = 0x34;
        break;
    case 1:
        sp190 = 0x4D;
        break;
    case 5:
    default:
        sp190 = 0;
        break;
    }
    if (arg2 == 0) {
        s32 hit;

        hit = func_150AC9C0(*(f32 *)((u8 *)arg0 + 0) - arg1[0], *(f32 *)((u8 *)arg0 + 4) - arg1[1], *(f32 *)((u8 *)arg0 + 8) - arg1[2], arg1[0], arg1[1], arg1[2], &sp188, &surface.words[0], &position.x, &position.y, &position.z, &sp184, &sp198, 0, 0.0f);
        if (hit != 0) {
            sp19F = 1;
        } else {
            sp19F = 0;
            sp198 = -1;
        }
    } else {
        sp198 = -1;
        position = *(Vec3 *)arg0;
        surface = *(Surface *)arg2;
        sp19F = 1;
    }
    sp197 = func_15145C90(sp198);
    if ((randomU32() & 1) || (sp197 == 0)) {
        sp18C = 1;
    } else {
        sp18C = 0;
    }
    if (arg3 == 1) {
        if (sp18C != 0) {
            sp180 = (randomU32() % 3U) + 0x459;
            if (maxPlayerIndex == 0) {
                func_1000FA64((u16)sp180, (s16) (s32) *(f32 *)((u8 *)arg0 + 0), (s16) (s32) *(f32 *)((u8 *)arg0 + 4), (s16) (s32) *(f32 *)((u8 *)arg0 + 8), 0x4000, 0x4B0, 0x320, D_1000EC24, 0x28, 0, 0, 0);
                sp180 = 0x106;
            }
        } else {
            sp180 = 0xB0;
        }
        func_10010E78(0, sp180, 0x6590U, (s32) (s16) ((randomU32() % 500U) - 0xFA), 0, 0, (s32) *(f32 *)((u8 *)arg0 + 0), (s32) *(f32 *)((u8 *)arg0 + 4), (s32) *(f32 *)((u8 *)arg0 + 8), 0x1F4, 0x320);
    }
    if (randomUnitFloat() < D_800DCA24) {
        emitter.field00 = 5 >> D_800DCA20;
        emitter.field04 = 4 >> D_800DCA20;
        emitter.position = *(Vec3 *)arg0;
        emitter.field32 = 0x50;
        emitter.field34 = 3;
        emitter.field2E = 0xFF;
        emitter.field30 = -0x3D;
        emitter.field38 = 1;
        emitter.field3C = 0xC;
        emitter.field3E = 0xA;
        emitter.field40 = 1;
        emitter.field42 = 4;
        emitter.field43 = 2;
        emitter.field46 = 0xFF;
        emitter.field47 = 0xFF;
        emitter.field44 = 3;
        emitter.field45 = 0xFF;
        emitter.field48 = 0xFF;
        emitter.field4D = 0xFF;
        emitter.field4E = 0xFF;
        emitter.field4F = 0xFF;
        emitter.field50 = 0xFF;
        emitter.field55 = 0xFF;
        emitter.field1C = 0.0f;
        emitter.field20 = 0.0f;
        emitter.field2C = 0;
        emitter.field49 = 0;
        emitter.field4A = 0;
        emitter.field4B = 0;
        emitter.field4C = 0;
        emitter.field51 = 0;
        emitter.field52 = 0;
        emitter.field53 = 0;
        emitter.field54 = 0;
        emitter.field56 = 0;
        emitter.field57 = 1;
        emitter.field58 = 0x24;
        emitter.field5C = 0x200005;
        emitter.field60 = 0x60600;
        emitter.field64 = 0xA;
        emitter.field66 = 0x19;
        emitter.field68 = 1;
        emitter.field6A = 0;
        emitter.field6C = 1.0f;
        emitter.field70 = -1;
        emitter.field71 = 0;
        emitter.field72 = -1;
        emitter.field73 = -1;
        emitter.field14 = 8.25f;
        emitter.field18 = D_800AB188;
        emitter.field24 = 7.0f;
        emitter.field28 = 16.0f;
        func_15152B38(&emitter.field00, arg4, arg5);
    }
    if ((sp190 != 0) && (maxPlayerIndex < 2)) {
        packet.position = *(Vec3 *)arg0;
        func_15145974(arg1, &packet.transform.y, &packet.transform.x);
        packet.field58 = 0;
        packet.field5C = 0;
        packet.field60 = 0xFF;
        packet.field62 = 0;
        packet.field63 = 0;
        packet.field64 = 0;
        packet.field65 = 0;
        packet.field66 = 0;
        packet.field67 = 0;
        packet.field68 = 2;
        packet.field6A = 0;
        packet.field6C = 0;
        packet.field70 = 0;
        packet.field72 = 0xC;
        packet.field74 = 0x15;
        packet.field00 = 1.0f;
        packet.field04 = 1.0f;
        packet.field1C = 1.0f;
        packet.field20 = 1.0f;
        packet.field24 = 1.0f;
        packet.field0C = 0.65f;
        packet.field08 = 0.65f;
        packet.transform.z = 0.0f;
        packet.field56 = (s16) sp190;
        if (sp18C != 0) {
            if (vec3Normalize(arg1, &normal.x, &sp80, &sp7C) != 0) {
                temp_fv1_2 = (randomUnitFloat() * 12.0f) + 3.0f;
                packet.field54 = (randomU32() % 11U) + 0x1E;
                packet.field34 = -normal.x * temp_fv1_2;
                packet.field38 = -normal.y * temp_fv1_2;
                packet.field3C = -normal.z * temp_fv1_2;
                packet.rotation.x = ((randomUnitFloat() * D_800AB190) + D_800AB194) * D_800AB198;
                packet.rotation.y = ((randomUnitFloat() * D_800AB19C) + D_800AB1A0) * D_800AB1A4;
                packet.rotation.z = ((randomUnitFloat() * D_800AB1A8) + D_800AB1AC) * D_800AB1B0;
                packet.field4C = ((randomUnitFloat() * D_800AB1B4) + -744.0f) * D_800AB1B8;
                packet.field50 = 0x39E8;
                packet.field61 = 8;
                func_15132A4C(&packet.field00, 3, 0xFF, 0, arg4, arg5);
            }
        } else {
            aux.timer = (randomU32() & 0xF) + 0x14;
            aux.angle = 0.0f;
            aux.rate = ((randomUnitFloat() * D_800AB1BC) + D_800AB1BC) * D_800AB1C0;
            aux.amplitude = ((randomUnitFloat() * D_800AB1C4) + 4000.0f) * D_800AB1C8;
            packet.field54 = 0x12C;
            packet.field34 = 0.0f;
            packet.field38 = 0.0f;
            packet.field3C = 0.0f;
            packet.rotation = packet.transform;
            packet.field50 = 0x3980;
            packet.field61 = 0xC;
            packet.field4C = 0.0f;
            temp_v0 = func_15132A4C(&packet.field00, 3, 0xFF, 0x10, arg4, arg5);
            if (temp_v0 != 0) {
                func_10022EC0((u8 *)temp_v0 + 0x170, &aux.timer, 0x10U);
            }
        }
    }
    if ((sp19F != 0) && (sp197 != 0)) {
        func_15102920((randomUnitFloat() * 20.0f) + 15.0f, 0xFF, &surface.words[0], &position.x, 0x12C, 1, 1, 0, arg4, arg5);
    }
}
