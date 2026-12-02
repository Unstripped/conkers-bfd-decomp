#include "types.h"
#include "game_functions.h"
/* Keep the initial shared headers visible to declaration discovery.
 * The encoding check below rejects an incompatible earlier GBI include. */
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include "PR/mbi.h"
#include "game_render_view.h"

enum EffectPrimColorMode {
    EFFECT_PRIM_CLEAR = 0,
    EFFECT_PRIM_ALPHA_ONLY = 1,
    EFFECT_PRIM_ALT_COLOR = 2,
    EFFECT_PRIM_LIT_COLOR = 3
};

enum EffectEnvColorMode {
    EFFECT_ENV_CLEAR = 0,
    EFFECT_ENV_GREY = 1,
    EFFECT_ENV_GREY_SCALED_ALPHA = 4,
    EFFECT_ENV_COLOR_ALT_ALPHA = 6,
    EFFECT_ENV_BLACK_COLOR_ALPHA = 8,
    EFFECT_ENV_GREY_ALT_ALPHA = 9,
    EFFECT_ENV_ALT_COLOR = 10,
    EFFECT_ENV_ALT_RGB_COLOR_ALPHA = 11,
    EFFECT_ENV_COLOR_CLEAR_ALPHA = 13
};

/*
 * Reviewed source unit: src/game/game_16EE20.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_state_callback_helper_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_15141A7C
 * - actorGetFacingBasis
 * - func_15145AD8
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

#if !defined(G_GEOMETRYMODE) || G_GEOMETRYMODE != 0xD9
/* IDO treats #error and negative array bounds as warnings. */
struct ConkerRequiresRetailGbi { int geometry_command_must_be_0xd9 : -1; };
#endif

/* Reviewed bank-01 model records; descriptive labels, not original symbols.
 * See config/model-semantic-names.json.
 */
enum {
    MODEL_CONKER = 0,
    MODEL_CONKER_VARIANT_1 = 1,
    MODEL_CONKER_VARIANT_2 = 2,
    MODEL_CONKER_VARIANT_3 = 3,
    MODEL_CONKER_VARIANT_4 = 4,
    MODEL_ROCKMAN = 16,
    MODEL_BUGGER_LUGS = 33,
    MODEL_BIG_BIG_GUY = 43,
    MODEL_DINO_BABY = 54,
    MODEL_HAYBOT_HAY_COVERED = 69,
    MODEL_HAYBOT = 75,
    MODEL_FANGY = 83,
    MODEL_BUGA_THE_KNUT = 84,
    MODEL_SHC_SOLDIER = 88,
    MODEL_COW = 121,
    MODEL_THE_EXPERIMENT = 123,
    MODEL_ROCKWOMAN = 145,
    MODEL_CONKER_BLACK_OUTFIT = 150,
    MODEL_RED_DINOSAUR = 165
};

void effectDetachFromOwner(void **object) {
    actorRemoveEffectsByObject(object, object[0xB]);
}
void func_15141990(void **object) {
    effectDetachFromOwner(object);
}
void func_151419B0(void **object) {
    effectDetachFromOwner(object);
}

extern f32 D_800A56A4;
extern s32  maxPlayerIndex;
extern f32 D_800A56C4;
extern f32 D_800A56C8;
void effectActorLinkMessage(void *entity, u8 *pair, u8 event) {
    u8 *link;
    s32 first;

    link = (u8 *)entity + 0x28;
    if (event == 0) {
        first = *(s32 *)pair;
        if ((first == *(s32 *)(link + 4)) || (link[8] == pair[4])) {
            effectNodeDestroy(entity);
        }
    } else if (event == 0x2D) {
        if (*(s32 *)pair == *(s32 *)(link + 4)) {
            *(s32 *)(link + 4) = *(s32 *)(pair + 4);
            link[8] = pair[9];
        } else if (*(s32 *)(pair + 4) == *(s32 *)(link + 4)) {
            *(s32 *)(link + 4) = *(s32 *)pair;
            link[8] = pair[8];
        }
    }
}
s32 func_1510F8CC(s32);
s32 actorEffectSelectorIndex(void *);
s32 func_15141CC0(u32);
void actorStartTimedEffect(void *, s32);
s32 effectListFindByKind(void *, s16, void **);
extern u8 multiplayerActive;
extern s32 D_8008A084[];
extern s32 D_8008A0B4[];

#if 0 /* CONKER_DEFERRED_CANDIDATE func_15141A7C CURRENT (3828) */
void func_15141A7C(void *arg0, s32 arg1) {
    void *current;
    u8 *actor = arg0;
    s32 index;
    s32 result;
    s32 *entry;
    u8 *object;
    void *next;

    if (multiplayerActive != 0) {
        return;
    }
    index = actorEffectSelectorIndex(arg0);
    if (D_8008A084[index] != 0) {
        result = ((s32 (*)(s32, void *))D_8008A084[index])(
            func_15141CC0(func_1510F8CC(*(s32 *)(actor + 0x184))), arg0);
        if (result != -1) {
            entry = &D_8008A0B4[result * 2];
            if (entry[0] != 0) {
                if (entry[1] > 0) {
                    actorStartTimedEffect(arg0, result);
                } else {
                    ((void (*)(void *, s32, s32, s32))entry[0])(
                        arg0, arg1, 0, result);
                }
            }
        }
    }
    current = *(void **)(actor + 0x2F4);
    if (effectListFindByKind(current, 0x1A, &current) != 0) {
        do {
            object = *(u8 **)((u8 *)current + 0x10);
            entry = &D_8008A0B4[*(s32 *)(object + 0x28) * 2];
            if (entry[0] != 0) {
                ((void (*)(void *, s32, s16))entry[0])(
                    arg0, arg1, *(s16 *)(object + 0xE));
            }
            next = *(void **)((u8 *)current + 0x14);
            current = next;
        } while (effectListFindByKind(next, 0x1A, &current) != 0);
    }
}
#endif /* CONKER_DEFERRED_CANDIDATE func_15141A7C */
#pragma GLOBAL_ASM("asm/nonmatchings/game_16EE20/func_15141A7C.s")
/*
 * Descriptive role: actor_get_effect_selector_callback_index.
 * Actor model byte +0x04 selects one of 12 callbacks in D_8008A084;
 * default 11 is the null slot. A selected callback returns a separate
 * D_8008A0B4 effect-handler index, or -1 when no handler is selected.
 */
s32 actorEffectSelectorIndex(void *actor) {
    switch (*(u8 *)((u8 *)actor + 4)) {
    case MODEL_COW:
        return 0xA;
    case MODEL_BUGGER_LUGS:
        return 9;
    case MODEL_THE_EXPERIMENT:
        return 8;
    case MODEL_CONKER:
    case MODEL_CONKER_VARIANT_1:
    case MODEL_CONKER_VARIANT_2:
    case MODEL_CONKER_VARIANT_3:
    case MODEL_CONKER_VARIANT_4:
    case MODEL_CONKER_BLACK_OUTFIT:
        return 0;
    case MODEL_ROCKMAN:
    case MODEL_ROCKWOMAN:
        return 1;
    case MODEL_BIG_BIG_GUY:
        return 2;
    case MODEL_BUGA_THE_KNUT:
        return 5;
    case MODEL_DINO_BABY:
    case MODEL_FANGY:
    case MODEL_RED_DINOSAUR:
        return 6;
    case MODEL_SHC_SOLDIER:
        return 7;
    case MODEL_HAYBOT_HAY_COVERED:
        return 3;
    case MODEL_HAYBOT:
        return 4;
    default:
        return 0xB;
    }
}
extern s32 currentLevel;

s32 func_15141CC0(u32 kind) {
    if (currentLevel == 0x2F) {
        return 6;
    }
    if (currentLevel == 0x42) {
        return 7;
    }
    if (currentLevel == 0x27) {
        return 8;
    }
    if (currentLevel == 0x19) {
        return 5;
    }
    switch (kind) {
    case 10:
        return 0;
    case 7:
        return 2;
    case 11:
        return 1;
    case 15:
        return 3;
    case 2:
    case 8:
    case 12:
        if (currentLevel == 2) {
            return 7;
        }
        return 4;
    case 5:
        if (currentLevel == 0x14) {
            return 5;
        }
        return 9;
    case 0:
        return 9;
    default:
        return 9;
    }
}
extern s32 D_8008A084[];
extern s32 D_8008A0B4[];

/*
 * Descriptive role: actor_request_timed_effect_handler.
 * Checks the separate 12-callback and 20-handler index domains, their null
 * slots and the global gate; requests a handler only for a positive duration.
 * actorAddress retains the existing integer ABI.
 */
void actorRequestTimedEffectHandler(s32 actorAddress, s32 selectorCallbackIndex, s32 effectHandlerIndex) {
    s32 *handlerRecord;

    if ((selectorCallbackIndex < 0xC) && (selectorCallbackIndex >= 0) && (effectHandlerIndex < 0x14) && (effectHandlerIndex >= 0) &&
        (multiplayerActive == 0) && (D_8008A084[selectorCallbackIndex] != 0) && (effectHandlerIndex != -1)) {
        handlerRecord = (s32 *)((u8 *)D_8008A0B4 + effectHandlerIndex * 8);
        if ((handlerRecord[0] != 0) && (handlerRecord[1] > 0)) {
            actorStartTimedEffect((void *)actorAddress, effectHandlerIndex);
        }
    }
}
void *func_10022EC0(void *, const void *, u32);

void actorStartTimedEffect(void *actor, s32 handlerIndex) {
    void *found;
    void *current;

    current = *(void **)((u8 *)actor + 0x2F4);
    found = 0;
    if (effectListFindByKind(current, 0x1A, &current) != 0) {
        do {
            u8 *obj;
            s32 *entry;

            obj = *(u8 **)((u8 *)current + 0x10);
            if (handlerIndex == *(s32 *)(obj + 0x28)) {
                entry = (s32 *)((u8 *)D_8008A0B4 + handlerIndex * 8);
                found = current;
                *(s16 *)(obj + 0xE) = entry[1];
            }
            current = *(void **)((u8 *)current + 0x14);
        } while (effectListFindByKind(current, 0x1A, &current) != 0);
    }
    if (found == 0) {
        u8 *created;
        struct {
            s32 id;
            void *owner;
            u8 flag;
        } packet;

        packet.id = handlerIndex;
        packet.owner = actor;
        packet.flag = *(u8 *)((u8 *)actor + 0x3B);
        created = effectTimedCreate((s16)*(s32 *)((u8 *)D_8008A0B4 + handlerIndex * 8 + 4), -1, -1, -1,
                               1, 0x32, 0xC, 0xFF, 1);
        if (created != 0) {
            func_10022EC0(created + 0x28, &packet, 0xC);
            actorAddEffect((s32)created, (s32)actor, 0x1A);
        }
    }
}
typedef struct Game141F78Packet {
    s32 code;
    s16 value;
    u8 kind;
    u8 zero7;
    s32 zero8;
    s32 zeroC;
    u8 color[6];
    u8 zero16;
    u8 seven;
    s32 type;
    s32 owner;
    u8 ff;
    u8 pad21;
    s16 size;
    s16 count;
} Game141F78Packet;

void *func_1513C650(s32, u8, u8, s32, f32, f32, f32, f32, f32,
                     u8, u8, s32, s32, s32, u8, s32);
f32 randomUnitFloat();

void func_15141F78(u8 effectKind, void *hit, f32 sizeScale, u8 angle,
                   void *position, u8 surfaceType) {
    Game141F78Packet packet;
    f32 scale;

    packet.kind = effectKind;
    packet.zero7 = 0;
    packet.code = 0x6F701;
    packet.value = (randomU32() % 61U) + 0x64;
    packet.zero8 = 0;
    packet.zeroC = 0;
    packet.color[0] = (randomU32() & 0x7F) + 0x80;
    packet.color[1] = 0xFF;
    packet.color[2] = 0xFF;
    packet.color[3] = 0xFF;
    packet.color[4] = 0xFF;
    packet.color[5] = 0xFF;
    packet.type = 0x3B0002;
    packet.zero16 = 0;
    packet.seven = 7;
    packet.ff = 0xFF;
    packet.owner = *(s32 *)((u8 *)hit + 0x18);
    packet.size = 0x28;
    packet.count = 6;
    scale = ((randomUnitFloat() * 5.0f) + 10.0f) * sizeScale;
    func_1513C650((s32)&packet, 0, 0, (s32)((u8 *)hit + 4),
                   *(f32 *)position, *(f32 *)hit, *(f32 *)((u8 *)position + 8),
                   scale, scale, angle, surfaceType == 2 ? 1 : 0, 3, 1, 0, 0xFF, 1);
}
extern s32 D_800A5200[];
extern u8 actors[];
s32 func_150A2AEC(s32, s32, s32 *, s32);

s32 func_151420F8(s32 actorAddress) {
    typedef struct { s32 words[6]; } Copy6;
    Copy6 pattern;

    pattern = *(Copy6 *)D_800A5200;
    if (func_150A2AEC((actorAddress - (s32)actors) / 0x32C, 6, pattern.words, actorAddress) == -1) {
        return 0;
    }
    return 1;
}
void particleBurstEmit(s16 *, void *, s32, s32, s32);
extern f32 D_800A5470;
extern f32 D_800A5474;

typedef struct Game16EE20EffectPacket {
    s16 field00;
    s16 field02;
    s16 field04;
    s16 field06;
    Vec3i position;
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
    s16 field34;
    s16 field36;
    s16 field38;
    s16 field3A;
    u8 field3C;
    u8 pad3D[3];
    f32 field40;
    s16 field44;
    s16 field46;
    s32 field48;
} Game16EE20EffectPacket;

void impactBurstEmit(u8 effectKind, void *position, s32 hitParam, f32 scaleA, f32 scaleB) {
    Game16EE20EffectPacket packet;

    packet.position = *(Vec3i *)position;
    packet.field14 = 2.5f * scaleA;
    packet.field18 = 2 * scaleA;
    packet.field1C = D_800A5470;
    packet.field20 = D_800A5474;
    packet.field2C = 3;
    packet.field2E = 3;
    packet.field02 = 0xFF;
    packet.field04 = -0x19;
    packet.field06 = 0xA;
    packet.field30 = 3;
    packet.field24 = 3.0f * scaleB;
    packet.field28 = 3.5f * scaleB;
    packet.field00 = 0;
    packet.field32 = 1;
    packet.field34 = 9;
    packet.field36 = 0xF;
    packet.field38 = 0xB4;
    packet.field3A = 0x4B;
    packet.field44 = 0xC;
    packet.field46 = 0x15;
    packet.field40 = 0.0f;
    packet.field48 = hitParam;
    packet.field3C = effectKind;
    particleBurstEmit(&packet.field00, &packet.position, 0, 0xFF, 1);
}
s32 tunableParamMidpoint(s32 unused0, void *unused1, s32 low, s32 high, void *unused4, s32 unused5) {
    return (high + low) >> 1;
}
s32 tunableParamInt(s32 unused0, void *unused1, s32 unused2, s32 unused3, s32 result, void *unused5, s32 unused6) {
    return result;
}
s32 func_151422F8(s32 unused0, s32 unused1, s32 unused2, s32 unused3, s32 result) {
    return result;
}
extern u8 matricesAreFixedPoint;

void matrixGetTranslation(void *matrices, s32 index, f32 *out) {
    u8 *matrix;

    matrix = ((u8 *)matrices) + (index << 6);
    if (matricesAreFixedPoint != 0) {
        {
            f32 scale = 0.000015258789f;
            out[0] = (((f32)((*((s16 *)(matrix + 0x18))) << 0x10)) + ((f32)(*((s16 *)(matrix + 0x38))))) * scale;
            out[1] = (((f32)((*((s16 *)(matrix + 0x1A))) << 0x10)) + ((f32)(*((s16 *)(matrix + 0x3A))))) * scale;
            out[2] = (((f32)((*((s16 *)(matrix + 0x1C))) << 0x10)) + ((f32)(*((s16 *)(matrix + 0x3C))))) * scale;
        }
        return;
    }
    out[0] = *((f32 *)(matrix + 0x30));
    out[1] = *((f32 *)(matrix + 0x34));
    out[2] = *((f32 *)(matrix + 0x38));
}
extern f32 D_8009A220[];

f32 byteAngleSin(u8 angle) {
    u8 quadrant;
    s32 index;

    if (angle & 0x40) {
        index = 0x40 - (angle & 0x3F);
    } else {
        index = angle & 0x3F;
    }
    quadrant = angle & 0xC0;
    if ((quadrant == 0) || (quadrant == 0xC0)) {
        return D_8009A220[index];
    }
    return -D_8009A220[index];
}
/* Call context: findActorByUniqueId: unique active project prototype */
void * findActorByUniqueId(u8);

void *func_15142444(u8 playerId, void *actor) {
    void *target;

    if (playerId == 0xFF) {
        if (*(s32 *)((u8 *)actor + 0x1D4) != 0) {
            return actor;
        }
        return 0;
    }
    if ((actor != 0) && (*(s32 *)((u8 *)actor) != 0) && (playerId == *(u8 *)((u8 *)actor + 0x3B))) {
        if (*(s32 *)((u8 *)actor + 0x1D4) != 0) {
            return actor;
        }
        return 0;
    }
    target = findActorByUniqueId(playerId);
    if ((target != 0) && (*(s32 *)((u8 *)target + 0x1D4) != 0)) {
        return target;
    }
    return 0;
}
/* Call context: func_150A7790: unique active project prototype */
void func_150A7790(void *, s32);
void func_150A8050(void *, f32, f32, f32);

void matrixBuildFixedScaledRotationAxes(void *dest, f32 horizScale, f32 vertScale, f32 rotX, f32 rotY, f32 rotZ, f32 axisScaleX, f32 axisScaleY, f32 axisScaleZ, f32 posX, f32 posY, f32 posZ) {
    f32 mtx[4][4];

    func_150A8050(mtx, rotX, rotY, rotZ);
    mtx[3][0] = posX;
    mtx[3][1] = posY;
    mtx[3][2] = posZ;
    mtx[0][0] *= axisScaleX * horizScale;
    mtx[0][1] *= axisScaleY * horizScale;
    mtx[0][2] *= axisScaleZ * horizScale;
    mtx[1][0] *= axisScaleX * vertScale;
    mtx[1][1] *= axisScaleY * vertScale;
    mtx[1][2] *= axisScaleZ * vertScale;
    mtx[2][0] *= axisScaleX * horizScale;
    mtx[2][1] *= axisScaleY * horizScale;
    mtx[2][2] *= axisScaleZ * horizScale;
    func_150A7790(mtx, (s32)dest);
}
/* Call context: func_150A7790: unique active declaration in the allowed source */
f32 sqrtf(f32);

#pragma intrinsic(sqrtf)
void matrixBuildFixedLookAt(s32 dest, f32 horizScale, f32 vertScale, f32 scaleX, f32 scaleY, f32 scaleZ, f32 eyeX, f32 eyeY, f32 eyeZ, f32 targetX, f32 targetY, f32 targetZ) {
    f32 mtx[4][4];
    f32 inv;
    f32 fx;
    f32 fy;
    f32 fz;
    f32 rx;
    f32 rz;
    f32 ux;
    f32 uy;
    f32 uz;

    fx = targetX - eyeX;
    fy = targetY - eyeY;
    fz = targetZ - eyeZ;
    inv = 1.0f / sqrtf((fx * fx) + (fy * fy) + (fz * fz));
    fx *= inv;
    fy *= inv;
    fz *= inv;
    rx = fz;
    rz = -fx;
    inv = 1.0f / sqrtf((rx * rx) + (rz * rz));
    rx *= inv;
    rz *= inv;
    ux = fy * rz;
    uy = (fz * rx) - (fx * rz);
    uz = -fy * rx;
    inv = 1.0f / sqrtf((ux * ux) + (uy * uy) + (uz * uz));
    mtx[0][0] = rx * scaleX * horizScale;
    mtx[1][0] = ux * inv * scaleX * vertScale;
    mtx[2][0] = fx * scaleX * horizScale;
    mtx[3][0] = eyeX;
    mtx[0][1] = 0.0f;
    mtx[1][1] = uy * inv * scaleY * vertScale;
    mtx[2][1] = fy * scaleY * horizScale;
    mtx[3][1] = eyeY;
    mtx[0][2] = rz * scaleZ * horizScale;
    mtx[1][2] = uz * inv * scaleZ * vertScale;
    mtx[2][2] = fz * scaleZ * horizScale;
    mtx[3][2] = eyeZ;
    mtx[0][3] = 0.0f;
    mtx[1][3] = 0.0f;
    mtx[2][3] = 0.0f;
    mtx[3][3] = 1.0f;
    func_150A7790(mtx, dest);
}
/* Call context: func_150A7790: unique active project prototype */
void func_150A7790(void *, s32);
void func_150A8050(void *, f32, f32, f32);

void matrixBuildFixedScaledRotation(s32 dest, f32 horizScale, f32 vertScale, f32 rotX, f32 rotY, f32 rotZ, f32 posX, f32 posY, f32 posZ) {
    f32 transform[4][4];

    func_150A8050(transform, rotX, rotY, rotZ);
    transform[3][0] = posX;
    transform[3][1] = posY;
    transform[3][2] = posZ;
    transform[0][0] *= horizScale;
    transform[0][1] *= horizScale;
    transform[0][2] *= horizScale;
    transform[1][0] *= vertScale;
    transform[1][1] *= vertScale;
    transform[1][2] *= vertScale;
    transform[2][0] *= horizScale;
    transform[2][1] *= horizScale;
    transform[2][2] *= horizScale;
    func_150A7790(transform, dest);
}
/* Call context: func_150A8050: unique active project prototype */
void func_150A8050(void *, f32, f32, f32);

void matrixBuildScaledRotation(void *matrix, f32 horizScale, f32 vertScale, f32 rotX, f32 rotY, f32 rotZ, f32 posX, f32 posY, f32 posZ) {
    f32 *elements = matrix;

    func_150A8050(matrix, rotX, rotY, rotZ);
    elements[12] = posX;
    elements[13] = posY;
    elements[14] = posZ;
    elements[0] *= horizScale;
    elements[1] *= horizScale;
    elements[2] *= horizScale;
    elements[4] *= vertScale;
    elements[5] *= vertScale;
    elements[6] *= vertScale;
    elements[8] *= horizScale;
    elements[9] *= horizScale;
    elements[10] *= horizScale;
}
extern u8 D_8008A160[];

void effectPaletteRandomColor(u8 palette, u8 *outRed, u8 *outGreen, u8 *outBlue) {
    u8 *entry;

    entry = ((randomU32() & 3) * 3) + (palette * 0xC) + D_8008A160;
    *outRed = entry[0];
    *outGreen = entry[1];
    *outBlue = entry[2];
}
s32 func_15142A5C(void *actor) {
    s16 *state = *(s16 **)((u8 *)actor + 0x2D0);

    if (state[0x1E] > 0) {
        return 1;
    }
    return 0;
}
extern f32 D_800A5624;

f32 cubicWeightFirstPoint(f32 t) {
    return (1.0f - t) * (t - 2.0f) * t * D_800A5624;
}
f32 cubicWeightSecondPoint(f32 t) {
    return (t + 1.0f) * (t - 1.0f) * (t - 2.0f) * 0.5f;
}
f32 cubicWeightThirdPoint(f32 t) {
    return (2.0f - t) * (t + 1.0f) * t * 0.5f;
}
extern f32 D_800A5628;

f32 cubicWeightFourthPoint(f32 t) {
    return (t + 1.0f) * (t - 1.0f) * t * D_800A5628;
}
extern s32 effectCachedGeometrySet;
extern s32 effectCachedGeometryClear;

Gfx *effectGfxSetGeometryMode(Gfx *gdl, s32 setBits, s32 clearBits) {
    if ((~effectCachedGeometryClear) & clearBits) {
        gSPClearGeometryMode(gdl++, clearBits);
        effectCachedGeometryClear |= clearBits;
    }
    if ((~effectCachedGeometrySet) & setBits) {
        gSPSetGeometryMode(gdl++, setBits);
        effectCachedGeometrySet |= setBits;
    }
    return gdl;
}
extern s16 effectCachedEnvRed;
extern s16 effectCachedEnvGreen;
extern s16 effectCachedEnvBlue;
extern s16 effectCachedEnvAlpha;

Gfx *effectGfxSetEnvColor(Gfx *gdl, s32 red, s32 green, s32 blue, s32 alpha, u8 *syncFlag) {
    if ((red != effectCachedEnvRed) || (green != effectCachedEnvGreen) || (blue != effectCachedEnvBlue) || (alpha != effectCachedEnvAlpha)) {
        if (*syncFlag == 1) {
            gDPPipeSync(gdl++);
            *syncFlag = 0;
        }
        gDPSetEnvColor(gdl++, red, green, blue, alpha);
        effectCachedEnvRed = red;
        effectCachedEnvGreen = green;
        effectCachedEnvBlue = blue;
        effectCachedEnvAlpha = alpha;
    }
    return gdl;
}
extern s16 effectCachedPrimRed;
extern s16 effectCachedPrimGreen;
extern s16 effectCachedPrimBlue;
extern s16 effectCachedPrimAlpha;
extern s16 effectCachedPrimMinLevel;
extern s16 effectCachedPrimLodFrac;

Gfx *effectGfxSetPrimColor(Gfx *gdl, s32 minLevel, s32 lodFrac, s32 red, s32 green, s32 blue, s32 alpha, u8 *syncFlag) {
    if ((minLevel != effectCachedPrimMinLevel) || (lodFrac != effectCachedPrimLodFrac) || (red != effectCachedPrimRed) || (green != effectCachedPrimGreen) || (blue != effectCachedPrimBlue) || (alpha != effectCachedPrimAlpha)) {
        if (*syncFlag == 1) {
            gDPPipeSync(gdl++);
            *syncFlag = 0;
        }
        gDPSetPrimColor(gdl++, minLevel, lodFrac, red, green, blue, alpha);
        effectCachedPrimMinLevel = minLevel;
        effectCachedPrimLodFrac = lodFrac;
        effectCachedPrimRed = red;
        effectCachedPrimGreen = green;
        effectCachedPrimBlue = blue;
        effectCachedPrimAlpha = alpha;
    }
    return gdl;
}
s32 spriteLoadTextureRegion();
s32 effectGfxResolveTexture(s32, s32, s32, u8);               /* extern */
extern s32 effectCachedTexture;
extern s32 effectCachedTextureClamp;
extern s32 effectCachedTextureOriginS;
extern s32 effectCachedTextureOriginT;
extern s32 effectCachedTextureSprite;

s32 effectGfxSetTexture(s32 dlist, s32 source, s32 packedIndex, s32 paramA, s32 paramB, s32 paramC, s32 index, u8 mode, s32 paramD, u8 *syncFlag, s32 flags) {
    s32 resolved;
    s32 newDlist;

    resolved = effectGfxResolveTexture(source, index, packedIndex >> 0x10, mode);
    if ((resolved != effectCachedTexture) || (paramA != effectCachedTextureClamp) || (paramB != effectCachedTextureOriginS) || (paramC != effectCachedTextureOriginT) || (paramD != effectCachedTextureSprite)) {
        if (*syncFlag == 1) {
            *syncFlag = 0;
        }
        if ((currentLevel == 0x18) || (currentLevel == 0x13) || (currentLevel == 6) || (currentLevel == 0x3B) || (currentLevel == 2) || (multiplayerActive != 0)) {
            flags = 3;
        }
        newDlist = spriteLoadTextureRegion(dlist, source, packedIndex >> 8, paramD, 0, 0, 0, paramA, paramB, paramC, flags);
        effectCachedTexture = resolved;
        effectCachedTextureClamp = paramA;
        effectCachedTextureOriginS = paramB;
        effectCachedTextureOriginT = paramC;
        dlist = newDlist;
        effectCachedTextureSprite = effectCachedTextureSprite; // ORIG: target loads then stores effectCachedTextureSprite onto itself (lw at 0x162c, sw at 0x1634)
    }
    return dlist;
}
extern s32 effectCachedOtherModeHi;
extern s32 effectCachedOtherModeLo;

Gfx *effectGfxSetOtherMode(Gfx *gdl, s32 modeHi, s32 modeLo, u8 *syncFlag) {
    if ((modeHi != effectCachedOtherModeHi) || (modeLo != effectCachedOtherModeLo)) {
        if (*syncFlag == 1) {
            gDPPipeSync(gdl++);
            *syncFlag = 0;
        }
        gDPSetOtherMode(gdl++, modeHi | 0xF, modeLo);
        effectCachedOtherModeHi = modeHi;
        effectCachedOtherModeLo = modeLo;
    }
    return gdl;
}
s16 effectGfxCombineKey(u8 value, s32 unused) {
    return (s16) (0x7FFF - value);
}
extern s32 jetRibbonTexture;
extern s32 D_80091514;
extern s32 D_80091564[];
typedef struct {
    s32 *field0;
    s32 *field4;
    s32 *field8;
} Game16EE20PointerGroup;
extern Game16EE20PointerGroup effectTextureDescriptors[];

s32 effectGfxResolveTexture(s32 source, s32 index, s32 subIndex, u8 mode) {
    s32 value;
    u32 address;

    switch (mode) {
    case 4:
        value = jetRibbonTexture;
        break;
    case 3:
        value = D_80091514;
        break;
    case 1:
        value = 0;
        break;
    case 2:
        value = D_80091564[index];
        break;
    case 5:
        value = index;
        break;
    case 6:
        address = *(u32 *)source;
        index = *(s32 *)source; // FAKE: parameter reused for a second read of the pointer word (move a1,v0 at 0x1780)
        if (address >= 0x10000000U) {
            value = ((s32 *)address)[subIndex];
        } else {
            value = index;
        }
        break;
    default:
        value = effectTextureDescriptors[index].field0[subIndex];
        break;
    }
    return value;
}
void matrixTransformPoint(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void func_151EFEB8(void *, s32);
extern s32 matrixOffsetTraceStep;
extern s32 matrixOffsetTraceMatrix;
extern f32 matrixOffsetTraceX;
extern f32 matrixOffsetTraceY;
extern f32 matrixOffsetTraceZ;

void matrixTransformOffset(f32 *offset, f32 *result, s32 matrix) {
    matrixOffsetTraceStep = 1;
    if (offset != 0 && (offset[0] != 0.0f || offset[1] != 0.0f || offset[2] != 0.0f)) {
        matrixOffsetTraceStep = 2;
        matrixOffsetTraceX = offset[0];
        matrixOffsetTraceY = offset[1];
        matrixOffsetTraceZ = offset[2];
        if (matricesAreFixedPoint != 0) {
            u8 transform[0x40];

            matrixOffsetTraceStep = 3;
            matrixOffsetTraceMatrix = matrix;
            func_151EFEB8(transform, matrix);
            matrixTransformPoint(transform, offset[0], offset[1], offset[2],
                          &result[0], &result[1], &result[2]);
            matrixOffsetTraceStep = 4;
        } else {
            matrixOffsetTraceStep = 5;
            matrixOffsetTraceMatrix = matrix;
            matrixTransformPoint((void *)matrix, offset[0], offset[1], offset[2],
                          &result[0], &result[1], &result[2]);
            matrixOffsetTraceStep = 6;
        }
    } else {
        matrixOffsetTraceStep = 7;
        matrixGetTranslation(matrix, 0, result);
        matrixOffsetTraceStep = 8;
    }
    matrixOffsetTraceStep = 0;
}
typedef struct Game16EE20Region {
    s16 x;
    s16 y;
    s16 z;
    s16 radiusX;
    s16 height;
    s16 radiusZ;
    u8 padC[4];
    f32 rotation;
    u8 pad14;
    u8 flags;
    u8 pad16[0xE];
    f32 cosineX;
    f32 sineX;
    f32 sineZ;
    f32 cosineZ;
} Game16EE20Region;

extern f32 D_800A5644;

void scenePointVolumeRandomColumn(Game16EE20Region *emitter, f32 *outX, f32 *outZ, f32 *outTop, f32 *outBottom) {
    switch (emitter->flags & 3) {
    default:
        *outX = emitter->x;
        *outZ = emitter->z;
        *outTop = emitter->y + emitter->height;
        *outBottom = emitter->y - emitter->height;
        return;
    case 2:
        {
            u8 angle;
            f32 cosine;
            f32 sine;
            f32 offsetX;
            f32 offsetZ;

            angle = emitter->rotation * D_800A5644;
            cosine = byteAngleSin(angle - 0x40);
            sine = byteAngleSin(angle);
            offsetX = randomUnitFloat() * (2.0f * emitter->radiusX) + -emitter->radiusX;
            offsetZ = randomUnitFloat() * (2.0f * emitter->radiusZ) + -emitter->radiusZ;
            *outX = emitter->x + (offsetX * sine + offsetZ * cosine);
            *outZ = emitter->z + (offsetZ * sine - offsetX * cosine);
            *outTop = emitter->y + emitter->height;
            *outBottom = emitter->y;
        }
        return;
    case 0:
        {
            u8 angle;
            f32 cosine;
            f32 sine;
            f32 radius;

            angle = randomU32() & 0xFF;
            cosine = byteAngleSin(angle - 0x40);
            sine = byteAngleSin(angle);
            radius = randomUnitFloat() * emitter->radiusX;
            *outX = emitter->x + radius * sine;
            *outZ = emitter->z - radius * cosine;
            *outTop = emitter->y + emitter->height;
            *outBottom = emitter->y;
        }
        return;
    case 1:
        {
            u8 angle;
            f32 cosine;
            f32 sine;
            f32 radius;

            angle = randomU32() & 0xFF;
            cosine = byteAngleSin(angle - 0x40);
            sine = byteAngleSin(angle);
            radius = randomUnitFloat() * emitter->radiusX;
            *outX = emitter->x + radius * sine;
            *outZ = emitter->z - radius * cosine;
            *outTop = emitter->y + emitter->height;
            *outBottom = emitter->y - emitter->height;
        }
        return;
    }
}
/* Call context: func_15047D60: unique active project prototype */
f32 func_15047D60(f32);
f32 func_15047C00(f32);                             /* extern */

void yawPitchRadiusToVectorRadians(f32 yaw, f32 pitch, f32 radius, f32 *out) {
    f32 cosYaw = func_15047C00(yaw);
    f32 sinYaw = func_15047D60(yaw);
    f32 cosPitch = func_15047C00(pitch);
    f32 sinPitch = func_15047D60(pitch);
    f32 horizontal = radius * cosPitch;

    out[0] = horizontal * sinYaw;
    out[1] = -radius * sinPitch;
    out[2] = horizontal * cosYaw;
}
f32 func_15047C00(f32);                             /* extern */
f32 func_15047D60(f32);                             /* extern */

void sinCosScaled(f32 angle, f32 radius, f32 *outSine, f32 *outCosine) {
    f32 cosine;
    f32 sine;

    cosine = func_15047C00(angle);
    sine = func_15047D60(angle);
    *outSine = radius * sine;
    *outCosine = radius * cosine;
}
/* Call context: byteAngleSin: unique active project prototype */

void yawPitchRadiusToVector(s16 yaw, s16 pitch, f32 radius, void *out) {
    f32 sinYaw;
    f32 cosYaw;
    f32 sinPitch;
    f32 horizontal;
    f32 outY;
    f32 cosPitch;
    s32 angle0;
    s32 angle1;

    sinYaw = byteAngleSin(yaw);
    angle0 = yaw;
    angle0 -= 0x40;
    cosYaw = byteAngleSin(angle0);
    sinPitch = byteAngleSin(pitch);
    angle1 = pitch;
    angle1 -= 0x40;
    cosPitch = byteAngleSin(angle1);
    outY = -radius * cosPitch;
    horizontal = radius * sinPitch;
    *(f32 *)((u8 *)out) = (f32) (horizontal * cosYaw);
    *(f32 *)((u8 *)out + 4) = outY;
    *(f32 *)((u8 *)out + 8) = (f32) (horizontal * sinYaw);
}
extern void yawPitchRadiusToVector(s16 arg0, s16 arg1, f32 arg2, void *arg3);

void func_15143834(s16 yaw, s16 pitch, f32 radius, void *out) {
    yawPitchRadiusToVector(yaw, pitch, radius, out);
}

void yawRadiusToXZOffset(s16 yaw, f32 radius, f32 *outCosine, f32 *outSine) {
    f32 sine;
    f32 cosine;
    s32 angle;

    sine = byteAngleSin(yaw);
    angle = yaw;
    angle -= 0x40;
    cosine = byteAngleSin(angle);
    *outCosine = radius * cosine;
    *outSine = radius * sine;
}
extern s32 scenePointCount;
extern s32 scenePointTable;

void intRangeClamp(s32 *, s32 *, s32, s32);
typedef struct {
    /* 0x00 */ s16 pos[3];
    /* 0x06 */ s16 rot[3];
    /* 0x0C */ f32 scale;
    /* 0x10 */ f32 radius;
    /* 0x14 */ u8 unk14;
    /* 0x15 */ u8 flags;
    /* 0x16 */ u8 unk16;
    /* 0x17 */ u8 unk17;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ u8 pad24[0x10];
} Game16EE20Entry;

s32 scenePointFindMatching(s32 start, s32 end, u16 fieldMask, Game16EE20Entry *target) {
    s32 i;
    s32 result;
    u16 flags;
    u16 matched;

    result = 0;
    if (target == NULL) {
        return 0;
    }
    intRangeClamp(&start, &end, 0, scenePointCount);
    for (i = start; i < end; i++) {
        flags = 0;
        matched = 0;
        if (fieldMask & 1) {
            if (target->pos[0] == ((Game16EE20Entry *)scenePointTable)[i].pos[0] &&
                target->pos[1] == ((Game16EE20Entry *)scenePointTable)[i].pos[1] &&
                target->pos[2] == ((Game16EE20Entry *)scenePointTable)[i].pos[2]) {
                flags = 1;
                matched = 1;
            }
        } else {
            flags = 1;
        }
        if (fieldMask & 2) {
            if (target->rot[0] == ((Game16EE20Entry *)scenePointTable)[i].rot[0] &&
                target->rot[1] == ((Game16EE20Entry *)scenePointTable)[i].rot[1] &&
                target->rot[2] == ((Game16EE20Entry *)scenePointTable)[i].rot[2]) {
                flags |= 2;
                matched |= 2;
            }
        } else {
            flags |= 2;
        }
        if (fieldMask & 4) {
            if (target->scale == ((Game16EE20Entry *)scenePointTable)[i].scale) {
                flags |= 4;
                matched |= 4;
            }
        } else {
            flags |= 4;
        }
        if (fieldMask & 8) {
            if (target->radius == ((Game16EE20Entry *)scenePointTable)[i].radius) {
                flags |= 8;
                matched |= 8;
            }
        } else {
            flags |= 8;
        }
        if (fieldMask & 0x10) {
            if (target->unk14 == ((Game16EE20Entry *)scenePointTable)[i].unk14) {
                flags |= 0x10;
                matched |= 0x10;
            }
        } else {
            flags |= 0x10;
        }
        if (fieldMask & 0x20) {
            if (target->flags == ((Game16EE20Entry *)scenePointTable)[i].flags >> 2) {
                flags |= 0x20;
                matched |= 0x20;
            }
        } else {
            flags |= 0x20;
        }
        if (fieldMask & 0x40) {
            if (target->unk16 == ((Game16EE20Entry *)scenePointTable)[i].unk16) {
                flags |= 0x40;
                matched |= 0x40;
            }
        } else {
            flags |= 0x40;
        }
        if (fieldMask & 0x80) {
            if (target->unk17 == ((Game16EE20Entry *)scenePointTable)[i].unk17) {
                flags |= 0x80;
                matched |= 0x80;
            }
        } else {
            flags |= 0x80;
        }
        if (fieldMask & 0x100) {
            if (target->unk18 == ((Game16EE20Entry *)scenePointTable)[i].unk18) {
                flags |= 0x100;
                matched |= 0x100;
            }
        } else {
            flags |= 0x100;
        }
        if (fieldMask & 0x200) {
            if (target->unk1C == ((Game16EE20Entry *)scenePointTable)[i].unk1C) {
                flags |= 0x200;
                matched |= 0x200;
            }
        } else {
            flags |= 0x200;
        }
        if (fieldMask & 0x400) {
            if (target->unk20 == ((Game16EE20Entry *)scenePointTable)[i].unk20) {
                flags |= 0x400;
                matched |= 0x400;
            }
        } else {
            flags |= 0x400;
        }
        if (fieldMask & 0x1000) {
            if (flags == 0x7FF) {
                result = scenePointTable + i * 0x34;
            }
        } else if (matched != 0) {
            result = scenePointTable + i * 0x34;
        }
    }
    return result;
}

void intRangeClamp(s32 *rangeLo, s32 *rangeHi, s32 limitLo, s32 limitHi) {
    s32 diff;
    s32 swapped;
    s32 hi;
    s32 lo;

    if (limitHi < limitLo) {
        diff = limitLo ^ limitHi;
        swapped = limitHi ^ diff;
        limitHi = swapped;
        limitLo = diff ^ swapped;
    }
    hi = *rangeHi;
    lo = *rangeLo;
    diff = lo ^ hi;
    if (hi < lo) {
        *rangeLo = diff;
        swapped = *rangeHi ^ diff;
        *rangeHi = swapped;
        lo = (*rangeLo ^= swapped);
    }
    if (lo < limitLo) {
        *rangeLo = limitLo;
    }
    if (limitHi < *rangeHi) {
        *rangeHi = limitHi;
    }
}
s32 func_15143DA8(s32 *value, s32 lowBound, s32 highBound) {
    s32 swapped;
    s32 current;

    if (highBound < lowBound) {
        s32 diff = lowBound ^ highBound;
        swapped = highBound ^ diff;
        highBound = swapped;
        lowBound = diff ^ swapped;
    }
    current = *value;
    if (current < lowBound) {
        *value = lowBound;
        return 1;
    }
    if (highBound < current) {
        *value = highBound;
        return 2;
    }
    return 0;
}
s32 actorFacingByteAngle(u16 *actor) {
    return (((s32)actor[0x3D] >> 8) + 0x40) & 0xFF;
}
s16 actorFacingByteAngleRelative(void *actor) {
    void *parent;

    parent = *(void **)((u8 *)actor + 0x31C);
    if (parent != 0) {
        return (s16) ((s32) (*(u16 *)((u8 *)actor + 0x7A) - *(s16 *)((u8 *)parent + 0x12)) >> 8);
    }
    return (s16) ((s32) *(u16 *)((u8 *)actor + 0x7A) >> 8);
}
f32 vec3Length(void *vec) {
    f32 y;
    f32 z;
    f32 x;

    x = *(f32 *)((u8 *)vec);
    y = *(f32 *)((u8 *)vec + 4);
    z = *(f32 *)((u8 *)vec + 8);
    return sqrtf((x * x) + (y * y) + (z * z));
}
typedef struct Game143E94Packet {
    s8 type;
    u8 pad1;
    s16 lifetime;
    s8 size;
    s8 one;
    s8 negative;
} Game143E94Packet;

s32 scenePointActorOutside(s32, s32);
void func_1512D748(void *, s32, s32);
void *func_151D8868(Game143E94Packet *, s32, u8, s32);

extern s32 D_800BE9E8;
extern s32 cameras;

u8 func_15143E94(s32 cameraMode, s32 flagId) {
    u8 success = 0;

    {
        s8 limit = maxPlayerIndex + 1;
        s8 index = 0;
        s8 found = 0;
        s8 effect_found;

        while (!found && index < limit) {
            if (actors[index * 0x32C + 0x1CA] != 0) {
                found = 1;
            } else {
                index++;
            }
        }
        if (found != 0) {
            index = 0;
            effect_found = 0;
            while (!effect_found && index < limit) {
                if (scenePointActorOutside(index, flagId) == 0) {
                    effect_found = 1;
                } else {
                    index++;
                }
            }
            if (effect_found != 0) {
                Game143E94Packet packet;

                func_1512D748(D_800BE9E8 * 0x9A0 + (u8 *)cameras, cameraMode, 1);
                packet.type = 1;
                packet.lifetime = (randomU32() & 0xF) + 0x14;
                packet.size = (randomU32() & 3) + 4;
                packet.negative = -1;
                packet.one = 1;
                func_151D8868(&packet, 0, 0xFF, 0);
                success = 1;
            }
        }
    }
    return success;
}
extern u8 D_80090B64[];
extern s32 frameTicks;

s32 effectAnimationAdvance(u8 animIndex, s32 *speed, s32 *position, u8 wrapMode) {
    s32 boundary;
    s32 result = 0;
    u8 frameCount;

    frameCount = D_80090B64[animIndex * 0xC];
    boundary = (frameCount << 16) - 1;
    *position += *speed * frameTicks;
    if (boundary < *position) {
        if (wrapMode & 1) {
            result = 1;
        } else if (wrapMode & 2) {
            *speed = 0;
            *position = boundary;
        } else if (wrapMode & 4) {
            *position = boundary - (*position % boundary);
            *speed = -*speed;
        } else {
            do {
                *position -= boundary;
            } while (boundary < *position);
        }
    } else if (*position < 0 && !(wrapMode & 8)) {
        if (wrapMode & 0x10) {
            *speed = 0;
            *position = 0;
        } else if (wrapMode & 4) {
            *position = -*position % boundary;
            *speed = -*speed;
        } else {
            do {
                *position += boundary;
            } while (*position < 0);
        }
    }
    return result;
}
void effectResolvePrimColor(s16 *outRed, s16 *outGreen, s16 *outBlue, s16 *outAlpha, u8 colorR, u8 colorG, u8 colorB, s32 colorA, u8 altR, u8 altG, u8 altB, u8 altA, u8 intensity, u8 mode) {
    switch (mode) {
    case EFFECT_PRIM_ALT_COLOR:
        *outRed = altR;
        *outGreen = altG;
        *outBlue = altB;
        *outAlpha = altA;
        return;
    case EFFECT_PRIM_CLEAR:
        *outRed = *outGreen = *outBlue = *outAlpha = 0;
        return;
    case EFFECT_PRIM_ALPHA_ONLY:
        *outRed = *outGreen = *outBlue = 0;
        *outAlpha = altA;
        return;
    case EFFECT_PRIM_LIT_COLOR:
        *outRed = (colorR * intensity) >> 8;
        *outGreen = (colorG * intensity) >> 8;
        *outBlue = (colorB * intensity) >> 8;
        *outAlpha = 0;
        return;
    case 4:
        *outRed = (colorR * intensity) >> 8;
        *outGreen = (colorG * intensity) >> 8;
        *outBlue = (colorB * intensity) >> 8;
        *outAlpha = 0;
        return;
    default:
        *outRed = (colorR * intensity) >> 8;
        *outGreen = (colorG * intensity) >> 8;
        *outBlue = (colorB * intensity) >> 8;
        *outAlpha = 0;
        return;
    }
}
void effectResolveEnvColor(s16 *outRed, s16 *outGreen, s16 *outBlue, s16 *outAlpha, u8 colorR, u8 colorG, u8 colorB, u8 colorA, u8 altR, u8 altG, u8 altB, u8 altA, u8 intensity, u8 mode) {
    switch (mode) {
    case 2:
    case 3:
        *outRed = colorR;
        *outGreen = colorG;
        *outBlue = colorB;
        *outAlpha = colorA;
        return;
    case EFFECT_ENV_COLOR_CLEAR_ALPHA:
        *outRed = colorR;
        *outGreen = colorG;
        *outBlue = colorB;
        *outAlpha = 0;
        return;
    case EFFECT_ENV_CLEAR:
        *outRed = *outGreen = *outBlue = *outAlpha = 0;
        return;
    case EFFECT_ENV_GREY:
        *outBlue = intensity;
        *outGreen = intensity;
        *outRed = intensity;
        *outAlpha = 0;
        return;
    case 7:
    case 12:
        *outRed = *outGreen = *outBlue = 0;
        *outAlpha = altA;
        return;
    case EFFECT_ENV_BLACK_COLOR_ALPHA:
        *outRed = *outGreen = *outBlue = 0;
        *outAlpha = colorA;
        return;
    case EFFECT_ENV_GREY_SCALED_ALPHA:
        *outBlue = intensity;
        *outGreen = intensity;
        *outRed = intensity;
        *outAlpha = (colorA * altA) >> 8;
        return;
    case 5:
        *outBlue = intensity;
        *outGreen = intensity;
        *outRed = intensity;
        *outAlpha = (colorA * altA) >> 8;
        return;
    case EFFECT_ENV_COLOR_ALT_ALPHA:
        *outRed = colorR;
        *outGreen = colorG;
        *outBlue = colorB;
        *outAlpha = altA;
        return;
    case EFFECT_ENV_ALT_COLOR:
        *outRed = altR;
        *outGreen = altG;
        *outBlue = altB;
        *outAlpha = altA;
        return;
    case EFFECT_ENV_ALT_RGB_COLOR_ALPHA:
        *outRed = altR;
        *outGreen = altG;
        *outBlue = altB;
        *outAlpha = colorA;
        return;
    case EFFECT_ENV_GREY_ALT_ALPHA:
        *outBlue = intensity;
        *outGreen = intensity;
        *outRed = intensity;
        *outAlpha = altA;
        return;
    default:
        *outBlue = intensity;
        *outGreen = intensity;
        *outRed = intensity;
        *outAlpha = (colorA * altA) >> 8;
        return;
    }
}
s32 func_151444DC(s32 value, s32 hi, s32 lo) {
    if (hi < value) {
        s32 delta = (hi - lo) + 1;
        do {
            value -= delta;
        } while (hi < value);
    }
    if (value < lo) {
        s32 delta = (hi - lo) + 1;
        do {
            value += delta;
        } while (value < lo);
    }
    return value;
}
f32 wrapFloatRange(f32 value, f32 hi, f32 lo) {
    if (hi < value) {
        do {
            value -= hi - lo;
        } while (hi < value);
    }
    if (value < lo) {
        do {
            value += hi - lo;
        } while (value < lo);
    }
    return value;
}
extern f32 D_800A5694;

f32 scenePointVolumeFootprintArea(void *object) {
    Game16EE20Region *region = object;
    f32 area;
    s16 radius;
    s32 shape;

    shape = region->flags & 3;
    switch (shape) {
    default:
        area = 1.0f;
        break;
    case 2:
        area = (f32) (region->radiusX * region->radiusZ) * 4.0f;
        break;
    case 0:
    case 1:
        radius = region->radiusX;
        area = (f32) (radius * radius) * D_800A5694;
        break;
    }
    return area;
}
extern f32 D_800A5698;
extern f32 D_800A569C;

f32 scenePointVolumeSize(void *object) {
    Game16EE20Region *region = object;
    s16 radiusInt;
    f32 radius;
    f32 volume;

    switch (region->flags & 3) {
    case 2:
        volume = region->radiusX * region->height * region->radiusZ;
        break;
    case 0:
        radiusInt = region->radiusX;
        volume = (radiusInt * radiusInt) * D_800A5698 * region->height;
        break;
    case 1:
        radius = region->radiusX;
        volume = ((radius * D_800A569C) * radius) * radius;
        break;
    default:
        volume = 1.0f;
        break;
    }
    return volume;
}
void scenePointVolumeRandomPoint(Game16EE20Region *region, f32 *out) {
    f32 radiusZ;
    f32 height;
    f32 radiusX;
    f32 cosineX;
    f32 sineX;
    f32 sineZ;
    f32 cosineZ;
    s32 mode;

    radiusX = region->radiusX;
    height = region->height;
    radiusZ = region->radiusZ;
    cosineX = region->cosineX;
    sineX = region->sineX;
    sineZ = region->sineZ;
    cosineZ = region->cosineZ;
    mode = region->flags & 3;
    switch (mode) {
    default:
        out[0] = region->x;
        out[1] = region->y;
        out[2] = region->z;
        return;
    case 2:
        {
            f32 y;
            f32 x;
            f32 mixed;
            f32 z;
            f32 savedX;
            f32 rotatedZ;

            x = randomUnitFloat() * (2.0f * radiusX) - radiusX;
            y = randomUnitFloat() * height;
            z = randomUnitFloat() * (2.0f * radiusZ) - radiusZ;
            savedX = x;
            mixed = y * cosineX + z * sineX;
            x = x * cosineZ + mixed * sineZ;
            y = y * sineX - z * cosineX;
            out[0] = region->x + x;
            out[1] = region->y + y;
            rotatedZ = mixed * cosineZ - savedX * sineZ;
            out[2] = region->z + rotatedZ;
        }
        return;
    case 0:
        {
            f32 y;
            f32 x;
            f32 mixed;
            f32 z;
            f32 savedX;
            f32 radius;
            u8 angle;

            radius = randomUnitFloat() * radiusX;
            angle = randomU32() & 0xFF;
            x = byteAngleSin(angle - 0x40) * radius;
            y = randomUnitFloat() * height;
            z = byteAngleSin(angle) * radius;
            savedX = x;
            mixed = y * cosineX + z * sineX;
            x = x * cosineZ + mixed * sineZ;
            y = y * sineX - z * cosineX;
            out[0] = region->x + x;
            out[1] = region->y + y;
            out[2] = region->z + (mixed * cosineZ - savedX * sineZ);
        }
        return;
    case 1:
        {
            Vec3f offset;

            yawPitchRadiusToVectorRadians(randomUnitFloat() * 6.2831855f, randomUnitFloat() * 6.2831855f,
                          randomUnitFloat() * radiusX, &offset.x);
            out[0] = region->x + offset.x;
            out[1] = region->y + offset.y;
            out[2] = region->z + offset.z;
        }
        return;
    }
}
f32 vec3Dot(void *lhs, void *rhs) {
    return *(f32 *)((u8 *)lhs + 8) * *(f32 *)((u8 *)rhs + 8) + (*(f32 *)((u8 *)lhs + 4) * *(f32 *)((u8 *)rhs + 4) + *(f32 *)((u8 *)rhs) * *(f32 *)((u8 *)lhs));
}

f32 cameraViewYawDegrees(s32 cameraIndex) {
    f32 yaw;

    yaw = *(f32 *)((u8 *)cameras + (cameraIndex * 0x9A0) + 0x380);
    if (yaw > 360.0f) {
        do {
            yaw -= 360.0f;
        } while (yaw > 360.0f);
    }
    if (yaw < 0.0f) {
        do {
            yaw += 360.0f;
        } while (yaw < 0.0f);
    }
    return yaw;
}

s32 cameraGetPosition(s32 cameraIndex) {
    return (cameraIndex * 0x9A0) + cameras + 0x2F8;
}

f32 wrapAngle(f32 angle) {
    f32 period = D_800A56A4;
    {
        f32 wrapped = angle;
        if (period < angle) {
            do {
                wrapped -= period;
            } while (period < wrapped);
        }
        if (wrapped < 0.0f) {
            do {
                wrapped += period;
            } while (wrapped < 0.0f);
        }
        return wrapped;
    }
}
f32 wrapDegrees(f32 degrees) {
    f32 wrapped;

    wrapped = degrees;
    if (degrees > 360.0f) {
        do {
            wrapped -= 360.0f;
        } while (wrapped > 360.0f);
    }
    if (wrapped < 0.0f) {
        do {
            wrapped += 360.0f;
        } while (wrapped < 0.0f);
    }
    return wrapped;
}
s16 func_15144C2C(s16 value) {
    s16 wrapped;

    wrapped = value;
    if (value >= 0x100) {
        do {
            wrapped -= 0xFF;
        } while (wrapped >= 0x100);
    }
    if (wrapped < 0) {
        do {
            wrapped += 0xFF;
        } while (wrapped < 0);
    }
    return wrapped;
}
extern f32 D_800A56A8;
extern f32 D_800A56AC;
f32 wrapAngle(f32);
f32 fabsf(f32);
#pragma intrinsic(fabsf)

f32 angleDifference(f32 angleA, f32 angleB) {
    f32 delta;

    angleA = wrapAngle(angleA);
    delta = fabsf(angleA - wrapAngle(angleB));
    if (D_800A56A8 < delta) {
        delta = D_800A56AC - delta;
    }
    return delta;
}
void func_150A7A00(void *, f32, f32, f32, f32 *, f32 *, f32 *, f32 *);
extern f32 D_800A56B0;
extern f32 nearClipDistance;
extern u8 viewProjectionMatrix[];

s32 func_15144CEC(f32 *worldPos, f32 *screenPos, f32 *outExtra, f32 *outDepth,
                  f32 *outInvDepth, u8 viewIndex) {
    f32 defaultExtra;
    f32 defaultDepth;
    f32 defaultInvDepth;
    f32 sx;
    f32 sy;

    if (outExtra == NULL) {
        outExtra = &defaultExtra;
    }
    if (outDepth == NULL) {
        outDepth = &defaultDepth;
    }
    if (outInvDepth == NULL) {
        outInvDepth = &defaultInvDepth;
    }
    func_150A7A00(&viewProjectionMatrix[viewIndex << 6], worldPos[0], worldPos[1], worldPos[2],
                   screenPos, screenPos + 1, outExtra, outDepth);
    if ((D_800A56B0 <= *outDepth) || (*outDepth <= nearClipDistance)) {
        return 0;
    }
    if (*outDepth != 0.0f) {
        *outInvDepth = 1.0f / *outDepth;
    } else {
        return 0;
    }
    sx = renderViews[viewIndex].field0C;
    sy = renderViews[viewIndex].field10;
    screenPos[0] = renderViews[viewIndex].center_x + (screenPos[0] * (sx + 5.0f) * *outInvDepth);
    screenPos[1] = renderViews[viewIndex].center_y - (screenPos[1] * (sy + 5.0f) * *outInvDepth);
    return 1;
}

void vec3Cross(void *, void *, void *);

s32 triangleGetBasis(void *triangle, void *outPerpendicular, void *outEdge, void *outNormal) {
    typedef struct {
        f32 x;
        f32 y;
        f32 z;
    } TriangleVector;
    TriangleVector vertices[3];
    TriangleVector normal;
    TriangleVector first_edge;
    TriangleVector second_edge;

    if (outNormal == 0) {
        outNormal = &normal;
    }
    vertices[0].x = (f32)((s16 *)triangle)[0];
    vertices[0].y = (f32)((s16 *)triangle)[1];
    vertices[0].z = (f32)((s16 *)triangle)[2];
    vertices[1].x = (f32)((s16 *)triangle)[3];
    vertices[1].y = (f32)((s16 *)triangle)[4];
    vertices[1].z = (f32)((s16 *)triangle)[5];
    vertices[2].x = (f32)((s16 *)triangle)[6];
    vertices[2].y = (f32)((s16 *)triangle)[7];
    vertices[2].z = (f32)((s16 *)triangle)[8];
    if ((vertices[0].x == vertices[1].x) &&
        (vertices[0].y == vertices[1].y) &&
        (vertices[0].z == vertices[1].z)) {
        return 0;
    }
    if ((vertices[0].x == vertices[2].x) &&
        (vertices[0].y == vertices[2].y) &&
        (vertices[0].z == vertices[2].z)) {
        return 0;
    }
    if ((vertices[1].x == vertices[2].x) &&
        (vertices[1].y == vertices[2].y) &&
        (vertices[1].z == vertices[2].z)) {
        return 0;
    }
    first_edge.x = vertices[0].x - vertices[1].x;
    first_edge.y = vertices[0].y - vertices[1].y;
    first_edge.z = vertices[0].z - vertices[1].z;
    second_edge.x = vertices[2].x - vertices[1].x;
    second_edge.y = vertices[2].y - vertices[1].y;
    second_edge.z = vertices[2].z - vertices[1].z;
    vec3Cross(&first_edge, &second_edge, outNormal);
    vec3Cross(&first_edge, outNormal, outPerpendicular);
    *(TriangleVector *)outEdge = first_edge;
    return 1;
}
void vec3Cross(void *lhs, void *rhs, void *out) {
    *(f32 *)((u8 *)out) = (*(f32 *)((u8 *)lhs + 4) * *(f32 *)((u8 *)rhs + 8)) - (*(f32 *)((u8 *)rhs + 4) * *(f32 *)((u8 *)lhs + 8));
    *(f32 *)((u8 *)out + 4) = (*(f32 *)((u8 *)lhs + 8) * *(f32 *)((u8 *)rhs)) - (*(f32 *)((u8 *)rhs + 8) * *(f32 *)((u8 *)lhs));
    *(f32 *)((u8 *)out + 8) = (*(f32 *)((u8 *)lhs) * *(f32 *)((u8 *)rhs + 4)) - (*(f32 *)((u8 *)rhs) * *(f32 *)((u8 *)lhs + 4));
}
s32 vec3Normalize(Vec3f *vec, Vec3f *out,
    f32 *outLength, f32 *outInvLength) {
    f32 magnitude_squared;
    f32 inverse;

    if (outInvLength == 0) {
        outInvLength = &inverse;
    }
    magnitude_squared = (vec->x * vec->x) + (vec->y * vec->y) +
                        (vec->z * vec->z);
    if (magnitude_squared == 0.0f) {
        return 0;
    }
    if (outLength != 0) {
        *outLength = sqrtf(magnitude_squared);
        *outInvLength = 1.0f / *outLength;
    } else {
        *outInvLength = 1.0f / sqrtf(magnitude_squared);
    }
    out->x = *outInvLength * vec->x;
    out->y = *outInvLength * vec->y;
    out->z = *outInvLength * vec->z;
    return 1;
}
s32 func_151452C4(void *, void *, Vec3f *, f32, Vec3f *, Vec3f *, f32 *, f32 *);

s32 func_151451F0(void *rayOrigin, void *rayDirection, Vec3f *center, f32 radius, f32 maxDistance,
                  Vec3f *outNear, Vec3f *outFar, f32 *outNearT, f32 *outFarT) {
    f32 value;

    if (func_151452C4(rayOrigin, rayDirection, center, radius, outNear, outFar, outNearT, outFarT) != 0) {
        value = *outNearT;
        if ((value < 0.0f) && (*outFarT < 0.0f)) {
            return 0;
        }
        if ((value >= 0.0f) && (*outFarT < 0.0f)) {
            return 1;
        }
        if (value < maxDistance) {
            return 1;
        } else {
            return 0;
        }
    }
    return 0;
}
f32 vec3Dot(void *, void *);

s32 func_151452C4(void *rayOrigin, void *rayDirection, Vec3f *center, f32 radius,
                  Vec3f *outNear, Vec3f *outFar, f32 *outNearT, f32 *outFarT) {
    f32 dx;
    f32 dy;
    f32 dz;
    Vec3f direction;
    Vec3f origin;
    f32 lenSq;
    f32 projection;
    f32 root;
    f32 nearDistance;
    f32 farDistance;
    f32 dot;

    dx = center->x - ((Vec3f *)rayOrigin)->x;
    dy = center->y - ((Vec3f *)rayOrigin)->y;
    dz = center->z - ((Vec3f *)rayOrigin)->z;
    direction = *(Vec3f *)rayDirection;
    origin = *(Vec3f *)rayOrigin;
    projection = dx * direction.x + dy * direction.y + dz * direction.z;
    lenSq = dx * dx + dy * dy + dz * dz;
    if (radius * radius < lenSq - projection * projection) {
        return 0;
    }
    root = sqrtf(radius * radius - (lenSq - projection * projection));
    if (projection < root) {
        root = -root;
    }
    nearDistance = projection - root;
    farDistance = projection + root;
    outNear->x = nearDistance * direction.x + origin.x;
    outNear->y = nearDistance * direction.y + origin.y;
    outNear->z = nearDistance * direction.z + origin.z;
    *outNearT = nearDistance;
    outFar->x = farDistance * direction.x + origin.x;
    outFar->y = farDistance * direction.y + origin.y;
    outFar->z = farDistance * direction.z + origin.z;
    *outFarT = farDistance;
    {
        Vec3f delta;

        delta.x = outNear->x - ((Vec3f *)rayOrigin)->x;
        delta.y = outNear->y - ((Vec3f *)rayOrigin)->y;
        delta.z = outNear->z - ((Vec3f *)rayOrigin)->z;
        dot = vec3Dot(&delta, rayDirection);
    }
    if (dot < 0.0f) {
        return 0;
    }
    return 1;
}

s32 cameraPointWithinRadius(u8 cameraIndex, f32 radius, void *point) {
    f32 dz;
    f32 dx;
    f32 dy;
    void *cameraPos;

    cameraPos = (void *)cameraGetPosition((s32) cameraIndex);
    dx = *(f32 *)((u8 *)point) - *(f32 *)((u8 *)cameraPos);
    dy = *(f32 *)((u8 *)point + 4) - *(f32 *)((u8 *)cameraPos + 4);
    dz = *(f32 *)((u8 *)point + 8) - *(f32 *)((u8 *)cameraPos + 8);
    if ((radius * radius) < ((dx * dx) + (dy * dy) + (dz * dz))) {
        return 0;
    }
    return 1;
}
s32 lineClosestPoint(Vec3f *, Vec3f *, Vec3f *, Vec3f *, f32 *);

void segmentClosestPoint(void *start, void *direction, void *point, void *closest, f32 *outT) {
    typedef struct { f32 values[3]; } Copy3;
    f32 defaultT;
    f32 t;

    if (outT == 0) {
        outT = &defaultT;
    }
    if (lineClosestPoint(start, direction, point, closest, outT) != 0) {
        t = *outT;
        if (t < 0.0f) {
            *(Copy3 *)closest = *(Copy3 *)start;
        } else if (t > 1.0f) {
            *(f32 *)((u8 *)closest) = *(f32 *)((u8 *)direction) + *(f32 *)((u8 *)start);
            *(f32 *)((u8 *)closest + 4) = *(f32 *)((u8 *)direction + 4) + *(f32 *)((u8 *)start + 4);
            *(f32 *)((u8 *)closest + 8) = *(f32 *)((u8 *)direction + 8) + *(f32 *)((u8 *)start + 8);
        }
    } else {
        *(Copy3 *)closest = *(Copy3 *)start;
    }
}
s32 lineClosestPoint(Vec3f *start, Vec3f *direction, Vec3f *point, Vec3f *closest, f32 *outT) {
    f32 len;
    f32 d0;
    f32 d2;
    f32 dflt;

    if (outT == 0) {
        outT = &dflt;
    }
    len = direction->x * direction->x + direction->y * direction->y + direction->z * direction->z;
    if (len == 0.0f) {
        return 0;
    }
    d0 = direction->x * start->x + direction->y * start->y + direction->z * start->z;
    d2 = direction->x * point->x + direction->y * point->y + direction->z * point->z;
    *outT = (d2 - d0) / len;
    closest->x = start->x + direction->x * *outT;
    closest->y = start->y + direction->y * *outT;
    closest->z = start->z + direction->z * *outT;
    return 1;
}

typedef struct {
    u8 pad0[0x12];
    s16 rotation;
    u8 pad14[0x69];
    u8 active;
    u8 pad7E[2];
    s16 yaw;
    s16 pitch;
} Game145740Node;

typedef struct {
    u8 pad0[4];
    u8 kind;
    u8 pad5[0x75];
    u16 yaw;
    u8 pad7C[0x155];
    s8 pitch;
    u8 pad1D2[0x14A];
    Game145740Node *node;
} Game145740Actor;

void func_1505A184(u16, f32, f32, f32 *, f32 *, f32 *);
extern f32 D_800A56B4;
extern f32 D_800A56B8;

#if 0 /* CONKER_DEFERRED_CANDIDATE actorGetFacingBasis CURRENT (1849) */
void actorGetFacingBasis(Game145740Actor *arg0, Vec3f *arg1,
                   Vec3f *arg2, Vec3f *arg3, f32 arg4) {
    s16 yaw;
    f32 pitch;
    volatile f32 shiftedPitch;
    volatile f32 radius;
    f32 yawRadians;
    f32 pitchRadians;
    s16 pitchUnits;
    Game145740Node *node;

    pitchUnits = arg0->kind;
    if (pitchUnits == 0x96 && (node = arg0->node)->active != 0) {
        yaw = arg0->yaw + node->yaw;
    } else {
        node = arg0->node;
        if (node != 0) {
            yaw = arg0->yaw - node->rotation;
        } else {
            yaw = arg0->yaw;
        }
    }
    if (pitchUnits == 0x96 && node->active != 0) {
        pitchUnits = node->pitch + 0x400;
    } else {
        pitchUnits = arg0->pitch * 0xC8;
    }
    *(volatile f32 *)&pitch = (f32)pitchUnits * 0.0054931640625f;
    pitchRadians = pitch * D_800A56B4;
    func_1505A184((u16)yaw, 2000.0f, pitch, &arg1->x, &arg1->z, &arg1->y);
    if (arg2 != 0) {
        arg2->y = func_15047C00(pitchRadians) * 1000.0f;
        radius = func_15047D60(pitchRadians) * 1000.0f;
        yawRadians = (f32)yaw * D_800A56B8;
        arg2->x = func_15047C00(yawRadians) * radius;
        arg2->z = func_15047D60(yawRadians) * -radius;
        if (arg3 != 0) {
            shiftedPitch = pitchRadians + arg4;
            arg3->y = func_15047C00(shiftedPitch) * 1000.0f;
            radius = func_15047D60(shiftedPitch) * 1000.0f;
            arg3->x = func_15047C00(yawRadians) * radius;
            arg3->z = func_15047D60(yawRadians) * -radius;
        }
    }
}
#endif /* CONKER_DEFERRED_CANDIDATE actorGetFacingBasis */
#pragma GLOBAL_ASM("asm/nonmatchings/game_16EE20/actorGetFacingBasis.s")

/* Call context: func_150484A0: unique active project prototype */
f32 func_150484A0(f32, f32);
extern f32 D_800A56BC;
extern f32 D_800A56C0;

void directionToYawPitch(void *vec, f32 *outYaw, f32 *outPitch) {
    f32 z;
    f32 x;

    *outYaw = func_150484A0(*(f32 *)((u8 *)vec), *(f32 *)((u8 *)vec + 8)) * D_800A56BC;
    if (outPitch != 0) {
        x = *(f32 *)((u8 *)vec);
        z = *(f32 *)((u8 *)vec + 8);
        *outPitch = (func_150484A0(sqrtf((x * x) + (z * z)), *(f32 *)((u8 *)vec + 4)) * D_800A56C0) - 90.0f;
    }
}
extern f32 D_800A548C[];

f32 func_15145A0C(f32 input, f32 scale, f32 inputScale) {
    return D_800A548C[(s32) (input * inputScale * 100.0f)] * scale;
}
/* Call context: func_15053694: unique active project prototype */
void func_15053694(u8 *);

void func_15145A50(u8 *actor) {
    s32 state;
    void *parent;

    *(s8 *)((u8 *)actor + 5) = 3;
    if (currentLevel != 0x33) {
        if ((multiplayerActive != 0) || ((state = *(s32 *)((u8 *)actor)) == 5) || (state == 1) || (state == 0x15)) {
            parent = *(void **)((u8 *)actor + 0x31C);
            *(s32 *)((u8 *)actor) = 5;
            if (parent != 0) {
                *(s8 *)((u8 *)parent + 0x78) = 0;
            }
        } else {
            func_15053694(actor);
        }
    }
}
typedef struct Game145AD8Locals {
    f32 sp38;
    f32 sp3C;
    f32 sp40;
    f32 sp44;
    f32 sp48;
    f32 sp4C;
    Vec3f third;
    Vec3f second;
    Vec3f first;
    f32 sp74;
    f32 sp78;
} Game145AD8Locals;

void func_1515C1A0(void *, void *, f32 *, f32 *);

#if 0 /* CONKER_DEFERRED_CANDIDATE func_15145AD8 CURRENT (787) */
s32 func_15145AD8(Vec3f *arg0, Vec3f *arg1,
                   u8 *arg2, f32 *arg3, f32 *arg4, f32 *arg5,
                   f32 *arg6, Vec3f *arg7) {
    Vec3f sp7C;
    f32 sp78;
    f32 sp74;
    Vec3f first;
    Vec3f second;
    Vec3f thirdVector;
    f32 sp4C;
    f32 sp48;
    f32 sp44;
    f32 scale;
    f32 sp3C;
    f32 sp38;

    if (arg5 != 0) {
        arg5 = &sp78;
    }
    if (arg6 != 0) {
        arg6 = &sp74;
    }
    if (arg7 != 0) {
        arg7 = &sp7C;
    }
    func_1515C1A0(arg2, arg7, arg5, arg6);
    if (*arg6 == 0.0f) {
        return 0;
    }
    if (*arg5 == 0.0f) {
        return 0;
    }
    scale = *(f32 *)(arg2 + 0xDC);
    sp3C = *(f32 *)(arg2 + 0xE0);
    first.x = arg0->x;
    first.y = arg0->y * scale;
    first.z = arg0->z;
    second.x = arg1->x;
    second.y = arg1->y * scale;
    second.z = arg1->z;
    if (vec3Normalize(&second, &second,
                      &sp4C, &sp38) == 0) {
        return 0;
    }
    thirdVector.x = arg7->x;
    thirdVector.y = arg7->y * scale;
    thirdVector.z = arg7->z;
    if (func_151451F0(&first, &second, &thirdVector,
                      *arg5, sp4C, (Vec3f *)arg3, (Vec3f *)arg4,
                      &sp48, &sp44) == 0) {
        return 0;
    }
    arg3[1] *= sp3C;
    arg4[1] *= sp3C;
    return 1;
}
#endif /* CONKER_DEFERRED_CANDIDATE func_15145AD8 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_16EE20/func_15145AD8.s")
extern s32 placedObjects;

s32 func_15145C90(s32 surfaceIndex) {
    if (surfaceIndex < 0) {
        return 1;
    }
    return ((((u8 (*)[0xA0])placedObjects)[surfaceIndex][0x6F] & 0x80) == 0x80) & 0xFF;
}

typedef struct Game16EE20Transform {
    f32 values[12];
} Game16EE20Transform;

void pointsTransformByRotationPositionPtrs(u8 *params, f32 **inputs, f32 **outputs, s32 count) {
    f32 matrix[4][4];
    f32 **src;
    f32 **dst;
    f32 *in;
    f32 *out;

    func_150A8050(matrix, *(f32 *)(params), *(f32 *)(params + 4), *(f32 *)(params + 8));
    matrix[3][0] = *(s16 *)(params + 0x10);
    matrix[3][1] = *(s16 *)(params + 0x12);
    matrix[3][2] = *(s16 *)(params + 0x14);
    if (count <= 0) {
        return;
    }
    src = inputs; // FAKE: cursor copy of the parameter keeps the pointer in its own saved register
    dst = outputs; // FAKE: cursor copy of the parameter keeps the pointer in its own saved register
    do {
        in = *src;
        out = *dst;
        matrixTransformPoint(matrix, in[0], in[1], in[2], out, out + 1, out + 2);
        count--;
        src++;
        dst++;
    } while (count > 0);
}
void pointsTransformByRotationPosition(u8 *params, Vec3f *inputs, Vec3f *outputs, s32 count) {
    f32 matrix[4][4];
    s32 i;

    func_150A8050(matrix, *(f32 *)(params), *(f32 *)(params + 4), *(f32 *)(params + 8));
    matrix[3][0] = *(s16 *)(params + 0x10);
    matrix[3][1] = *(s16 *)(params + 0x12);
    matrix[3][2] = *(s16 *)(params + 0x14);
    for (i = 0; count > 0; i++) {
        matrixTransformPoint(matrix, inputs[i].x, inputs[i].y, inputs[i].z, &outputs[i].x, &outputs[i].y, &outputs[i].z);
        count--;
    }
}
void matrixTransformOffsets(f32 **sources, f32 **destinations, s32 matrixAddr, s32 count) {
    f32 *input;
    f32 transform[4][4];
    f32 *output;
    f32 **outputs;

    if (matricesAreFixedPoint != 0) {
        func_151EFEB8(transform, matrixAddr);
        if (count > 0) {
            f32 **inputs = sources; // FAKE: cursor copy of the parameter keeps the pointer in its own saved register

            outputs = destinations; // FAKE: cursor copy of the parameter keeps the pointer in its own saved register
            do {
                input = *inputs;
                if (input != NULL && (input[0] != 0.0f || input[1] != 0.0f || input[2] != 0.0f)) {
                    output = *outputs;
                    matrixTransformPoint(transform, input[0], input[1], input[2], output, output + 1, output + 2);
                } else {
                    matrixGetTranslation(matrixAddr, 0, *outputs);
                }
                count--;
                inputs++;
                outputs++;
            } while (count > 0);
        }
    } else {
        if (count > 0) {
            f32 **inputs = sources; // FAKE: cursor copy of the parameter keeps the pointer in its own saved register

            outputs = destinations; // FAKE: cursor copy of the parameter keeps the pointer in its own saved register
            do {
                input = *inputs;
                if (input != NULL && (input[0] != 0.0f || input[1] != 0.0f || input[2] != 0.0f)) {
                    output = *outputs;
                    matrixTransformPoint((void *)matrixAddr, input[0], input[1], input[2], output, output + 1, output + 2);
                } else {
                    matrixGetTranslation(matrixAddr, 0, *outputs);
                }
                count--;
                inputs++;
                outputs++;
            } while (count > 0);
        }
    }
}
s32 func_15146078(f32 *direction, Vec3f *first,
                   Vec3f *second) {
    u8 zero_count;
    u8 nonzero_axis;
    u8 zero_axis;
    u32 second_axis;
    u32 first_axis;
    f32 zero;
    f32 magnitude;
    f32 inverse;

    zero = 0.0f;
    if (zero == direction[0] && zero == direction[1] && zero == direction[2]) {
        return 0;
    }
    zero_count = 0;
    if (zero == direction[0]) {
        zero_count++;
        zero_axis = 0;
    } else {
        nonzero_axis = 0;
    }
    if (zero == direction[1]) {
        zero_count++;
        zero_axis = 1;
    } else {
        nonzero_axis = 1;
    }
    if (zero == direction[2]) {
        zero_count++;
        zero_axis = 2;
    } else {
        nonzero_axis = 2;
    }
    if (zero_count == 2) {
        switch (nonzero_axis) {
        case 0:
            first->x = 0.0;
            first->z = 0.0;
            first->y = 1.0;
            second->x = 0.0;
            second->y = 0.0;
            second->z = 1.0;
            return 1;
        case 1:
            first->y = 0.0;
            first->z = 0.0;
            first->x = 1.0;
            second->x = 0.0;
            second->y = 0.0;
            second->z = 1.0;
            return 1;
        case 2:
            first->y = 0.0;
            first->z = 0.0;
            first->x = 1.0;
            second->x = 0.0;
            second->z = 0.0;
            second->y = 1.0;
            break;
        }
        return 1;
    } else {
        first_axis = 1;
        second_axis = 2;
        if (zero_count == 1 && zero_axis == 2) {
            first_axis = 2;
            second_axis = 1;
        }
        first->x = 1.0;
        ((f32 *)first)[first_axis] = 1.0;
        ((f32 *)first)[second_axis] = -direction[0] - direction[first_axis] / direction[second_axis];
        vec3Cross(first, direction, second);
        vec3Cross(second, direction, first);
        vec3Normalize(first, first, &magnitude, &inverse);
        vec3Normalize(second, second, &magnitude, &inverse);
    }
    return 1;
}
s32 lightsBuildViewCommands(s32, s32, s32, s32, s32, s32, s32, s32,
                   s32, void *, s32, s32, s32, s32);
s32 func_1515E544(s32, s32, u8, u8, void *);
extern u8 drawBufferIndex;
extern u8 D_800D9BD0[];
extern s32 D_800D9E10[];
extern u8 D_800D9E20;
extern u8 D_800D9E21;

s32 func_151462C8(s32 dlist, u8 *object, u8 mode, u8 *actor,
                   u8 playerId, s16 slot, f32 *position, u8 flags, s32 extra) {
    s32 model;
    s32 data;
    s32 index;

    index = slot * 4;
    model = *(s32 *)(object + index + 8);
    if (model != 0) {
        data = *(s32 *)(object + 0x18);
        if (data != 0) {
            if (mode == 1) {
                if (actor != NULL) {
                    if (*(s32 *)actor == 0 || playerId != actor[0x3B] ||
                        actor[4] == 0xFF || actor[0x302] == 0) {
                        mode = 2;
                    }
                } else {
                    mode = 0;
                }
            }
            switch (mode) {
                case 1:
                    dlist = func_1515E544(dlist, *(s32 *)(actor + index + 0x304),
                        actor[0x301], actor[0x302], *(void **)(actor + 0x314));
                    break;
                case 2:
                    dlist = func_1515E544(dlist, *(s32 *)((u8 *)D_800D9E10 + index),
                        D_800D9E20, D_800D9E21,
                        D_800D9BD0 + (slot * 0x10) + (drawBufferIndex * 8));
                    break;
                default:
                case 0:
                    dlist = lightsBuildViewCommands(dlist, slot, (s32)position[0],
                        (s32)position[1], (s32)position[2], extra, model,
                        *(s32 *)object, data, object + 4, *(s32 *)(object + 0x1C),
                        0, 8 | ((flags & 1) ? 2 : 0) | ((flags & 2) ? 0x10 : 0), 0);
                    break;
            }
        }
    }
    return dlist;
}

u8 func_151464B8(s16 *shape) {
    s32 i = 0;
    s16 mask = 0;
    s32 bits;

    for (; i <= maxPlayerIndex; i++) {
        mask |= 1 << i;
    }
    bits = shape[1] & mask;
    return (bits == 0) & 0xFF;
}
extern void effectBroadcastAll(s32 arg0, u8 arg1);

void effectBroadcastActorSwap(void *actorA, void *actorB) {
    struct {
        void *field0;
        void *field4;
        u8 field8;
        u8 field9;
    } packet;

    packet.field0 = actorA;
    packet.field4 = actorB;
    packet.field8 = *(u8 *)((u8 *) actorA + 0x3B);
    packet.field9 = *(u8 *)((u8 *) actorB + 0x3B);
    effectBroadcastAll((s32) &packet, 0x2D);
}
typedef struct Game16EE20TransformNode {
    u8 pad0[2];
    u8 transformIndex;
    u8 pad3[0x1B];
    u16 child;
    u16 childTransform;
    u8 pad22[0x12];
    s32 transforms;
    u8 pad38[0x10];
    u8 *model;
} Game16EE20TransformNode;

s32 func_15031070(void *, void *, s32 *, s32 *);
void *coreNodeFind(void *, s32, s32);
void matrixTransformOffsets(f32 **, f32 **, s32, s32);

s32 func_1514654C(u8 *actor, Game16EE20TransformNode *node, s32 index,
                   f32 **inputs, f32 **outputs, s32 count) {
    f32 (*base)[4][4];
    s32 matrix;
    s32 i;
    s32 selected;
    s32 auxiliary;
    f32 transform[4][4];

    if ((actor == 0) || (node == 0) ||
        ((base = *(f32 (**)[4][4])(actor + 0x1D4)) == 0)) {
        return 0;
    }
    if (node->model != 0) {
        if (node->model[0x3F6] == 0) {
            return 0;
        }
        matrix = ((s32 *)(node->model + 0x3E8))[drawBufferIndex] + (index << 6);
    } else if (node->child) {
        u8 *model;

        model = coreNodeFind(actor, node->child, 0);
        if (model == 0) {
            return 0;
        }
        if (func_15031070(model, actor, &selected, &auxiliary) == 0) {
            return 0;
        }
        if (*(s32 *)(model + 0x48) != 0) {
            matrix = (node->childTransform << 6) + selected;
        } else {
            matrix = selected;
        }
    } else if (node->transforms != 0) {
        matrix = node->transforms + (drawBufferIndex << 6);
    } else {
        matrixTransformOffsets(inputs, outputs, (s32)base[node->transformIndex], count);
        return 1;
    }
    if (matrix != 0) {
        func_151EFEB8(transform, matrix);
        for (i = 0; i < count; i++) {
            matrixTransformPoint(transform, inputs[i][0], inputs[i][1], inputs[i][2],
                          outputs[i], outputs[i] + 1, outputs[i] + 2);
        }
    } else {
        return 0;
    }
    return 1;
}



s32 func_1514672C(struct17 *vec) {
    f32 hi = D_800A56C4;
    {
        f32 x = fabsf(vec->unk0);
        if ((hi < x) || (hi < fabsf(vec->unk8)) || (hi < vec->unk4) || (vec->unk4 < D_800A56C8)) {
            return 0;
        }
        return 1;
    }
}
f32 randomUnitFloat();                                /* extern */
extern f32 frameDelta;

void randomTargetEaseUpdate(f32 *timer, f32 maxDelay, f32 *target, f32 rangeMin, f32 rangeMid, f32 rangeMax, f32 rate, f32 *current) {

    *timer -= frameDelta;
    if (*timer < 0.0f) {
        *timer = randomUnitFloat() * maxDelay;
        if (randomU32(timer) & 3) {
            *target = (randomUnitFloat() * (rangeMid - rangeMin)) + rangeMin;
        } else {
            *target = (randomUnitFloat() * (rangeMax - rangeMid)) + rangeMid;
        }
    }
    *current = (*target - *current) * rate + *current;
}
