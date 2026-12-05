// func_151BA518 (src/game/game_1E73B0.c): stage 3: full=821 text=740 reloc=9 shape=266; whole-file: 711/715 insns, frame 0x1D8 vs 0x1E8, same 9 saved GPRs + fs0-fs5. Float literals proven (kept in fs1-fs3 across calls): 0.001f=D_800AA7D0, 28864.0f=D_800AA7D4, -14432.0f=D_800AA7D8. Separate loop counters i/j/k give the target's bne exits (Q1224). Remaining: uopt colours &angles (cand 369 -> fp) where the target leaves it uncoloured and instead puts loop-3 &D_800AA708[k] (cand 327, -ve save: s2 first-use cost) and the loop-2 bound 2 (cand 399) in s2 with matrix in s3; that costs the 4 missing addiu sp,0x15C struct-copy sources and adds a spill of &D_708[k]. Target has 16 more frame bytes of named locals below 'second' (0xC4); try named constant locals or per-loop source pointers, fewer CFG nodes (Q2355) to lower s2's first-use cost.
/* func_1514FCE8's burst config (Game1E73B0Effect's layout). */
typedef struct D10MEffect {
    s16 field00, field02, field04, field06;
    s32 field08, field0C;
    Vec3f position;
    f32 field1C, field20, field24, field28, field2C, field30;
    s32 field34, field38;
    f32 field3C, field40, field44, field48;
    s16 field4C, field4E, field50, field52, field54, field56;
    s8 field58;
    u8 pad59[3];
} D10MEffect;

typedef struct D10MHit {
    u8 data[0x24];
} D10MHit;

/* effectSpawnWithParams' source record (blood.c Blood38424Burst layout). */
typedef struct D10MBurst {
    f32 first, second, width, height;
    Vec3f angles, scale, position, velocity;
    f32 field40, field44, field48, field4C;
    s32 flags;
    s16 life;
    u16 kind;
    u8 byte58, pad59[3];
    s32 word5C;
    u8 colors[9], pad69, variant, pad6B;
    void *parent;
    u8 parentKind, pad71;
    s16 value72, value74;
    u8 pad76[6];
} D10MBurst;

typedef struct D10MObject {
    u8 pad0[0x14];
    f32 x, y, z;
    u8 pad20[0x1B];
    u8 type;
    u8 pad3C[0x38];
    u8 flags74;
    u8 pad75[0x15F];
    s32 matrix;
} D10MObject;

void func_1514FCE8(s16 *, u8, s32);
void collisionHitFromState(void *, void *);
void func_1503F404(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void matrixTransformOffset(f32 *, f32 *, s32);
void *effectSpawnWithParams(void *, s32, s32, void *, s32, u8, s32);
f32 randomUnitFloat(void);
extern s32 maxPlayerIndex;
extern s8 playerActorCount;
extern Vec3f D_800AA590;
extern Vec3f D_800AA59C;
extern Vec3f D_800AA5A8;
extern Vec3f D_800AA5B4[];
extern Vec3f D_800AA5CC[];
extern Vec3f D_800AA5FC[];
extern f32 D_800AA62C[];
extern Vec3f D_800AA63C;
extern Vec3f D_800AA648[];
extern Vec3f D_800AA660[];
extern Vec3f D_800AA678[];
extern Vec3f D_800AA6A8[];
extern Vec3f D_800AA6D8[];
extern f32 D_800AA708[];
extern f32 D_800AA7BC, D_800AA7C0, D_800AA7C4, D_800AA7C8, D_800AA7CC;
extern f32 D_800AA7DC;

void func_151BA518(void *arg0, u8 arg1, s32 arg2) {
    D10MEffect effect;
    D10MHit hit;
    Vec3f angles;
    s32 matrix;
    D10MBurst burst;
    Vec3f first;
    Vec3f second;
    f32 speed;
    s32 i;
    s32 j;
    s32 k;

    effect.field00 = 0;
    effect.field02 = 0xFF;
    effect.field04 = -0x3F;
    effect.field06 = 0x34;
    effect.field08 = 6;
    effect.field0C = 5 >> ((maxPlayerIndex >= 2) ? 1 : 0);
    effect.position.x = ((D10MObject *)arg0)->x;
    effect.position.y = ((D10MObject *)arg0)->y + 25.0f;
    effect.position.z = ((D10MObject *)arg0)->z;
    effect.field34 = 6;
    effect.field1C = 50.0f;
    effect.field20 = 42.0f;
    effect.field24 = 98.0f;
    effect.field28 = 68.0f;
    effect.field2C = D_800AA7BC;
    effect.field30 = D_800AA7C0;
    effect.field38 = 3 >> ((maxPlayerIndex >= 2 || playerActorCount >= 8) ? 1 : 0);
    effect.field4C = 0x19;
    effect.field4E = 0xF;
    effect.field50 = 0x64;
    effect.field52 = 0x64;
    effect.field54 = 0xC;
    effect.field56 = 0x14;
    effect.field3C = 18.0f;
    effect.field40 = D_800AA7C4;
    effect.field44 = D_800AA7C8;
    effect.field48 = 0.0f;
    if (maxPlayerIndex >= 2 || playerActorCount >= 8) {
        effect.field58 = -1;
    } else {
        effect.field58 = 0;
    }
    func_1514FCE8(&effect.field00, arg1, arg2);
    if (((D10MObject *)arg0)->matrix == 0 || (((D10MObject *)arg0)->flags74 & 0xF) == 0xF) {
        return;
    }
    collisionHitFromState(&hit, arg0);
    matrix = ((D10MObject *)arg0)->matrix + 0x40;
    func_1503F404(matrix, (s32)&first.x, (s32)&first.y, (s32)&first.z, (s32)&angles.x,
                  (s32)&angles.y, (s32)&angles.z, (s32)&second.x, (s32)&second.y, (s32)&second.z);
    burst.first = 1.0f;
    burst.scale.x = 1.0f;
    burst.scale.y = 1.0f;
    burst.scale.z = 1.0f;
    burst.flags = 0x39E9;
    burst.byte58 = 0;
    burst.word5C = 0;
    burst.colors[0] = 0xFF;
    burst.colors[1] = 0xD;
    burst.colors[2] = 0;
    burst.colors[3] = 0xC;
    burst.colors[4] = 0;
    burst.colors[5] = 0;
    burst.colors[6] = 0;
    burst.colors[7] = 0;
    burst.colors[8] = 2;
    burst.variant = 0;
    burst.parent = arg0;
    burst.second = D_800AA7CC;
    burst.field44 = 0.0f;
    burst.parentKind = ((D10MObject *)arg0)->type;
    burst.value72 = 0xC;
    burst.value74 = 0x15;

    speed = (randomUnitFloat() * 200.0f + 83.0f) * 0.001f;
    burst.life = randomU32() % 36 + 0x1E;
    burst.kind = 0x27;
    burst.width = burst.height = 0.75f;
    burst.field4C = (randomUnitFloat() * 0.0f + -488.0f) * 0.001f;
    matrixTransformOffset(&D_800AA590.x, &burst.position.x, matrix);
    matrixTransformOffset(&D_800AA59C.x, &burst.velocity.x, matrix);
    burst.velocity.x -= burst.position.x;
    burst.velocity.y -= burst.position.y;
    burst.velocity.z -= burst.position.z;
    burst.velocity.x *= speed;
    burst.velocity.y *= speed;
    burst.velocity.z *= speed;
    burst.angles = angles;
    burst.angles.x += 109.0f;
    burst.field40 = (randomUnitFloat() * 28864.0f + -14432.0f) * 0.001f;
    burst.field48 = (randomUnitFloat() * 28864.0f + -14432.0f) * 0.001f;
    effectSpawnWithParams(&burst, 3, 0xFF, &hit, 0, arg1, arg2);

    speed = (randomUnitFloat() * 200.0f + 83.0f) * 0.001f;
    burst.life = randomU32() % 36 + 0x1E;
    burst.kind = 0x28;
    burst.width = burst.height = 0.5f;
    burst.field4C = (randomUnitFloat() * 0.0f + -488.0f) * 0.001f;
    matrixTransformOffset(&D_800AA5A8.x, &burst.position.x, matrix);
    matrixTransformOffset(&D_800AA5B4[randomU32() & 1].x, &burst.velocity.x, matrix);
    burst.velocity.x -= burst.position.x;
    burst.velocity.y -= burst.position.y;
    burst.velocity.z -= burst.position.z;
    burst.velocity.x *= speed;
    burst.velocity.y *= speed;
    burst.velocity.z *= speed;
    burst.angles = angles;
    burst.field40 = (randomUnitFloat() * 28864.0f + -14432.0f) * 0.001f;
    burst.field48 = (randomUnitFloat() * 28864.0f + -14432.0f) * 0.001f;
    effectSpawnWithParams(&burst, 3, 0xFF, &hit, 0, arg1, arg2);

    burst.kind = 0x29;
    for (i = 0; i < 4; i++) {
        if (randomU32() & 1) {
            speed = (randomUnitFloat() * 200.0f + 83.0f) * 0.001f;
            burst.life = randomU32() % 36 + 0x1E;
            burst.width = burst.height = D_800AA62C[i];
            burst.field4C = (randomUnitFloat() * 0.0f + -488.0f) * 0.001f;
            matrixTransformOffset(&D_800AA5CC[i].x, &burst.position.x, matrix);
            matrixTransformOffset(&D_800AA5FC[i].x, &burst.velocity.x, matrix);
            burst.velocity.x -= burst.position.x;
            burst.velocity.y -= burst.position.y;
            burst.velocity.z -= burst.position.z;
            burst.velocity.x *= speed;
            burst.velocity.y *= speed;
            burst.velocity.z *= speed;
            burst.angles = angles;
            burst.field40 = (randomUnitFloat() * 28864.0f + -14432.0f) * 0.001f;
            burst.field48 = (randomUnitFloat() * 28864.0f + -14432.0f) * 0.001f;
            effectSpawnWithParams(&burst, 3, 0xFF, &hit, 0, arg1, arg2);
        }
    }

    burst.kind = 0x2B;
    matrixTransformOffset(&D_800AA63C.x, &burst.position.x, matrix);
    burst.width = burst.height = D_800AA7DC;
    for (j = 0; j < 2; j++) {
        if (randomU32() & 1) {
            speed = (randomUnitFloat() * 200.0f + 83.0f) * 0.001f;
            burst.life = randomU32() % 36 + 0x1E;
            burst.field4C = (randomUnitFloat() * 0.0f + -488.0f) * 0.001f;
            matrixTransformOffset(&D_800AA648[j].x, &burst.velocity.x, matrix);
            burst.velocity.x -= burst.position.x;
            burst.velocity.y -= burst.position.y;
            burst.velocity.z -= burst.position.z;
            burst.velocity.x *= speed;
            burst.velocity.y *= speed;
            burst.velocity.z *= speed;
            burst.angles = angles;
            burst.angles.x += D_800AA660[j].x;
            burst.angles.y += D_800AA660[j].y;
            burst.angles.z += D_800AA660[j].z;
            burst.field40 = (randomUnitFloat() * 28864.0f + -14432.0f) * 0.001f;
            burst.field48 = (randomUnitFloat() * 28864.0f + -14432.0f) * 0.001f;
            effectSpawnWithParams(&burst, 3, 0xFF, &hit, 0, arg1, arg2);
        }
    }

    burst.kind = 0x2C;
    for (k = 0; k < 4; k++) {
        if (randomU32() & 1) {
            speed = (randomUnitFloat() * 200.0f + 83.0f) * 0.001f;
            burst.life = randomU32() % 36 + 0x1E;
            burst.width = burst.height = D_800AA708[k];
            burst.field4C = (randomUnitFloat() * 0.0f + -488.0f) * 0.001f;
            matrixTransformOffset(&D_800AA678[k].x, &burst.position.x, matrix);
            matrixTransformOffset(&D_800AA6A8[k].x, &burst.velocity.x, matrix);
            burst.velocity.x -= burst.position.x;
            burst.velocity.y -= burst.position.y;
            burst.velocity.z -= burst.position.z;
            burst.velocity.x *= speed;
            burst.velocity.y *= speed;
            burst.velocity.z *= speed;
            burst.angles = angles;
            burst.angles.x += D_800AA6D8[k].x;
            burst.angles.y += D_800AA6D8[k].y;
            burst.angles.z += D_800AA6D8[k].z;
            burst.field40 = (randomUnitFloat() * 28864.0f + -14432.0f) * 0.001f;
            burst.field48 = (randomUnitFloat() * 28864.0f + -14432.0f) * 0.001f;
            effectSpawnWithParams(&burst, 3, 0xFF, &hit, 0, arg1, arg2);
        }
    }
}
