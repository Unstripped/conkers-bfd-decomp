#include "types.h"
#include "game_functions.h"
#include "game_record.h"

/*
 * Reviewed source unit: src/game/game_36680.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_early_callback_state_groups.md
 *
 * TODO: Implement these source-unit functions:
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

void func_100226F0(void *, s32);
void lightSetDefaultColor(s32, s32, s32, u8);

extern u8 fallbackColorA[3];
extern u8 fallbackColorB[3];
extern u8 viewTintLightDirection[4][3];
extern u8 fallbackAmountA;
extern u8 fallbackAmountB;
extern u8 D_800DCD40[0x38];
extern void *lightList;
extern s32 defaultLightActive;
extern s32 pointType15List;
extern s32 pointType24List;

void lightStateReset(void) {
    s32 i;
    lightList = 0;
    defaultLightActive = 1;
    pointType15List = 0;
    pointType24List = 0;
    lightSetDefaultColor(0xFF, 0xFF, 0xFF, 0);
    fallbackColorA[0] = 0;
    fallbackColorA[1] = 0;
    fallbackColorA[2] = 0;
    fallbackColorB[0] = 0xFF;
    fallbackColorB[1] = 0xFF;
    fallbackColorB[2] = 0xFF;
    for (i = 0; i < 4; i++) {
        viewTintLightDirection[i][0] = 0x7F;
        viewTintLightDirection[i][1] = 0;
        viewTintLightDirection[i][2] = 0;
    }
    fallbackAmountA = 0;
    fallbackAmountB = 0;
    func_100226F0(D_800DCD40, sizeof(D_800DCD40));
}
void scenePointInit(u32);
extern u32 scenePointCount;

void scenePointsInit(void) {
    u32 index;

    index = 0;
    if (scenePointCount != 0) {
        do {
            scenePointInit(index);
            index += 1;
        } while (index < scenePointCount);
    }
}
typedef struct Game36680Point {
    s16 position[3];
    u8 pad6[0xF];
    u8 type;
    u8 flags;
    u8 pad17;
    u32 color;
    u32 settings;
    u32 action;
    u8 pad24[0x10];
} Game36680Point;

typedef struct Game36680PointLink {
    struct Game36680PointLink *next;
    Game36680Point *point;
} Game36680PointLink;

extern Game36680Point *scenePointTable;
void *func_10003C40(s32, s32, s32, s32);
void scenePointRunAction(s32);
void lightEffectSpawn(s32, s32);

void scenePointInit(u32 index) {
    s32 type;
    s32 bgr[3];
    u32 color;
    s16 x;
    s16 y;
    s16 z;
    s32 settings;
    s32 strength;
    s32 enabled;
    s32 duration;
    void *light;
    s32 callback;

    type = scenePointTable[index].type >> 2;
    switch (type) {
    case 9:
    case 10:
    case 16:
        color = scenePointTable[index].color;
        bgr[2] = color & 0xFF;
        bgr[1] = (color >> 8) & 0xFF;
        bgr[0] = (color >> 16) & 0xFF;
        scenePointTable[index].flags |= 4;
        switch (type) {
        case 10:
            lightSetDefaultColor(bgr[2], bgr[1], bgr[0], 0);
            if (scenePointTable[index].action != 0) {
                scenePointRunAction(scenePointTable[index].action);
            }
            break;
        case 9:
            x = scenePointTable[index].position[0];
            y = scenePointTable[index].position[1];
            z = scenePointTable[index].position[2];
            settings = (scenePointTable[index].settings >> 8) & 0xFF;
            strength = (scenePointTable[index].color >> 24) & 0x7F;
            enabled = (scenePointTable[index].color >> 31) & 1;
            callback = scenePointTable[index].action & 0xFFFF;
            duration = (scenePointTable[index].action >> 16) & 0xFFFF;
            light = func_1515D5AC(x, y, z, settings, bgr[2], bgr[1], bgr[0], strength, enabled, duration);
            if (light != 0 && callback != 0) {
                lightEffectSpawn((s32)light, callback);
            }
            break;
        case 16:
            fallbackColorA[0] = bgr[2];
            fallbackColorA[1] = bgr[1];
            fallbackColorA[2] = bgr[0];
            fallbackColorB[0] = scenePointTable[index].settings & 0xFF;
            fallbackColorB[1] = (scenePointTable[index].settings >> 8) & 0xFF;
            fallbackColorB[2] = (scenePointTable[index].settings >> 16) & 0xFF;
            fallbackAmountA = (scenePointTable[index].settings >> 24) & 0xFF;
            fallbackAmountB = (scenePointTable[index].color >> 24) & 0xFF;
            break;
        }
        break;
    case 15: {
        Game36680PointLink *link = func_10003C40(sizeof(Game36680PointLink), 1, 0, 0);
        link->point = &scenePointTable[index];
        link->next = (Game36680PointLink *)pointType15List;
        pointType15List = (s32)link;
    } break;
    case 24: {
        Game36680PointLink *link = func_10003C40(sizeof(Game36680PointLink), 1, 0, 0);
        link->point = &scenePointTable[index];
        link->next = (Game36680PointLink *)pointType24List;
        pointType24List = (s32)link;
    } break;
    }
}

void func_150095D8(s32 light, u8 effectId) {
    func_1516127C(light, 0xFF, 1);
}

void func_15009600(s32 light, u8 effectId) {
    func_15161334(light, 0xFF, 1);
}
typedef struct {
    s8 flags;
    s8 updateIndex;
    s16 lifetime;
    u8 typeIndex;
} Game36680LightDescriptor;

typedef struct {
    u8 bytes[4];
} Game36680PackedLightIndices;

void *lightNodeCreate();
extern Game36680PackedLightIndices D_80082BE0;

void func_15009628(s32 light, s32 effectId) {
    Game36680LightDescriptor descriptor;
    Game36680PackedLightIndices packed = D_80082BE0;

    descriptor.flags = 0;
    descriptor.updateIndex = -1;
    descriptor.lifetime = 0x12C;
    descriptor.typeIndex = packed.bytes[effectId - 3];
    lightNodeCreate(&descriptor, light, 0, 0xFF, 1);
}

void func_1500969C(s32 light, u8 effectId) {
    lightNodeCreateFollowPlacedObject(light, 0xFF, 1);
}
typedef struct {
    u8 bytes[5];
} Game36680PackedLightIndices5;

extern Game36680PackedLightIndices5 D_80082BE4;

void func_150096C4(s32 light, s32 effectId) {
    Game36680LightDescriptor descriptor;
    Game36680PackedLightIndices5 packed = D_80082BE4;

    descriptor.flags = 0;
    descriptor.updateIndex = -1;
    descriptor.lifetime = 0x12C;
    descriptor.typeIndex = packed.bytes[effectId - 8];
    lightNodeCreate(&descriptor, light, 0, 0xFF, 1);
}


void func_15009740(s32 light, u8 effectId) {
    func_15161494(light, 0xFF, 1);
}
void *lightNodeCreateDropoutFlickerPreset();

void func_15009768(s32 light, u8 effectId) {
    lightNodeCreateDropoutFlickerPreset(light, 0, 0, 0xE, 0xFF, 1);
}

void func_150097A4(s32 light, u8 effectId) {
    func_15161540(light, 0xFF, 1);
}
void func_150121C0(s32 arg0);

void func_150097CC(s32 light, s32 effectId) {
    s32 effect;

    effect = (s32) lightNodeCreateDropoutFlickerPreset(light, 0, 2, 0xE, 0xFF, 1);
    if (effect != 0) {
        func_150121C0(effect);
    }
}
void func_151B8DB0(void *arg0, u8 arg1, u8 arg2, s32 arg3);

void func_15009818(void *light, u8 effectId) {
    func_151B8DB0(light, 0, 0xFF, 1);
}
void func_15009844(void *light, u8 effectId) {
    func_151B8DB0(light, 1, 0xFF, 1);
}
void func_15108850(s32 arg0);

void func_15009870(s32 light, s32 effectId) {
    func_15108850(light);
}
void func_15009894(s32 light, u8 effectId) {
    lightNodeCreateDropoutFlickerPreset(light, 1, 0, 0xE, 0xFF, 1);
}
void *func_15162034(s32 arg0, u8 arg1, s32 arg2);

void func_150098D0(s32 light, u8 effectId) {
    func_15162034(light, 0xFF, 1);
}
void *lightNodeCreateColorWavePreset(s32 arg0, u8 arg1, u8 arg2, u8 arg3, s8 arg4, s16 arg5, u8 arg6, s32 arg7);

void func_150098F8(s32 light, u8 effectId) {
    lightNodeCreateColorWavePreset(light, 1, 0x16, 0, -1, 0x12C, 0xFF, 1);
}
void *lightNodeCreateFlickerPreset(s32 arg0, u8 arg1, u8 arg2, u8 arg3, s16 arg4, s8 arg5, u8 arg6, s32 arg7);

void func_15009944(s32 light, u8 effectId) {
    lightNodeCreateFlickerPreset(light, 1, 6, 0, 0x12C, 2, 0xFF, 1);
}
void *func_10022EC0(void *, const void *, u32);
s32 lightNodeCreateRampCycle(s32, u8, u8, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern u8 D_80095B48[];
extern u8 D_80095B4C[];
extern u8 D_80095B50[];

void lightSpawnRampCycleStaggered(void *light, s32 effectId) {
    s32 effect;
    u8 payload[1];

    payload[0] = D_80095B50[effectId];
    effect = lightNodeCreateRampCycle((s32)light, D_80095B48[effectId], D_80095B4C[effectId], 2, 0x12C, 0xC, -1, 0, -1, 1, 1, 0xFF, 1);
    if (effect != 0) {
        func_10022EC0((u8 *)effect + 0x48, payload, 1);
    }
}
extern u8 D_80095B27[];

void lightSpawnTypeOnlyFreeOnDestroy(s32 light, s32 effectId) {
    Game36680LightDescriptor descriptor;

    descriptor.flags = 2;
    descriptor.updateIndex = -1;
    descriptor.lifetime = 0x12C;
    descriptor.typeIndex = D_80095B27[effectId];
    lightNodeCreate(&descriptor, light, 0, 0xFF, 1);
}
void *lightNodeCreateFlashBurstsPreset(s32 arg0, u8 arg1, u8 arg2, u8 arg3, s16 arg4, s8 arg5, u8 arg6, s32 arg7);

void func_15009AA0(s32 light, u8 effectId) {
    lightNodeCreateFlashBurstsPreset(light, 1, 0, 2, 0x12C, 0xD, 0xFF, 1);
}
void func_15009AEC(s32 light, u8 effectId) {
    lightNodeCreateFlickerPreset(light, 2, 6, 0, 0x12C, 2, 0xFF, 1);
}
void func_15009B38(s32 light, u8 effectId) {
    lightNodeCreateFlickerPreset(light, 0x14, 6, 0, 0x12C, 2, 0xFF, 1);
}
void func_15009B84(s32 light, u8 effectId) {
    lightNodeCreateFlickerPreset(light, 3, 6, 0, 0x12C, 2, 0xFF, 1);
}
typedef struct Game36680LightParameters {
    s32 index;
    f32 offset;
    f32 radius;
} Game36680LightParameters;

s32 func_15187EC0(s32, f32, u8, u8, u8, u8, u8, u8);
/* These callers consume the allocation pointer left by lightNodeCreate. */
void *lightNodeCreateFromFields(s32, u8, s8, s16, u8, s32, u8, s32);

void func_15009BD0(s32 light, s32 effectId) {
    void *result;
    Game36680LightParameters parameters;

    parameters.offset = 0.0f;
    parameters.radius = 90.0f;
    parameters.index = func_15187EC0(0, 0.0f, 0, 0, 0, 220, 220, 255);
    result = lightNodeCreateFromFields(light, 2, 0x10, 0x12C, 0, 12, 255, 1);
    if (result != 0) {
        func_10022EC0((u8 *)result + 0x18, &parameters, 12);
    }
}
void func_15009C7C(s32 light, s32 effectId) {
    void *result;
    Game36680LightParameters parameters;

    parameters.offset = 0.0f;
    parameters.radius = 50.0f;
    parameters.index = func_15187EC0(0, 0.0f, 0, 0, 0, 220, 220, 255);
    result = lightNodeCreateFromFields(light, 2, 0x10, 0x12C, 0, 12, 255, 1);
    if (result != 0) {
        func_10022EC0((u8 *)result + 0x18, &parameters, 12);
    }
}
void *lightNodeCreatePulsePreset(s32 arg0, u8 arg1, u8 arg2, s16 arg3, u8 arg4, s32 arg5, u8 arg6, s32 arg7);

void func_15009D28(s32 light, u8 effectId) {
    lightNodeCreatePulsePreset(light, 1, 5, 0x12C, 0, 0, 0xFF, 1);
}
void func_15009D6C(s32 light, u8 effectId) {
    lightNodeCreatePulsePreset(light, 2, 5, 0x12C, 0, 0, 0xFF, 1);
}
void func_15009DB0(s32 light, u8 effectId) {
    lightNodeCreateFlickerPreset(light, 4, 6, 0, 0x12C, 2, 0xFF, 1);
}
void func_15009DFC(s32 light, u8 effectId) {
    lightNodeCreateFlickerPreset(light, 5, 6, 0, 0x12C, 2, 0xFF, 1);
}
void func_15009E48(s32 light, u8 effectId) {
    lightNodeCreateDropoutFlickerPreset(light, 1, 1, 0xE, 0xFF, 1);
}
void func_15009E84(s32 light, u8 effectId) {
    lightNodeCreatePulsePreset(light, 3, 5, 0x12C, 0, 0, 0xFF, 1);
}
void lightNodeCreateTypeOnly(s32, u8, u8, s32);

void lightSpawnTypeOnly(void *light, u8 effectId) {
    lightNodeCreateTypeOnly((s32) light, 0x20, 0xFF, 1);
}
void func_15009EF4(s32 light, u8 effectId) {
    lightNodeCreateDropoutFlickerPreset(light, 1, 3, 0x23, 0xFF, 1);
}
void func_15009F30(s32 light, u8 effectId) {
    lightNodeCreatePulsePreset(light, 4, 0x24, 0x12C, 0, 0, 0xFF, 1);
}
void func_15009F74(s32 light, s32 effectId) {
    void *result;
    Game36680LightParameters parameters;

    parameters.offset = 0.0f;
    parameters.radius = 60.0f;
    parameters.index = func_15187EC0(1, 0.1f, 100, 100, 100, 255, 100, 100);
    result = lightNodeCreateFromFields(light, 2, 0x10, 0x12C, 0, 12, 255, 1);
    if (result != 0) {
        func_10022EC0((u8 *)result + 0x18, &parameters, 12);
    }
}
void func_1500A028(s32 light, u8 effectId) {
    lightNodeCreatePulsePreset(light, 5, 5, 0x12C, 0, 0, 0xFF, 1);
}
void func_1500A06C(s32 light, u8 effectId) {
    lightNodeCreatePulsePreset(light, 6, 5, 0x12C, 0, 0, 0xFF, 1);
}
void func_1500A0B0(s32 light, u8 effectId) {
    lightNodeCreateFlickerPreset(light, 7, 6, 0, 0x12C, 2, 0xFF, 1);
}
void func_1500A0FC(s32 light, u8 effectId) {
    lightNodeCreateFlickerPreset(light, 9, 6, 0, 0x12C, 2, 0xFF, 1);
}
void func_1500A148(s32 light, u8 effectId) {
    lightNodeCreateFlickerPreset(light, 0xA, 6, 0, 0x12C, 2, 0xFF, 1);
}
void func_1500A194(s32 light, u8 effectId) {
    lightNodeCreateFlickerPreset(light, 0xB, 0x26, 0, 0x12C, 2, 0xFF, 1);
}
void func_1500A1E0(s32 light, u8 effectId) {
    lightNodeCreateDropoutFlickerPreset(light, 1, 4, 0xE, 0xFF, 1);
}
void func_1500A21C(s32 light, u8 effectId) {
    lightNodeCreatePulsePreset(light, 7, 5, 0x12C, 0, 0, 0xFF, 1);
}
void func_1500A260(s32 light, u8 effectId) {
    lightNodeCreateFlashBurstsPreset(light, 2, 0, 2, 0x12C, 0xD, 0xFF, 1);
}
typedef struct Game36680FourBytes {
    u32 word;
} Game36680FourBytes;
extern Game36680FourBytes D_80095B70;

void func_1500A2AC(void *light, s32 effectId) {
    Game36680FourBytes indices;

    indices = D_80095B70;
    func_151B8DB0(light, *((u8 *)&indices + effectId - 0x33), 0xFF, 1);
}
void *lightNodeCreateFlash(s32, u8, u8, s32);
typedef struct Game36680TwoBytes {
    u16 half;
} Game36680TwoBytes;
extern Game36680TwoBytes lightFlashSelectors;

void lightSpawnFlash(s32 light, s32 effectId) {
    Game36680TwoBytes indices;

    indices = lightFlashSelectors;
    lightNodeCreateFlash(light, *((u8 *)&indices + effectId - 0x38), 0xFF, 1);
}
void func_1500A33C(s32 light, u8 effectId) {
    lightNodeCreatePulsePreset(light, 8, 5, 0x12C, 0, 0, 0xFF, 1);
}
void func_1500A380(s32 light, u8 effectId) {
    lightNodeCreatePulsePreset(light, 9, 0x28, 0x12C, 0, 0, 0xFF, 1);
}
void func_1500A3C4(s32 light, u8 effectId) {
    lightNodeCreateFlickerPreset(light, 0xF, 6, 0, 0x12C, 2, 0xFF, 1);
}
void func_1500A410(s32 light, u8 effectId) {
    lightNodeCreatePulsePreset(light, 0xA, 5, 0x12C, 0, 0, 0xFF, 1);
}
void func_1500A454(s32 light, u8 effectId) {
    lightNodeCreateDropoutFlickerPreset(light, 0, 5, 0xE, 0xFF, 1);
}
void func_1500A490(s32 light, u8 effectId) {
    lightNodeCreatePulsePreset(light, 0xB, 5, 0x12C, 0, 0, 0xFF, 1);
}
void func_1500A4D4(s32 light, u8 effectId) {
    lightNodeCreatePulsePreset(light, 0xC, 0x29, 0x12C, 0, 0, 0xFF, 1);
}
void func_1500A518(s32 light, u8 effectId) {
    lightNodeCreatePulsePreset(light, 0xD, 0x29, 0x12C, 0, 0, 0xFF, 1);
}
void func_1500A55C(s32 light, u8 effectId) {
    lightNodeCreateColorWavePreset(light, 1, 0x16, 0, -1, 0x12C, 0xFF, 1);
}
void func_1500A5A8(s32 light, u8 effectId) {
    lightNodeCreateFlickerPreset(light, 0x11, 6, 0, 0x12C, 2, 0xFF, 1);
}
void func_1500A5F4(s32 light, u8 effectId) {
    lightNodeCreateFlickerPreset(light, 0x12, 6, 0, 0x12C, 2, 0xFF, 1);
}
void func_1500A640(s32 light, u8 effectId) {
    lightNodeCreateFlickerPreset(light, 0x13, 6, 0, 0x12C, 2, 0xFF, 1);
}
void func_1500A68C(s32 light, u8 effectId) {
    lightNodeCreateFlickerPreset(light, 0x15, 6, 0, 0x12C, 2, 0xFF, 1);
}
typedef struct Game36680SixIndices {
    u8 bytes[6];
} Game36680SixIndices;

typedef struct Game36680LightAttachment {
    f32 offset;
    f32 scale;
    s32 object;
    f32 x;
    f32 y;
    f32 z;
} Game36680LightAttachment;

s32 func_150B060C(u8, void *);
extern Game36680SixIndices lightTiltedObjectIdsByLevel;
extern s32 currentLevel;

void lightSpawnTiltedOffsetObjectByLevel(s32 light, s32 effectId) {
    Game36680LightDescriptor descriptor;
    Game36680LightAttachment attachment;
    s32 row;
    Game36680SixIndices indices = lightTiltedObjectIdsByLevel;
    void *result;

    row = (currentLevel == 6) ? 1 : 0;
    if (func_150B060C(indices.bytes[row * 3 + effectId - 0x49], &attachment) != 0) {
        descriptor.flags = 0;
        descriptor.updateIndex = 0x17;
        descriptor.lifetime = 0x12C;
        descriptor.typeIndex = 0;
        result = lightNodeCreate(&descriptor, light, 0x18, 255, 1);
        if (result != 0) {
            func_10022EC0((u8 *)result + 0x18, &attachment, 0x18);
        }
    }
}
void func_1500A79C(s32 light, u8 effectId) {
    lightNodeCreateFlickerPreset(light, 0x16, 6, 0, 0x12C, 2, 0xFF, 1);
}
typedef struct Game36680AttachmentObject {
    u8 pad0[0x10];
    s16 x;
    s16 y;
    s16 z;
} Game36680AttachmentObject;

extern Game36680SixIndices lightTiltedObjectIds;

void lightSpawnTiltedOffsetObject(s32 light, s32 effectId) {
    Game36680LightDescriptor descriptor;
    Game36680LightAttachment attachment;
    s32 unused;
    Game36680SixIndices indices = lightTiltedObjectIds;
    void *result;

    attachment.object = (s32)placedObjectFindById(indices.bytes[effectId - 0x50]);
    if (attachment.object != 0) {
        attachment.offset = -400.0f;
        attachment.scale = 4.0f;
        attachment.x = ((Game36680AttachmentObject *)attachment.object)->x;
        attachment.y = ((Game36680AttachmentObject *)attachment.object)->y;
        attachment.z = ((Game36680AttachmentObject *)attachment.object)->z;
        descriptor.flags = 0;
        descriptor.updateIndex = 0x17;
        descriptor.lifetime = 0x12C;
        descriptor.typeIndex = 0;
        result = lightNodeCreate(&descriptor, light, 0x18, 255, 1);
        if (result != 0) {
            func_10022EC0((u8 *)result + 0x18, &attachment, 0x18);
        }
    }
}
void func_1500A8C8(s32 light, u8 effectId) {
    lightNodeCreateDropoutFlickerPreset(light, 0, 6, 0xE, 0xFF, 1);
}
void func_1500A904(s32 light, s32 effectId) {
    lightNodeCreateDropoutFlickerPreset(light, 1, (effectId - 0x50) & 0xFF, 0xE, 0xFF, 1);
}
typedef void (*Func1500A94CCallback)(s32 arg0, s32 arg1);
extern Func1500A94CCallback lightEffectSpawners[];

void lightEffectSpawn(s32 light, s32 effectId) {
    Func1500A94CCallback callback;

    if ((effectId > 0) && (effectId < 0x59)) {
        callback = lightEffectSpawners[effectId];
        if (callback != 0) {
            callback(light, effectId);
        }
    }
}
s32 func_10024770(void);
extern f32 D_80095BB8;
extern f32 D_80095BBC;
extern f32 D_80095BC0;
extern f32 D_80095BC4;
extern f32 D_80095BC8;
extern f32 D_80095BCC;
extern f32 D_80095BD0;
extern f32 D_80095BD4;
extern f32 D_80095BD8;

void lightDefaultColorWaveStartRandomPhase(s32 unused) {
    f32 parameters[12];
    f32 fraction;
    s32 seed;
    void *result;

    parameters[0] = 35.0f;
    parameters[1] = 35.0f;
    parameters[2] = 60.0f;
    parameters[3] = 34.0f;
    parameters[4] = 30.0f;
    parameters[5] = 50.0f;
    seed = func_10024770();
    fraction = (f32)((randomU32() * seed) & 0xFFFFU) * D_80095BB8;
    parameters[6] = (fraction + fraction) * D_80095BBC;
    seed = func_10024770();
    fraction = (f32)((randomU32() * seed) & 0xFFFFU) * D_80095BC0;
    parameters[7] = (fraction + fraction) * D_80095BC4;
    seed = func_10024770();
    fraction = (f32)((randomU32() * seed) & 0xFFFFU) * D_80095BC8;
    parameters[8] = (fraction + fraction) * D_80095BCC;
    parameters[9] = D_80095BD0;
    parameters[10] = D_80095BD4;
    parameters[11] = D_80095BD8;
    result = effectTimedCreate(0x12C, -1, 0x2D, -1, 0, 0, 0x30, 255, 1);
    if (result != 0) {
        func_10022EC0((u8 *)result + 0x28, parameters, 0x30);
    }
}
typedef void (*Func1500AB5CCallback)(s32 arg0);
extern Func1500AB5CCallback pointActionCallbacks[];

void scenePointRunAction(s32 kind) {
    Func1500AB5CCallback callback;

    if ((kind > 0) && (kind < 6)) {
        callback = pointActionCallbacks[kind];
        if (callback != 0) {
            callback(kind);
        }
    }
}

void func_100226F0(void *, s32);
void func_1502B8E0(void *, s32, s32, s32, s32, s32);
extern u8 recordSlotResources[0x3C];
extern u8 D_800DD478[0x618];
extern u8 D_800DDA90[0xF0];

void recordSlotResourcesLoad(s32 arg0) {
    func_100226F0(recordSlotResources, sizeof(recordSlotResources));
    func_1502B8E0(recordSlotResources, sizeof(recordSlotResources), 3, 0xC, arg0, 0xA);
    func_100226F0(D_800DDA90, sizeof(D_800DDA90));
    func_100226F0(D_800DD478, sizeof(D_800DD478));
}
typedef struct Game36680ResourceState {
    void *data;
    s32 size;
    s32 cursor;
    u8 active;
    u8 padD[3];
} Game36680ResourceState;

typedef struct Game36680ResourceChoice {
    u16 id;
    u16 flags;
} Game36680ResourceChoice;

typedef struct Game36680ResourceInfo {
    u8 flags;
    u8 frames;
    u16 length;
    s16 x;
    s16 y;
    u8 width;
    u8 pad9;
} Game36680ResourceInfo;

/* The second argument counts variadic resource-path components. */
void *func_1502B020(s32 *, s32, ...);
extern Game36680ResourceInfo recordResourceInfo[];
extern u16 slotRecordCount[];
extern s16 slotTexCoordMax[][2];

void recordResourcesLoad(void) {
    s32 i;
    u32 id;
    s32 size;
    u32 length;

    for (i = 0; i < 15; i++) {
        ((Game36680ResourceState *)D_800DDA90)[i].data = NULL;
        ((Game36680ResourceState *)D_800DDA90)[i].cursor = 0;
        ((Game36680ResourceState *)D_800DDA90)[i].size = 0;
        ((Game36680ResourceState *)D_800DDA90)[i].active = 0;
        id = ((Game36680ResourceChoice *)recordSlotResources)[i].id;
        if (id != 0xFF && (slotRecordCount[i] != 0 || ((Game36680ResourceChoice *)recordSlotResources)[i].id == 0x3B)) {
            ((Game36680ResourceState *)D_800DDA90)[i].data = func_1502B020(&size, 2, 0, id);
            ((Game36680ResourceState *)D_800DDA90)[i].size = (size + 15) & ~15;
            length = recordResourceInfo[id].length;
            if (size == 0 || length == 0) {
                length = 0;
                ((Game36680ResourceState *)D_800DDA90)[i].data = NULL;
            }
            slotTexCoordMax[i][0] = (recordResourceInfo[id].width << 5) - 1;
            slotTexCoordMax[i][1] = ((length / recordResourceInfo[id].width) << 6) / 5 - 1;
        }
    }
}
extern u8 D_80095CC4[];
extern s16 slotSpriteSize[][2];
extern u8 slotResourceId[];
extern u8 slotFrameCount[];
extern u8 D_800DDBE0[];
extern u8 D_800DDBF0[];
extern u8 D_800DDC20[][2];
extern u8 slotCreationChoiceSet[];
extern s32 slotAlternateFrameMask;
extern s32 slotPingPongMask;
extern s32 slotRandomReverseMask;

void recordSlotSetup(s32 slot, s32 resourceId, s32 flagsIn) {
    Game36680ResourceInfo *info;
    u8 *cursor;
    s32 flags;

    if (resourceId != 255) {
        cursor = &slotFrameCount[slot];
        info = &recordResourceInfo[resourceId];
        *cursor = info->frames;
        flags = info->flags;
        if (flags & 0x10) {
            *cursor -= 1;
            D_800DDBE0[slot] = *cursor;
        } else {
            D_800DDBE0[slot] = 0;
        }
        if (flags & 0x80) {
            D_800DDBF0[slot] = 2;
        } else {
            D_800DDBF0[slot] = 1;
        }
        cursor = (u8 *)slotSpriteSize[slot];
        ((s16 *)cursor)[0] = info->x;
        ((s16 *)cursor)[1] = info->y;
        slotResourceId[slot] = resourceId;
        slotCreationChoiceSet[slot] = flagsIn & 0xFF7F;
        if (flagsIn & 0x80) {
            slotAlternateFrameMask |= 1 << slot;
        }
        if (flags & 1) {
            slotPingPongMask |= 1 << slot;
        }
        if (flags & 8) {
            slotRandomReverseMask |= 1 << slot;
        }
    } else {
        slotFrameCount[slot] = 0;
    }
    resourceId = D_80095CC4[slot]; // FAKE: parameter reused for the default frame so it stays in a1 (lui a1 at the table load)
    slotRecordCount[slot] = 0;
    cursor = D_800DDC20[slot];
    cursor[0] = resourceId;
    cursor[1] = resourceId;
}

typedef struct Game36680RecordHeader {
    u8 pad0[0x18];
    u16 count;
} Game36680RecordHeader;

extern Game36680RecordHeader *levelSettings;
s32 func_151EF610(void);

u32 recordCreate(u32 recordIndex, s32 slot, s32 typeBits, s16 posX, s16 posY,
                  s16 posZ, s32 jitter, u8 alpha, s32 arg8) {
    s16 scale;

    if (recordIndex >= levelSettings->count - 1) {
        return levelSettings->count - 1;
    }
    recordTable[recordIndex].x = posX;
    recordTable[recordIndex].y = posY;
    recordTable[recordIndex].z = posZ;
    if (slotFrameCount[slot] >= 2) {
        if ((1 << slot) & slotAlternateFrameMask) {
            recordTable[recordIndex].frame = (slot << 2) + (arg8 & 1);
        } else {
            recordTable[recordIndex].frame = (recordIndex & 3) + (slot << 2);
        }
    } else {
        recordTable[recordIndex].frame = 0x3C;
    }
    recordTable[recordIndex].type = (typeBits << 5) | slot;
    recordTable[recordIndex].alpha = alpha;
    recordTable[recordIndex].resource = slotResourceId[slot];
    if (jitter != 0) {
        scale = func_151EF610() % jitter + jitter - jitter + 0x100; // FAKE: no-op + arg6 - arg6 renumbers the sum so uopt keeps the target's operand order and registers (natural form 143, no variants.py recipe below 149)
        recordTable[recordIndex].scaleX = (slotSpriteSize[slot][0] * scale) >> 10;
        if (recordResourceInfo[slotResourceId[slot]].flags & 4) {
            scale = scale + (func_151EF610() % jitter) * 4;
        }
        recordTable[recordIndex].scaleY = (slotSpriteSize[slot][1] * scale) >> 10;
    } else {
        recordTable[recordIndex].scaleX = slotSpriteSize[slot][0] >> 2;
        recordTable[recordIndex].scaleY = slotSpriteSize[slot][1] >> 2;
    }
    return recordIndex + 1;
}
extern f32 triangleBlendWeights[][2];
u32 recordCreate(u32, s32, s32, s16, s16, s16, s32, u8, s32);

#define LERP(a, b, t) ((a) + (t) * (f32)((b) - (a)))
#define FLERP(a, b, t) ((a) + (t) * ((b) - (a)))
u32 recordCreateScatter(s16 count, u8 alpha, s32 slot, s32 typeBits, u32 recordIndex, s16 **corners) {
    f32 *weights;
    s32 n;
    s32 index;
    u32 result;

    index = 0;
    n = count;
    if (n != 0) {
        weights = triangleBlendWeights[0];
        do {
            result = recordCreate(recordIndex, slot, typeBits,
                (s16)FLERP(LERP(corners[0][0], corners[1][0], weights[0]), corners[2][0], weights[1]),
                FLERP(LERP(corners[0][1], corners[1][1], weights[0]), corners[2][1], weights[1]),
                FLERP(LERP(corners[0][2], corners[1][2], weights[0]), corners[2][2], weights[1]),
                128, alpha, recordIndex);
            index++;
            weights += 2;
            recordIndex = result;
        } while (index != n);
    }
    return recordIndex;
}

typedef struct {
    Vec3f points[3];
} Game36680Triangle;

void func_15049350(Game36680Triangle);
extern u8 recordPlacementPatterns[];
extern u16 slotAlternateFrameParity;
extern f32 trianglePlaneNormalX, trianglePlaneNormalY, trianglePlaneNormalZ, trianglePlaneOffset;

u32 recordCreatePattern(s16 patternIndex, s32 alphaWord, s32 slot, s32 typeBits, u32 recordIndex, s16 **corners) {
    f32 centerX;
    f32 centerY;
    f32 centerZ;
    u32 index;
    f32 x;
    f32 y;
    f32 z;
    Game36680Triangle triangle;

    centerX = 0.0f;
    centerY = 0.0f;
    centerZ = 0.0f;
    for (index = 0; index < 3; index++) {
        triangle.points[index].x = corners[index][0];
        triangle.points[index].y = corners[index][1];
        triangle.points[index].z = corners[index][2];
        centerX += triangle.points[index].x / 3.0f;
        centerY += triangle.points[index].y / 3.0f;
        centerZ += triangle.points[index].z / 3.0f;
    }
    func_15049350(triangle);
    for (index = 1; index <= ((f32 **)recordPlacementPatterns)[patternIndex][0] * 2;) {
        x = ((f32 **)recordPlacementPatterns)[patternIndex][index++] + centerX;
        z = ((f32 **)recordPlacementPatterns)[patternIndex][index++] + centerZ;
        if (trianglePlaneNormalY != 0.0f) {
            y = (trianglePlaneOffset - trianglePlaneNormalX * x - trianglePlaneNormalZ * z) / trianglePlaneNormalY;
        } else {
            y = centerY;
        }
        recordIndex = recordCreate(recordIndex, slot, typeBits, (s16)(s32)x, (s32)y, (s32)z,
                            0x80, ((u8 *)&alphaWord)[3], (s32)slotAlternateFrameParity >> slot);
    }
    slotAlternateFrameParity ^= 1 << slot;
    return recordIndex;
}

u32 recordCreateWithSound(s16 arg0, u8 alpha, s32 slot, s32 typeBits, u32 recordIndex, s16 **corners) {
    u16 volume;
    s32 x;
    s32 y;
    s32 z;

    volume = arg0;
    x = (corners[0][0] + corners[1][0] + corners[2][0]) / 3;
    y = (corners[0][1] + corners[1][1] + corners[2][1]) / 3;
    z = (corners[0][2] + corners[1][2] + corners[2][2]) / 3;
    recordIndex = recordCreate(recordIndex, slot, typeBits, (s16)x, (s16)y, (s16)z, 0x80, alpha, recordIndex);
    if ((f32)(u16)arg0 > 62.5f) {
        volume = 62;
    }
    func_1000FA64(0x4D, (s16)x, (s16)y, (s16)z, 0x8000, volume, volume >> 3, 0, 0, 0, 0, 0);
    return recordIndex;
}
void func_1500B8F4(s16 count, u8 alpha, s32 slot, s32 typeBits, u32 recordIndex, s16 **corners) {
    f32 *weights;
    s32 n;
    s32 index;
    u32 result;

    index = 0;
    n = count;
    if (n != 0) {
        weights = triangleBlendWeights[0];
        do {
            result = recordCreate(recordIndex, slot, typeBits,
                (s16)FLERP(LERP(corners[0][0], corners[1][0], weights[0]), corners[2][0], weights[1]),
                FLERP(LERP(corners[0][1], corners[1][1], weights[0]), corners[2][1], weights[1]),
                FLERP(LERP(corners[0][2], corners[1][2], weights[0]), corners[2][2], weights[1]),
                0, alpha, recordIndex);
            index++;
            weights += 2;
            recordIndex = result;
        } while (index != n);
    }
    slotFrameCount[slot] = 0x57;
}
void func_1500BAB8(s16 count, u8 alpha, s32 slot, s32 typeBits, u32 recordIndex, s16 **corners) {
    f32 *weights;
    s32 n;
    s32 index;
    u32 result;

    index = 0;
    n = count;
    if (n != 0) {
        weights = triangleBlendWeights[0];
        do {
            result = recordCreate(recordIndex, slot, typeBits,
                (s16)FLERP(LERP(corners[0][0], corners[1][0], weights[0]), corners[2][0], weights[1]),
                FLERP(LERP(corners[0][1], corners[1][1], weights[0]), corners[2][1], weights[1]),
                FLERP(LERP(corners[0][2], corners[1][2], weights[0]), corners[2][2], weights[1]),
                0, alpha, recordIndex);
            index++;
            weights += 2;
            recordIndex = result;
        } while (index != n);
    }
    slotFrameCount[slot] = 8;
}

void func_1500BC7C(s16 count, u8 alpha, s32 slot, s32 typeBits, u32 recordIndex, s16 **corners) {
    f32 *weights;
    s32 n;
    s32 index;
    u32 result;

    index = 0;
    n = count;
    if (n != 0) {
        weights = triangleBlendWeights[0];
        do {
            result = recordCreate(recordIndex, slot, typeBits,
                (s16)FLERP(LERP(corners[0][0], corners[1][0], weights[0]), corners[2][0], weights[1]),
                FLERP(LERP(corners[0][1], corners[1][1], weights[0]), corners[2][1], weights[1]),
                FLERP(LERP(corners[0][2], corners[1][2], weights[0]), corners[2][2], weights[1]),
                0, alpha, recordIndex);
            index++;
            weights += 2;
            recordIndex = result;
        } while (index != n);
    }
    slotFrameCount[slot] = 0x21;
}
extern s32 billboardQuadLimit;
extern s32 billboardVertexBuffers[];

void billboardBuffersReset(s32 unused) {
    billboardVertexBuffers[0] = 0;
    billboardVertexBuffers[1] = 0;
    billboardQuadLimit = 0x6E;
}
/* Call context: billboardBuffersReset: unique active project prototype */
extern s8 billboardQueueCount;
extern s8 billboardAnimationTimer;
extern s32 recordCount;

void recordStateReset(void) {
    billboardAnimationTimer = 0;
    billboardQueueCount = 0;
    slotPingPongMask = slotAlternateFrameMask = slotRandomReverseMask = 0;
    recordCount = 0;
    billboardBuffersReset(0);
}
typedef struct {
    s32 (*create)(s32, s32, s32, s32, s32, s16 **);
    u8 pad04[8];
} Game36680Creator;

typedef struct {
    s16 creator;
    s16 count;
} Game36680CreationChoice;

void recordSlotSetup(s32, s32, s32);
void collisionSelectSet(s32);
void recordTableSort(s32, s32);
extern u8 extendedMemoryActive;
extern s32 recordSortAxis;
extern Game36680Creator recordCreators[];
extern Game36680CreationChoice recordCreationChoices[][8];
extern s16 **collisionTriangles;
extern s32 lastSlotTriangleCount;
extern u32 *triangleAttributes;
extern u8 slotPhaseReverseBits[];
extern s16 recordFramePhases[];

void recordTableBuild(void) {
    s32 i;
    s32 resource;
    s32 variant;
    u32 packed;
    Game36680ResourceChoice *choice;
    s16 *phase;
    u8 *frames;

    recordStateReset();
    if (levelSettings->count != 0 && (currentLevel != 6 || extendedMemoryActive != 0) && currentLevel != 0x1D) {
        i = 0;
        choice = (Game36680ResourceChoice *)recordSlotResources;
        for (; i < 15; i++) {
            recordSlotSetup(i, choice->id, choice->flags);
            choice++;
        }
        recordTable = func_10003C40(levelSettings->count * 14, 1, 2, 0);
        collisionSelectSet(0);
        if (triangleAttributes != 0) {
            for (i = 0; i < lastSlotTriangleCount; i++) {
                packed = triangleAttributes[i];
                if (packed & 0xF0000) {
                    resource = ((packed >> 16) & 15) - 1;
                    variant = (packed >> 20) & 7;
                    recordCount = recordCreators[recordCreationChoices[slotCreationChoiceSet[resource]][variant].creator].create(
                        recordCreationChoices[slotCreationChoiceSet[resource]][variant].count, (u8)variant, resource, ((packed >> 5) & 3) ^ 3,
                        recordCount, (s16 **)(i * 12 + (u8 *)collisionTriangles));
                    slotRecordCount[resource]++;
                }
            }
        }
        for (i = 0; i < recordCount; i++) {
            recordTable[i].padB = 0;
        }
        recordSortAxis = 0;
        recordTableSort(0, recordCount - 1);
        for (i = 0, phase = recordFramePhases; i != 60; i++, phase++) {
            resource = i >> 2;
            frames = &slotFrameCount[resource];
            if (*frames != 0) {
                *phase = (func_151EF610() % *frames) << 8;
            } else {
                *phase = 0;
            }
            slotPhaseReverseBits[resource] = func_151EF610();
        }
    }
}
