// func_151C3B0C (src/game/game_1EF500.c): stage 6 text-identical: full=10 text=0 reloc=10 shape=10; only diff = 5 local aggregate initialisers emitted in the TU's own .data (0x60 bytes, ROM-verified) where expected uses D_800AA9D0/D_800AA9E8/D_800AAA00/D_800AAA14/D_800AAA28; needs .data placement game_1EF500.o(.data) at 0x800AA9D0 (size 0x60). Left as C in D9AI copy.
#include "types.h"
#include "game_functions.h"

typedef struct Game1EF500TrailSpawn {
    u8 field00;
    u8 field01;
    s16 field02;
    s16 field04;
    u8 pad06[2];
    s32 field08;
    s32 field0C;
    u8 field10;
    u8 field11;
    u8 field12;
    u8 field13;
    f32 field14;
    f32 field18;
    Vec3f position;
    f32 field28[6];
    s32 flags;
    u8 field44;
    u8 field45;
    u8 field46;
    u8 field47;
    s32 field48;
    u8 field4C;
    u8 pad4D[7];
    s16 field54;
    s16 field56;
} Game1EF500TrailSpawn;

void *effectQuadCreate(s32, s32, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);
extern u8 defaultVertexColors[];
extern u8 multiplayerActive;
s32 lightEffectCreate(u8 *, s32 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
f32 randomUnitFloat();

typedef struct Game1EF500EmitterLight {
    u8 field0;
    s8 field1;
    s16 field2;
    u8 field4;
} Game1EF500EmitterLight;

typedef struct Game1EF500EmitterState {
    u8 pad0[0x30];
    Vec3f position30;
    u8 pad3C[0x24];
    Vec3f position60;
    Vec3f vector6C;
    u8 pad78[0x10];
    s32 field88;
} Game1EF500EmitterState;

typedef struct Game1EF500EmitterOwner {
    u8 pad0;
    u8 field1;
    u8 pad2[0xA];
    u8 fieldC;
    u8 padD[0x103];
    Game1EF500EmitterState state110;
} Game1EF500EmitterOwner;

extern s32 currentLevel;
extern f32 D_800AAA64;
extern f32 D_800AAA68;
extern f32 D_800AAA6C;
extern f32 D_800AAA70;
extern f32 D_800AAA74;
extern f32 D_800AAA78;

typedef struct D9AISprite {
    s32 flags;
    s16 duration;
    u8 texture;
    u8 field7;
    s32 field8;
    s32 fieldC;
    u8 field10, field11, field12, field13;
    u8 field14, field15, field16, field17;
    s32 field18;
    u8 pad1C[4];
    u8 field20;
    u8 pad21;
    s16 field22;
    s16 field24;
    u8 pad26[2];
} D9AISprite;

typedef struct D9AIBurst {
    s16 countBase, countRange;
    u8 kind, pad05;
    u16 variant;
    s32 flags, field0C;
    s16 lifeBase, lifeRange;
    s32 field14, field18;
    u8 colors[7], alphaBase, alphaRange, field25;
    s16 field26, field28, field2A;
    f32 size, sizeBase, sizeRange;
    Vec3f position;
    s16 yawBase, pitchBase, yawRange, pitchRange;
    f32 speedBase, speedRange, growthBase, growthRange;
    s32 flags5C;
    s8 modes[2];
    u8 mode62, mode63, spawnKind, pad65[3];
    f32 extra;
} D9AIBurst;

void *func_1513C650(s32, u8, u8, s32, f32, f32, f32, f32, f32, u8, u8, s32, s32, s32, u8, s32);
void func_15153634(D9AIBurst *, u8, u8, s32);

void func_151C3B0C(Game1EF500EmitterOwner *effect, f32 debrisChance, f32 quadChance, f32 burstChance,
                   f32 lightChance, u8 arg5, u8 arg6, u8 arg7) {
    Game1EF500EmitterState *state;
    s32 kind;
    s32 type;

    state = &effect->state110;
    kind = state->field88 & 0x1F;
    if (currentLevel == 0x2B || currentLevel == 0x30) {
        switch (kind) {
        case 1:
            type = 3;
            break;
        case 0:
        case 5:
        default:
            type = 4;
            break;
        }
    } else if (kind == 0xB && currentLevel == 4) {
        type = 1;
    } else if ((kind == 1 || kind == 0xA) && currentLevel == 0xE) {
        type = 2;
    } else if (currentLevel == 0x34) {
        type = 3;
    } else if (currentLevel == 0x27) {
        type = 5;
    } else {
        type = 0;
        debrisChance = 0.0f;
        quadChance = 0.0f;
        burstChance = 0.0f;
    }
    if (randomUnitFloat() < debrisChance) {
        D9AISprite sprite;
        f32 size;
        s32 textures[6] = { 0x6F, 0x6F, 0x70, 0x70, 0x4F, 0x76 };
        u8 isFour;

        size = randomUnitFloat() * 15.0f + 15.0f;
        sprite.texture = textures[type];
        sprite.field7 = 0;
        sprite.flags = (multiplayerActive ? 0x20000 : 0) | 0xBF01;
        sprite.duration = randomU32() % 61 + 60;
        sprite.field8 = 0;
        sprite.fieldC = 0;
        sprite.field10 = randomU32() % 56 + 200;
        sprite.field11 = 0xFF;
        sprite.field12 = 0;
        sprite.field13 = 0;
        sprite.field14 = 0;
        sprite.field15 = 0xFF;
        isFour = type == 4;
        sprite.field18 = ((isFour ? 0x48 : 0x3B) << 16) + 2;
        sprite.field16 = 0;
        sprite.field17 = isFour ? 6 : 7;
        sprite.field20 = arg5;
        sprite.field22 = 0x20;
        sprite.field24 = 7;
        func_1513C650((s32)&sprite, 0, 0, (s32)&state->vector6C, state->position30.x, state->position30.y,
                      state->position30.z, size, size, randomU32() & 0xFF, 0, 0, 0, 0, effect->fieldC,
                      effect->field1);
    }
    if (randomUnitFloat() < quadChance) {
        Game1EF500TrailSpawn quad;
        s32 textures[6] = { 0x6D, 0x6D, 0x6E, 0x6E, 0x6D, 0x6D };

        quad.field00 = textures[type];
        quad.field01 = 0;
        quad.field02 = 0x3B03;
        quad.field04 = randomU32() % 6 + 13;
        quad.field08 = 0;
        quad.field0C = 0;
        quad.field10 = 0xFF;
        quad.field11 = 0xFF;
        quad.field12 = 0xFF;
        quad.field13 = 0xFF;
        quad.field14 = randomUnitFloat() * 5.0f + 7.0f;
        quad.field18 = randomUnitFloat() * 40.0f + 10.0f;
        quad.position = state->position30;
        quad.field28[0] = state->position30.x - state->position60.x;
        quad.field28[1] = state->position30.y - state->position60.y;
        quad.field28[2] = state->position30.z - state->position60.z;
        quad.field28[3] = D_800AAA64;
        quad.field28[4] = 1.0f;
        quad.field28[5] = D_800AAA68;
        quad.flags = (multiplayerActive ? 0x40000000 : 0) | 0x8DC0009;
        quad.field44 = randomU32() % 76 + 180;
        quad.field45 = 0xFF;
        quad.field46 = 0;
        quad.field47 = 7;
        quad.field48 = 0;
        quad.field4C = arg7;
        quad.field54 = 8;
        quad.field56 = 0x1F;
        effectQuadCreate((s32)&quad, (s32)defaultVertexColors, 0x22, 0, 0, 0x1C, 2, 0, 0, 0, effect->fieldC,
                         effect->field1);
    }
    if (randomUnitFloat() < burstChance) {
        D9AIBurst burst;
        u8 colorsA[6][3] = {
            { 0xB7, 0x77, 0x34 }, { 0xB7, 0x77, 0x34 }, { 0xAA, 0x52, 0x1E },
            { 0xAA, 0x52, 0x1E }, { 0x98, 0x92, 0x79 }, { 0xFF, 0xC0, 0x00 },
        };
        u8 colorsB[6][3] = {
            { 0x5C, 0x30, 0x00 }, { 0x5C, 0x30, 0x00 }, { 0x00, 0x00, 0x00 },
            { 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00 }, { 0x8D, 0x8D, 0x00 },
        };

        burst.countBase = 5;
        burst.countRange = 15;
        burst.kind = 0x6C;
        burst.variant = 0x5103;
        burst.flags = 0x200005;
        burst.field0C = 0;
        burst.lifeBase = 20;
        burst.lifeRange = 15;
        burst.field14 = 0;
        burst.field18 = 0;
        burst.colors[3] = 0xFF;
        burst.colors[0] = colorsA[type][0];
        burst.colors[1] = colorsA[type][1];
        burst.colors[2] = colorsA[type][2];
        burst.colors[4] = colorsB[type][0];
        burst.colors[5] = colorsB[type][1];
        burst.colors[6] = colorsB[type][2];
        burst.alphaBase = 0xE6;
        burst.alphaRange = 0x14;
        burst.field25 = 0xFF;
        burst.field26 = 0x19;
        burst.field28 = 0xA;
        burst.field2A = 0x1E;
        burst.size = D_800AAA6C;
        burst.sizeBase = 60.0f;
        burst.sizeRange = 65.0f;
        burst.position = state->position30;
        burst.yawBase = 0;
        burst.pitchBase = -40;
        burst.yawRange = 0xFF;
        burst.pitchRange = 40;
        burst.speedBase = 9.0f;
        burst.speedRange = 17.0f;
        burst.growthBase = D_800AAA70;
        burst.growthRange = D_800AAA74;
        burst.flags5C = (multiplayerActive ? 0x800000 : 0) | 0x40E07;
        burst.modes[0] = 0x10;
        burst.modes[1] = -1;
        burst.mode62 = 8;
        burst.mode63 = 6;
        burst.spawnKind = 1;
        burst.extra = D_800AAA78;
        func_15153634(&burst, arg6, effect->fieldC, effect->field1);
    }
    if (randomUnitFloat() < lightChance) {
        Game1EF500EmitterLight light;
        s32 coordinates[3];
        u8 colors[2][3] = { { 0xFF, 0xFF, 0xFF }, { 0xFF, 0xA7, 0xA7 } };
        u8 pick;

        light.field0 = 3;
        light.field1 = -1;
        light.field2 = randomU32() % 6 + 3;
        light.field4 = 0;
        coordinates[0] = (s32)state->position30.x;
        coordinates[1] = (s32)state->position30.y;
        coordinates[2] = (s32)state->position30.z;
        pick = randomU32() & 1;
        lightEffectCreate((u8 *)&light, coordinates, randomU32() % 6 + 10, colors[pick][0], colors[pick][1],
                          colors[pick][2], 0xFF, 0, 0, effect->fieldC, effect->field1);
    }
}
