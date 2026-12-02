#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1BB950.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_recovered_pointer_helper_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_1518E73C
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */


void func_1518E4A0(void *arg0) {
    func_1518E308(arg0);
    actorRemoveEffectsByObject(arg0, *(void **)((u8 *)arg0 + 0x18));
}
void func_1518E4CC(void *arg0) {
    func_1518E4A0(arg0);
    effectNodeDestroyDefault(arg0);
}
void func_1518E4F8(void *arg0) {
    func_1518E4A0(arg0);
    effectNodeFree(arg0);
}

void func_1518E524(s8 *arg0, u8 *arg1, s8 *arg2, s8 *arg3, s8 *arg4, u8 *arg5, s16 *arg6) {
    s32 temp_v1;

    *arg1 = 2;
    if (randomU32() & 1) {
        *arg1 |= 1;
    }
    temp_v1 = randomU32() & 1;
    switch (temp_v1) {                              /* irregular */
    case 0:
        *arg0 = 0x13;
        break;
    case 1:
        *arg0 = 0x14;
        break;
    }
    *arg2 = 0;
    *arg3 = 0;
    *arg4 = 0;
    *arg5 = 0xFF;
    *arg6 = 0x301;
}
/* Call context: effectPaletteRandomColor: unique active project prototype */
void effectPaletteRandomColor(u8, u8 *, u8 *, u8 *);

void func_1518E5D8(s8 *arg0, u8 *arg1, u8 *arg2, u8 *arg3, u8 *arg4, u8 *arg5, s16 *arg6) {
    s32 var_v0;

    if (randomU32() & 1) {
        *arg1 |= 1;
    }
    *arg0 = 0x16;
    if (randomU32() & 1) {
        var_v0 = 3;
    } else {
        var_v0 = 4;
    }
    effectPaletteRandomColor(var_v0, arg2, arg3, arg4);
    *arg5 = 0xC8;
    *arg6 = 0x401;
}
typedef struct Game1BB950State {
    u8 pad0;
    u8 variant;
    u8 pad2[0xA];
    u8 intensity;
    u8 padD[0xB];
    s32 owner;
    u8 pad1C[2];
    s16 timer;
    u8 pad20;
    s8 callback;
} Game1BB950State;

void *func_1518D1C0(s32, s16, s16, u8, u8, s32, void *);
extern u8 D_800A7460;
extern u8 D_800A749C;

s32 func_1518E66C(Game1BB950State *arg0) {
    func_1518D1C0(arg0->owner, 3, 0, 0, arg0->intensity, arg0->variant, &D_800A7460);
    arg0->timer = 0x80;
    arg0->callback = -1;
    return 0;
}
s32 func_1518E6D4(Game1BB950State *arg0) {
    func_1518D1C0(arg0->owner, 4, 0, 0, arg0->intensity, arg0->variant, &D_800A749C);
    arg0->timer = 0x80;
    arg0->callback = -1;
    return 0;
}
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
/* Call context: func_10022EC0: verified SDK alias memcpy=0x10022EC0 in config/game/us-sdk.ld; prototype and unsigned size_t in lib/ultralib/include/compiler/ido/memory.h */
/* Call context: doubleBufferAcquire: unique active project prototype */
void *func_10022EC0(void *, const void *, u32);
void doubleBufferAcquire(void *, s16, s32, void **, u8 *);

extern f32 frameDeltaInverse;
extern f32 cameraAngleSine[];
extern f32 cameraAngleCosine[];

typedef struct D8RGame1BB950Vertex {
    s16 x, y, z, flag;
    u8 other[8];
} D8RGame1BB950Vertex;

typedef struct D8RGame1BB950Ribbon {
    u8 unknown0[0x2C];
    f32 width;
    f32 progress;
    Vec3f start;
    Vec3f end;
    u8 unknown4C[0x74];
    u8 vertexTemplate[0x40];
    u8 *buffers[1];
    u8 unknown104[0x5C];
    f32 swayScale;
} D8RGame1BB950Ribbon;

void *func_1518E73C(D8RGame1BB950Ribbon *arg0, s16 arg1) {
    D8RGame1BB950Vertex *vertices;
    void *result;
    f32 cosine;
    f32 sine;
    f32 speed;
    f32 swaySine;
    f32 swayCosine;
    f32 acrossX;
    f32 acrossY;
    f32 alongX;
    f32 alongY;
    f32 offset;
    s32 flip;
    f32 sway;
    u8 fresh;

    doubleBufferAcquire(arg0->buffers, arg1, 0x40, (void **)&vertices, &fresh);
    result = vertices;
    if (vertices != NULL) {
        if (fresh != 0) {
            func_10022EC0(arg0->buffers[arg1], arg0->vertexTemplate, 0x40);
            func_10022EC0(arg0->buffers[arg1] + 0x40, arg0->vertexTemplate, 0x40);
        }
    } else {
        return NULL;
    }
    sine = cameraAngleSine[arg1];
    cosine = cameraAngleCosine[arg1];
    flip = -1;
    speed = ((arg0->end.x - arg0->start.x) * cosine - sine * (arg0->end.z - arg0->start.z)) * frameDeltaInverse;
    if (speed < 0.0f) {
        speed = -speed;
        flip = 0;
    }
    sway = sqrtf(speed) * arg0->swayScale;
    if (1.5707964f < sway) {
        sway = 1.5707964f;
    }
    if (flip != 0) {
        sway = -sway;
    }
    { // FAKE: storage-less block closing on the calls keeps the sine reload first after the jal (Q2081)
        f32 func_15048A40(u8);
        f32 func_150489B0(u8);

        swaySine = func_15048A40(sway * 40.743664f);
        swayCosine = func_150489B0(sway * 40.743664f);
    }
    acrossX = arg0->width * swayCosine;
    acrossY = arg0->width * swaySine;
    alongX = arg0->progress * swaySine;
    alongY = arg0->progress * swayCosine;
    vertices[0].x = arg0->start.x + acrossX * cosine;
    vertices[0].y = arg0->start.y + acrossY;
    vertices[0].z = arg0->start.z - acrossX * sine;
    vertices[1].x = arg0->start.x + -acrossX * cosine;
    vertices[1].y = arg0->start.y - acrossY;
    vertices[1].z = arg0->start.z - -acrossX * sine;
    offset = -(acrossX + alongX);
    vertices[2].x = arg0->start.x + offset * cosine;
    vertices[2].y = arg0->start.y + alongY - acrossY;
    vertices[2].z = arg0->start.z - offset * sine;
    offset = acrossX - alongX;
    vertices[3].x = arg0->start.x + offset * cosine;
    vertices[3].y = arg0->start.y + alongY + acrossY;
    vertices[3].z = arg0->start.z - offset * sine;
    return result;
}
