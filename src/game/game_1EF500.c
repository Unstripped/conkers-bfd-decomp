#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1EF500.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dense_pointer_families_continued.md
 *
 * TODO: Implement these source-unit functions:
 * - func_151C3B0C
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct {
    u8 pad0[0x3A0];
    f32 angle;
} Game1C2050Player;

typedef struct Game1C2050Owner {
    u8 pad0[0x318];
    Game1C2050Player *player;
} Game1C2050Owner;

typedef struct {
    u8 pad0[0x2C];
    s16 id;
} Game1C2050Scene;

void func_1000E7A0(u32, s32);
s32 func_100114D0(s32, s32, s32, s32, s32, s32, s32 *, s32 *, s32 *);
s32 func_1510F8CC(s32);
s32 func_1000B060(f32, f32, u32);
extern f32 D_800AAA30, D_800AAA34;
extern Game1C2050Scene *levelSettings;
extern u8 multiplayerActive;

void func_151C2050(Game1C2050Owner *actor, Vec3f *position,
                    Vec3f *arg2, s32 arg3, f32 arg4) {
    s32 pan;
    s32 volume;
    s16 scene;
    s32 direction;
    s16 playerScene;
    Game1C2050Player *player;
    f32 intensity;

    if (actor != 0) {
        if (multiplayerActive != 0 || (player = actor->player) == 0) {
            scene = levelSettings->id;
            if (scene == 0x24 || scene == 0x13 || scene == 0x4D || scene == 0x85 || scene == 0x93) {
                func_100114D0((s32)position->x, (s32)position->y, (s32)position->z,
                    0x7FFF, 0x3E8, 0x64, &pan, &volume, 0);
                if ((u32)volume >= 0x1001U) {
                    volume = (u32)volume >> 7;
                    func_1000E7A0(8, (func_1510F8CC(arg3) + 1) | (volume << 8) | (pan << 16));
                }
            }
        } else {
            playerScene = levelSettings->id;
            if (playerScene == 0x24 || playerScene == 0x13) {
                intensity = 255.0f - arg4 * D_800AAA30;
                if (intensity > 16.0f) {
                    direction = func_1000B060(arg2->x, arg2->z, (u32)(player->angle * D_800AAA34));
                    func_1000E7A0(8, (func_1510F8CC(arg3) + 1) | ((s32)intensity << 8) | (direction << 16));
                }
            }
        }
    }
}
void *func_10022EC0(void *, const void *, u32);
void *effectQuadCreate(s32, s32, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);
void func_151C436C(s32, void *, s32);
u8 func_151C43E0(void *, u8 *, f32);
void func_151C4510(void *, void *, f32);
s32 func_151C455C(s32, u8 *, f32);
s32 vec3Normalize(f32 *, f32 *, f32 *, f32 *);
struct Game1F1F60Hit;
s32 func_151C4B0C(struct Game1F1F60Hit *, struct Game1F1F60Hit *, Vec3f *, Vec3f *, f32 *, f32, u8, Vec3f *,
                  Vec3f *, u8 *, u8, f32, void *, s8, u8, u8, s32, u8);
s32 func_151D5B6C(void *, void *, void *, s8, s32);
extern u8 defaultVertexColors[];

typedef struct Game1EF500TrailExt {
    u8 flags;
    u8 pad1[3];
    f32 velocity[3];
    f32 accel[3];
    f32 drift[3];
    u8 path[0x38];
    f32 direction[3];
    u8 pad6C[0x20];
    u8 extra[4];
    u8 *owner;
    u8 ownerId;
    u8 pad95[3];
    f32 scale;
    s8 field9C;
    u8 pad9D;
    s16 field9E;
    u8 chance;
    u8 fieldA1;
    u8 padA2[2];
    s32 fieldA4;
    s8 fieldA8;
    u8 padA9[3];
    s32 handle;
} Game1EF500TrailExt;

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

void *func_151C229C(Vec3f *position, Vec3f *arg1, s32 arg2, Vec3f *arg3, u8 arg4, s32 arg5,
                    f32 speed, f32 arg7, f32 arg8, f32 arg9, f32 arg10, u8 arg11, u8 *owner,
                    u8 arg13, u8 arg14, u8 arg15, u8 chanceThreshold, u8 arg17, u8 arg18, s8 arg19,
                    s32 arg20, f32 arg21, u8 arg22, s8 arg23, s32 extraSize, u8 arg25, s32 arg26) {
    void *result;
    Game1EF500TrailSpawn spawn;
    Game1EF500TrailExt ext;
    Vec3f sourceDir;
    u8 useSource;
    Vec3f targetDir;
    u8 useTarget;
    s32 unused; /* extra named home in the original frame */
    void *from;
    Vec3f *dir;

    useSource = 0;
    useTarget = arg4 && arg3 != NULL;
    if (useTarget) {
        targetDir = *arg3;
    }
    ext.flags = (arg17 ? 1 : 0) | (arg18 ? 2 : 0) | (arg14 ? 4 : 0) | (arg15 ? 8 : 0);
    ext.handle = 0;
    ext.fieldA8 = arg23;
    ext.field9C = arg19;
    ext.fieldA4 = arg20;
    ext.chance = (randomU32() & 0xFF) < chanceThreshold ? 1 : 0;
    ext.field9E = 0;
    ext.fieldA1 = 0;
    if (arg2 != 0 && arg3 != NULL) {
        if (!useTarget) {
            if (vec3Normalize(&arg3->x, &targetDir.x, NULL, NULL) != 0) {
                useTarget = 1;
            } else {
                return NULL;
            }
        }
        from = (void *)arg2;
        dir = &targetDir;
    } else {
        if (arg1 != NULL) {
            if (vec3Normalize(&arg1->x, &sourceDir.x, NULL, NULL) != 0) {
                useSource = 1;
            } else {
                return NULL;
            }
        }
        from = position;
        dir = &sourceDir;
    }
    ext.handle = arg14 ? func_151D5B6C(from, dir, owner, arg23, 0) : -1;
    if (func_151C4B0C((struct Game1F1F60Hit *)arg5, (struct Game1F1F60Hit *)ext.path, position,
                      useSource ? &sourceDir : NULL, (f32 *)ext.extra, arg7, arg13, (Vec3f *)arg2,
                      useTarget ? &targetDir : NULL, &ext.flags, 3, arg10, owner, arg23, arg14, arg15,
                      ext.handle, 0) == 0) {
        return NULL;
    }
    ext.velocity[0] = ext.direction[0] * speed;
    ext.velocity[1] = ext.direction[1] * speed;
    ext.velocity[2] = ext.direction[2] * speed;
    ext.accel[0] = 0.0f;
    ext.accel[1] = 0.0f;
    ext.accel[2] = 0.0f;
    ext.drift[0] = ext.direction[0] * arg9;
    ext.drift[1] = ext.direction[1] * arg9;
    ext.drift[2] = ext.direction[2] * arg9;
    ext.owner = owner;
    ext.ownerId = (owner != NULL) ? owner[0x3B] : 0x63;
    spawn.field00 = 0x41;
    ext.scale = speed;
    spawn.field01 = 4;
    spawn.field02 = 0x4503;
    spawn.field04 = 0x12C;
    spawn.field08 = 0;
    spawn.field0C = 0;
    spawn.field10 = 0;
    spawn.field11 = 0;
    spawn.field12 = 0;
    spawn.field13 = 0xFF;
    spawn.field44 = arg11;
    spawn.field45 = 0xFF;
    spawn.field18 = arg9;
    spawn.field14 = arg8;
    spawn.position = *position;
    spawn.field28[0] = 0.0f;
    spawn.field28[1] = 0.0f;
    spawn.field28[2] = 0.0f;
    spawn.field28[3] = 0.0f;
    spawn.field28[4] = 0.0f;
    spawn.field28[5] = 0.0f;
    spawn.flags = 0xC04C0008;
    spawn.field46 = 0;
    spawn.field47 = 0;
    spawn.field4C = arg22;
    result = effectQuadCreate((s32)&spawn, (s32)defaultVertexColors, 0x16, 0, 0, 0x14, 0, 0, 0, extraSize + 0xB0, arg25, arg26);
    if (result != NULL) {
        u8 failed;

        failed = 0;
        func_10022EC0((u8 *)result + 0x110, &ext, 0xB0);
        func_151C436C((s32)result, (u8 *)result + 0x110, (s32)arg21);
        if (func_151C43E0(result, (u8 *)result + 0x110, arg21) == 0) {
            failed = 1;
        }
        func_151C4510(result, (u8 *)result + 0x110, arg21);
        if (func_151C455C((s32)result, (u8 *)result + 0x110, arg21) == 0) {
            failed = 1;
        }
        if (failed) {
            effectNodeDestroy(result);
            return NULL;
        }
    }
    return result;
}
typedef struct {
    u8 pad00[0x60];
    Vec3f direction;
    u8 pad6C[0x20];
    f32 lifetime;
    u8 pad90[8];
    f32 scale;
    s8 field9C;
    u8 pad9D;
    u16 sound;
    u8 enabled, listener;
} Game1C2734State;

typedef struct {
    u8 pad00[0x34];
    Vec3f position;
} Game1C2734Owner;

typedef struct {
    u8 pad00[0x2F8];
    Vec3f position;
    u8 pad304[0x7C];
    f32 rotation;
    u8 pad384[0x61C];
} Game1C2734Listener;

typedef struct {
    u16 sound, range;
} Game1C2734Sound;

void func_151C436C(s32, void *, s32);
u8 func_151C43E0(void *, u8 *, f32);
void func_151C4510(void *, void *, f32);
s32 func_151C455C(s32, u8 *, f32);
s32 func_1000A420(s32, s32, s32, f32, s32, s32, s32, s32, s32,
                  s32 *, s32 *, s32 *);
s32 func_1000F3D0(u16);
void func_1000F85C(u16, s16, s32);
s32 func_10010F30(s32, u16, u8, s16, s32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
extern s32 maxPlayerIndex, frameTicks;
extern Game1C2734Sound D_8008FBE8[];
extern f32 frameDelta;
extern Game1C2734Listener *cameras;

s8 func_151C2734(Game1C2734Owner *effect) {
    s8 success;
    Game1C2734State *state;
    Game1C2734Listener *selected;
    s32 sound;
    u32 random;
    s32 index;
    f32 dx, dy, dz;
    f32 dot;
    f32 distance;
    s32 pan;
    s32 attenuation;

    state = (Game1C2734State *)((u8 *)effect + 0x110);
    success = 1;
    func_151C436C((s32)effect, state, frameTicks);
    if (func_151C43E0(effect, (u8 *)state, frameDelta) == 0) {
        success = 0;
    }
    func_151C4510(effect, state, frameDelta);
    if (func_151C455C((s32)effect, (u8 *)state, frameDelta) == 0) {
        success = 0;
    }
    if (state->enabled && success == 1) {
        sound = 0;
        selected = NULL;
        if (state->sound == 0) {
            random = randomU32();
            for (index = 0; index <= maxPlayerIndex; index++) {
                selected = &cameras[index];
                dx = selected->position.x - effect->position.x;
                dy = selected->position.y - effect->position.y;
                dz = selected->position.z - effect->position.z;
                dot = state->direction.x * dx + dy * state->direction.y + dz * state->direction.z;
                if (dot < (f32)(u32)D_8008FBE8[random & 7].range * state->scale &&
                    (f32)(D_8008FBE8[random & 7].range - 10) * state->scale < dot) {
                    distance = sqrtf(dx * dx + dy * dy + dz * dz);
                    if (distance != 0.0f && distance < state->lifetime * state->scale) {
                        dot /= distance;
                        if (0.9f < dot) {
                            sound = D_8008FBE8[random & 7].sound;
                            state->listener = index;
                            break;
                        }
                    }
                }
                selected = NULL;
            }
        } else {
            if (func_1000F3D0(state->sound) != 0) {
                selected = &cameras[state->listener];
            } else {
                state->enabled = 0;
            }
        }
        if (selected != NULL) {
            pan = 0x40;
            func_1000A420(effect->position.x - selected->position.x, effect->position.y - selected->position.y,
                          effect->position.z - selected->position.z, selected->rotation,
                          effect->position.x - selected->position.x, effect->position.y - selected->position.y,
                          effect->position.z - selected->position.z, 10000, 9999, &pan, &attenuation, NULL);
            if (sound != 0) {
                state->sound = func_10010F30(sound, 0x6590, pan & 0x7F, 0, pan & 0x80);
            } else {
                func_1000F85C(state->sound, 4, pan & 0x7F);
                func_1000F85C(state->sound, 0x100, pan & 0x80);
            }
        }
    }
    return success;
}
void *func_10022EC0(void *, const void *, u32);
s32 cameraGetPosition(s32);
void doubleBufferAcquire(void *, s16, s32, void **, u8 *);

typedef struct {
    u8 pad0[0x10];
    Vec3f displacement;
} Game1C2AD0Motion;

typedef struct {
    u8 pad0[0x2C];
    f32 width;
    u8 pad30[4];
    Vec3f position;
    u8 pad40[0x1C];
    u8 alpha;
    u8 pad5D[0x63];
    u8 vertexTemplate[0x40];
    void *buffers[4];
    Game1C2AD0Motion motion;
} Game1C2AD0Strip;

typedef struct Game1C2AD0Vertex {
    s16 x, y, z, flag;
    u8 pad8[7];
    u8 alpha;
} Game1C2AD0Vertex;

void *func_151C2AD0(Game1C2AD0Strip *effect, s16 viewIndex) {
    Vec3f start;
    Vec3f end;
    Vec3f delta;
    Vec3f normal;
    Vec3f midpoint;
    Vec3f offset;
    f32 lengthSquared;
    f32 scale;
    Game1C2AD0Vertex *vertices;
    void *base;
    Game1C2AD0Motion *motion;
    u8 fresh;
    Vec3f *camera;

    doubleBufferAcquire(effect->buffers, viewIndex, 0x40, (void **)&vertices, &fresh);
    base = vertices;
    if (vertices != NULL) {
        if (fresh != 0) {
            func_10022EC0(effect->buffers[viewIndex], effect->vertexTemplate, 0x40);
            func_10022EC0((u8 *)effect->buffers[viewIndex] + 0x40, effect->vertexTemplate, 0x40);
        }
    } else {
        return NULL;
    }
    motion = &effect->motion;
    camera = (Vec3f *)cameraGetPosition(viewIndex);
    start = effect->position;
    end.x = effect->position.x - motion->displacement.x;
    end.y = effect->position.y - motion->displacement.y;
    end.z = effect->position.z - motion->displacement.z;
    delta.x = end.x - start.x;
    delta.y = end.y - start.y;
    delta.z = end.z - start.z;
    midpoint.x = delta.x * 0.5f + start.x - camera->x;
    midpoint.y = delta.y * 0.5f + start.y - camera->y;
    midpoint.z = delta.z * 0.5f + start.z - camera->z;
    normal.x = delta.y * midpoint.z - midpoint.y * delta.z;
    normal.y = delta.z * midpoint.x - midpoint.z * delta.x;
    normal.z = delta.x * midpoint.y - midpoint.x * delta.y;
    lengthSquared = normal.x * normal.x + normal.y * normal.y + normal.z * normal.z;
    if (lengthSquared == 0.0f) {
        offset.x = 0.0f;
        offset.y = 0.0f;
        offset.z = 0.0f;
    } else {
        scale = effect->width / sqrtf(lengthSquared);
        offset.x = normal.x * scale;
        offset.y = normal.y * scale;
        offset.z = normal.z * scale;
    }
    vertices->x = (s32)(start.x - offset.x);
    vertices->y = (s32)(start.y - offset.y);
    vertices->z = (s32)(start.z - offset.z);
    vertices->alpha = effect->alpha;
    vertices->flag = 0;
    vertices++;
    vertices->x = (s32)(end.x - offset.x);
    vertices->y = (s32)(end.y - offset.y);
    vertices->z = (s32)(end.z - offset.z);
    vertices->alpha = 0;
    vertices->flag = 0;
    vertices++;
    vertices->alpha = 0;
    vertices->flag = 0;
    vertices->x = (s32)(end.x + offset.x);
    vertices->y = (s32)(end.y + offset.y);
    vertices->z = (s32)(end.z + offset.z);
    vertices++;
    vertices->x = (s32)(start.x + offset.x);
    vertices->y = (s32)(start.y + offset.y);
    vertices->z = (s32)(start.z + offset.z);
    vertices->alpha = effect->alpha;
    vertices->flag = 0;
    return base;
}
s32 func_151C2E4C(void *arg0, void *arg1) {
    if (arg0 == arg1) {
        return 0;
    }
    if (*(s32 *)arg0 == 0) {
        return 0;
    }
    if (*(u8 *)((u8 *)arg0 + 4) == 0xFF) {
        return 0;
    }
    return 1;
}
s32 func_151C2E94(void *arg0, void *arg1) {
    if (arg0 == arg1) {
        return 0;
    }
    if (*(s32 *)arg0 == 0) {
        return 0;
    }
    if (*(u8 *)((u8 *)arg0 + 4) == 0xFF) {
        return 0;
    }
    if (*(u8 *)((u8 *)arg0 + 0x127) == 0xFF) {
        return 0;
    }
    return 1;
}
void func_151D4DAC(s32, s32, s32, s32, s32, s32, void *, s32, s32);
void func_15081690(void *, f32, f32, f32, f32, f32, f32, void *, f32, s32, s32, s32, s8, s32, s32);

void func_151C2EF0(s32 arg0, s32 arg1, void *arg2, s32 arg3, s32 arg4, s32 arg5) {
    func_151D4DAC(arg0, arg1, arg3, arg4, arg5, *(s32 *)((u8 *)arg2 + 0x1B4), (u8 *)arg2 + 0x170, *(u8 *)((u8 *)arg2 + 0xC), *(u8 *)((u8 *)arg2 + 1));
}

typedef struct Game1EF500EmitterParticle {
    s32 field0;
    s32 field4;
    Vec3f position8;
    f32 field14;
    f32 field18;
    f32 field1C;
    f32 field20;
    f32 field24;
    f32 field28;
    s16 field2C;
    s16 field2E;
    s16 field30;
    s16 field32;
    s32 field34;
    s32 field38;
    s16 field3C;
    s16 field3E;
    s16 field40;
    u8 fields42[23];
    s32 field5C;
    s32 field60;
    s16 field64;
    s16 field66;
    s16 field68;
    u8 field6A;
    f32 field6C;
    s8 fields70[4];
} Game1EF500EmitterParticle;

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

s32 func_15102920(f32, u8, void *, void *, s16, u8, u8, s32, u8, s32);
s32 lightEffectCreate(u8 *, s32 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_15152B38(void *, u8, s32);
f32 randomUnitFloat();
extern f32 D_800AAA3C;
extern f32 D_800AAA40;
extern u8 splitScreenEffectShift;
extern f32 effectDensityScale;

void func_151C2F48(Game1EF500EmitterOwner *effect) {
    Game1EF500EmitterState *state;
    Game1EF500EmitterLight light;
    s32 coordinates[3];

    state = &effect->state110;
    func_15102920(randomUnitFloat() * 30.0f + 8.0f, 0xFF, &state->vector6C, &state->position30,
                 (randomU32() % 46U) + 0x19, 1, 1, state->field88,
                 effect->fieldC, effect->field1);
    if (randomUnitFloat() < D_800AAA3C * effectDensityScale) {
        light.field0 = 3;
        light.field1 = -1;
        light.field2 = (randomU32() % 7U) + 4;
        light.field4 = 0;
        coordinates[0] = (s32)state->position30.x;
        coordinates[1] = (s32)state->position30.y;
        coordinates[2] = (s32)state->position30.z;
        lightEffectCreate((u8 *)&light, coordinates, (randomU32() % 9U) + 0xC,
                     0xFF, 0xFF, 0xFF, 0xFF, 0, 0, effect->fieldC, effect->field1);
        {
            Game1EF500EmitterParticle descriptor;

            descriptor.field0 = 5 >> splitScreenEffectShift;
            descriptor.field4 = 4 >> splitScreenEffectShift;
            descriptor.position8 = state->position30;
            descriptor.field14 = 8.25f;
            descriptor.field18 = D_800AAA40;
            descriptor.field1C = 0.0f;
            descriptor.field20 = 0.0f;
            descriptor.field24 = 7.0f;
            descriptor.field28 = 16.0f;
            descriptor.field2C = 0;
            descriptor.field2E = 0xFF;
            descriptor.field30 = -0x3D;
            descriptor.field32 = 0x50;
            descriptor.field34 = 3;
            descriptor.field38 = 1;
            descriptor.field3C = 0xC;
            descriptor.field3E = 0xA;
            descriptor.field40 = 1;
            descriptor.fields42[0] = 4;
            descriptor.fields42[1] = 2;
            descriptor.fields42[2] = 3;
            descriptor.fields42[3] = 0xFF;
            descriptor.fields42[4] = 0xFF;
            descriptor.fields42[5] = 0xFF;
            descriptor.fields42[6] = 0xFF;
            descriptor.fields42[7] = 0;
            descriptor.fields42[8] = 0;
            descriptor.fields42[9] = 0;
            descriptor.fields42[10] = 0;
            descriptor.fields42[11] = 0xFF;
            descriptor.fields42[12] = 0xFF;
            descriptor.fields42[13] = 0xFF;
            descriptor.fields42[14] = 0xFF;
            descriptor.fields42[15] = 0;
            descriptor.fields42[16] = 0;
            descriptor.fields42[17] = 0;
            descriptor.fields42[18] = 0;
            descriptor.fields42[19] = 0xFF;
            descriptor.fields42[20] = 0;
            descriptor.fields42[21] = 3;
            descriptor.fields42[22] = 0x24;
            descriptor.field5C = 0x200005;
            descriptor.field60 = 0x60600;
            descriptor.field64 = 0xA;
            descriptor.field66 = 0x19;
            descriptor.field68 = 1;
            descriptor.field6A = 0;
            descriptor.field6C = 1.0f;
            descriptor.fields70[0] = -1;
            descriptor.fields70[1] = 0;
            descriptor.fields70[2] = -1;
            descriptor.fields70[3] = -1;
            func_15152B38(&descriptor, effect->fieldC, effect->field1);
        }
    }
}
typedef struct Game1EF500EmitterSpawn {
    s32 field0;
    s32 field4;
    s16 field8;
    s16 fieldA;
    s32 fieldC;
    s32 field10;
    u8 colors14[9];
    u8 field1D;
    s16 field1E;
    s16 field20;
    s16 field22;
    f32 field24;
    f32 field28;
    f32 field2C;
    Vec3f position30;
    f32 field3C;
    f32 field40;
    f32 field44;
    f32 field48;
    f32 field4C;
    f32 field50;
    f32 field54;
    s32 field58;
    s32 field5C;
    s8 fields60[6];
    /* The constructor copies a full 0x70-byte record; these fields are unused here. */
    u8 fields66[0xA];
} Game1EF500EmitterSpawn;

extern f32 D_800AAA54;
extern f32 D_800AAA58;
extern f32 D_800AAA5C;
extern f32 D_800AAA60;

extern f32 D_800AAA44;
extern f32 D_800AAA48;
extern f32 D_800AAA4C;
extern f32 D_800AAA50;

void func_151C329C(Vec3f *position, u8 arg1, s32 arg2) {
    Game1EF500EmitterParticle descriptor;
    Game1EF500EmitterSpawn spawn;
    Game1EF500EmitterLight light;
    s32 coordinates[3];

    descriptor.field0 = 5;
    descriptor.field4 = 7;
    descriptor.position8 = *position;
    descriptor.field14 = D_800AAA44;
    descriptor.field18 = D_800AAA48;
    descriptor.field1C = D_800AAA4C;
    descriptor.field20 = D_800AAA50;
    descriptor.field24 = 15.0f;
    descriptor.field28 = 30.0f;
    descriptor.field2C = 0;
    descriptor.field2E = 0xFF;
    descriptor.field30 = -0x40;
    descriptor.field32 = 0x50;
    descriptor.field34 = 3;
    descriptor.field38 = 1;
    descriptor.field3C = 0x14;
    descriptor.field3E = 0xF;
    descriptor.field40 = 1;
    descriptor.fields42[0] = 4;
    descriptor.fields42[1] = 2;
    descriptor.fields42[2] = 3;
    descriptor.fields42[3] = 0xFF;
    descriptor.fields42[4] = 0xFF;
    descriptor.fields42[5] = 0xFF;
    descriptor.fields42[6] = 0xFF;
    descriptor.fields42[7] = 0;
    descriptor.fields42[8] = 0;
    descriptor.fields42[9] = 0;
    descriptor.fields42[10] = 0;
    descriptor.fields42[11] = 0xFF;
    descriptor.fields42[12] = 0xFF;
    descriptor.fields42[13] = 0xFF;
    descriptor.fields42[14] = 0xFF;
    descriptor.fields42[15] = 0;
    descriptor.fields42[16] = 0;
    descriptor.fields42[17] = 0;
    descriptor.fields42[18] = 0;
    descriptor.fields42[19] = 0xFF;
    descriptor.fields42[20] = 0;
    descriptor.fields42[21] = 3;
    descriptor.fields42[22] = 0x24;
    descriptor.field5C = 0x200005;
    descriptor.field60 = 0x60600;
    descriptor.field64 = 8;
    descriptor.field66 = 0x1F;
    descriptor.field68 = 1;
    descriptor.field6A = 0;
    descriptor.field6C = 1.0f;
    descriptor.fields70[0] = -1;
    descriptor.fields70[1] = 0;
    descriptor.fields70[2] = -1;
    descriptor.fields70[3] = -1;
    func_15152B38(&descriptor, arg1, arg2);
    spawn.field1D = 0x2B;
    spawn.field8 = 0x4403;
    spawn.field0 = 0x200005;
    spawn.field4 = 0x20000;
    spawn.fieldA = (randomU32() % 7U) + 6;
    spawn.fieldC = 0;
    spawn.field10 = 0;
    spawn.colors14[0] = 0xFF;
    spawn.colors14[1] = 0xFF;
    spawn.colors14[2] = 0xFF;
    spawn.colors14[3] = 0xFF;
    spawn.colors14[4] = 0xFF;
    spawn.colors14[5] = 0xFF;
    spawn.colors14[6] = 0xFF;
    spawn.colors14[7] = 0xFF;
    spawn.colors14[8] = 0xFF;
    spawn.field28 = spawn.field2C = randomUnitFloat() * 196.0f + 106.0f;
    spawn.position30 = *position;
    spawn.field1E = 3;
    spawn.field20 = 0x55;
    spawn.field22 = 1;
    spawn.field3C = 0.0f;
    spawn.field40 = 0.0f;
    spawn.field44 = 0.0f;
    spawn.field48 = 0.0f;
    spawn.field4C = 0.0f;
    spawn.field50 = 0.0f;
    spawn.field54 = 0.0f;
    spawn.field24 = 1.0f;
    spawn.field58 = 1 | ((randomU32() & 1) ? 0x40 : 0) | ((randomU32() & 1) ? 0x80 : 0) | 0x8000 | 0x4000 | 0x200;
    spawn.fields60[0] = 6;
    spawn.fields60[1] = 6;
    spawn.fields60[2] = -1;
    spawn.fields60[3] = -1;
    spawn.fields60[4] = -1;
    spawn.fields60[5] = 4;
    func_15130280(&spawn, 1, 0, 0, arg1, arg2);
    light.field0 = 3;
    light.field1 = -1;
    light.field2 = (randomU32() % 7U) + 6;
    light.field4 = 0;
    coordinates[0] = (s32)position->x;
    coordinates[1] = (s32)position->y;
    coordinates[2] = (s32)position->z;
    lightEffectCreate((u8 *)&light, coordinates, (randomU32() & 1) + 5,
                 0xFF, 0xFF, 0xFF, 0xFF, 0, 0, (s32)arg1, arg2);
}
void func_151C36D8(Vec3f *position, u8 arg1, s32 arg2) {
    Game1EF500EmitterParticle descriptor;
    Game1EF500EmitterSpawn spawn;
    Game1EF500EmitterLight light;
    s32 coordinates[3];

    descriptor.field0 = 8;
    descriptor.field4 = 6;
    descriptor.position8 = *position;
    descriptor.field14 = D_800AAA54;
    descriptor.field18 = D_800AAA58;
    descriptor.field1C = D_800AAA5C;
    descriptor.field20 = D_800AAA60;
    descriptor.field24 = 10.0f;
    descriptor.field28 = 8.0f;
    descriptor.field2C = 0;
    descriptor.field2E = 0xFF;
    descriptor.field30 = -0x40;
    descriptor.field32 = 0x50;
    descriptor.field34 = 3;
    descriptor.field38 = 0;
    descriptor.field3C = 0xF;
    descriptor.field3E = 0xA;
    descriptor.field40 = 1;
    descriptor.fields42[0] = 4;
    descriptor.fields42[1] = 2;
    descriptor.fields42[2] = 3;
    descriptor.fields42[3] = 0xFF;
    descriptor.fields42[4] = 0xFF;
    descriptor.fields42[5] = 0xFF;
    descriptor.fields42[6] = 0xFF;
    descriptor.fields42[7] = 0;
    descriptor.fields42[8] = 0;
    descriptor.fields42[9] = 0;
    descriptor.fields42[10] = 0;
    descriptor.fields42[11] = 0xFF;
    descriptor.fields42[12] = 0xFF;
    descriptor.fields42[13] = 0xFF;
    descriptor.fields42[14] = 0xFF;
    descriptor.fields42[15] = 0;
    descriptor.fields42[16] = 0;
    descriptor.fields42[17] = 0;
    descriptor.fields42[18] = 0;
    descriptor.fields42[19] = 0xFF;
    descriptor.fields42[20] = 0;
    descriptor.fields42[21] = 3;
    descriptor.fields42[22] = 0x24;
    descriptor.field5C = 0x200005;
    descriptor.field60 = 0x60600;
    descriptor.field64 = 8;
    descriptor.field66 = 0x1F;
    descriptor.field68 = 1;
    descriptor.field6A = 0;
    descriptor.field6C = 1.0f;
    descriptor.fields70[0] = -1;
    descriptor.fields70[1] = 0;
    descriptor.fields70[2] = -1;
    descriptor.fields70[3] = -1;
    func_15152B38(&descriptor, arg1, arg2);
    spawn.field1D = 0x2B;
    spawn.field8 = 0x4403;
    spawn.field0 = 0x200005;
    spawn.field4 = 0x20000;
    spawn.fieldA = (randomU32() % 5U) + 4;
    spawn.fieldC = 0;
    spawn.field10 = 0;
    spawn.colors14[0] = 0xFF;
    spawn.colors14[1] = 0xFF;
    spawn.colors14[2] = 0xFF;
    spawn.colors14[3] = 0xFF;
    spawn.colors14[4] = 0xFF;
    spawn.colors14[5] = 0xFF;
    spawn.colors14[6] = 0xFF;
    spawn.colors14[7] = 0xFF;
    spawn.colors14[8] = 0xFF;
    spawn.field28 = spawn.field2C = randomUnitFloat() * 60.0f + 80.0f;
    spawn.position30 = *position;
    spawn.field1E = 2;
    spawn.field20 = 0x7F;
    spawn.field22 = 1;
    spawn.field3C = 0.0f;
    spawn.field40 = 0.0f;
    spawn.field44 = 0.0f;
    spawn.field48 = 0.0f;
    spawn.field4C = 0.0f;
    spawn.field50 = 0.0f;
    spawn.field54 = 0.0f;
    spawn.field24 = 1.0f;
    spawn.field58 = 1 | ((randomU32() & 1) ? 0x40 : 0) | ((randomU32() & 1) ? 0x80 : 0) | 0x8000 | 0x4000 | 0x200;
    spawn.fields60[0] = 6;
    spawn.fields60[1] = 6;
    spawn.fields60[2] = -1;
    spawn.fields60[3] = -1;
    spawn.fields60[4] = -1;
    spawn.fields60[5] = 4;
    func_15130280(&spawn, 1, 0, 0, arg1, arg2);
    light.field0 = 3;
    light.field1 = -1;
    light.field2 = (randomU32() % 7U) + 6;
    light.field4 = 0;
    coordinates[0] = (s32)position->x;
    coordinates[1] = (s32)position->y;
    coordinates[2] = (s32)position->z;
    lightEffectCreate((u8 *)&light, coordinates, (randomU32() & 1) + 5,
                 0xFF, 0xFF, 0xFF, 0xFF, 0, 0, (s32)arg1, arg2);
}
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

void func_151C436C(s32 effect, void *state, s32 ticks) {
    while (ticks > 0) {
        ticks--;
        *(f32 *)((u8 *)state + 0x10) += (*(f32 *)((u8 *)state + 0x1C) - *(f32 *)((u8 *)state + 0x10)) * 0.228659f;
        *(f32 *)((u8 *)state + 0x14) += (*(f32 *)((u8 *)state + 0x20) - *(f32 *)((u8 *)state + 0x14)) * 0.228659f;
        *(f32 *)((u8 *)state + 0x18) += (*(f32 *)((u8 *)state + 0x24) - *(f32 *)((u8 *)state + 0x18)) * 0.228659f;
    }
}
typedef struct Game1EF500Hit {
    s32 surface;
    u8 pad04[4];
    Vec3f position;
    u8 pad14[0xC];
    Vec3f normal;
    u8 pad2C[0x2D];
    u8 status;
    u8 pad5A[0xA];
} Game1EF500Hit;

u8 func_151C43E0(void *effect, u8 *state, f32 delta) {
    u8 result;
    void *object;
    Game1EF500TrailExt *ext = (Game1EF500TrailExt *)state;
    u8 flags;
    f32 limit;
    f32 amount;
    Game1EF500Hit hit;

    result = 1;
    object = ext->owner;
    flags = ext->flags;
    if (flags & 4) {
        limit = *(f32 *)ext->extra;
        if (limit < delta) {
            amount = ext->scale * limit;
        } else {
            amount = ext->scale * delta;
        }
        if (amount != 0.0f) {
            Vec3f *pos = (Vec3f *)((u8 *)effect + 0x34);
            f32 *dir = ext->direction;

            func_15081690(object, pos->x, pos->y,
                          pos->z, dir[0], dir[1],
                          dir[2], &hit, amount, 1, 0, !(ext->flags & 8),
                          ext->fieldA8, 0, ext->handle);
            if (hit.status >= 2) {
                func_151C2EF0(hit.surface, (s32)object, effect, (s32)&hit.position, (s32)&hit.normal, (s32)&hit);
                result = 0;
            }
        }
    }
    return result;
}
void func_151C4510(void *effect, void *state, f32 delta) {
    *(f32 *)((u8 *)effect + 0x34) = (f32) ((*(f32 *)((u8 *)state + 4) * delta) + *(f32 *)((u8 *)effect + 0x34));
    *(f32 *)((u8 *)effect + 0x38) = (f32) ((*(f32 *)((u8 *)state + 8) * delta) + *(f32 *)((u8 *)effect + 0x38));
    *(f32 *)((u8 *)effect + 0x3C) = (f32) ((*(f32 *)((u8 *)state + 0xC) * delta) + *(f32 *)((u8 *)effect + 0x3C));
}
typedef void (*Game1EF500TimerCallback)(void *, s32);
typedef void (*Game1EF500DoneCallback)(s32);
extern Game1EF500DoneCallback D_8008FBD0[];
extern s32 placedObjects;
extern Game1EF500TimerCallback D_800E0940;

s32 func_151C455C(s32 effect, u8 *state, f32 delta) {
    s32 temp_v1;
    s32 var_v1;
    s8 temp_v0;

    var_v1 = 1;
    *(f32 *)(state + 0x8C) -= delta;
    if (*(f32 *)(state + 0x8C) <= 0.0f) {
        if ((D_800E0940 != 0) && (state[0] & 1)) {
            temp_v1 = *(s32 *)(state + 0x84);
            if (temp_v1 != 0) {
                D_800E0940(state + 0x30, (temp_v1 - placedObjects) / 160);
            }
        }
        if (state[0] & 2) {
            temp_v0 = *(s8 *)(state + 0x9C);
            if (temp_v0 != -1) {
                D_8008FBD0[temp_v0](effect);
            }
        }
        var_v1 = 0;
    }
    return var_v1;
}
typedef struct Game1EF500TimedEmitter {
    s16 *position;
    s32 timer;
    s32 minimumDelay;
    s32 delayRange;
    s16 minimumLife;
    s16 lifeRange;
    f32 base;
    f32 jitter;
    f32 field1C;
    f32 field20;
    f32 spread;
    f32 field28;
    f32 field2C;
    f32 field30;
    f32 field34;
} Game1EF500TimedEmitter;

typedef struct Game1EF500TimedOwner {
    u8 pad0;
    u8 category;
    u8 pad2[0xA];
    u8 group;
    u8 padD[0x1B];
    Game1EF500TimedEmitter emitter;
} Game1EF500TimedOwner;

extern f32 D_800AAA80;
extern f32 D_800AAA84;
extern s32 frameTicks;

void func_151C4644(Game1EF500TimedOwner *effect) {
    u8 *object;
    f32 values[17];
    Game1EF500TimedEmitter *emitter;

    emitter = &effect->emitter;
    effect->emitter.timer -= (u32)frameTicks;
    if (effect->emitter.timer < 0) {
        values[0] = emitter->field1C;
        values[1] = emitter->field20;
        values[2] = randomUnitFloat() * emitter->spread;
        values[3] = randomUnitFloat() * emitter->spread;
        values[4] = randomUnitFloat() * D_800AAA80;
        values[5] = randomUnitFloat() * D_800AAA84;
        values[6] = emitter->field28;
        values[7] = emitter->field28;
        values[8] = 0.0f;
        values[9] = randomUnitFloat() * emitter->jitter + emitter->base;
        values[10] = 0.0f;
        values[11] = emitter->position[0];
        values[12] = emitter->position[1];
        values[13] = emitter->position[2];
        values[14] = emitter->field2C;
        values[15] = emitter->field30;
        values[16] = emitter->field34;
        object = effectTimedCreate((s16)((randomU32() % (u32)(emitter->lifeRange + 1)) + emitter->minimumLife),
                               -1, 0x2B, -1, 1, 0, 0x44, effect->group, effect->category);
        if (object != 0) {
            func_10022EC0(object + 0x28, values, 0x44);
        }
        emitter->timer = (randomU32() % ((u32)emitter->delayRange + 1)) + emitter->minimumDelay;
    }
}
