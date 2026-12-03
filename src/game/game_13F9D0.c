#include "types.h"
#include <PR/gbi.h>
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_13F9D0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_complete_code_selected_segments.md
 *
 * TODO: Implement these source-unit functions:
 * - func_15112A80
 * - func_15114A1C
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct D2B3Limits {
    f32 rateTrack;
    f32 rateIdle;
    f32 maxStep;
    f32 yawMax;
    f32 yawMin;
    f32 yawMargin;
    f32 pitchMax;
    f32 pitchMin;
    f32 pitchMargin;
    f32 restYaw;
    f32 restPitch;
    f32 range;
    u16 soundId;
    u16 soundDelay;
} D2B3Limits;

typedef struct D2B3Head {
    f32 pitch;
    f32 yaw;
    u8 pad8[8];
    s16 pos[3];
    u8 pad16[0x26];
    D2B3Limits *limits;
} D2B3Head;

/* One entry of the placed-object pool (stride 0xA0). */
typedef struct PlacedObject {
    /* 0x00 */ f32 rotationXDegrees;
    /* 0x04 */ f32 rotationYDegrees;
    /* 0x08 */ f32 rotationZDegrees;
    /* 0x0C */ u8 pad0C[4];
    /* 0x10 */ s16 position[3];
    /* 0x16 */ u8 pad16[2];
    /* 0x18 */ f32 verticalOffset;
    /* 0x1C */ s32 displayList;
    /* 0x20 */ s32 matrices[2];
    /* 0x28 */ u8 pad28[4];
    /* 0x2C */ f32 scaleX;
    /* 0x30 */ f32 scaleY;
    /* 0x34 */ f32 scaleZ;
    /* 0x38 */ void (*update)(struct PlacedObject *);
    /* 0x3C */ u8 pad3C[0x10];
    /* 0x4C */ u8 enabled;
    /* 0x4D */ u8 pad4D;
    /* 0x4E */ u8 attachKind;
    /* 0x4F */ u8 flags;
    /* 0x50 */ u16 cullRadiusX;
    /* 0x52 */ u16 cullRadiusY;
    /* 0x54 */ u8 pad54[6];
    /* 0x5A */ s16 origin[3];
    /* 0x60 */ f32 spinX;
    /* 0x64 */ f32 spinY;
    /* 0x68 */ f32 spinZ;
    /* 0x6C */ u16 effectFlags;
    /* 0x6E */ u8 disabled;
    /* 0x6F */ u8 updateFlags;
    /* 0x70 */ u8 stateFlags;
    /* 0x71 */ u8 pad71;
    /* 0x72 */ u8 id;
    /* 0x73 */ u8 pad73[5];
    /* 0x78 */ void (*actorCallback)(struct PlacedObject *, struct127 *);
    /* 0x7C */ s32 effectScale;
    /* 0x80 */ s32 groupState;
    /* 0x84 */ u8 pad84[4];
    /* 0x88 */ u16 nearFadeDistance;
    /* 0x8A */ u8 alpha;
    /* 0x8B */ u8 playerAlpha[4];
    /* 0x8F */ u8 pad8F;
    /* 0x90 */ u16 drawDistance;
    /* 0x92 */ u8 acceptsNonPlayers;
    /* 0x93 */ u8 pad93;
    /* 0x94 */ void *effectNode;
    /* 0x98 */ u8 pad98[8];
} PlacedObject;

typedef f32 Matrix4[4][4];

typedef struct PlacedObjectDrawEntry {
    u16 objectIndex;
    u16 value;
} PlacedObjectDrawEntry;

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
f32 fabsf(f32);
#pragma intrinsic(fabsf)
f32 func_150484A0(f32, f32);
f32 angleDeltaDegrees(f32, f32);
void func_10010F30(s32, s32, s32, s32, s32);
extern struct127 actors[];
extern f32 radiansToDegrees, D_800A2F54, headPlayerDistanceSq;
extern s32 placedObjectCount;
extern PlacedObject *placedObjects;
extern s32 maxPlayerIndex;
extern u8 drawBufferIndex;

void func_15112520(D2B3Head *head) {
    f32 dx, dy, dz, absDelta;
    f32 pitch, yaw;
    f32 delta, rate;
    D2B3Limits *lim;
    s32 volume;
    static s16 headSoundCountdown = 0;

    lim = head->limits;
    dx = actors[0].x_position - head->pos[0];
    dy = (actors[0].y_position + 65.0f) - head->pos[1];
    dz = actors[0].z_position - head->pos[2];
    headPlayerDistanceSq = dx * dx + dy * dy + dz * dz;
    if (lim->range * lim->range < headPlayerDistanceSq) {
        pitch = lim->restPitch;
        yaw = lim->restYaw;
        if (pitch < 0.0f) {
            pitch += 360.0f;
        }
        rate = lim->rateIdle;
    } else {
        yaw = func_150484A0(dx, dz);
        pitch = func_150484A0(dy, sqrtf(dx * dx + dz * dz));
        dx = radiansToDegrees; // FAKE: dx reused as the radians-to-degrees scale so it keeps its FPU register
        yaw = yaw * dx;
        pitch = pitch * dx;
        if (pitch < 0.0f) {
            pitch += 360.0f;
        } else if (pitch >= 360.0f) {
            pitch -= 360.0f;
        }
        if (yaw < 0.0f) {
            yaw += 360.0f;
        } else if (yaw >= 360.0f) {
            yaw -= 360.0f;
        }
        delta = angleDeltaDegrees(lim->restYaw, yaw);
        if (pitch > 180.0f) {
            pitch -= 360.0f;
        }
        if (lim->yawMax + lim->yawMargin < delta || delta < lim->yawMin - lim->yawMargin) {
            yaw = lim->restYaw;
            pitch = lim->restPitch;
            rate = lim->rateIdle;
        } else {
            rate = lim->rateTrack;
            delta = delta < lim->yawMin ? lim->yawMin : (lim->yawMax < delta ? lim->yawMax : delta);
            yaw = lim->restYaw + delta;
            if (yaw < 0.0f) {
                yaw += 360.0f;
            } else if (yaw >= 360.0f) {
                yaw -= 360.0f;
            }
            if (lim->pitchMax + lim->pitchMargin < pitch || pitch < lim->pitchMin - lim->pitchMargin) {
                pitch = 0.0f;
            } else {
                pitch = pitch < lim->pitchMin ? lim->pitchMin : (lim->pitchMax < pitch ? lim->pitchMax : pitch);
            }
        }
        if (pitch < 0.0f) {
            pitch += 360.0f;
        }
    }
    delta = angleDeltaDegrees(head->yaw, yaw);
    absDelta = fabsf(delta);
    if (lim->maxStep < absDelta) {
        delta = (delta < 0.0f ? -1.0f : 1.0f) * lim->maxStep;
    }
    head->yaw = head->yaw + delta * rate;
    if (headSoundCountdown == 0 && absDelta > 4.0f) {
        headSoundCountdown = -1;
    }
    if (head->yaw < 0.0f) {
        head->yaw += 360.0f;
    } else if (head->yaw >= 360.0f) {
        head->yaw -= 360.0f;
    }
    delta = angleDeltaDegrees(head->pitch, 360.0f - pitch);
    head->pitch = head->pitch + delta * rate;
    if (headSoundCountdown == 0 && fabsf(delta) > 4.0f) {
        headSoundCountdown = -1;
    }
    if (head->pitch < 0.0f) {
        head->pitch += 360.0f;
    } else if (head->pitch >= 360.0f) {
        head->pitch -= 360.0f;
    }
    if (headSoundCountdown == -1 && lim->soundDelay != 0) {
        headSoundCountdown = lim->soundDelay;
        volume = 32000.0f - headPlayerDistanceSq * D_800A2F54;
        if (volume > 0) {
            func_10010F30(lim->soundId, 0x7D00, 0x40, 0, 0);
        }
    } else if (headSoundCountdown > 0) {
        headSoundCountdown--;
    }
}

s32 func_150A6360(void *, void *, f32, f32, f32, f32, f32, f32);
s32 cutsceneObjectHasTrack(s32, s32);
s32 func_150859AC(s16, s16);
s32 func_1503F800(void *, s16, s16, s32, s32);
extern PlacedObjectDrawEntry **viewDrawLists[];
extern u16 D_800DBEE8[];
extern Matrix4 viewFloatMatrices[];
extern u8 D_800C35EA;
extern u8 cutsceneUntrackedObjectsActive;
extern u8 *renderViews;
extern struct108 *cameras;
extern s32 frameTicks;
extern f32 farClipDistance;

void func_15112A80(s32 arg0) {
    s32 view;
    s32 i;
    PlacedObject *obj;
    s32 range;
    s32 depths[16];
    s32 pad9C;
    s32 visibleMask;
    s32 end;
    s32 start;
    s32 clear;
    s32 pad88;
    s32 slot;
    s32 groupInfo;

    for (view = 0; view <= maxPlayerIndex; view++) {
        void *renderView = renderViews + view * 0x180;

        if (func_150859AC(view, 0) == 0) {
            continue;
        }
        D_800DBEE8[view] = 0;
        clear = ~(1 << view);
        for (i = 0; i < placedObjectCount;) {
            groupInfo = placedObjects[i].stateFlags;
            end = i;
            end += groupInfo >> 4;
            visibleMask = 0;
            start = i;
            for (; i <= end; i++) {
                obj = &placedObjects[i];
                obj->updateFlags &= clear;
                if (obj->disabled == 1) {
                    continue;
                }
                if (obj->stateFlags & 8) {
                    continue;
                }
                if (!(obj->flags & 1)) {
                    continue;
                }
                if (obj->alpha == 0) {
                    continue;
                }
                if ((&cutsceneUntrackedObjectsActive)[arg0] == 0 && (&D_800C35EA)[arg0] == 1 &&
                    cutsceneObjectHasTrack(i, arg0) == 0) {
                    continue;
                }
                if (((&D_800C35EA)[arg0] != 1 || cutsceneObjectHasTrack(i, arg0) == 0) &&
                    (obj->effectFlags & 0x100) &&
                    func_1503F800(obj->pad98, obj->position[0], obj->position[2], view, 0) != 0) {
                    continue;
                }
                slot = i - start;
                if (cameras[view].playerData->aimMode != 0) {
                    range = farClipDistance;
                } else if (obj->drawDistance == 0) {
                    range = farClipDistance;
                } else if (obj->drawDistance == 1) {
                    range = 40000;
                } else {
                    range = obj->drawDistance;
                }
                depths[slot] = func_150A6360(renderView, viewFloatMatrices[view], obj->position[0],
                                             obj->position[1] + obj->verticalOffset, obj->position[2],
                                             obj->cullRadiusX, obj->cullRadiusY, range);
                if (depths[slot] < 0) {
                    depths[slot] = -depths[slot];
                }
                if (depths[slot] == 0) {
                    obj->playerAlpha[view] = 0;
                    continue;
                }
                if (range < depths[slot]) {
                    obj->playerAlpha[view] = 0;
                    continue;
                }
                if (depths[slot] < range - 200) {
                    s32 step = frameTicks * 10;

                    if (obj->nearFadeDistance != 0) {
                        if (depths[slot] < obj->nearFadeDistance) {
                            if (step < obj->playerAlpha[view]) {
                                obj->playerAlpha[view] -= step;
                            } else {
                                obj->playerAlpha[view] = 0;
                            }
                        } else if (obj->playerAlpha[view] < 255 - step) {
                            obj->playerAlpha[view] += step;
                        } else {
                            obj->playerAlpha[view] = 255;
                        }
                        if (obj->playerAlpha[view] == 0) {
                            continue;
                        }
                    } else {
                        obj->playerAlpha[view] = 255;
                    }
                } else {
                    s32 alpha;

                    alpha = ((range - depths[slot]) * 255) / 200;
                    if (alpha >= 256) {
                        alpha = 255;
                    }
                    obj->playerAlpha[view] = alpha;
                }
                visibleMask |= 1 << view;
            }
            if (visibleMask != 0) {
                for (i = start; i <= end; i++) {
                    slot = i - start;
                    placedObjects[i].updateFlags |= 1 << view;
                    (*viewDrawLists[view])[D_800DBEE8[view]].objectIndex = i;
                    (*viewDrawLists[view])[D_800DBEE8[view]].value = depths[slot];
                    D_800DBEE8[view]++;
                }
            }
        }
    }
}

void placedObjectsMarkUpdatable(void) {
    s32 index;

    for (index = 0; index < placedObjectCount; index++) {
        placedObjects[index].updateFlags &= ~0x40;
        if (((placedObjects[index].updateFlags & 0xF) || ((placedObjects[index].stateFlags & 4) == 4)) &&
            placedObjects[index].update != NULL) {
            placedObjects[index].updateFlags |= 0x40;
        }
    }
}

Gfx *func_151733D8(Gfx *, s32);
Gfx *func_1515E544(Gfx *, s32, u8, u8, void *);
Gfx *placedObjectDraw(Gfx *, PlacedObject *, Mtx *, s32, s32, s32);
extern Mtx **placedObjectMatrixBuffers[];
extern u8 identityMtx;
extern u8 D_800D9BD0[];
extern s32 D_800D9E10[];
extern u8 D_800D9E20;
extern u8 D_800D9E21;

void func_150A7790(Matrix4, Mtx *);
void func_150A7B80(Mtx *);
void func_150A7CB0(Matrix4, f32, f32, f32);
void func_150A7A48(Matrix4, Matrix4, Matrix4);
void func_150A8050(Matrix4, f32, f32, f32);
void func_150442C0(Matrix4, f32, f32, f32);
void placedObjectBuildTransform(Matrix4, PlacedObject *);
extern Matrix4 D_800DBF08[];

void placedObjectsBuildMatrices(void) {
    s32 index;
    PlacedObject *object;
    s32 attachKind;
    Matrix4 matrix;
    struct127 *actor;
    s32 view;
    f32 (*parent)[4];
    s32 pad;
    f32 translation[3];
    s32 pad2[4];

    for (view = 0; view <= maxPlayerIndex; view++) {
        if (func_150859AC(view, 0) == 0) {
            continue;
        }
        for (index = 0; index < D_800DBEE8[view]; index++) {
            object = &placedObjects[(*viewDrawLists[view])[index].objectIndex];
            if ((object->stateFlags & 1) == 1) {
                func_150A7B80(*placedObjectMatrixBuffers[drawBufferIndex] + (*viewDrawLists[view])[index].objectIndex);
                continue;
            }
            attachKind = object->attachKind;
            if (attachKind == 3) {
                continue;
            }
            if (attachKind < 3) {
                placedObjectBuildTransform(matrix, object);
                func_150A7790(matrix, *placedObjectMatrixBuffers[drawBufferIndex] + (*viewDrawLists[view])[index].objectIndex);
            } else if (attachKind > 100 && attachKind < 125) {
                actor = (struct127 *)((attachKind - 100) * sizeof(struct127) + (s32)actors); // FAKE: integer-address actor pointer; &actors[attachKind - 100] and actors + (attachKind - 100) fold -100 * 0x32C into the load displacements
                if (actor->matrices == NULL) {
                    func_150A7CB0(matrix, object->scaleX, object->scaleY, object->scaleZ);
                    matrix[3][0] = actor->x_position;
                    matrix[3][1] = actor->y_position;
                    matrix[3][2] = actor->z_position;
                    func_150A7790(matrix, *placedObjectMatrixBuffers[drawBufferIndex] + (*viewDrawLists[view])[index].objectIndex);
                } else {
                    translation[0] = translation[2] = 0.0f;
                    translation[1] = (s16)actor->attachedObjectYOffset;
                    parent = (f32 (*)[4])actor->matrices;
                    func_150A7CB0(matrix, object->scaleX, object->scaleY, object->scaleZ);
                    matrix[3][0] = parent[3][0];
                    matrix[3][1] = parent[3][1];
                    matrix[3][2] = parent[3][2];
                    func_150442C0(matrix, translation[0], translation[1], translation[2]);
                    object->position[0] = matrix[3][0];
                    object->position[1] = matrix[3][1];
                    object->position[2] = matrix[3][2];
                    func_150A7790(matrix, *placedObjectMatrixBuffers[drawBufferIndex] + (*viewDrawLists[view])[index].objectIndex);
                }
            } else {
                func_150A7790(D_800DBF08[drawBufferIndex], *placedObjectMatrixBuffers[drawBufferIndex] + (*viewDrawLists[view])[index].objectIndex);
            }
        }
    }
}


Gfx *placedObjectsDrawView(Gfx *gdl, s32 pass, s16 view) {
    s32 pad;
    s32 passFlags;
    s32 index;

    if (pass == 0) {
        passFlags = 0;
    } else {
        passFlags = 0x10;
    }
    gdl = func_151733D8(gdl, 0);
    { Gfx *command = gdl++; command->words.w0 = 0xD9A3FFFF; command->words.w1 = 0; }
    { Gfx *command = gdl++; command->words.w0 = 0xD9FFFFFF; command->words.w1 = 0x20000; }
    gdl = func_1515E544(gdl, D_800D9E10[view], D_800D9E20, D_800D9E21,
                        D_800D9BD0 + view * 0x10 + drawBufferIndex * 8);
    for (index = 0; index < D_800DBEE8[view]; index++) {
        gdl = placedObjectDraw(
            gdl,
            &placedObjects[(*viewDrawLists[view])[index].objectIndex],
            *placedObjectMatrixBuffers[drawBufferIndex] + (*viewDrawLists[view])[index].objectIndex,
            view, (*viewDrawLists[view])[index].value, passFlags);
    }
    { Gfx *command = gdl++; command->words.w0 = 0xDA380003; command->words.w1 = (u32)&identityMtx; }
    { Gfx *command = gdl++; command->words.w0 = 0xD9AFFDFF; command->words.w1 = 0; }
    { Gfx *command = gdl++; command->words.w0 = 0xD9FFFFFF; command->words.w1 = 0x20000; }
    return gdl;
}

Gfx *func_1511FC2C(Gfx *, f32, f32, f32, f32, s32);
Gfx *func_1511FC44(Gfx *, f32, f32, f32, s32);
Gfx *func_1510CDB8(Gfx *, s32, s32, s32);
Gfx *placedObjectEmitTextureBindings(Gfx *, PlacedObject *);
Gfx *func_150CF5E8(Gfx *);
Gfx *func_150A50C0(s32, Gfx *, Matrix4, s32, s32, s32);
extern u8 D_80083D40[];
extern u8 D_80083EC0[];
extern Gfx *gfxListBuffers[];
extern s32 gfxListCommandLimit;

Gfx *placedObjectDraw(Gfx *gdl, PlacedObject *object, Mtx *mtx, s32 view, s32 unused, s32 passFlags) {
    s32 alpha;
    Gfx *start;
    s32 overflow;
    u16 flags;

    start = gdl;
    if (object->playerAlpha[view] == 0xFF && object->alpha == 0xFF) {
        alpha = 0xFF;
    } else {
        alpha = (object->playerAlpha[view] * object->alpha) / 255;
        if (alpha == 0) {
            return gdl;
        }
    }
    if (alpha == 0xFF) {
        if (passFlags == (object->flags & 0x10)) {
            return gdl;
        }
    } else if (passFlags != 0) {
        return gdl;
    }
    flags = object->effectFlags;
    if (object->effectFlags != 0) { // FAKE: re-read of effectFlags beside the local copy
        if (flags & 1) {
            gdl = func_1511FC2C(gdl, object->position[0], object->position[1] + object->verticalOffset, object->position[2], object->rotationYDegrees, view);
        } else if (flags & 0x10) {
            gdl = func_1511FC2C(gdl, object->position[0], object->position[1] + object->verticalOffset, object->position[2], object->effectScale, view);
        } else if (flags & 0x20) {
            gdl = func_1511FC44(gdl, object->position[0], object->position[1] + object->verticalOffset, object->position[2], view);
        }
    }
    { Gfx *command = gdl++; command->words.w0 = 0xE7000000; command->words.w1 = 0; }
    if (alpha < 0xFF) {
        { Gfx *command = gdl++; command->words.w0 = 0xDB060020; command->words.w1 = (u32)D_80083D40; }
    } else {
        { Gfx *command = gdl++; command->words.w0 = 0xDB060020; command->words.w1 = (u32)D_80083EC0; }
    }
    if ((object->flags & 2) == 2) {
        { Gfx *command = gdl++; command->words.w0 = 0xD9FFFFFF; command->words.w1 = 0x400000; }
    } else {
        { Gfx *command = gdl++; command->words.w0 = 0xD9BFFFFF; command->words.w1 = 0; }
    }
    { Gfx *command = gdl++; command->words.w0 = 0xD9FFFFFF; command->words.w1 = 0x20000; }
    gdl = placedObjectEmitTextureBindings(func_1510CDB8(gdl, 0xFF, alpha, view), object);
    if (passFlags == 0) {
        { Gfx *command = gdl++; command->words.w0 = 0xD9FFFFFF; command->words.w1 = 0x110000; }
    }
    { Gfx *command = gdl++; command->words.w0 = 0xDB060004; command->words.w1 = object->matrices[drawBufferIndex]; }
    { Gfx *command = gdl++; command->words.w0 = 0xDA380003; command->words.w1 = (u32)mtx; }
    { Gfx *command = gdl++; command->words.w0 = 0xD9F7FFFF; command->words.w1 = 0; }
    if (object->effectFlags & 0x200) {
        gdl = func_150CF5E8(gdl);
    }
    if ((object->stateFlags & 2) == 2) {
        gdl = func_150A50C0(object->displayList, gdl, viewFloatMatrices[view], 0, 0, object->matrices[drawBufferIndex] + 0xFF000000);
    } else {
        { Gfx *command = gdl++; command->words.w0 = 0xDE000000; command->words.w1 = object->displayList; }
    }
    { Gfx *command = gdl++; command->words.w0 = 0xD9EEFFFF; command->words.w1 = 0;
      command = gdl++; command->words.w0 = 0xE7000000; command->words.w1 = 0; }
    overflow = (gfxListCommandLimit < (gdl - gfxListBuffers[drawBufferIndex])) ? 1 : 0;
    if (overflow != 0) {
        return start;
    }
    return gdl;
}
void *func_1510D970(s32, PlacedObject *, s32, s32, s32);

void placedObjectsUpdateEffects(void) {
    s32 player;
    s32 blocked;
    s32 index;
    s32 active;
    void *effectNode;
    PlacedObject *object;

    for (index = 0; index < placedObjectCount; index++) {
        blocked = 0;
        object = &placedObjects[index];
        for (player = 0; player < maxPlayerIndex; player++) {
            if ((func_150859AC(player, 0) == 0) || (object->playerAlpha[player] != 0)) {
                continue;
            }
            blocked = 1;
            break;
        }
        if ((object->stateFlags & 8) || (object->enabled == 0) || ((object->flags & 0x10) == 0x10) ||
            (blocked != 0) ||
            ((cutsceneUntrackedObjectsActive == 0) && (D_800C35EA == 1) && (cutsceneObjectHasTrack(index, 0) == 0)) ||
            !(object->flags & 1)) {
            active = 0;
        } else {
            active = 1;
        }
        if (active != 0) {
            if (object->effectNode == NULL) {
                object->effectNode = func_1510D970(1, object, 0, 1, 0);
            }
        } else {
            effectNode = object->effectNode;
            if (effectNode != NULL) {
                effectNodeDestroy(effectNode);
                object->effectNode = NULL;
            }
        }
    }
}
extern s32 descriptorGroupCount;
extern s32 groupedPlacedObjectCount;

typedef struct Game13F9D0Group {
    u16 unk0;
    u16 count;
    s32 unk4;
    u16 entries[8];
} Game13F9D0Group;

extern Game13F9D0Group *descriptorGroups;

void placedObjectsRunUpdates(s32 unused) {
    s16 originX;
    s16 originY;
    s16 originZ;
    s32 count;
    s32 groupState;
    s32 i;
    s32 j;
    s32 entry;
    PlacedObject *object;

    count = placedObjectCount - groupedPlacedObjectCount;
    originX = 0;
    originY = 0;
    originZ = 0;
    groupState = 0;
    for (i = 0; i < count; i++) {
        object = &placedObjects[i];
        if (((object->updateFlags & 0x40) == 0x40) && (object->disabled == 0)) {
            object->update(object);
        }
    }
    for (i = 0; i < descriptorGroupCount; i++) {
        if ((descriptorGroups[i].entries[0] >> 12) == 2) {
            for (j = 0; j < descriptorGroups[i].count; j++) {
                entry = descriptorGroups[i].entries[j];
                if ((entry >> 12) == 2) {
                    object = &placedObjects[entry & 0xFFF];
                    if (((object->updateFlags & 0x40) == 0x40) && (object->disabled == 0)) {
                        if (j != 0) {
                            object->origin[0] = originX;
                            object->origin[1] = originY;
                            object->origin[2] = originZ;
                            object->groupState = groupState;
                        }
                        object->update(object);
                    }
                    if (j == 0) {
                        originX = object->origin[0];
                        originY = object->origin[1];
                        originZ = object->origin[2];
                        groupState = object->groupState;
                    }
                }
            }
        }
    }
}

extern u32 *placedObjectActorMasks;

/* Semantic role: placed_object_test_actor_mask.
 * Require flag 0x80; -1 accepts that flag without consulting the actor mask.
 * See docs/evidence/assets/naming/placed_object_helper_semantics.md.
 */
s32 placedObjectTestActorMask(PlacedObject *placedObject, s32 actorIndexOrAny) {
    if (placedObject->flags & 0x80) {
        if (actorIndexOrAny == -1) {
            return 1;
        }
        if (placedObjectActorMasks[placedObject - placedObjects] &
            (1 << actorIndexOrAny)) {
            return 1;
        }
    }
    return 0;
}
/* Semantic role: placed_object_first_actor_mask_index.
 * Require flag 0x80 and scan bits 0..31; zero also represents no set bit.
 * See docs/evidence/assets/naming/placed_object_helper_semantics.md.
 */
s32 placedObjectFirstActorMaskIndex(PlacedObject *placedObject) {
    s32 actorIndex;

    actorIndex = 0;
    if (placedObject->flags & 0x80) {
        for (; actorIndex < 32; actorIndex++) {
            if (placedObjectActorMasks[placedObject - placedObjects] & (1U << actorIndex)) {
                return actorIndex;
            }
        }
    }
    return 0;
}
void placedObjectCarryActor(struct127 *, s32);

void placedObjectsDispatchActorCallbacks(void) {
    s32 index;
    s32 bit;
    struct127 *actor;

    for (index = 0; index < placedObjectCount; index++) {
        if (placedObjectActorMasks[index] != 0) {
            for (bit = 0; bit < 25 && placedObjectActorMasks[index] != 0; bit++) {
                if (placedObjectActorMasks[index] & (1 << bit)) {
                    placedObjectActorMasks[index] ^= 1 << bit;
                    actor = &actors[bit];
                    if (placedObjects[index].actorCallback != NULL &&
                        (placedObjects[index].acceptsNonPlayers != 0 || actor->playerIndex != 0xFF)) {
                        placedObjects[index].actorCallback(&placedObjects[index], actor);
                    }
                    if ((placedObjects[index].flags & 4) == 4 &&
                        !(placedObjects[index].flags & 8)) {
                        placedObjectCarryActor(actor, index);
                    }
                }
            }
            placedObjects[index].flags &= ~0x8C;
        }
    }
}

void func_15048190(Matrix4, f32, f32, f32, f32);
void matrixTransformPoint(Matrix4, f32, f32, f32, f32 *, f32 *, f32 *);

void placedObjectMovePoint(s32 objectIndex, f32 *x, f32 *y, f32 *z) {
    f32 dx;
    f32 dy;
    f32 dz;
    f32 rx;
    f32 ry;
    f32 rz;
    Matrix4 matrix;
    Matrix4 rotation;
    f32 axes[3][3];

    axes[0][0] = 1.0f;
    axes[0][1] = 0.0f;
    axes[0][2] = 0.0f;
    axes[1][0] = 0.0f;
    axes[1][1] = 1.0f;
    axes[1][2] = 0.0f;
    axes[2][0] = 0.0f;
    axes[2][1] = 0.0f;
    axes[2][2] = 1.0f;
    dx = *x - placedObjects[objectIndex].position[0];
    dy = *y - placedObjects[objectIndex].position[1];
    dz = *z - placedObjects[objectIndex].position[2];
    if (placedObjects[objectIndex].rotationXDegrees != 0.0f) {
        func_15048190(matrix, placedObjects[objectIndex].rotationXDegrees, 1.0, 0.0, 0.0); // FAKE: double literals so the 1.0 and 0.0 constants are not shared with the axes initialisers
        matrixTransformPoint(matrix, axes[1][0], axes[1][1], axes[1][2], &axes[1][0], &axes[1][1], &axes[1][2]);
        matrixTransformPoint(matrix, axes[2][0], axes[2][1], axes[2][2], &axes[2][0], &axes[2][1], &axes[2][2]);
    }
    if (placedObjects[objectIndex].rotationZDegrees != 0.0f) {
        func_15048190(matrix, placedObjects[objectIndex].rotationZDegrees, axes[2][0], axes[2][1], axes[2][2]);
        matrixTransformPoint(matrix, axes[1][0], axes[1][1], axes[1][2], &axes[1][0], &axes[1][1], &axes[1][2]);
        matrixTransformPoint(matrix, axes[0][0], axes[0][1], axes[0][2], &axes[0][0], &axes[0][1], &axes[0][2]);
    }
    if (placedObjects[objectIndex].rotationYDegrees != 0.0f) {
        func_15048190(matrix, placedObjects[objectIndex].rotationYDegrees, axes[1][0], axes[1][1], axes[1][2]);
        matrixTransformPoint(matrix, axes[0][0], axes[0][1], axes[0][2], &axes[0][0], &axes[0][1], &axes[0][2]);
        matrixTransformPoint(matrix, axes[2][0], axes[2][1], axes[2][2], &axes[2][0], &axes[2][1], &axes[2][2]);
    }
    func_15048190(matrix, placedObjects[objectIndex].spinX, axes[0][0], axes[0][1], axes[0][2]);
    func_15048190(rotation, placedObjects[objectIndex].spinZ, axes[2][0], axes[2][1], axes[2][2]);
    func_150A7A48(matrix, rotation, matrix);
    func_15048190(rotation, placedObjects[objectIndex].spinY, axes[1][0], axes[1][1], axes[1][2]);
    func_150A7A48(matrix, rotation, matrix);
    matrixTransformPoint(matrix, dx, dy, dz, &rx, &ry, &rz);
    rx = placedObjects[objectIndex].origin[0] + (rx - dx);
    ry = placedObjects[objectIndex].origin[1] + (ry - dy);
    rz = placedObjects[objectIndex].origin[2] + (rz - dz);
    *x += rx;
    *y += ry;
    *z += rz;
}

extern f32 D_800A2F60;
extern u16 actorPlacedObjectIndexPlusOne[];

void placedObjectCarryActor(struct127 *actor, s32 objectIndex) {
    if (actor == NULL || objectIndex >= placedObjectCount) {
        return;
    }
    placedObjectMovePoint(objectIndex, &actor->x_position, &actor->y_position, &actor->z_position);
    actor->movingAngle += placedObjects[objectIndex].spinY * D_800A2F60;
    if ((actor->unk137 != 0) && ((objectIndex + 1) == actorPlacedObjectIndexPlusOne[actor - actors])) {
        actor->unk7A = actor->movingAngle;
    }
}


/* Semantic role: placed_object_build_orientation.
 * Compose placement-derived X/Y/Z rotations, expressed in degrees.
 * See docs/evidence/assets/naming/placed_object_helper_semantics.md.
 */
void placedObjectBuildOrientation(Matrix4 orientation, PlacedObject *object) {
    Matrix4 xzRotation;

    func_150A8050(orientation, 0.0f, object->rotationYDegrees, 0.0f);
    func_150A8050(xzRotation, object->rotationXDegrees, 0.0f, object->rotationZDegrees);
    func_150A7A48(xzRotation, orientation, orientation);
}

/* Semantic role: placed_object_build_transform.
 * Add the vertical offset to Y; pass the placement scale floats to the scale matrix.
 * See docs/evidence/assets/naming/placed_object_helper_semantics.md.
 */
void placedObjectBuildTransform(Matrix4 transform, PlacedObject *placedObject) {
    Matrix4 scaleMatrix;

    placedObjectBuildOrientation(transform, placedObject);
    transform[3][0] = placedObject->position[0];
    transform[3][1] = placedObject->position[1] + placedObject->verticalOffset;
    transform[3][2] = placedObject->position[2];
    func_150A7CB0(scaleMatrix, placedObject->scaleX, placedObject->scaleY, placedObject->scaleZ);
    func_150A7A48(scaleMatrix, transform, transform);
}
/* Semantic role: placed_object_find_by_id.
 * Return the first matching object address; zero ID or no match returns zero.
 * See docs/evidence/assets/naming/placed_object_helper_semantics.md.
 */
void *placedObjectFindById(u8 objectId) {
    s32 index;

    if (objectId == 0) {
        return NULL;
    }
    for (index = 0; index < placedObjectCount; index++) {
        if (objectId == placedObjects[index].id) {
            return &placedObjects[index];
        }
    }
    return NULL;
}
/* Call context: func_10004074: unique active project prototype */
void func_10004074(s32);
extern s32 D_800DBEF8;
extern s32 D_800DBEFC;

#pragma GLOBAL_ASM("asm/nonmatchings/game_13F9D0/func_15114A1C.s")

void placedObjectDelete(u32 index) {
    u32 groupedStart;

    if (index < placedObjectCount) {
        if (placedObjects[index].effectNode != NULL) {
            effectNodeDestroy(placedObjects[index].effectNode);
            placedObjects[index].effectNode = NULL;
        }
        placedObjects[index].stateFlags |= 8;
        placedObjects[index].disabled = 1;
    }
    index = placedObjectCount - 1; // FAKE: the parameter is reused as the trailing-object cursor; a separate local changes the register allocation
    groupedStart = placedObjectCount - groupedPlacedObjectCount;
    while (placedObjectCount != 0 && (placedObjects[index].stateFlags & 8)) {
        if (index >= groupedStart && groupedPlacedObjectCount != 0) {
            groupedPlacedObjectCount--;
        } else {
            groupedStart--;
        }
        placedObjectCount--;
        index--;
    }
}

typedef struct Game13F9D0SoundEntry {
    u8 pad0[0x10];
    s16 x;
    s16 y;
    s16 z;
    u8 pad16[0x5E];
    u16 sound;
} Game13F9D0SoundEntry;

typedef struct Game13F9D0SoundVoice {
    u8 pad0[2];
    s16 x;
    s16 y;
    s16 z;
    u8 pad8[0x10];
    Game13F9D0SoundEntry *owner;
    s32 positioned;
} Game13F9D0SoundVoice;

s32 func_15114CC4(Game13F9D0SoundVoice *voice, s32 unused1, s32 *forceUpdate, s32 unused3) {
    Game13F9D0SoundEntry *owner;

    owner = voice->owner;
    if ((owner != 0) && ((*forceUpdate != 0) || (voice->positioned == 0))) {
        voice->positioned = 1;
        voice->x = owner->x;
        voice->y = owner->y;
        voice->z = owner->z;
        return 0;
    }
    return 1;
}

u16 func_10010E78(u16, s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
void func_100111C8(u16);
void func_1001123C(u16);
s32 func_1001147C(u16);

void func_15114D24(Game13F9D0SoundEntry *emitter, s32 soundId, s32 volume,
                   s16 nearDistance, s32 farDistance, s32 flags) {
    u16 sound;

    if ((flags & 1) && (emitter->sound != 0) && (func_1001147C(emitter->sound) == soundId)) {
        return;
    }
    if (soundId == -1) {
        if (emitter->sound != 0) {
            func_100111C8(emitter->sound);
            emitter->sound = 0;
        }
        return;
    }
    if (flags & 8) {
        sound = 0;
    } else {
        sound = emitter->sound;
    }
    if (flags & 4) {
        func_10010E78(sound, soundId, volume, 0, 0, -1, emitter->x, emitter->y, emitter->z, nearDistance, (s16)farDistance);
        if (!(flags & 8)) {
            emitter->sound = 0;
        }
    } else if (flags & 2) {
        if (sound != 0) {
            func_1001123C(sound);
            sound = 0;
        }
        emitter->sound = func_10010E78(sound, soundId, volume, 0, 0, -1, emitter->x, emitter->y, emitter->z, nearDistance, (s16)farDistance);
    } else {
        if (sound != 0) {
            func_1001123C(sound);
        }
        emitter->sound = func_1000FA64(soundId, emitter->x, emitter->y, emitter->z, volume, (s16)farDistance, nearDistance,
                                       func_15114CC4, (s32)emitter, 0, 0, 0);
    }
}

extern s32 func_1001001C(s32 (*callback)(Game13F9D0SoundVoice *, s32, s32 *, s32), s32 emitter, s32 arg2, s32 arg3, s32 arg4);

void func_15114F04(s32 emitter, s32 arg1, s32 arg2) {
    func_1001001C(func_15114CC4, emitter, 0, arg1, arg2);
}
/* Call context: func_150AD770: unique active project prototype */
void func_150AD770(void);
extern s32 activityCode;
extern s32 currentLevel;
typedef struct {
    s32 a;
    s32 b;
    s32 c;
} Game13F9D0PtrTriple;

extern Game13F9D0PtrTriple *D_800DBDD8[];
extern s32 slotTriangleCount[];
extern s32 D_800DBF9C;
extern s32 D_800DBFA0;
extern s32 D_800DBFA4;

void func_15114F44(s32 arg0, s32 arg1, s32 arg2) {
    s32 i;
    s32 j;
    Game13F9D0PtrTriple *triangles;

    if ((currentLevel == 0x12) || (currentLevel == 0x36) || (currentLevel == 0x13)) {
        for (i = 0; i < 2; i++) {
            triangles = D_800DBDD8[i];
            for (j = 0; j < slotTriangleCount[i]; j++) {
                if (((triangles[j].a & 0xF0000000) != 0x80000000) ||
                    ((triangles[j].b & 0xF0000000) != 0x80000000) ||
                    ((triangles[j].c & 0xF0000000) != 0x80000000) ||
                    (triangles[j].a & 3) || (triangles[j].b & 3) || (triangles[j].c & 3)) {
                    activityCode = 0x0C00005A;
                    func_150AD770();
                }
            }
        }
        D_800DBF9C = arg0;
        D_800DBFA0 = arg1;
        D_800DBFA4 = arg2;
    }
}
