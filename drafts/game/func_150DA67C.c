// func_150DA67C (src/game/game_105FC0.c): stage 6: full=32 text=0 reloc=32 shape=32; TEXT MATCH in .scratch/D9AH/game_105FC0.c (D9AH, base a95983a0); reloc = literal .rodata+off vs D_800A0BA0..D_800A0BDC (16 offsets verified against ROM words); needs the 105FC0 .rodata placement extended to 0x800A0B68-0x800A0BE0 (object pads to 128 bytes). Rules: all-literal constants (0.060000002f used twice = one word) fix the B head; block scopes per arm (packet/extension/result | spray/hit | emitter | triangle; frame unchanged) give the A-head mtc1 zero;nop (.bgnb right after the node-start li.s) and lift the emitter arm's addu v0,sp,0x6C into the test block (Q1981); with the barrier as1 no longer sinks the 0.0f stores, so extension.z first, int fields, then the zeros.
typedef struct D9ACHalfBlock18 {
    u16 h[9];
} D9ACHalfBlock18;
typedef struct D9ACContact {
    struct127 *actor;
    f32 distance;
    Vec3f position;
    u8 pad14[0x30];
    D9ACHalfBlock18 points;
    u8 pad56[3];
    u8 type;
    u8 pad5A[2];
    u8 *placedObject;
    s32 field60;
} D9ACContact;
typedef struct D9ACState {
    struct127 *owner;
    u8 pad4[0x2C];
    u16 sound;
    u8 pad32[6];
    f32 phase;
    u8 pad3C[4];
    f32 splatTimer;
    f32 sprayTimer;
    f32 debrisTimer;
} D9ACState;
typedef struct D9AHPacket {
    u32 field00, field04;
    s16 field08, field0A;
    u32 field0C, field10;
    u8 field14, field15, field16, field17;
    u8 field18, field19, field1A, field1B, field1C, field1D;
    s16 field1E, field20, field22;
    f32 field24, scaleX, scaleY;
    Vec3f position;
    f32 field3C, field40, field44;
    Vec3f field48;
    f32 speed;
    u32 flags;
    u8 pad5C[4];
    s8 field60, field61, field62, field63, field64, field65;
    u8 pad66[0xA];
} D9AHPacket;
typedef struct D9AHExtension {
    u8 field0, field1, field2, field3;
    f32 x, y, z;
} D9AHExtension;
typedef struct D9AHSprayConfig {
    Vec3f position;
    f32 magnitudeBase, magnitudeRange;
    f32 scaleBase, scaleRange;
    f32 directionBase, directionRange;
    s16 countBase, countRange;
    s16 variantBase, variantRange;
    s16 lifeBase, lifeRange;
    s16 modeBase, modeRange;
    u8 kind;
    u8 pad35[3];
    f32 chance;
    s16 field3C, field3E;
    s32 field40;
} D9AHSprayConfig;
typedef struct D9AHEmitter {
    u8 flags;
    u8 pad1[3];
    Vec3f direction;
    Vec3f first;
    Vec3f second;
    f32 radius;
} D9AHEmitter;
typedef struct D9AHTriangleEmitter {
    Vec3f direction;
    D9ACHalfBlock18 points;
    u8 pad1E[2];
    f32 radius;
} D9AHTriangleEmitter;
f32 randomUnitFloat(void);
void func_150472C0(Game71820Hit *, void *);
void func_15153CCC(void *, D9AHSprayConfig *, void *, u8, s32);
void func_15153C84(void *, D9AHSprayConfig *, void *, u8, s32);
void particleSplatSpawn(u8, f32, u8, s32, f32 *, s16, u8, u8, u8, u8, s32);
extern Vec3f D_800A5480;

void func_150DA67C(u8 *effect, D9ACContact *contact, Vec3f *normal) {
    D9ACState *state;
    struct127 *object;

    state = *(D9ACState **)(effect + 0x98);
    object = contact->actor;
    if (contact->type != 0) {
        if (contact->type >= 2 && (object->id == 0x33 || object->id == 0x3A)) {
            state->debrisTimer += (0.19900002f + randomUnitFloat() * 0.15400001f) * frameDelta;
            if (state->debrisTimer > 1.0f) {
                D9AHPacket packet;
                D9AHExtension extension;
                void *result;

                extension.z = 0.993627f;
                packet.field1D = 0x6C;
                packet.field08 = 0x5103;
                packet.field00 = 0x200005;
                packet.field1E = 0x2E;
                packet.field20 = 5;
                packet.flags = 0x90DE07;
                packet.field60 = 8;
                packet.field61 = 6;
                packet.field04 = 0;
                packet.field0C = 0;
                packet.field10 = 0;
                packet.field62 = 0x24;
                packet.field63 = -1;
                packet.field64 = -1;
                packet.field65 = 0;
                packet.field22 = 0x2E;
                packet.field14 = 0xDD;
                packet.field15 = 0xD3;
                packet.field16 = 0xCD;
                packet.field17 = 0xFF;
                packet.field18 = 0x57;
                packet.field19 = 0x55;
                packet.field1A = 0x5A;
                packet.field1C = 0xFF;
                packet.field3C = 0.0f;
                packet.field40 = 0.0f;
                packet.field44 = 0.0f;
                packet.field24 = 1.038235f;
                packet.position = contact->position;
                packet.field48 = D_800A5480;
                do {
                    extension.field0 = randomU32() & 0xFF;
                    extension.field1 = randomU32() & 0xFF;
                    extension.field2 = randomU32() % 5U + 4;
                    extension.field3 = randomU32() % 5U + 4;
                    extension.x = randomUnitFloat() * 10.0f;
                    extension.y = randomUnitFloat() * 10.0f;
                    packet.speed = randomUnitFloat() * 0.091000006f + 0.101f;
                    packet.flags &= ~0xC0;
                    packet.flags |= (randomU32() & 1 ? 0x40 : 0) | (randomU32() & 1 ? 0x80 : 0);
                    packet.field1B = randomU32() % 101U + 0x64;
                    packet.field0A = randomU32() % 11U + 0x46;
                    packet.scaleX = packet.scaleY = randomUnitFloat() * 116.0f + 131.0f;
                    result = func_15130280(&packet, 1, NULL, 0x10, effect[0xC], effect[1]);
                    if (result != NULL) {
                        func_10022EC0((u8 *)result + 0xA8, &extension, 0x10);
                    }
                    state->debrisTimer -= 1.0f;
                } while (state->debrisTimer > 1.0f);
            }
        } else {
            state->sprayTimer += (0.060000002f + randomUnitFloat() * 0.060000002f) * frameDelta;
            if (state->sprayTimer > 1.0f) {
                D9AHSprayConfig spray;
                Game71820Hit hit;

                func_150472C0(&hit, contact);
                spray.position = contact->position;
                spray.magnitudeBase = 3.48f;
                spray.magnitudeRange = 2.6599998f;
                spray.scaleBase = 1.3310001f;
                spray.scaleRange = 1.1600001f;
                spray.directionBase = 0.015f;
                spray.directionRange = 0.0069999998f;
                spray.countBase = 1;
                spray.countRange = 2;
                spray.variantBase = 3;
                spray.variantRange = 1;
                spray.lifeBase = 0x14;
                spray.lifeRange = 0xA;
                spray.modeBase = 0xC8;
                spray.modeRange = 0x37;
                spray.chance = 0.2f;
                spray.field3C = 0x10;
                spray.field3E = 0xF;
                spray.field40 = 0;
                spray.kind = 3;
                if (contact->type >= 2) {
                    D9AHEmitter emitter;

                    emitter.flags = 1;
                    emitter.direction.x = -normal->x;
                    emitter.direction.y = -normal->y;
                    emitter.direction.z = -normal->z;
                    emitter.first = emitter.second = D_800A5480;
                    emitter.radius = 300.0f;
                    do {
                        func_15153CCC(&emitter, &spray, &hit, effect[0xC], effect[1]);
                        state->sprayTimer -= 1.0f;
                    } while (state->sprayTimer > 1.0f);
                } else {
                    D9AHTriangleEmitter triangle;

                    triangle.direction.x = -normal->x;
                    triangle.direction.y = -normal->y;
                    triangle.direction.z = -normal->z;
                    triangle.points = contact->points;
                    triangle.radius = 300.0f;
                    do {
                        func_15153C84(&triangle, &spray, &hit, effect[0xC], effect[1]);
                        state->sprayTimer -= 1.0f;
                    } while (state->sprayTimer > 1.0f);
                }
            }
        }
        if (contact->type == 1) {
            state->splatTimer += (0.2f + randomUnitFloat() * 0.104f) * frameDelta;
            if (state->splatTimer > 1.0f) {
                do {
                    particleSplatSpawn(3, randomUnitFloat() * 30.0f + 15.0f, randomU32() % 101U + 0x64,
                                       (s32)&contact->points, &contact->position.x, randomU32() % 81U + 0x3C, 1, 1, 1,
                                       effect[0xC], effect[1]);
                    state->splatTimer -= 1.0f;
                } while (state->splatTimer > 1.0f);
            }
        }
    }
}
