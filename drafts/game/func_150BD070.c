// func_150BD070 (src/game/game_E8C10.c): stage 6 (text-identical): full=32 text=0 reloc=32 shape=32; D9AE: ring fix = Q1799: 0xCE00 written as its five flag bits '| 0x8000 | 0x4000 | 0x800 | 0x400 | 0x200' (ugen one or per term, as1 merges them into one ori and renames the preceding '| A' or onto the run's second-to-last register, so the 4 hidden temps sit between 'ori t7,s0,7' and 'or t0,t7,s1'); remaining reloc diff = its 16 literals (object .rodata+0x50..0x8F = ROM 0x8009FEFC..0x8009FF38), needs placement: split (0x00,0x50)@0x8009FEA8 + (0x50,0x40)@0x8009FEFC, or the whole-TU lever in .scratch/D9AE/levB/game_E8C10.c (.rodata 0xB0 @0x8009FE90 ROM-exact: const u8 ids[2]={0x4C,0x4D} here, BB760 0.05f/0.01f/0.05f/0.01f/0.2f, BCFB8 1.1f)
typedef struct GameE8C10Particle {
    f32 field0;
    f32 field4;
    f32 field8;
    f32 fieldC;
    f32 field10;
    f32 field14;
    f32 field18;
    f32 field1C;
    f32 field20;
    f32 field24;
    f32 field28;
    f32 field2C;
    f32 field30;
    f32 field34;
    f32 field38;
    f32 field3C;
    f32 field40;
    f32 field44;
    f32 field48;
    f32 field4C;
    s32 field50;
    s16 field54;
    s16 field56;
    u8 field58;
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
    s8 field69;
    u8 field6A;
    u8 pad6B[0x1];
    s32 field6C;
    u8 field70;
    u8 pad71[0x1];
    s16 field72;
    s16 field74;
    u8 pad76[0x2];
    s32 field78;
} GameE8C10Particle;

f32 randomUnitFloat(void);

typedef union D9RPointIds {
    u16 value;
    u8 bytes[2];
} D9RPointIds;

typedef struct D9RScenePoint {
    s16 x, y, z;
} D9RScenePoint;

typedef struct D9RSpawn {
    s32 field00, field04;
    s16 field08, lifetime;
    s32 field0C, field10;
    u8 colors[8];
    u8 field1C, field1D;
    s16 field1E, field20, field22;
    f32 field24, field28, field2C;
    Vec3f position, velocity, direction;
    f32 field54;
    s32 flags, field5C;
    s8 controls[6];
    u8 field66;
    u8 pad67;
    s16 field68;
    u8 pad6A[2];
    f32 field6C;
} D9RSpawn;

void scenePointVolumeRandomPoint(void *, void *);
void yawPitchRadiusToVector(s16, s16, f32, void *);
void *effectSpawnWithParams(void *, s32, s32, s32, s32, u8, s32);
void *func_10022EC0(void *, const void *, u32);
void func_151D5334(void *, f32, f32, f32, u8, u8, s32);
extern D9RPointIds D_8009FE90;
extern s32 scenePointTable;
extern Vec3f D_800A5480;

void func_150BD070(u8 arg0, s32 arg1) {
    D9RScenePoint *points[2];
    D9RPointIds ids;

    ids = D_8009FE90;
    points[0] = (D9RScenePoint *)(ids.bytes[0] * 0x34 + scenePointTable);
    points[1] = (D9RScenePoint *)(ids.bytes[1] * 0x34 + scenePointTable);
    {
        s16 i;
        GameE8C10Particle particle;

        i = randomU32() % 9U + 0xD;
        particle.field50 = 0x12DE8;
        particle.field56 = 1;
        particle.field58 = 0;
        particle.field5C = 0;
        particle.field60 = 0xFF;
        particle.field61 = 8;
        particle.field62 = 0;
        particle.field63 = 0;
        particle.field64 = 0;
        particle.field65 = 0;
        particle.field66 = 0;
        particle.field67 = 0;
        particle.field68 = 2;
        particle.field69 = -1;
        particle.field6A = 2;
        particle.field6C = 0;
        particle.field70 = 0;
        particle.field72 = 0xC;
        particle.field74 = 0x15;
        particle.field78 = 0;
        particle.field0 = 1.0f;
        particle.field4 = 1.0f;
        particle.field1C = 1.0f;
        particle.field20 = 1.0f;
        particle.field24 = 1.0f;
        particle.field44 = 0.0f;
        for (; i > 0; i--) {
            particle.field54 = randomU32() % 26U + 0x28;
            particle.field8 = particle.fieldC = randomUnitFloat() * 0.24700001f + 0.20300001f;
            particle.field10 = randomUnitFloat() * 360.0f;
            particle.field14 = randomUnitFloat() * 360.0f;
            particle.field18 = randomUnitFloat() * 360.0f;
            particle.field40 = randomUnitFloat() * 45.466003f + -22.733002f;
            particle.field48 = randomUnitFloat() * 45.466003f + -22.733002f;
            scenePointVolumeRandomPoint(points[randomU32() & 1], &particle.field28);
            yawPitchRadiusToVector(randomU32() % 31U - 0x54, randomU32() % 26U - 0x2D,
                                   randomUnitFloat() * 21.800001f + 30.2f, &particle.field34);
            particle.field4C = randomUnitFloat() * 1.1290001f + -1.909f;
            effectSpawnWithParams(&particle, 3, 0xFF, 0, 0, arg0, arg1);
        }
    }
    {
        s16 j;
        D9RSpawn packet;
        f32 value;
        void *result;

        j = randomU32() % 9U + 0x11;
        packet.field00 = 0x200005;
        packet.field04 = 0;
        packet.field08 = 0x5103;
        packet.field0C = 0;
        packet.field10 = 0;
        packet.colors[0] = 0xD4;
        packet.colors[1] = 0xAA;
        packet.colors[2] = 8;
        packet.colors[3] = 0xFF;
        packet.colors[4] = 0x15;
        packet.colors[5] = 4;
        packet.colors[6] = 0;
        packet.field1C = 0xFF;
        packet.field1D = 0x6C;
        packet.field1E = 0x23;
        packet.field20 = 7;
        packet.field24 = 1.012537f;
        packet.velocity = D_800A5480;
        packet.flags = 7 | ((randomU32() & 1) ? 0x40 : 0) | ((randomU32() & 1) ? 0x80 : 0) | 0x8000 | 0x4000 |
                       0x800 | 0x400 | 0x200 | 0x20000 | 0x800000;
        packet.field5C = 0;
        packet.controls[0] = 8;
        packet.controls[1] = 6;
        packet.controls[2] = 0x10;
        packet.controls[3] = -1;
        packet.controls[4] = -1;
        packet.controls[5] = 0;
        packet.field66 = 0xFF;
        packet.field68 = 0;
        packet.field6C = 0.0f;
        value = 0.917015f;
        for (; j > 0; j--) {
            packet.field22 = packet.lifetime = randomU32() % 31U + 0x1E;
            packet.colors[7] = randomU32() % 101U + 0x9B;
            packet.field28 = packet.field2C = randomUnitFloat() * 755.0f + 1262.0f;
            scenePointVolumeRandomPoint(points[randomU32() & 1], &packet.position);
            yawPitchRadiusToVector(randomU32() % 41U - 0x59, randomU32() % 51U - 0x40,
                                   randomUnitFloat() * 45.600002f + 18.800001f, &packet.direction);
            packet.field54 = randomUnitFloat() * 0.559f + -0.777f;
            result = func_15130280(&packet, 1, NULL, 4, arg0, arg1);
            if (result != NULL) {
                func_10022EC0((u8 *)result + 0xA8, &value, 4U);
            }
        }
    }
    {
        Vec3f origin;

        origin.x = points[0]->x;
        origin.y = points[0]->y;
        origin.z = points[0]->z;
        func_151D5334(&origin, 0.0f, 1000.0f, 0.001f, 5, arg0, arg1);
    }
    {
        Vec3f origin;

        origin.x = points[0]->x;
        origin.y = points[0]->y;
        origin.z = points[0]->z;
        func_151D5404(&origin, 506.0f, 1013.0f, 0.0009871669f, 0xF, 0x14, arg0, arg1);
    }
}
