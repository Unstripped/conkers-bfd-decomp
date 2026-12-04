// func_150B963C (src/game/game_E6A10.c): stage 6: full=2 text=0 reloc=2 shape=2; text-identical in .scratch/D9S/game_E6A10.c, only reloc D_8009FE00 -> own .rodata: 0.2f literal (0x3E4CCCCD) loaded once across the three lerp stores; the TU .rodata (0.2f + 12 zero bytes) equals ROM 0x8009FE00..0x8009FE0F and needs a reviewed us-rodata.ld placement there. Keys: speed arm declares sine/cosine (its .endb after return 1 sets as1 XBB so the collision beqz takes beqzl + join instr), else-block Vec3f pos, descriptor scope after pos.y, Vec3f p with p.z uncoloured, inline squared diffs keep distSq dead home store
typedef struct D9SActor {
    s32 id;
    u8 pad04[0x10];
    Vec3f position;
    u8 pad20[0x1B];
    u8 state;
    f32 speed;
    u8 pad40[0x36];
    u16 yaw;
} D9SActor;

typedef struct D9SObject {
    u8 pad00;
    u8 field01;
    u8 pad02[0xA];
    u8 field0C;
    u8 pad0D[3];
    f32 radius;
    u8 pad14[0xC];
    Vec3f position;
    u8 pad2C[0xC];
    Vec3f origin;
    Vec3f velocity;
    u8 pad50[0x10];
    s32 flags;
    s16 field64;
    u8 pad66[0xB];
    u8 field71;
    u8 pad72;
    u8 field73;
    u8 pad74;
    u8 field75;
    u8 pad76[2];
    u8 field78;
    u8 pad79[0x97];
    f32 ground;
    u8 field114[0x14];
    s32 field128;
    u8 pad12C[0x20];
    s32 field14C;
    u8 pad150[0x18];
    s32 field168;
} D9SObject;

typedef struct D9SDescriptor {
    u8 kind;
    u8 field01;
    s16 mode;
    s16 lifetime;
    u8 pad06[2];
    s32 field08;
    s32 field0C;
    u8 color[4];
    f32 scale14;
    f32 scale18;
    Vec3f position;
    Vec3f velocity;
    Vec3f acceleration;
    s32 flags;
    u8 field44;
    u8 field45;
    u8 field46;
    u8 field47;
    u8 pad48[8];
    s32 field50;
    s16 field54;
    s16 field56;
} D9SDescriptor;

typedef struct D9SParticle {
    u8 pad000[0x128];
    f32 field128[2];
} D9SParticle;

typedef struct D9SBurst {
    Vec3f position;
    f32 sizeBase, sizeRange, growthBase, growthRange, speedBase, speedRange;
    s16 countBase, countRange, yawBase, yawRange, pitchBase, pitchRange;
    s16 fadeBase, fadeRange, lifeBase, lifeRange;
    u8 green, enabled, red, pad3B;
    s32 callbacks[6];
    u8 blue, alphaBase, alphaRange, pad57;
    s32 field58, field5C;
    s32 flags[7];
    u8 field7C, field7D, pad7E[2];
    s16 field80, field82;
    s32 field84;
} D9SBurst;

void *findActorByUniqueId(u8);
s32 collisionFindGround(f32 *, u16, f32, void *);
f32 randomUnitFloat(void);
void *func_1513D594(s32, s32, u8, u8, u8, u8, s16, f32, f32, s32, s32, s32, s32, u8, s32, u8, s32);
void *func_10022EC0(void *, const void *, u32);
void func_15151A38(D9SBurst *, u8, s32);
s32 func_10010F88(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
extern void *D_80088720;
extern f32 D_80088724[];
extern void *D_80088730;
extern s32 D_80088740;
extern f32 D_8009FDE0;
extern f32 D_8009FDE4;
extern f32 D_8009FDE8;
extern f32 D_8009FDEC;
extern f32 D_8009FDF0;
extern f32 D_8009FDF4;
extern f32 D_8009FDF8;
extern f32 D_8009FDFC;
extern u8 defaultVertexColors[];

s32 func_150B963C(D9SObject *arg0) {
    f32 distSq;
    Vec3f p;

    if (D_80088730 == NULL || ((D9SActor *)D_80088730)->id == 0 || ((D9SActor *)D_80088730)->state != 1) {
        D_80088730 = findActorByUniqueId(1);
    }
    if (D_80088730 != NULL) {
        p.x = ((D9SActor *)D_80088730)->position.x;
        p.y = ((D9SActor *)D_80088730)->position.y;
        p.z = ((D9SActor *)D_80088730)->position.z;
        distSq = (arg0->origin.x - p.x) * (arg0->origin.x - p.x) + (arg0->origin.y - p.y) * (arg0->origin.y - p.y) + (arg0->origin.z - p.z) * (arg0->origin.z - p.z);
        if (distSq < arg0->radius * arg0->radius + D_8009FDE0) {
            if (((D9SActor *)D_80088730)->speed > 15.0f && (randomU32() & 1)) {
                f32 sine;
                f32 cosine;

                sine = byteAngleSin(((D9SActor *)D_80088730)->yaw >> 8);
                cosine = byteAngleSin((((D9SActor *)D_80088730)->yaw >> 8) + 0x40);
                arg0->field71 = 1;
                arg0->flags |= 0x7D;
                arg0->field73 = 1;
                arg0->field75 = 1;
                arg0->field78 = 0;
                arg0->velocity.x = ((D9SActor *)D_80088730)->speed * sine * D_8009FDE4;
                arg0->velocity.y = randomUnitFloat() * 15.0f + 10.0f;
                arg0->velocity.z = ((D9SActor *)D_80088730)->speed * cosine * D_8009FDE8;
                arg0->field64 = 300;
                arg0->flags |= 0x80;
                arg0->position.x = 0.0f;
                arg0->position.y = 0.0f;
                arg0->position.z = 0.0f;
                return 1;
            } else {
                Vec3f pos;

                pos.x = arg0->origin.x;
                pos.y = arg0->origin.y + 100.0f;
                pos.z = arg0->origin.z;
                if (collisionFindGround(&pos.x, 0, arg0->origin.y - 2000.0f, &arg0->ground) != 0) {
                    pos.y = arg0->ground;
                    {
                        D9SDescriptor descriptor;
                        D9SParticle *object;
                        f32 rate;

                        descriptor.field54 = 0x19;
                        descriptor.field56 = 0xA;
                        descriptor.kind = 4;
                        descriptor.field01 = 0;
                        descriptor.mode = 0x3B02;
                        descriptor.lifetime = (randomU32() % 31U) + 0x28;
                        descriptor.field08 = 0;
                        descriptor.field0C = 0;
                        descriptor.color[0] = 0xFF;
                        descriptor.color[1] = 0xFF;
                        descriptor.color[2] = 0xFF;
                        descriptor.color[3] = 0xFF;
                        descriptor.scale14 = descriptor.scale18 = (randomUnitFloat() * 25.0f + 25.0f) * D_8009FDEC;
                        descriptor.position = pos;
                        descriptor.flags = 0x0C5C0001;
                        descriptor.field44 = 0xFF;
                        descriptor.field45 = 0xFF;
                        descriptor.field46 = 0;
                        descriptor.field47 = 7;
                        descriptor.velocity.x = 0.0f;
                        descriptor.velocity.y = 0.0f;
                        descriptor.velocity.z = 0.0f;
                        descriptor.acceleration.x = 0.0f;
                        descriptor.acceleration.y = 0.0f;
                        descriptor.acceleration.z = 0.0f;
                        rate = (randomUnitFloat() * 80.0f + 50.0f) * D_8009FDF0;
                        descriptor.field50 = arg0->field128;
                        object = func_1513D594((s32)&descriptor, (s32)defaultVertexColors, 0x18, 0, 0,
                                               (randomU32() & 1) * 2 + (randomU32() & 1),
                                               randomU32() & 0xFF, 500.0f, 500.0f, 0,
                                               (s32)arg0->field114, arg0->field14C, arg0->field168, 0, 8,
                                               arg0->field0C, arg0->field01);
                        if (object != NULL) {
                            func_10022EC0(object->field128, &rate, 8);
                        }
                    }
                }
            }
            {
                D9SBurst burst;

                burst.position = arg0->origin;
                burst.sizeBase = 3.0f;
                burst.sizeRange = D_8009FDF4;
                burst.growthBase = D_8009FDF8;
                burst.growthRange = D_8009FDFC;
                burst.speedBase = 5.0f;
                burst.speedRange = 7.0f;
                burst.countBase = 6;
                burst.countRange = 6;
                burst.yawBase = 0;
                burst.yawRange = 0xFF;
                burst.pitchBase = -0x40;
                burst.pitchRange = 0x1E;
                burst.fadeBase = 3;
                burst.fadeRange = 3;
                burst.lifeBase = 0x1E;
                burst.lifeRange = 0x14;
                burst.green = 1;
                burst.enabled = 0x21;
                burst.red = 0x48;
                burst.callbacks[0] = 1;
                burst.callbacks[1] = 0;
                burst.callbacks[2] = 0;
                burst.callbacks[3] = 0;
                burst.callbacks[4] = 0;
                burst.callbacks[5] = 0;
                burst.blue = 0;
                burst.alphaBase = 0x9A;
                burst.alphaRange = 0x65;
                burst.field58 = arg0->field14C;
                burst.field5C = arg0->field168;
                burst.flags[0] = 0;
                burst.flags[1] = 0x220005;
                burst.flags[2] = 0x1D0600;
                burst.flags[3] = 1;
                burst.flags[4] = 0x3B;
                burst.flags[5] = 0x80;
                burst.flags[6] = 0x20;
                burst.field7C = 0;
                burst.field7D = 7;
                burst.field80 = 0xA;
                burst.field82 = 0x19;
                burst.field84 = arg0->field128;
                func_15151A38(&burst, arg0->field0C, arg0->field01);
            }
            func_10010F88(D_80088740, 0x61A8, 0, 0, 0, arg0->origin.x, arg0->origin.y, arg0->origin.z, 1000, 4000);
            return 0;
        }
    }
    if (D_80088720 == NULL || ((D9SActor *)D_80088720)->id == 0 || ((D9SActor *)D_80088720)->state != 1) {
        D_80088720 = findActorByUniqueId(1);
    }
    if (D_80088720 != NULL) {
        D_80088724[0] = ((D9SActor *)D_80088720)->position.x;
        D_80088724[1] = ((D9SActor *)D_80088720)->position.y + 50.0f;
        D_80088724[2] = ((D9SActor *)D_80088720)->position.z;
    }
    arg0->position.x += 0.2f * (D_80088724[0] - arg0->position.x);
    arg0->position.y += 0.2f * (D_80088724[1] - arg0->position.y);
    arg0->position.z += 0.2f * (D_80088724[2] - arg0->position.z);
    return 1;
}
