#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_3DF10.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_early_callback_state_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_15010A60
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct {
    f32 scale[10];
    Vec3f position;
    f32 motion[7];
    u32 flags;
    s16 life, resource;
    u8 mode, pad59[3];
    void *surface;
    u8 values[12];
    s32 word6C;
    u8 byte70, pad71;
    s16 half72, half74;
    u8 pad76[6];
} Game3DF10Particle;
typedef struct {
    u8 mode, kind, count, pad03;
    s16 life;
    u8 pad06[0x2A];
    s32 resource, model;
    u8 byte38, pad39[3];
} Game3DF10Model;
typedef struct { f32 values[6]; Vec3f position; f32 zero[2]; } Game3DF10Motion;
typedef struct { u8 kind, mode; s16 life; u8 flags, pad05; } Game3DF10Light;
void *func_10022EC0(void *, const void *, u32);
u32 func_10024770(void);
void func_150E8854(void);
void collisionSelectSet();
void *collisionLeafAt(s32, s32);
void *effectSpawn(void *, s32, s32, s32, u8, s32);
void *func_1513B5E0(s8 *, u8, s32, u8, s32);
s32 lightEffectCreate(u8 *, s32 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern Vec3f D_80096450[];
extern u8 D_80096498[], D_8009649E[];

typedef struct D8XEffectNode {
    u8 pad0[0x50];
    s32 dataOffset;
    u8 pad54[0xA4];
    u8 data[1];
} D8XEffectNode;

void func_15010A60(void) {
    Game3DF10Particle particle;
    s32 i;
    Game3DF10Model model;
    Game3DF10Motion motion;
    f32 values[6];
    void *owner;
    u32 ticks;
    Game3DF10Light light;
    s32 position[3];
    void *ownerRef;
    D8XEffectNode *effect;
    Vec3f point;
    f32 value;

    func_150E8854();
    model.kind = 3;
    model.count = 6;
    model.life = 300;
    model.resource = 9;
    model.mode = 0;
    model.model = 0x1AF;
    model.byte38 = 0;
    particle.flags = 0xD00;
    particle.life = 300;
    particle.resource = 0x56;
    particle.mode = 0;
    particle.values[0] = 255;
    particle.values[1] = 16;
    particle.values[2] = 0;
    particle.values[3] = 0;
    particle.values[4] = 0;
    particle.values[5] = 0;
    particle.values[6] = 0;
    particle.values[7] = 0;
    particle.values[8] = 2;
    particle.values[10] = 2;
    particle.word6C = 0;
    particle.byte70 = 0;
    particle.half72 = 1;
    particle.half74 = 255;
    particle.scale[4] = 0.0f;
    particle.scale[5] = 0.0f;
    particle.scale[6] = 0.0f;
    particle.motion[0] = 0.0f;
    particle.motion[1] = 0.0f;
    particle.motion[2] = 0.0f;
    particle.motion[3] = 0.0f;
    particle.motion[4] = 0.0f;
    particle.motion[5] = 0.0f;
    particle.motion[6] = 0.0f;
    motion.zero[0] = 0.0f;
    motion.zero[1] = 0.0f;
    particle.scale[0] = 1.0f;
    particle.scale[1] = 1.0f;
    particle.scale[3] = 1.0f;
    particle.scale[2] = 1.0f;
    particle.scale[7] = 1.0f;
    particle.scale[8] = 1.0f;
    particle.scale[9] = 1.0f;
    for (i = 0; i < 6; i++) {
        point = D_80096450[i];
        particle.position = point;
        motion.position = point;
        collisionSelectSet(0);
        particle.surface = collisionLeafAt((s32) particle.position.x, (s32) particle.position.z);
        ticks = func_10024770();
        value = 2.0f * ((f32) ((randomU32() * ticks) & 0xFFFF) * 1.5259022e-05f) * 3.1415927f;
        motion.values[0] = value;
        values[0] = value;
        ticks = func_10024770();
        value = 2.0f * ((f32) ((randomU32() * ticks) & 0xFFFF) * 1.5259022e-05f) * 3.1415927f;
        motion.values[1] = value;
        values[1] = value;
        ticks = func_10024770();
        value = (f32) ((randomU32() * ticks) & 0xFFFF) * 1.5259022e-05f * 3.8000002f + 2.0f;
        motion.values[4] = value;
        values[4] = value;
        ticks = func_10024770();
        value = (f32) ((randomU32() * ticks) & 0xFFFF) * 1.5259022e-05f * 3.8000002f + 2.0f;
        motion.values[5] = value;
        values[5] = value;
        ticks = func_10024770();
        value = (f32) ((randomU32() * ticks) & 0xFFFF) * 1.5259022e-05f * 0.11000001f + 0.05f;
        motion.values[2] = value;
        values[2] = value;
        ticks = func_10024770();
        value = (f32) ((randomU32() * ticks) & 0xFFFF) * 1.5259022e-05f * 0.11000001f + 0.05f;
        motion.values[3] = value;
        values[3] = value;
        owner = effectSpawn(&particle, 3, 255, 0x18, 255, 1);
        if (owner != NULL) {
            func_10022EC0((u8 *) owner + 0x170, values, 0x18);
        }
        if (D_80096498[i] != 0) {
            effect = func_1513B5E0((s8 *) &model, 0, 0x2C, 255, 1);
            if (effect != NULL) {
                func_10022EC0(&effect->data[effect->dataOffset], &motion, 0x2C);
            }
            position[0] = (s32) D_80096450[i].x;
            position[1] = (s32) D_80096450[i].y;
            position[2] = (s32) D_80096450[i].z;
            ownerRef = owner;
            light.kind = 2;
            light.mode = 0x16;
            light.life = 300;
            light.flags = 0;
            effect = (D8XEffectNode *) lightEffectCreate((u8 *) &light, position, 12, 255, 255, 255, 255, 0, 4, 255, 1);
            if (effect != NULL) {
                func_10022EC0((u8 *) effect + 0x18, &ownerRef, 4);
            }
        }
    }
}
