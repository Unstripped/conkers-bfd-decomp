// func_150EB8C4 (src/game/game_1188E0.c): stage 3: full=82 text=80 reloc=2 shape=68; not attempted by D8Q (budget), Conker candidate as stored in the file's #if 0 block: frame 0x120 vs 0x110, packet 16 bytes high, float snapshot allocation and init scheduling.
typedef struct Game1188E0Particle {
    f32 field0, field4, field8, fieldC;
    Vec3f angles, scale, position, velocity, field40;
    f32 field4C;
    s32 field50;
    s16 field54, field56;
    u8 field58, pad59[3];
    s32 field5C;
    u8 field60, field61, field62, field63;
    u8 field64, field65, field66, field67;
    u8 field68, pad69, field6A, pad6B;
    s32 field6C;
    u8 field70, pad71;
    s16 field72, field74;
    u8 pad76[2];
    s32 field78;
} Game1188E0Particle;

f32 randomUnitFloat(void);
void func_150E83AC(void *, s16, u8, s32);
void *func_15164F0C(u8, u8, void *, u8, s32);
void func_151D5514(void *, u8, s32);
void *func_151541B8(void *, f32, f32, f32, f32, u8, s32);
void *effectSpawnWithParams(void *, s32, s32, s32, s32, u8, s32);
void yawPitchRadiusToVector(s16, s16, f32, void *);
extern Vec3f D_800A1490, D_800A149C;
extern Vec3f D_800A14A8[], D_800A5480;
extern u8 D_800A14D8[], D_800BE9EB;
extern f32 D_800A14E8, D_800A14EC, D_800A14F0, D_800A14F4, D_800A14F8;

void func_150EB8C4(void) {
    Game1188E0Particle packet;
    f32 range40, base40, range4C, base4C;
    u32 yaw, pitch;
    u8 index;

    func_15164F0C(2, D_800BE9EB, NULL, 255, 1);
    func_150E83AC(&D_800A149C, (s16)(randomU32() % 62U + 120), 255, 1);
    func_151D5514(&D_800A1490, 255, 1);
    func_151D3FF4(&D_800A1490.x, 255, 1);
    range40 = randomUnitFloat();
    func_151541B8(&D_800A1490, range40 * 4.0f + 12.0f, 1.6409999f,
                 (f32)(randomU32() % 56U + 200), 0.0f, 255, 1);
    packet.fieldC = 1.0f;
    packet.field8 = 1.0f;
    packet.field0 = 9.0f;
    packet.field4 = D_800A14E8;
    packet.angles = D_800A5480;
    base4C = D_800A14EC;
    range4C = D_800A14F0;
    packet.field40.y = 0.0f;
    base40 = D_800A14F4;
    packet.scale.x = 1.0f;
    packet.scale.y = 1.0f;
    packet.scale.z = 1.0f;
    packet.field50 = 0x29E9;
    packet.field58 = 0;
    packet.field5C = 0;
    packet.field60 = 255;
    packet.field61 = 13;
    packet.field62 = 0;
    packet.field63 = 12;
    packet.field64 = 0;
    packet.field65 = 0;
    packet.field66 = 0;
    packet.field67 = 0;
    packet.field68 = 2;
    packet.field6A = 2;
    packet.field6C = 0;
    packet.field70 = 0;
    packet.field72 = 25;
    packet.field74 = 10;
    packet.field78 = 0;
    range40 = D_800A14F8;
    index = 0;
    do {
        packet.position = D_800A14A8[index];
        yaw = randomU32();
        pitch = randomU32();
        yawPitchRadiusToVector((s16)(yaw % 26U + 45), (s16)((pitch & 15) - 25),
                     randomUnitFloat() * 30.0f + 15.0f, &packet.velocity);
        packet.field40.x = randomUnitFloat() * range40 + base40;
        packet.field40.z = randomUnitFloat() * range40 + base40;
        packet.field4C = randomUnitFloat() * range4C + base4C;
        packet.field54 = randomU32() % 51U + 50;
        packet.field56 = D_800A14D8[index];
        effectSpawnWithParams(&packet, 3, 255, 0, 0, 255, 1);
        index++;
    } while (index < 4);
}
