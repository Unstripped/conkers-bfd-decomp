// func_150D5A6C (src/game/game_1028F0.c): stage 6: full=40 text=0 reloc=40 shape=40; text-identical (fdiff CURRENT 0), needs own-rodata lever: game_1028F0 .rodata at 0x800A0A30 extent 0x80 = const kinds template {0x6C,0x6D,0x6E} (+0) + func_150D54C8 pool (+0xC) + this function's 19-literal pool 0x800A0A64-0x800A0AAC (+0x34); only diffs are %lo addends of literal loads. Extern f32 form scores text=7 (D_800A0A68 address takes s2 from &cosv).
typedef struct D9ASActor {
    u8 pad0[0x14];
    Vec3f position;
    u8 pad20[0xC];
    Vec3f previous;
    u8 pad38[3];
    u8 kind;
    u8 pad3C[0x38];
    u8 flags74;
    u8 pad75[0xD7];
    f32 width;
    f32 height;
    u8 pad154[0x30];
    s32 flags184;
    u8 pad188[0x4C];
    s32 unk1D4;
    u8 pad1D8[0x140];
    u8 *unk318;
} D9ASActor;

typedef struct D9ASBurst {
    f32 first, second, width, height;
    Vec3f angles, scale, position, velocity, acceleration;
    f32 scalar4C;
    s32 flags;
    s16 life, kind;
    u8 byte58, pad59[3];
    s32 word5C;
    u8 colors[9], pad69, variant, pad6B;
    void *parent;
    u8 parentKind, pad71;
    s16 value72, value74;
    u8 pad76[2];
    s32 word78;
} D9ASBurst;

s32 func_15134070(void *);
void func_10010630(u16, void *, s32, s32, s32);
void func_15145A50(u8 *);
s32 vec3Normalize(f32 *, f32 *, f32 *, f32 *);
s32 func_150AC9C0(f32, f32, f32, f32, f32, f32, void *, s16 *, f32 *, f32 *, f32 *, f32 *, s32 *, void *, f32);
s32 triangleGetBasis(void *, void *, void *, void *);
f32 vec3Dot(void *, void *);
s32 func_15146078(void *, void *, void *);
void *effectSpawn(void *, s32, s32, s32, u8, s32);
void func_151C0360(s32, s32, u8, s32);
void func_150D6388(f32 *, u8, s32);
void func_150D6434(s32, u8, s32);
void func_150D65F0(s32, s32, u8, s32);
void func_150D66A4(u8, u8, s32);
extern s32 *D_80089A20[];
extern s32 D_800A3F14[];
extern s32 maxPlayerIndex;

void func_150D5A6C(D9ASActor *actor, u8 arg1, s32 arg2) {
    Vec3f pos;
    Vec3f dir;
    Vec3f hit;
    u8 hitFlag;
    u8 valid;
    s16 triangle[9];
    f32 length;
    f32 inverse;
    s32 surface;
    s32 kind;

    hitFlag = 0;
    pos.x = actor->position.x;
    pos.y = actor->position.y + 50.0f;
    pos.z = actor->position.z;
    dir.x = actor->position.x - actor->previous.x;
    dir.y = actor->position.y - actor->previous.y;
    dir.z = actor->position.z - actor->previous.z;
    kind = func_15134070(actor);
    if (kind == 0x63) {
        return;
    }
    if ((actor->flags184 & 0x1F) == 0xE) {
        func_10010630(0x434, actor, 0x7D00, 0x2BC, 0x7D0);
    } else {
        func_10010630(0x4C8, actor, -0x7D00, 0x2BC, 0x7D0);
    }
    func_10010630((randomU32() & 1) + 0x2B6, actor, 0x7D00, 0x3E8, 0xBB8);
    func_10010630((randomU32() & 3) + 0x2B1, actor, 0x7D00, 0x2BC, 0x7D0);
    func_151C05A4(&pos.x, arg1, arg2);
    func_151C05F0(&pos.x, arg1, arg2);
    func_15145A50((u8 *)actor);
    if (actor->unk1D4 == 0) {
        return;
    }
    if ((actor->flags74 & 0xF) == 0xF) {
        return;
    }
    valid = (vec3Normalize(&dir.x, &dir.x, &length, &inverse) != 0) ? 1 : 0;
    if (valid) {
        f32 dist;

        if (func_150AC9C0(actor->previous.x, actor->previous.y, actor->previous.z, dir.x, dir.y, dir.z, 0,
                          triangle, &hit.x, &hit.y, &hit.z, &dist, 0, &surface, 0.0f)
            && (dist < 397.0f)) {
            hitFlag = 1;
        }
    }
    {
        Vec3f normal;
        Vec3f basisA;
        Vec3f basisB;
        s32 fallback;
        D9ASBurst burst;

        fallback = 1;
        if (hitFlag) {
            fallback = 0;
            if (triangleGetBasis(triangle, &basisA, &basisB, &normal) != 0) {
                f32 lenA;
                f32 invA;
                f32 lenB;
                f32 invB;
                f32 lenN;
                f32 invN;

                vec3Normalize(&basisA.x, &basisA.x, &lenA, &invA);
                vec3Normalize(&basisB.x, &basisB.x, &lenB, &invB);
                vec3Normalize(&normal.x, &normal.x, &lenN, &invN);
                if (vec3Dot(&normal, &dir) > 0.0f) {
                    normal.x = -normal.x;
                    normal.y = -normal.y;
                    normal.z = -normal.z;
                }
            } else {
                fallback = 1;
            }
        }
        if (fallback) {
            if (valid) {
                normal.x = -dir.x;
                normal.y = -dir.y;
                normal.z = -dir.z;
                func_15146078(&normal, &basisA, &basisB);
            } else {
                normal.x = 0.0f;
                normal.y = 1.0f;
                normal.z = 0.0f;
                basisA.x = 1.0f;
                basisA.y = 0.0f;
                basisA.z = 0.0f;
                basisB.x = 0.0f;
                basisB.y = 0.0f;
                basisB.z = 1.0f;
            }
        }
        burst.first = 1.0f;
        burst.second = 1.0f;
        normal.x *= 1000.0f;
        normal.y *= 1000.0f;
        normal.z *= 1000.0f;
        burst.width = actor->width;
        burst.height = actor->height;
        burst.scale.x = 1.0f;
        burst.scale.y = 1.0f;
        burst.scale.z = 1.0f;
        burst.position = pos;
        burst.flags = 0x21E8;
        burst.byte58 = 0;
        burst.word5C = 0;
        burst.colors[0] = 0xFF;
        burst.colors[1] = 8;
        burst.colors[2] = 0;
        burst.colors[3] = 0;
        burst.colors[4] = 0;
        burst.colors[5] = 0;
        burst.colors[6] = 0;
        burst.colors[7] = 0;
        burst.colors[8] = 2;
        burst.variant = 1;
        burst.parent = actor;
        burst.parentKind = actor->kind;
        burst.word78 = 0;
        burst.acceleration.y = 0.0f;
        {
            const s32 kinds[3] = { 0x6C, 0x6D, 0x6E };
            s32 i;
            f32 sinv;
            f32 cosv;
            f32 speed;

            burst.value72 = 0xC;
            burst.value74 = 0x15;
            for (i = 0; i < 3; i++) {
                speed = randomUnitFloat() * 0.0132f + 0.0298f;
                yawRadiusToXZOffset(randomU32() & 0xFF, randomUnitFloat() * 759.0f, &cosv, &sinv);
                burst.velocity.x = (basisA.x * cosv + basisB.x * sinv + normal.x) * speed;
                burst.velocity.y = (basisA.y * cosv + basisB.y * sinv + normal.y) * speed;
                burst.velocity.z = (basisA.z * cosv + basisB.z * sinv + normal.z) * speed;
                burst.angles.x = randomUnitFloat() * 360.0f;
                burst.angles.y = randomUnitFloat() * 360.0f;
                burst.angles.z = randomUnitFloat() * 360.0f;
                burst.acceleration.x = randomUnitFloat() * 38.444f + -19.222f;
                burst.acceleration.z = randomUnitFloat() * 38.4440002f + -19.2220001f; // ORIG: loads second pool words with the bits of the x row's 38.444f/-19.222f (lwc1 D_800A0A7C/D_800A0A80 at 0x150D6028/0x150D6030; x reads D_800A0A74/D_800A0A78)
                burst.scalar4C = randomUnitFloat() * 0.648f + -1.3970001f;
                burst.life = (randomU32() % 21U) + 30;
                burst.kind = kinds[i];
                effectSpawn(&burst, 0, 0, 0, arg1, arg2);
            }
        }
        {
            s32 j;
            f32 sin2;
            f32 cos2;
            f32 speed2;

            burst.value72 = 0xC;
            burst.value74 = 0x15;
            for (j = 2; j < D_800A3F14[kind]; j++) {
                speed2 = randomUnitFloat() * 0.02f + 0.0052f;
                yawRadiusToXZOffset(randomU32() & 0xFF, randomUnitFloat() * 723.0f, &cos2, &sin2);
                burst.velocity.x = (basisA.x * cos2 + basisB.x * sin2 + normal.x) * speed2;
                burst.velocity.y = (basisA.y * cos2 + basisB.y * sin2 + normal.y) * speed2;
                burst.velocity.z = (basisA.z * cos2 + basisB.z * sin2 + normal.z) * speed2;
                burst.angles.x = randomUnitFloat() * 360.0f;
                burst.angles.y = randomUnitFloat() * 360.0f;
                burst.angles.z = randomUnitFloat() * 360.0f;
                burst.acceleration.x = randomUnitFloat() * 40.45f + -20.225f;
                burst.acceleration.z = randomUnitFloat() * 40.4500008f + -20.2250004f; // ORIG: loads second pool words with the bits of the x row's 40.45f/-20.225f (lwc1 D_800A0AA0/D_800A0AA4 at 0x150D6220/0x150D6228; x reads D_800A0A98/D_800A0A9C)
                burst.scalar4C = randomUnitFloat() * 0.62600005f + -1.0890001f;
                burst.life = (randomU32() % 41U) + 40;
                burst.kind = D_80089A20[kind][j];
                effectSpawn(&burst, 0, 0, 0, arg1, arg2);
            }
        }
        if ((actor->unk318 != NULL) && (maxPlayerIndex <= 0)) {
            func_150D66A4(actor->unk318[0x23D], arg1, arg2);
        }
        if (hitFlag && (actor->unk318 != NULL)) {
            if ((surface & 0x1F) == 0xE) {
                func_150D65F0((s32)triangle, (s32)&hit, arg1, arg2);
            } else {
                func_151C0360((s32)triangle, (s32)&hit, arg1, arg2);
            }
        }
        func_150D6434((s32)&pos, arg1, arg2);
        func_150D6388(&pos.x, arg1, arg2);
    }
}
