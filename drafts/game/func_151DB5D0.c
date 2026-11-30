// func_151DB5D0 (src/game/game_2062D0.c): stage 6 done: full=6 text=0 reloc=6 shape=6 (reloc = own .rodata literals 0.05f/0.03f/0.05f at D_800AB4B4..BC, needs a us-rodata.ld piece at file .rodata+0x2C); narrow ABI (u8,f32*,f32*,f32,f32,f32,f32,s16,u8,s16,s16,u8,u8,s32); bare u8 tests; field1B before field1C; 6 and 0xCE00 written as single bits
#include "types.h"
#include "game_functions.h"

typedef struct {
    s32 words[3];
} Game2062D0Vector3;

typedef struct {
    s32 field00;
    s32 field04;
    s16 field08;
    s16 field0A;
    s32 field0C;
    s32 field10;
    u8 field14, field15, field16, field17;
    u8 field18, field19, field1A, field1B, field1C, field1D;
    s16 field1E, field20, field22;
    f32 field24, scaleY, scaleX;
    Game2062D0Vector3 position;
    Game2062D0Vector3 vector3C;
    Game2062D0Vector3 vector48;
    f32 field54;
    s32 flags;
    s32 field5C;
    s8 field60, field61, field62, field63, field64, field65;
    u8 field66;
    u8 pad67;
    s16 field68;
    u8 pad6A[2];
    f32 field6C;
} Game1DC034Packet;
extern f32 D_800A5480;
void *func_10022EC0(void *, const void *, u32);
f32 randomUnitFloat(void);
typedef struct Game1DB5D0Extension {
    u8 flags;
    u8 pad1[3];
    f32 scale;
    s8 angleX, angleY, angleZ;
    s8 stepX, stepY, stepZ;
    u8 padE[2];
    Vec3f amplitude;
} Game1DB5D0Extension;

extern void (*D_8008FD38[])(void *);

void *func_151DB5D0(u8 arg0, f32 *arg1, f32 *arg2, f32 arg3, f32 arg4,
                    f32 arg5, f32 arg6, s16 arg7, u8 arg8, s16 arg9,
                    s16 arg10, u8 arg11, u8 arg12, s32 arg13) {
    Game1DC034Packet packet;
    void *result;
    Game1DB5D0Extension extension;
    s32 random2;
    s32 timed;
    s32 mode;
    s32 random1;

    timed = arg11 ? 1 : 0;
    mode = arg5 == 1.0f ? 0 : 2;
    extension.flags = mode | timed;
    extension.scale = arg5;
    extension.angleX = 0;
    extension.angleY = 0;
    extension.angleZ = 0;
    if (arg11) {
        extension.stepX = randomU32() % 7U - 3;
        extension.stepY = randomU32() % 7U - 3;
        extension.stepZ = randomU32() % 7U - 3;
        extension.amplitude.x = (randomUnitFloat() * 0.05f + 0.05f) * arg3;
        extension.amplitude.y = (randomUnitFloat() * 0.03f + 0.03f) * arg3;
        extension.amplitude.z = (randomUnitFloat() * 0.05f + 0.05f) * arg3;
    } else {
        extension.stepX = 0;
        extension.stepY = 0;
        extension.stepZ = 0;
        extension.amplitude = *(Vec3f *)&D_800A5480;
    }
    D_8008FD38[arg0](&packet);
    packet.field1D = 0x6C;
    packet.field08 = 0x5103;
    packet.field00 = 0x200005;
    packet.field04 = 0x9F0600;
    if (arg7 == -1) {
        packet.field0A = 300;
    } else {
        packet.field0A = arg7;
    }
    packet.field0C = 0;
    packet.field10 = 0;
    packet.field17 = 255;
    packet.field1B = arg8;
    packet.field1C = 255;
    packet.scaleX = arg3;
    packet.scaleY = arg3;
    packet.position = *(Game2062D0Vector3 *)arg1;
    packet.vector3C = *(Game2062D0Vector3 *)&D_800A5480;
    packet.vector48 = *(Game2062D0Vector3 *)arg2;
    packet.field54 = arg6;
    packet.field1E = arg9;
    packet.field20 = arg10;
    if (arg7 == -1) {
        packet.field22 = 1;
    } else {
        packet.field22 = arg7;
    }
    packet.field24 = arg4;
    random1 = (randomU32() & 1) ? 0x80 : 0;
    random2 = (randomU32() & 1) ? 0x40 : 0;
    timed = arg7 == -1 ? 0 : 1;
    mode = arg11 ? 0x1000 : 0;
    packet.flags = mode | timed | 4 | 2 | random2 | random1 | 0x8000 | 0x4000 | 0x800 | 0x400 | 0x200 | 0x40000 | 0x800000;
    packet.field60 = 8;
    packet.field61 = 6;
    packet.field62 = 5;
    packet.field63 = -1;
    packet.field64 = -1;
    packet.field65 = 0;
    packet.field5C = 0;
    packet.field66 = 255;
    packet.field68 = 1000;
    packet.field6C = 1000.0f;
    result = func_15130280(&packet, 1, NULL, 0x1C, arg12, arg13);
    if (result != NULL) {
        func_10022EC0((u8 *)result + 0xA8, &extension, 0x1C);
    }
    return result;
}
