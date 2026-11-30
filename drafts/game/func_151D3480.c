// func_151D3480 (src/game/game_200930.c): stage 1: score=none (not attempted by D4P this pass; old Conker deferred candidate CURRENT 17614 copied verbatim from the file's #if 0 block)
void func_151D3480(void *arg0, f32 *arg1, void *arg2, s32 arg3, s32 arg4, s32 arg5) {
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
        s8 field42;
        s8 field43;
        s8 field44;
        s8 field45;
        s8 field46;
        s8 field47;
        s8 field48;
        s8 field49;
        s8 field4A;
        s8 field4B;
        s8 field4C;
        s8 field4D;
        s8 field4E;
        s8 field4F;
        s8 field50;
        s8 field51;
        s8 field52;
        s8 field53;
        s8 field54;
        s8 field55;
        s8 field56;
        s8 field57;
        s8 field58;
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
        s8 field60;
        s8 field61;
        s8 field62;
        s8 field63;
        s8 field64;
        s8 field65;
        s8 field66;
        s8 field67;
        s8 field68;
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
    ImpactPacket packet;
    Vec3 normal;
    f32 sp80;
    f32 sp7C;
    Motion aux;
    f32 temp_ft0;
    f32 temp_ft1;
    f32 temp_ft4;
    f32 temp_fv0;
    f32 temp_fv1;
    f32 temp_fv1_2;
    s32 var_v1;
    void *temp_v0;

    arg3 &= 0xFF;
    if (arg3 >= 6) {
        return;
    }
    var_v1 = arg3;
    switch (arg3) {                              /* irregular */
    case 4:
        sp190 = 0xC;
block_9:
        if (arg2 == 0) {
            temp_fv0 = *(f32 *)((u8 *)arg1 + 0);
            temp_fv1 = *(f32 *)((u8 *)arg1 + 4);
            temp_ft4 = *(f32 *)((u8 *)arg1 + 8);
            if (func_150AC9C0(*(f32 *)((u8 *)arg0 + 0) - temp_fv0, *(f32 *)((u8 *)arg0 + 4) - temp_fv1, *(f32 *)((u8 *)arg0 + 8) - temp_ft4, temp_fv0, temp_fv1, temp_ft4, &sp188, &surface.words[0], &position.x, &position.y, &position.z, &sp184, &sp198, 0, 0.0f) != 0) {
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
        if (var_v1 == 1) {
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
            func_15152B38(&emitter.field00, (u8)arg4, arg5);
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
            packet.field0C = D_800AB18C;
            packet.field08 = D_800AB18C;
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
                    temp_ft1 = (randomUnitFloat() * D_800AB1B4) + -744.0f;
                    packet.field50 = 0x39E8;
                    packet.field61 = 8;
                    packet.field4C = temp_ft1 * D_800AB1B8;
                    func_15132A4C(&packet.field00, 3, 0xFF, 0, (u8) (s32) arg4, arg5);
                }
            } else {
                aux.timer = (randomU32() & 0xF) + 0x14;
                aux.angle = 0.0f;
                aux.rate = ((randomUnitFloat() * D_800AB1BC) + D_800AB1BC) * D_800AB1C0;
                temp_ft0 = randomUnitFloat() * D_800AB1C4;
                packet.field54 = 0x12C;
                packet.field34 = 0.0f;
                packet.field38 = 0.0f;
                packet.field3C = 0.0f;
                aux.amplitude = (temp_ft0 + 4000.0f) * D_800AB1C8;
                packet.rotation = packet.transform;
                packet.field50 = 0x3980;
                packet.field61 = 0xC;
                packet.field4C = 0.0f;
                temp_v0 = func_15132A4C(&packet.field00, 3, 0xFF, 0x10, (u8) (s32) arg4, arg5);
                if (temp_v0 != 0) {
                    func_10022EC0((u8 *)temp_v0 + 0x170, &aux.timer, 0x10U);
                }
            }
        }
        if ((sp19F != 0) && (sp197 != 0)) {
            func_15102920((randomUnitFloat() * 20.0f) + 15.0f, 0xFF, &surface.words[0], &position.x, 0x12C, 1, 1, 0, (s32)(u8)arg4, arg5);
        }
        break;
    case 2:
        sp190 = 0x57;
        goto block_9;
    case 3:
        sp190 = 0x58;
        goto block_9;
    case 0:
        sp190 = 0x34;
        goto block_9;
    case 1:
        sp190 = 0x4D;
        goto block_9;
    default:
        sp190 = 0;
        goto block_9;
    }
}
