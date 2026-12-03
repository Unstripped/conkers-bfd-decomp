// func_150FA520 (src/game/game_127060.c): stage 5: full=2 text=2 reloc=0 shape=2; D8AN: C unchanged (park == src). Derived ugen rule from a 748-file ugen corpus (.scratch/D8AN/copystat*.py): a word struct copy right after a conditional branch with no store in between emits the double-.set-noat idiom (data reg = queue front+1, 162 vs 17 cases) and single-noat (front+2, target t3) after a store (373 vs 51); branch on a uopt register (v0 here) is double in 98/99 cases. Copy-first (needed for the late sh zero, Q1747) therefore always gets t2. Tried without effect (mini harness .scratch/D8AN/mini): store before the branch, if(transform) / pointer transform / inline assignment / reload in the test / arg-register tests, block scopes around either call (f1-f8), hit/origin block-scoped, byte-offset/pointer/index spellings of copy src or dst (h1-h7). 7.1 ugen eval_mov source (decompals ido-matching-decomp) differs from 5.3 (5.3 always uses at), so the state variable is unidentified; next: find a 5.3 ugen disassembly of eval_mov or accept park.
typedef struct Game127060Primary {
    s16 field00, field02, field04, field06;
    Vec3f position;
    f32 field14, field18, field1C, field20, field24, field28;
    s16 field2C, field2E, field30, field32, field34, field36, field38, field3A;
    u8 field3C;
    u8 pad3D[3];
    f32 field40;
    s16 field44, field46;
    s32 field48;
} Game127060Primary;

typedef struct Game127060Secondary {
    s16 field00, field02, field04, field06;
    Vec3f position;
    s16 field14, field16;
    f32 field18, field1C;
    s16 field20, field22;
    f32 field24, field28;
    u8 field2C, field2D;
    u8 pad2E[2];
    f32 field30, field34;
    s8 field38, field39;
    u8 pad3A[2];
    f32 field3C;
    s8 field40;
    u8 pad41[3];
    f32 field44;
} Game127060Secondary;

typedef struct Game127060Spark {
    s32 field00, field04;
    s16 field08, field0A;
    s32 field0C, field10;
    u8 field14, field15, field16, field17;
    u8 field18, field19, field1A, field1B, field1C, field1D;
    s16 field1E, field20, field22;
    f32 field24, field28, field2C;
    Vec3f position;
    Vec3f field3C;
    Vec3f field48;
    f32 field54;
    s32 flags, field5C;
    u8 field60, field61, field62;
    s8 field63, field64;
    u8 field65, field66;
    u8 pad67[9];
} Game127060Spark;

typedef struct Game127060SparkMotion {
    f32 field00, field04, field08, field0C, field10;
} Game127060SparkMotion;

f32 randomUnitFloat(void);
void particleBurstEmit(s16 *, void *, void *, u8, s32);
void func_15150178(s16 *, f32 *, void *, u8, s32);
extern Vec3f D_800A1CFC[];
extern f32 D_800A1D98;
extern f32 D_800A1D9C;
extern f32 D_800A1DA0;
extern f32 D_800A1DA4;
extern f32 D_800A1DA8;
extern f32 D_800A1DAC;
extern f32 D_800A1DB0;
extern f32 D_800A1DB4;

void func_150FA520(void *arg0, u8 arg1, u8 arg2, s32 arg3) {
    Vec3f origin;
    Game71820Hit hit;
    Game127060Primary primary;
    Game127060Secondary secondary;
    Game127060Spark spark;
    Game127060SparkMotion motion;
    s32 transform;

    transform = *(s32 *)((u8 *)arg0 + 0x1D4);
    if (transform != 0) {
        matrixTransformOffset((f32 *)&D_800A1CFC[arg1], (f32 *)&origin, transform + 0x140);
        collisionHitFromState(&hit, (struct Game71820CollisionState *)arg0);
        {
        void *result;
        primary.field00 = 0;
        primary.position = origin;
        primary.field14 = 4.0f;
        primary.field2C = 9;
        primary.field2E = 6;
        primary.field02 = 0xFF;
        primary.field04 = -0x28;
        primary.field06 = 0x32;
        primary.field30 = 3;
        primary.field32 = 1;
        primary.field34 = 0x1E;
        primary.field36 = 0x32;
        primary.field38 = 0x64;
        primary.field3A = 0x64;
        primary.field44 = 0x10;
        primary.field46 = 0xF;
        primary.field48 = 0;
        primary.field3C = 1;
        primary.field18 = D_800A1D98;
        primary.field1C = D_800A1D9C;
        primary.field20 = D_800A1DA0;
        primary.field24 = 12.0f;
        primary.field28 = D_800A1DA4;
        primary.field40 = 1.0f;
        particleBurstEmit(&primary.field00, &primary.position, &hit, arg2, arg3);
        {
        s32 first;
        secondary.position = origin;
        secondary.field00 = 0;
        secondary.field14 = 7;
        secondary.field16 = 6;
        secondary.field02 = 0xFF;
        secondary.field04 = -0x3F;
        secondary.field06 = 0x18;
        secondary.field20 = 0x23;
        secondary.field22 = 0xB;
        secondary.field2C = 0x64;
        secondary.field2D = 0x64;
        secondary.field38 = 1;
        secondary.field39 = 1;
        secondary.field40 = 1;
        secondary.field18 = 8.0f;
        secondary.field1C = 10.0f;
        secondary.field24 = D_800A1DA8;
        secondary.field28 = D_800A1DAC;
        secondary.field30 = 123.0f;
        secondary.field34 = 104.0f;
        secondary.field3C = 1.0f;
        secondary.field44 = D_800A1DB0;
        func_15150178(&secondary.field00, (f32 *)&secondary.position, &hit, arg2, arg3);
        motion.field00 = 0.0f;
        motion.field08 = D_800A1DB4;
        motion.field04 = randomUnitFloat() * 3.0f + 10.0f;
        motion.field0C = randomUnitFloat() * 100.0f + 100.0f;
        motion.field10 = motion.field0C / (motion.field04 * motion.field04);
        spark.field1B = (u32)motion.field0C;
        spark.field1D = 0x79;
        spark.field08 = 0x4403;
        spark.field00 = 0x200005;
        spark.field04 = 0;
        spark.field0C = 0;
        spark.field10 = 0;
        spark.field18 = 0xDC;
        spark.field19 = 0xDC;
        spark.field1A = 0xFF;
        spark.field17 = 0xFF;
        spark.field14 = 0xFF;
        spark.field15 = 0xFF;
        spark.field16 = 0xFF;
        spark.field1C = 0xFF;
        spark.position = origin;
        spark.field3C = D_800A5480;
        spark.field1E = 1;
        spark.field20 = 0xFF;
        spark.field22 = 1;
        spark.field24 = 1.0f;
        if (randomU32() & 1) {
            first = 0x40;
        } else {
            first = 0;
        }
        spark.flags = ((randomU32() & 1) ? 0x80 : 0) | 0x4C000 | first;
        spark.field60 = 6;
        spark.field61 = 6;
        spark.field62 = 0x27;
        spark.field63 = -1;
        spark.field64 = -1;
        spark.field65 = 0;
        spark.field5C = 0;
        spark.field66 = 0xFF;
        spark.field48 = D_800A5480;
        spark.field0A = 0x12C;
        spark.field28 = 0.0f;
        spark.field2C = 0.0f;
        spark.field54 = 0.0f;
        result = func_15130280(&spark, 1, NULL, 0x14, arg2, arg3);
        if (result != NULL) {
            func_10022EC0((u8 *)result + 0xA8, &motion, 0x14);
        }
        func_151C329C(&origin, arg2, arg3);
        }
        }
    }
}
