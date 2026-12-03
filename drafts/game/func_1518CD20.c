// func_1518CD20 (src/game/game_1BA1D0.c): stage 6: full=19 text=11 reloc=8 shape=12 (D8AB); everything matches except the 114.0f sinCosScaled argument: uopt colours it into fs1 (mov.s f14,f22 per call, one extra insn) where the target rematerialises lui/mtc1 per call and puts 111/-90 in fs1/fs2. Fixes: count = remaining = ...; u32 motionFlags + game_10E510 flag ternaries; u8 flag + f32 speed block-scoped in the do body (.endb before the loop branch -> bgtzl); spawn stores in struct order (FIFO ring); point/center inline; bytes inline. Literal pool D_800A7450..5C: pi, 1.0405689f, 0.85338098f, 0.001f.
typedef struct Game1BA1D0Spawn {
    s32 flags, word04;
    s16 type, life;
    s32 word0C, word10;
    u8 color[4], color2[4];
    u8 byte1C, byte1D;
    s16 short1E, short20, short22;
    f32 value24, scaleX, scaleY;
    Vec3f position, offset, velocity;
    f32 acceleration;
    u32 motionFlags;
    u8 unused5C[4];
    s8 byte60, byte61, byte62, byte63, byte64, byte65;
    u8 unused66[0xA];
} Game1BA1D0Spawn;

void *func_10003C6C(s32, s32, s32, s32, s32);
void *func_10022EC0(void *, const void *, u32);
f32 randomUnitFloat(void);
void sinCosScaled(f32, f32, f32 *, f32 *);
void pointsTransformByRotationPosition(void *, Vec3f *, Vec3f *, s32);

void func_1518CD20(void *arg0, u8 arg1, s32 arg2) {
    s32 pad;
    Game1BA1D0Spawn spawn;
    Vec3f *points;
    Vec3f *transformed;
    u8 *result;
    f32 extra;
    s16 count;
    s16 remaining;
    s16 i;

    count = remaining = randomU32() % 11U + 25;
    if (count > 0) {
        points = func_10003C6C((count + 1) * sizeof(Vec3f), 3, 1, 0, 1);
        transformed = func_10003C6C((count + 1) * sizeof(Vec3f), 3, 1, 0, 1);
        if (points != NULL && transformed != NULL) {
            i = 0;
            if (count > 0) {
                do {
                    sinCosScaled(randomUnitFloat() * 3.1415927f + 3.1415927f, 114.0f, &points[i].x, &points[i].z);
                    points[i].x += 111.0f;
                    points[i].y = -90.0f;
                    i++;
                } while (i < count);
                i = 0;
            }
            points[count].x = 111.0f;
            points[count].y = -90.0f;
            points[count].z = 0.0f;
            pointsTransformByRotationPosition(arg0, points, transformed, count + 1);
            spawn.byte1D = 0x6C;
            spawn.type = 0x5103;
            spawn.flags = 0x200005;
            spawn.color[0] = 0xE7;
            spawn.color[1] = 0xE7;
            spawn.color[2] = 0xB6;
            spawn.color2[0] = 0x9E;
            spawn.color2[1] = 0x9E;
            spawn.color2[2] = 0x62;
            spawn.word04 = 0;
            spawn.word0C = 0;
            spawn.word10 = 0;
            spawn.color[3] = 0xFF;
            spawn.byte1C = 0xFF;
            spawn.offset.x = 0.0f;
            spawn.offset.y = 0.0f;
            spawn.offset.z = 0.0f;
            spawn.short1E = 25;
            spawn.short20 = 10;
            spawn.motionFlags = 0x80CE07;
            spawn.byte60 = 8;
            spawn.byte61 = 6;
            spawn.byte62 = 16;
            spawn.byte63 = -1;
            spawn.byte64 = -1;
            spawn.byte65 = 0;
            spawn.value24 = 1.0405689f;
            extra = 0.85338098f;
            do {
                u8 flag;
                f32 speed;

                spawn.motionFlags &= ~0xC0;
                flag = (randomU32() & 1) ? 0x80 : 0;
                spawn.motionFlags |= ((randomU32() & 1) ? 0x40 : 0) | flag;
                speed = (randomUnitFloat() * 202.0f + 250.0f) * 0.001f;
                spawn.short22 = spawn.life = randomU32() % 26U + 25;
                spawn.scaleY = randomUnitFloat() * 105.0f + 150.0f;
                spawn.scaleX = spawn.scaleY;
                spawn.position = transformed[i];
                spawn.velocity.x = (transformed[i].x - transformed[count].x) * speed;
                spawn.velocity.y = (transformed[i].y - transformed[count].y) * speed;
                spawn.velocity.z = (transformed[i].z - transformed[count].z) * speed;
                spawn.acceleration = (randomUnitFloat() * 880.0f + 13.0f) * 0.001f;
                spawn.color2[3] = randomU32() % 176U + 80;
                result = func_15130280(&spawn, 1, NULL, 4, arg1, arg2);
                if (result != NULL) {
                    func_10022EC0(result + 0xA8, &extra, 4);
                }
                remaining--;
                i++;
            } while (remaining > 0);
        }
    }
}
