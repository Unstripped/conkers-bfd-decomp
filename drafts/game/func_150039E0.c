// func_150039E0 (src/game/game_30E90.c): stage 5: full=12 text=11 reloc=1 shape=9 (741/741, frame 0xB8, s0-s7/fp and all temp slots match; reloc=1 is D_800DBED0+16 vs D_800DBEE0, same address; 1 FAKE: a dead early 'type = records[i].type;' gives the type load an earlier candidate bit than the origin cvt so spilltemps puts the cvt at 0x54). D10W rules: (1) loop2 'if (baseVertices == NULL) continue;' (Q1374: continue path -> LFTR drops i, offset IV + per-path bound rebuild), (2) a counter shared by several loops outranks their IV pointers (j v0/v1 swaps): own counter k per search loop, (3) a constant compared in an earlier loop joins one function-wide live range: displayList==1 test moves to another class via u32 field -> loop2's 1 colours s1, (4) type = records[i].type in asset path (t1, no ring temp), (5) store order = symmetric with sibling arm (unk9C before vertexCount; asset vertexCount before baseVertices; effectFlags before resource=0), (6) origin chain after spin chain. Open (10 lines): prologue lui between divu/mflo (as1probe scans 20-90: no single edit), loop-1 head needs no .noalias on lw placedObjects (delete it = target), behavior lw into local then copy (ours E then copy)
/* Draft for func_150039E0 (game_30E90.c), stage 5: 741/741 insns, frame 0xB8, s0-s7/fp, temp slots match.
 * Remaining 10 text lines: prologue `lui v1` (la D_800DBF00) between divu and mflo in the target;
 * loop-1 head `lw v0,0(s3)` before `move s4,zero` with `sw zero,0x84(sp)` in the bne slot (the target's
 * as1 treats that placedObjects load as aliasing $sp: deleting uopt's `.noalias $19,$sp` gives it);
 * behavior load: target `lw v1; sltu v1; beqz; move v0,v1` (local first, compare copy) vs ours
 * `lw v0; ...; move v1,v0` with the same v0/v1 roles everywhere else. Reloc-only: the LFTR end pointer
 * D_800DBED0+16 is D_800DBEE0 in expected/.
 */
typedef struct D10QRecord {
    /* 0x00 */ s16 position[3];
    /* 0x06 */ s16 rotation[3];
    /* 0x0C */ s32 model;
    /* 0x10 */ s32 type;
    /* 0x14 */ u32 behavior;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ u8 pad1C[4];
    /* 0x20 */ f32 scale[3];
    /* 0x2C */ u8 enabled;
    /* 0x2D */ u8 unk2D;
    /* 0x2E */ u16 cullRadiusX;
    /* 0x30 */ u16 cullRadiusY;
    /* 0x32 */ u8 flags;
    /* 0x33 */ u8 id;
    /* 0x34 */ u8 disabled;
    /* 0x35 */ u8 pad35[3];
    /* 0x38 */ s32 unk38;
    /* 0x3C */ u8 stateFlags;
    /* 0x3D */ u8 pad3D;
    /* 0x3E */ u16 effectFlags;
    /* 0x40 */ u16 drawDistance;
    /* 0x42 */ u8 pad42[2];
} D10QRecord;

typedef struct D10QObject {
    /* 0x00 */ f32 rotation[3];
    /* 0x0C */ s32 resource;
    /* 0x10 */ s16 position[3];
    /* 0x16 */ u16 vertexCount;
    /* 0x18 */ f32 verticalOffset;
    /* 0x1C */ u32 displayList;
    /* 0x20 */ Vtx *vertices[2];
    /* 0x28 */ Vtx *baseVertices;
    /* 0x2C */ f32 scale[3];
    /* 0x38 */ s32 update;
    /* 0x3C */ s32 unk3C;
    /* 0x40 */ s32 unk40;
    /* 0x44 */ s32 unk44;
    /* 0x48 */ u8 pad48[4];
    /* 0x4C */ u8 enabled;
    /* 0x4D */ u8 unk4D;
    /* 0x4E */ u8 attachKind;
    /* 0x4F */ u8 flags;
    /* 0x50 */ u16 cullRadiusX;
    /* 0x52 */ u16 cullRadiusY;
    /* 0x54 */ s16 type;
    /* 0x56 */ u8 pad56[4];
    /* 0x5A */ s16 origin[3];
    /* 0x60 */ f32 spin[3];
    /* 0x6C */ u16 effectFlags;
    /* 0x6E */ u8 disabled;
    /* 0x6F */ u8 updateFlags;
    /* 0x70 */ u8 stateFlags;
    /* 0x71 */ u8 index;
    /* 0x72 */ u8 id;
    /* 0x73 */ u8 unk73;
    /* 0x74 */ u16 unk74;
    /* 0x76 */ u8 pad76[2];
    /* 0x78 */ s32 actorCallback;
    /* 0x7C */ s32 effectScale;
    /* 0x80 */ s32 groupState;
    /* 0x84 */ s32 unk84;
    /* 0x88 */ u16 nearFadeDistance;
    /* 0x8A */ u8 alpha;
    /* 0x8B */ u8 playerAlpha[4];
    /* 0x8F */ u8 pad8F;
    /* 0x90 */ u16 drawDistance;
    /* 0x92 */ u8 acceptsNonPlayers;
    /* 0x93 */ u8 pad93;
    /* 0x94 */ s32 unk94;
    /* 0x98 */ s32 unk98;
    /* 0x9C */ s32 unk9C;
} D10QObject;

typedef struct D10QBehavior {
    s32 update;
    s32 actorCallback;
    s32 acceptsNonPlayers;
} D10QBehavior;

typedef struct D10QModelInfo {
    u8 enabled;
    u8 unk1;
    s16 cullRadiusY;
    s16 cullRadiusX;
    u16 drawDistance;
    u8 flags;
    u8 stateFlags;
    u16 effectFlags;
} D10QModelInfo;

typedef struct D10QResource {
    s32 displayList;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    u8 pad14[0x14];
    Vtx vertices[1];
} D10QResource;

typedef struct D10QAssetEntry {
    D10QResource *asset;
    s32 present;
} D10QAssetEntry;

s32 func_1502B7F0(void **, s32, ...);
s32 func_1502B6BC(u32 *, s32, s32 *, s32, ...);
void *func_10003C40(s32, s32, s32, s32);
s32 placedObjectChooseId(s32);
void placedObjectUpdateBoundRadius(void *, s32);
s32 textureResourceLoadDisplayList(s32, s32, s32, s32, void *);
void displayListRelocateMatrices(s8 *, s32);
extern s32 placedObjects;
extern s32 placedObjectCount;
extern s32 groupedPlacedObjectCount;
extern u32 *placedObjectActorMasks;
extern D10QAssetEntry *levelAssetEntries;
extern D10QBehavior D_80088C90[];
extern D10QModelInfo D_800A26C0[];
extern u16 D_800BE2A0;
extern u16 D_800BE2A2;
extern u16 D_800BE2A4;
extern s32 D_800DBED0[4];
extern s32 D_800DBEE0;
extern s32 D_800DBEE4;
extern s32 D_800DBEF8;
extern s32 D_800DBEFC;
extern u8 D_800DBF00;
extern u8 D_800DBF88;

void func_150039E0(s32 arg0, s32 arg1) {
    s32 i;
    s32 j;
    s32 type;
    u32 status;
    s32 found;
    D10QRecord *recordsA;
    D10QRecord *recordsB;
    D10QResource *resource;
    D10QObject *object;
    D10QRecord *records;
    s32 k;
    s8 hasSpecial;
    s32 isSpecial;
    D10QResource *asset;
    u32 behavior;

    D_800DBF88 = 0xFF;
    recordsA = NULL;
    recordsB = NULL;
    hasSpecial = 0;
    D_800BE2A0 = D_800BE2A2 = D_800BE2A4 = 0;
    D_800DBF00 = func_1502B7F0((void **)&recordsA, 2, 0xB, arg0) / sizeof(D10QRecord);
    placedObjectCount = D_800DBF00;
    groupedPlacedObjectCount = func_1502B7F0((void **)&recordsB, 3, 0xC, arg0, 2) / sizeof(D10QRecord);
    placedObjectCount += groupedPlacedObjectCount;
    placedObjects = (s32)func_10003C40(placedObjectCount * sizeof(D10QObject), 1, 2, 0);
    if (placedObjects == 0) {
        placedObjectCount = 0;
        groupedPlacedObjectCount = 0;
        D_800DBF00 = 0;
        return;
    }
    records = recordsA;
    for (i = 0; i < placedObjectCount; i++) {
        found = 0;
        isSpecial = 0;
        if (i == D_800DBF00) {
            records = &recordsB[-i];
        }
        object = i + (D10QObject *)placedObjects;
        object->position[0] = records[i].position[0];
        object->position[1] = records[i].position[1];
        object->position[2] = records[i].position[2];
        object->rotation[0] = records[i].rotation[0];
        object->rotation[1] = records[i].rotation[1];
        object->rotation[2] = records[i].rotation[2];
        object->scale[0] = records[i].scale[0];
        object->scale[1] = records[i].scale[1];
        object->scale[2] = records[i].scale[2];
        object->displayList = records[i].model;
        object->stateFlags = records[i].stateFlags & 0xFFF7;
        object->nearFadeDistance = 0;
        object->disabled = records[i].disabled;
        object->unk3C = records[i].unk18;
        type = records[i].type; // FAKE: dead; numbers the records[i].type load before the origin cvt (temp slot 0x54)
        behavior = records[i].behavior;
        if (behavior < 0xFFFF) {
            if (records[i].behavior == 0x28 || records[i].behavior == 0x42) {
                object->stateFlags |= 4;
                hasSpecial = 1;
            }
            object->update = D_80088C90[records[i].behavior].update;
            object->actorCallback = D_80088C90[records[i].behavior].actorCallback;
            object->acceptsNonPlayers = D_80088C90[records[i].behavior].acceptsNonPlayers;
            if (records[i].behavior == 0x16) {
                isSpecial = 1;
            }
        } else {
            object->update = behavior;
            object->actorCallback = 0;
        }
        object->unk40 = records[i].unk38;
        object->effectScale = 0;
        object->groupState = 0;
        object->unk84 = 0;
        object->unk74 = 0;
        object->attachKind = 0;
        object->effectFlags = 0;
        object->unk73 = 4;
        object->spin[0] = object->spin[1] = object->spin[2] = 0;
        object->origin[0] = object->origin[1] = object->origin[2] = object->verticalOffset = 0.0f;
        object->alpha = 0xFF;
        object->playerAlpha[0] = object->playerAlpha[1] = object->playerAlpha[2] = object->playerAlpha[3] = 0xFF;
        object->index = i;
        object->unk94 = 0;
        object->unk98 = 0;
        if (object->displayList == 0) {
            type = records[i].type;
            for (j = D_800DBF00; j < i; j++) {
                if (records[j].model == records[i].model && records[j].type == records[i].type &&
                    ((D10QObject *)placedObjects)[j].displayList != 0) {
                    found = j + 1;
                    break;
                }
            }
            if (found == 0) {
                resource = (D10QResource *)func_1502B6BC(&status, 0, NULL, 2, 3, type);
                object->resource = (s32)resource;
            }
            if (found != 0) {
                object->baseVertices = ((D10QObject *)placedObjects)[found - 1].baseVertices;
                object->displayList = ((D10QObject *)placedObjects)[found - 1].displayList;
                object->unk9C = ((D10QObject *)placedObjects)[found - 1].unk9C;
                object->vertexCount = ((D10QObject *)placedObjects)[found - 1].vertexCount;
                object->unk44 = ((D10QObject *)placedObjects)[found - 1].unk44;
            } else {
                object->baseVertices = resource->vertices;
                object->displayList = resource->displayList;
                object->unk9C = resource->unk8;
                object->vertexCount = (Vtx *)object->displayList - object->baseVertices;
                object->unk44 = resource->unk10;
            }
            if (i >= D_800DBF00) {
                object->enabled = D_800A26C0[type].enabled;
                object->unk4D = D_800A26C0[type].unk1;
                object->cullRadiusX = D_800A26C0[type].cullRadiusX;
                object->cullRadiusY = D_800A26C0[type].cullRadiusY;
                object->flags = D_800A26C0[type].flags;
                object->stateFlags = D_800A26C0[type].stateFlags & ~8;
                object->effectFlags = D_800A26C0[type].effectFlags;
                if (hasSpecial != 0) {
                    object->stateFlags |= 4;
                }
                object->drawDistance = D_800A26C0[type].drawDistance;
                object->id = records[i].id;
            } else {
                object->cullRadiusX = records[i].cullRadiusX;
                object->cullRadiusY = records[i].cullRadiusY;
                object->flags = records[i].flags;
                object->enabled = records[i].enabled;
                object->unk4D = records[i].unk2D;
                object->drawDistance = records[i].drawDistance;
                if (records[i].id != 0) {
                    object->id = records[i].id;
                } else {
                    object->id = placedObjectChooseId(1);
                }
            }
            if (type == 0x71) {
                object->unk40 = 0xE;
            }
            if (object->update != 0 || isSpecial != 0) {
                if (object->disabled == 0) {
                    object->updateFlags = 0xF;
                } else {
                    object->updateFlags = 0;
                }
            } else {
                object->updateFlags = 0x80;
            }
            object->type = type;
        } else {
            object->type = records[i].type | 0x8000;
            if (object->displayList == 1 || object->displayList == 2) {
                for (k = 0; k < i; k++) {
                    if (records[k].model == records[i].model && records[k].type == records[i].type &&
                        ((D10QObject *)placedObjects)[k].displayList != 0) {
                        found = k + 1;
                        break;
                    }
                }
                if (found == 0) {
                    type = records[i].type;
                    asset = levelAssetEntries[type].asset;
                    object->vertexCount = ((u32)asset->displayList - (u32)asset->vertices) >> 4;
                    object->baseVertices = asset->vertices;
                    object->unk44 = asset->unk10;
                    object->unk9C = asset->unk8;
                } else {
                    object->vertexCount = ((D10QObject *)placedObjects)[found - 1].vertexCount;
                    object->baseVertices = ((D10QObject *)placedObjects)[found - 1].baseVertices;
                    object->unk44 = ((D10QObject *)placedObjects)[found - 1].unk44;
                    object->unk9C = ((D10QObject *)placedObjects)[found - 1].unk9C;
                }
                if (object->displayList == 2) {
                    object->updateFlags = 0;
                } else {
                    object->updateFlags = 0x80;
                }
                if (found == 0) {
                    object->displayList = asset->displayList;
                } else {
                    object->displayList = ((D10QObject *)placedObjects)[found - 1].displayList;
                }
                object->effectFlags = records[i].effectFlags;
                object->resource = 0;
            }
            object->cullRadiusX = records[i].cullRadiusX;
            object->cullRadiusY = records[i].cullRadiusY;
            object->flags = records[i].flags;
            object->enabled = records[i].enabled;
            object->unk4D = records[i].unk2D;
            object->drawDistance = records[i].drawDistance;
            if (records[i].id != 0) {
                object->id = records[i].id;
            } else {
                object->id = placedObjectChooseId(1);
            }
        }
        placedObjectUpdateBoundRadius(object, (s32)(records + i));
        if (object->update == 0 && isSpecial == 0) {
            object->updateFlags |= 0x20;
        }
        if (found == 0) {
            textureResourceLoadDisplayList(object->displayList, 0, 1, 0x3F, NULL);
            displayListRelocateMatrices((s8 *)object->displayList, (s32)resource);
        }
    }
    for (i = 0; i < placedObjectCount; i++) {
        object = i + (D10QObject *)placedObjects;
        if (object->baseVertices == NULL) {
            continue;
        }
        if ((object->stateFlags & 1) == 1) {
            object->vertices[0] = func_10003C40(object->vertexCount * sizeof(Vtx), 1, 2, 0);
            object->vertices[1] = func_10003C40(object->vertexCount * sizeof(Vtx), 1, 2, 0);
        } else {
            object->vertices[0] = object->vertices[1] = object->baseVertices;
        }
        if (object->baseVertices != object->vertices[0]) {
            for (j = 0; j < object->vertexCount; j++) {
                object->vertices[0][j] = object->baseVertices[j];
            }
            if (object->vertices[0] != object->vertices[1]) {
                for (k = 0; k < object->vertexCount; k++) {
                    object->vertices[1][k] = object->baseVertices[k];
                }
            }
        }
    }
    D_800DBEE0 = (s32)func_10003C40(placedObjectCount * 0x40, 1, 2, 0);
    D_800DBEE4 = (s32)func_10003C40(placedObjectCount * 0x40, 1, 2, 0);
    D_800DBEF8 = (s32)func_10003C40(placedObjectCount * 4, 1, 0, 0);
    D_800DBEFC = (s32)func_10003C40(placedObjectCount, 1, 0, 0);
    for (i = 0; i < 4; i++) {
        D_800DBED0[i] = (s32)func_10003C40(placedObjectCount * 4, 1, 0, 0);
    }
    placedObjectActorMasks = func_10003C40(placedObjectCount * 4, 1, 0, 0);
    for (i = 0; i < placedObjectCount; i++) {
        placedObjectActorMasks[i] = 0;
    }
    for (i = D_800DBF00; i < placedObjectCount; i++) {
        if (((D10QObject *)placedObjects)[i].id == 0) {
            ((D10QObject *)placedObjects)[i].id = placedObjectChooseId(0);
        }
    }
}
