#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1D9F10.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_owner_point_lifecycle.md
 *
 * TODO: Implement these source-unit functions:
 * - func_151ACBD4
 * - func_151AD174
 * - func_151AD92C
 * - actorCurveFollowPlace
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct Game1D9F10Record {
    u8 pad0[0x10];
    s32 field10;
    s32 field14;
    u8 pad18[4];
    void *field1C;
    u8 field20;
    u8 pad21[3];
    s32 field24;
    f32 field28;
} Game1D9F10Record;

s32 func_151ACB38(void *, s8 *);
extern u8 actors;

Game1D9F10Record *actorCurveFollowCreate(void *actor, f32 radius, s32 extraSize) {
    Game1D9F10Record *record;

    if (actor == 0) {
        return 0;
    }
    record = func_15167A68(0x30, 0, extraSize + 0x30, 1, 0xFF, 1);
    if (record == 0) {
        return 0;
    }
    if (func_151ACB38(actor, (s8 *)record + 0x18) == 0) {
        effectNodeDestroyFree((u8 *)record);
        return 0;
    }
    *(void **)((u8 *)record + 0x1C) = actor;
    *(u8 *)((u8 *)record + 0x20) = *(u8 *)((u8 *)actor + 0x3B);
    *(s32 *)((u8 *)record + 0x24) = ((s32)actor - (s32)&actors) / 0x32C;
    *(f32 *)((u8 *)record + 0x28) = radius;
    *(s32 *)((u8 *)record + 0x10) = 1;
    *(s32 *)((u8 *)record + 0x14) = 0;
    return record;
}
s32 func_151ACB38(void *actor, s8 *matchedOut) {
    u8 result;

    result = 0;
    if (*(u8 *)((u8 *)actor + 0x3B) == 1) {
        *(u8 *)matchedOut = 1;
        result = 1;
    }
    return result;
}
void actorCurveFollowPlace(s32 arg0);

/* Residual: the reference spills arg0 to 0x18(sp) in the jal delay slot. */
typedef struct Game1D9F10ModelState {
    u8 pad0[0x9C];
    void *model;
} Game1D9F10ModelState;

typedef struct Game1D9F10ModelHolder {
    u8 pad0[0x31C];
    Game1D9F10ModelState *nested;
} Game1D9F10ModelHolder;

typedef struct Game1D9F10Owner {
    u8 pad0[0x1C];
    Game1D9F10ModelHolder *actor;
} Game1D9F10Owner;

void actorCurveFollowUpdate(Game1D9F10Owner *record) {
    void *model = record->actor->nested->model;

    if (model != 0) {
        actorCurveFollowPlace((s32)record);
    }
    if (record) { // FAKE: dead test keeps record live and homed across the call (target stores it in the jal delay slot; natural form 1, variants.py best 1)
    }
}
void func_151ACB94(s32 record, s32 arg1, u8 arg2) {
    effectOwnerLinkMessage(arg1, arg2, record + 0x1C, record + 0x20, record);
}
typedef struct Game1D9F10LinePoint {
    f32 x, y, z;
    f32 vx, vy, vz;
} Game1D9F10LinePoint;

typedef struct Game1D9F10LineVertex {
    s16 ob[3];
    s16 flag;
    s16 tc[2];
    u8 color[4];
} Game1D9F10LineVertex;

typedef struct Game1D9F10LineTexture {
    u8 pad0[6];
    u16 width;
    u16 height;
    u8 padA[2];
} Game1D9F10LineTexture;

typedef struct Game1D9F10Line {
    u8 pad0[0x14];
    f32 x;
    f32 top;
    f32 z;
    u8 pad20[4];
    f32 bottom;
    u8 pad28[4];
    f32 length;
    u8 pad30[4];
    f32 inverseLength;
    Game1D9F10LinePoint *points;
    f32 step;
    u16 texture;
    u8 count;
    u8 pad43;
    s32 field44;
    Game1D9F10LineVertex *vertices;
    f32 field4C;
    u8 pad50[2];
    s16 field52;
} Game1D9F10Line;

void *func_10022EC0(void *, const void *, u32);
void *func_10003C40(s32, s32, s32, s32);
extern Game1D9F10LineTexture effectTextureDescriptors[];
extern s32 currentLevel;

#if 0 /* CONKER_DEFERRED_CANDIDATE func_151ACBD4 CURRENT (15046) */
Game1D9F10Line *func_151ACBD4(void *arg0, s32 arg1) {
    Game1D9F10Line *line;
    s32 i;
    s32 x;
    s32 top;
    s32 z;
    s32 bottom;
    s32 shift;
    s32 r, g, b;
    Game1D9F10LineTexture *texture;
    s32 quarter;
    s32 buffer;
    s32 row;
    s32 t;

    line = func_15167A68(currentLevel == 0x2C ? 0x4E : 0x2F, 0, arg1 + 0x58, 1, 0xFF, 1);
    if (line == NULL) {
        return NULL;
    }
    func_10022EC0((u8 *)line + 0x10, arg0, 0x24);
    line->inverseLength = 1.0f / line->length;
    line->field44 = 0;
    line->field52 = 0;
    line->points = func_10003C40(0x1E0, 1, 0, 0);
    x = line->x;
    top = line->top;
    z = line->z;
    bottom = line->bottom;
    line->count = 20;
    for (i = 0; i < 20; i++) {
        line->points[i].x = x;
        line->points[i].y = (top - bottom) * i / 19 + bottom;
        line->points[i].z = z;
        line->points[i].vx = 0.0f;
        line->points[i].vy = 0.0f;
        line->points[i].vz = 0.0f;
    }
    line->step = (f32)(top - bottom) / 19;
    line->vertices = func_10003C40(0xA00, 1, 2, 0);
    if (currentLevel == 0xB) {
        line->texture = 0x37;
        shift = 4;
    } else {
        line->texture = 0x36;
        shift = 5;
    }
    r = 0xFF;
    g = 0xFF;
    if (currentLevel == 0x39) {
        r = 0x58;
        g = 0x4B;
        b = 0x2C;
    } else {
        b = 0xFF;
    }
    texture = &effectTextureDescriptors[line->texture];
    quarter = texture->width >> 2;
    for (buffer = 0; buffer < 2; buffer++) {
        t = 0x100;
        for (row = 0; row < 20; row++) {
            line->vertices[buffer * 80 + row * 4 + 0].flag = 0;
            line->vertices[buffer * 80 + row * 4 + 0].tc[0] = (0 * quarter + 0x100) << 5;
            line->vertices[buffer * 80 + row * 4 + 0].tc[1] = t << shift;
            line->vertices[buffer * 80 + row * 4 + 0].color[0] = r;
            line->vertices[buffer * 80 + row * 4 + 0].color[1] = g;
            line->vertices[buffer * 80 + row * 4 + 0].color[2] = b;
            line->vertices[buffer * 80 + row * 4 + 0].color[3] = 0xFF;
            line->vertices[buffer * 80 + row * 4 + 1].flag = 0;
            line->vertices[buffer * 80 + row * 4 + 1].tc[0] = (1 * quarter + 0x100) << 5;
            line->vertices[buffer * 80 + row * 4 + 1].tc[1] = t << shift;
            line->vertices[buffer * 80 + row * 4 + 1].color[0] = r;
            line->vertices[buffer * 80 + row * 4 + 1].color[1] = g;
            line->vertices[buffer * 80 + row * 4 + 1].color[2] = b;
            line->vertices[buffer * 80 + row * 4 + 1].color[3] = 0xFF;
            line->vertices[buffer * 80 + row * 4 + 2].flag = 0;
            line->vertices[buffer * 80 + row * 4 + 2].tc[0] = (2 * quarter + 0x100) << 5;
            line->vertices[buffer * 80 + row * 4 + 2].tc[1] = t << shift;
            line->vertices[buffer * 80 + row * 4 + 2].color[0] = r;
            line->vertices[buffer * 80 + row * 4 + 2].color[1] = g;
            line->vertices[buffer * 80 + row * 4 + 2].color[2] = b;
            line->vertices[buffer * 80 + row * 4 + 2].color[3] = 0xFF;
            line->vertices[buffer * 80 + row * 4 + 3].flag = 0;
            line->vertices[buffer * 80 + row * 4 + 3].tc[0] = (3 * quarter + 0x100) << 5;
            line->vertices[buffer * 80 + row * 4 + 3].tc[1] = t << shift;
            line->vertices[buffer * 80 + row * 4 + 3].color[0] = r;
            line->vertices[buffer * 80 + row * 4 + 3].color[1] = g;
            line->vertices[buffer * 80 + row * 4 + 3].color[2] = b;
            line->vertices[buffer * 80 + row * 4 + 3].color[3] = 0xFF;
            t += texture->height - 1;
        }
    }
    line->field4C = 0.0f;
    return line;
}
#endif /* CONKER_DEFERRED_CANDIDATE func_151ACBD4 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_1D9F10/func_151ACBD4.s")
#pragma GLOBAL_ASM("asm/nonmatchings/game_1D9F10/func_151AD174.s")

#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>

struct GameC2350Texture;
struct GameC2350Sprite;
Gfx *spriteLoadTextureRegion(Gfx *, struct GameC2350Texture *, s32, struct GameC2350Sprite *, s32, s32, s32, s32, s32, s32, s32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
extern u8 drawBufferIndex;
extern s32 textureLutMode;

Gfx *func_151AD92C(Gfx *gdl, Game1D9F10Line *line, s32 arg2) {
    s32 pad0;
    s32 i;
    s32 count;
    s32 width;
    s32 tstep;
    s32 shift;

    count = line->count;
    width = effectTextureDescriptors[line->texture].width;
    tstep = effectTextureDescriptors[line->texture].height - 1;
    if (line->texture == 0x36) {
        shift = 5;
    } else {
        shift = 4;
    }
    for (i = 0; i < count; i++) {
        f32 dx;
        f32 dy = 0.0f; // FAKE: dead initializer numbers dy's uopt candidate before the y/z loads (adjsave tie: dy f2, loads f12/f14)
        f32 dz;
        f32 x;
        f32 y;
        f32 z;
        Game1D9F10LinePoint *p;
        f32 len;
        f32 inv;
        f32 nx;
        f32 ny;
        f32 nz;
        s32 pad;

        p = &line->points[i];
        x = p->x;
        y = p->y;
        z = p->z;
        if (i != count - 1) {
            dx = p[1].x - p->x;
            dy = p[1].y - p->y;
            dz = p[1].z - p->z;
        } else {
            dy = 1.0f;
            dx = 0.0f;
            dz = 0.0f;
        }
        len = sqrtf(dz * dz + -dy * -dy);
        if (len != 0.0f) {
            nx = 0.0f;
            inv = 1.0f / len;
            ny = dz * inv;
            nz = -dy * inv;
        } else {
            nx = 100.0f;
            ny = 0.0f;
            nz = 0.0f;
        }
        nx *= 4.0f;
        ny *= 4.0f;
        nz *= 4.0f;
        line->vertices[(drawBufferIndex * count + i) * 4 + 0].ob[0] = x + nx;
        line->vertices[(drawBufferIndex * count + i) * 4 + 0].ob[1] = y + ny;
        line->vertices[(drawBufferIndex * count + i) * 4 + 0].ob[2] = z + nz;
        line->vertices[(drawBufferIndex * count + i) * 4 + 2].ob[0] = x - nx;
        line->vertices[(drawBufferIndex * count + i) * 4 + 2].ob[1] = y - ny;
        line->vertices[(drawBufferIndex * count + i) * 4 + 2].ob[2] = z - nz;
        len = sqrtf(-dy * -dy + dx * dx);
        if (len != 0.0f) {
            nz = 0.0f;
            inv = 1.0f / len;
            nx = -dy * inv;
            ny = dx * inv;
        } else {
            nx = 1.0f;
            nz = 1.0f;
            ny = 0.0f;
        }
        nx *= 4.0f;
        ny *= 4.0f;
        nz *= 4.0f;
        line->vertices[(drawBufferIndex * count + i) * 4 + 1].ob[0] = x + nx;
        line->vertices[(drawBufferIndex * count + i) * 4 + 1].ob[1] = y + ny;
        line->vertices[(drawBufferIndex * count + i) * 4 + 1].ob[2] = z + nz;
        line->vertices[(drawBufferIndex * count + i) * 4 + 3].ob[0] = x - nx;
        line->vertices[(drawBufferIndex * count + i) * 4 + 3].ob[1] = y - ny;
        line->vertices[(drawBufferIndex * count + i) * 4 + 3].ob[2] = z - nz;
    }
    gSPSetGeometryMode(gdl++, G_CULL_BACK);
    gSPClearGeometryMode(gdl++, G_CULL_FRONT);
    gSPTexture(gdl++, 0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON);
    gDPPipeSync(gdl++);
    gdl = spriteLoadTextureRegion(gdl, (struct GameC2350Texture *)&effectTextureDescriptors[line->texture], 0, NULL, 0, 0, 0, 0, 0x100, 0x100, 0x3E);
    gDPSetCombineMode(gdl++, G_CC_MODULATERGBA, G_CC_MODULATERGBA);
    gDPSetOtherMode(gdl++, textureLutMode | 0x80000 | 0x2000 | 0xC00 | 0xF, G_AC_NONE | G_ZS_PIXEL | G_RM_AA_ZB_OPA_SURF | G_RM_AA_ZB_OPA_SURF2);
    for (i = 0; i < count - 1; i++) {
        gSPVertex(gdl++, &line->vertices[(drawBufferIndex * count + i) * 4], 8, 0);
        gSP1Triangle(gdl++, 0, 1, 4, 0);
        gSP1Triangle(gdl++, 1, 5, 4, 0);
        gSP1Triangle(gdl++, 1, 2, 5, 0);
        gSP1Triangle(gdl++, 2, 6, 5, 0);
        gSP1Triangle(gdl++, 2, 3, 7, 0);
        gSP1Triangle(gdl++, 2, 7, 6, 0);
        gSPModifyVertex(gdl++, 0, G_MWO_POINT_ST, (((width + 0x100) << 5) << 16) | ((0x100 + i * tstep) << shift));
        gSPModifyVertex(gdl++, 4, G_MWO_POINT_ST, (((width + 0x100) << 5) << 16) | ((0x100 + (i + 1) * tstep) << shift));
        gSP1Triangle(gdl++, 3, 0, 7, 0);
        gSP1Triangle(gdl++, 0, 4, 7, 0);
        if (i == 0) {
            gSP1Triangle(gdl++, 2, 1, 0, 0);
            gSP1Triangle(gdl++, 3, 2, 0, 0);
        }
    }
    return gdl;
}
typedef struct Game1D9F10MotionKey {
    f32 x, y, z;
    u8 other[12];
} Game1D9F10MotionKey;
typedef struct Game1D9F10MotionModel {
    u8 pad00[0x38];
    Game1D9F10MotionKey *keys;
    f32 spacing;
    u8 pad40[2];
    u8 count;
} Game1D9F10MotionModel;
typedef struct {
    u8 pad0[0x98];
    u8 active_type;
    u8 pad99[3];
    Game1D9F10MotionModel *model;
    f32 progress;
    u8 padA4[0xA];
    u8 frame;
} Game1D9F10NestedState;

typedef struct {
    u8 pad0[0x14];
    f32 x, y, z;
    u8 pad20[0x2FC];
    Game1D9F10NestedState *nested;
} Game1D9F10Actor;

typedef struct {
    u8 pad0[0x1B];
    u8 type;
} Game1D9F10Event;

s32 func_151ACB38(void *, s8 *);
void func_151AE0E4(void *, u8);
void func_151AE264(void *);

void func_151AE06C(Game1D9F10Actor *actor, Game1D9F10Event *event) {
    s8 matched;
    u8 type;
    s32 active_type;

    if (func_151ACB38(actor, &matched) != 0) {
        type = event->type;
        active_type = actor->nested->active_type;
        if (active_type == 0) {
            func_151AE0E4(actor, type);
            return;
        }
        if ((type - active_type) == 0) {
            return;
        }
        func_151AE264(actor);
        func_151AE0E4(actor, type);
    }
}
void *effectNodeFindById(u8);
void curveProgressFromY(void *, void *, f32, f32, f32);
extern f32 D_800A9290;

void func_151AE0E4(void *actor, u8 type) {
    u8 *record;
    f32 point[3];
    u32 point_index;
    f32 dist;
    s32 count;
    s32 index;

    record = effectNodeFindById(type);
    if (record == 0) {
        for (;;) {
        }
    }
    if (*(s16 *)(record + 0x52) != 0 ||
        *(u8 *)((u8 *)actor + 0x1CA) == 0 ||
        *(u8 *)((u8 *)actor + 0x104) != 0) {
        return;
    }
    curveProgressFromY(*(u8 **)((u8 *)actor + 0x31C) + 0xA0, record,
                   *(f32 *)((u8 *)actor + 0x14),
                   *(f32 *)((u8 *)actor + 0x18),
                   *(f32 *)((u8 *)actor + 0x1C));
    count = 140.0f / *(f32 *)(record + 0x3C);
    index = *(f32 *)(*(u8 **)((u8 *)actor + 0x31C) + 0xA0) *
            (f32)(record[0x42] - count - 1);
    point_index = index * 0x18;
    point[0] = *(f32 *)((u32)*(u8 **)(record + 0x38) + point_index);
    point[1] = *(f32 *)((u32)*(u8 **)(record + 0x38) + point_index + 4U);
    point[2] = *(f32 *)((u32)*(u8 **)(record + 0x38) + point_index + 8U);
    dist = (point[0] - *(f32 *)((u8 *)actor + 0x14)) * (point[0] - *(f32 *)((u8 *)actor + 0x14)) +
           (point[1] - *(f32 *)((u8 *)actor + 0x18)) * (point[1] - *(f32 *)((u8 *)actor + 0x18)) +
           (point[2] - *(f32 *)((u8 *)actor + 0x1C)) * (point[2] - *(f32 *)((u8 *)actor + 0x1C));
    if (D_800A9290 < dist) {
        return;
    }
    (*(u8 **)((u8 *)actor + 0x31C))[0x98] = type;
    *(s8 *)((u8 *)actor + 0x8A) = 0x12;
    *(u8 **)(*(u8 **)((u8 *)actor + 0x31C) + 0x9C) = record;
    *(void **)(record + 0x44) = actor;
}
extern f32 D_800A9294;

void func_151AE264(void *actor) {
    f32 temp_fv0;
    void *temp_v0;

    temp_v0 = *(void **)(*(u8 **)((u8 *)actor + 0x31C) + 0x9C);
    temp_fv0 = *(f32 *)((u8 *)actor + 0x3C) * D_800A9294;
    *(f32 *)((u8 *)temp_v0 + 0x4C) = temp_fv0;
    *(s8 *)((u8 *)temp_v0 + 0x50) = *(u16 *)((u8 *)actor + 0x76) >> 8;
    *(u8 *)((u8 *)temp_v0 + 0x51) = *(u8 *)(*(u8 **)((u8 *)actor + 0x31C) + 0xAE);
    *(s16 *)((u8 *)temp_v0 + 0x52) = 0x14;
    *(s32 *)((u8 *)temp_v0 + 0x44) = 0;
    *(s8 *)(*(u8 **)((u8 *)actor + 0x31C) + 0x98) = 0;
    *(void **)(*(u8 **)((u8 *)actor + 0x31C) + 0x9C) = 0;
}
typedef struct {
    f32 field_0;
    f32 field_4;
    u8 pad_8[0x10];
} Game1D9F10CurvePoint;

typedef struct {
    u8 pad_0[0x38];
    Game1D9F10CurvePoint *points;
    u8 pad_3C[6];
    u8 count;
} Game1D9F10Curve;

void curveProgressFromY(void *progressOut, void *arg1, f32 x, f32 y, f32 z) {
    Game1D9F10Curve *curve = arg1;
    s32 count;
    s32 last;
    s32 upper;
    s32 i;

    count = curve->count;
    i = 0;
    last = count - 1;
    upper = count - 2;
    if (last > 0) {
        Game1D9F10CurvePoint *point = curve->points;

        for (;;) {
            if (y <= point->field_4) {
                break;
            }
            i++;
            point++;
            if (i == last) {
                break;
            }
        }
    }
    if (i >= upper) {
        *(f32 *)progressOut = 1.0f;
        return;
    }
    if (i == 0) {
        *(f32 *)progressOut = 0.0f;
        return;
    }
    {
        Game1D9F10CurvePoint *point = &curve->points[i];
        f32 span = point->field_4 - point[-1].field_4;

        if (span != 0.0f) {
            span = (y - point[-1].field_4) / span;
        } else {
            span = 0.0f;
        }
        *(f32 *)progressOut = (f32)(i - 1) / (f32)(count - 3) + span / (f32)last;
    }
}
s32 actorFacingByteAngle(u16 *);

void actorCurveFollowPlace(s32 record) {
    f32 oldZ;
    f32 oldY;
    f32 oldX;
    f32 z;
    f32 y;
    f32 x;
    f32 radius;
    f32 progress;
    Game1D9F10NestedState *state;
    Game1D9F10Actor *actor;
    Game1D9F10MotionModel *model;
    u8 angle;
    f32 cosine;
    f32 sine;
    f32 fraction;
    s32 reserve;

    actor = ((Game1D9F10Record *)record)->field1C;
    model = actor->nested->model;
    angle = actorFacingByteAngle((u16 *)actor) - 0x80;
    cosine = byteAngleSin(angle - 0x40);
    sine = byteAngleSin(angle);
    state = actor->nested;
    radius = ((Game1D9F10Record *)record)->field28;
    oldX = actor->x;
    progress = state->progress;
    oldY = actor->y;
    oldZ = actor->z;
    reserve = 140.0f / model->spacing;
    {
        s32 frame;
        s32 pad;
        f32 first[3];
        f32 next[3];

        frame = (model->count - reserve - 1) * progress;
        state->frame = frame;
        fraction = (model->count - reserve - 1) * progress - frame;
        first[0] = model->keys[frame].x;
        first[1] = model->keys[frame].y;
        first[2] = model->keys[frame].z;
        next[0] = model->keys[frame + 1].x;
        next[1] = model->keys[frame + 1].y;
        next[2] = model->keys[frame + 1].z;
        x = first[0] + (next[0] - first[0]) * fraction;
        y = first[1] + (next[1] - first[1]) * fraction;
        z = first[2] + (next[2] - first[2]) * fraction;
        x += radius * cosine;
        z += radius * sine;
    }
    actor->x = (x - oldX) + oldX;
    actor->y = (y - oldY) + oldY;
    actor->z = (z - oldZ) + oldZ;
}
extern s32 D_800A9270[];
extern void *effectListHeads[][104];

void *effectNodeFindById(u8 id) {
    u8 i;
    void *node;

    for (i = 0; i < 2; i++) {
        u8 j;

        for (j = 0; j < 2; j++) {
            node = effectListHeads[j][D_800A9270[i]];
            while (node != 0) {
                void *next;

                next = *(void **)((u8 *)node + 8);
                if (id == *(u8 *)((u8 *)node + 0x10)) {
                    return node;
                }
                node = next;
            }
        }
    }
    return 0;
}
void func_151AE640(void *node, void *payload, u8 message) {
    if (message == 0) {
        s32 id = *(s32 *)payload;

        if (id == *(s32 *)((u8 *)node + 0x44)) {
            *(s32 *)((u8 *)node + 0x44) = 0;
        }
    } else if (message == 0x2D) {
        if (*(s32 *)payload == *(s32 *)((u8 *)node + 0x44)) {
            *(s32 *)((u8 *)node + 0x44) = *(s32 *)((u8 *)payload + 4);
        } else if (*(s32 *)((u8 *)payload + 4) == *(s32 *)((u8 *)node + 0x44)) {
            *(s32 *)((u8 *)node + 0x44) = *(s32 *)payload;
        }
    }
}
