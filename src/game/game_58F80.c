#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_58F80.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_core_state_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_1502C408
 * - func_1502D824
 * - func_1502DB84
 * - func_1502DF38
 * - func_1502E4C4
 * - func_1502F01C
 * - func_1502F9FC
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct { u32 first, second; } Game58F80Command;
typedef struct {
    s32 active;
    u8 model, kind;
    u8 pad6[0x17E];
    u32 flags;
    u8 pad188[0x1A4];
} Game58F80DrawActor;
extern u8 actors;
extern u32 activityCode;
extern u32 D_80084160[], D_80084190[];
void *func_1502C408(void *, s32);
s32 func_1502C974(s32, s32, s32, s32, s32);
void *func_150368C4(s32, s32, s32);
s32 func_15030E08(s32, s32, s32);

Game58F80Command *func_1502BAD0(Game58F80Command *commands, s32 mode, s16 view) {
    Game58F80DrawActor *actor;
    s32 index;
    s32 active;

    { Game58F80Command *opening = commands++; opening->first = 0xDE000000; opening->second = (u32)D_80084160; }
    actor = (Game58F80DrawActor *)&actors;
    for (index = 0; index != 25; index++, actor++) {
        activityCode = (index & 0xFFFFFF) | 0x01000000;
        active = actor->active;
        if (active == 0 || actor->kind == 3 || actor->kind == 5) continue;
        if (actor->kind == 2) {
            if (mode != 2) continue;
        } else if (actor->model == 0xFF) continue;
        if (mode == 6) {
            if (actor->kind != 7) continue;
        } else if (mode == 0) {
            if (!((actor->flags >> 9) & 1)) continue;
        } else if (mode == 1) {
            if (actor->kind == 7 || actor->kind == 1) continue;
            if (actor->kind == 0 && actorViewOpacity((u8 *)actor, view) < 0xFF) continue;
        } else if (mode == 2 && actor->kind != 2) {
            if (actor->kind == 7 || (actor->kind != 0 && actor->kind != 1)) continue;
            if (actor->kind == 0 && actorViewOpacity((u8 *)actor, view) == 0xFF) continue;
        }
        if (actor->kind == 2) {
            commands = func_1502C408(commands, index);
        } else {
            commands = (Game58F80Command *)func_1502C974((s32)commands, index, view, mode, 0);
            if (index == 0) commands = func_150368C4((s32)commands, index, view);
        }
    }
    activityCode = 0x01FFFFFF;
    if (mode == 1) commands = (Game58F80Command *)func_15030E08((s32)commands, view, 0);
    else if (mode == 2) commands = (Game58F80Command *)func_15030E08((s32)commands, view, 1);
    else if (mode == 6) commands = (Game58F80Command *)func_15030E08((s32)commands, view, 2);
    { Game58F80Command *closing = commands++; closing->first = 0xDE000000; closing->second = (u32)D_80084190; }
    activityCode = 0;
    return commands;
}
void func_150345E4(s32);
void func_1502DF38(s32, s32);
void func_1502C608(s32);
void func_1502E4C4(s32);
void func_1502F264(s32);
void actorApplyRepresentationOverride(struct127 *);
void func_1503A08C(void *);
void func_1503A830(void *);
void func_1503DF48(s32);
void func_150A4B04(void *);
s32 func_1517AD00(s32, s32, s32);
void actorUpdateBlinkCode(s32);
void func_1502EAFC(void *);
extern u8 D_800C666F[];

void func_1502BD84(struct127 *actor, s32 index) {
    s32 type;

    type = actor->unk5;
    actor->matrices = 0;
    if (type == 5) {
        func_1502DF38(index, 1);
        return;
    }
    if (actor->id == 0xFF || type == 3) {
        return;
    }
    if (type == 2) {
        func_1502C608(index);
        return;
    }
    if (actor->representationOverride != 0) {
        actorApplyRepresentationOverride(actor);
    }
    func_1502E4C4(index);
    func_1502DF38(index, 0);
    func_1503A08C(actor);
    if (actor->matrices == 0) {
        actor->unk1FC = 2;
    } else {
        func_150345E4(index);
        func_1503A830(actor);
    }
    if (D_800C666F[index * 0x10] != 0) {
        func_1503DF48(index);
    }
    if (actor->interaction_state == 0) {
        return;
    }
    actorUpdateBlinkCode(index);
    func_1502F264(index);
    if (((u8 *)actor)[0xA4] != 0) {
        func_1502EAFC(actor);
    }
    if (actor->unkF8 & 0x4000) {
        func_150A4B04(actor);
    }
    if (*(s32 *)((u8 *)actor + 0x260) == 0) {
        return;
    }
    func_1517AD00(((u8 *)actor)[0x134], ((u8 *)actor)[0x135], index);
}
typedef struct Game58F80Actor {
    s32 active;
    u8 model;
    u8 kind;
    u8 pad6[0xE];
    f32 field_14;
    f32 field_18;
    f32 field_1C;
    u8 pad20[0x45];
    u8 owner65;
    u8 flags66;
    u8 pad67[0x5];
    u8 field6C[2];
    u8 pad6E[0x1A];
    u8 field88;
    u8 pad89[0x43];
    s16 fieldCC;
    u8 padCE[0x55];
    u8 field123;
    u8 pad124[0x3C];
    u16 field160;
    u8 pad162[0x1E];
    f32 field_180;
    u8 pad184[0x1A];
    u16 field_19E;
    u8 pad1A0[0xD4];
    u8 field_274;
    u8 pad275[0x5F];
    u8 *effect2D4;
    u8 pad2D8[0x54];
} Game58F80Actor;

extern u8 D_800D121C;
extern u8 gamePaused;
extern s8 matricesAreFixedPoint;
extern s8 D_800C3E70;
extern s32 D_800C3E74;
void func_100226F0(void *, s32);
void func_1503F964(void);
void func_1502BD84(struct127 *, s32);
void func_1502F3C8(void);
void func_1502F948(struct127 *);
void func_15030468(void);
void func_1507C22C(s32);

typedef struct {
    struct127 slot[25];
} Game58F80ActorTable;
#define GAME58F80_ACTORS (((Game58F80ActorTable *)&actors)->slot) // FAKE: record view of extern u8 actors (shared byte type) as a 25-entry struct127 table; global array subscripts keep f2/f0 at 0x3974, a pointer local swaps them
void func_1502BEE4(void) {
    s32 i;
    s32 j;
    s32 active;
    struct127 *actor;
    struct127 *owner;
    s16 flag;
    u8 ordered[25];
    u8 depth[25];
    s32 count;
    s32 maximum;

    func_1503F964();
    matricesAreFixedPoint = 0;
    maximum = 0;
    D_800C3E74 = 0;
    for (i = 0; i < 25; i++) {
        actor = &GAME58F80_ACTORS[i];
        flag = actor->supportActorSlot;
        if (flag != 0) {
            D_800C3E74 |= 1 << (flag + 31);
        }
    }
    func_100226F0(depth, 25);
    for (i = 0; i < 25; i++) {
        actor = &GAME58F80_ACTORS[i];
        active = actor->interaction_state;
        if (active != 0) {
            if (actor->linkedActorSlot != 0) {
                owner = actor;
                depth[i] = 0;
                while (owner->linkedActorSlot != 0) {
                    owner = &GAME58F80_ACTORS[owner->linkedActorSlot - 1];
                    depth[i]++;
                }
                if (maximum < depth[i]) {
                    maximum = depth[i];
                }
            } else {
                func_1502BD84(actor, i);
            }
        }
    }
    count = 0;
    if (maximum != 0) {
        for (i = 1; i <= maximum; i++) {
            for (j = 0; j < 25; j++) {
                if (i == depth[j]) {
                    ordered[count++] = j;
                }
            }
        }
        for (i = 0; i < count; i++) {
            func_1502BD84(&GAME58F80_ACTORS[ordered[i]], ordered[i]);
        }
    }
    func_1502F3C8();
    for (i = 0; i < 25; i++) {
        actor = &GAME58F80_ACTORS[i];
        if (actor->interaction_state != 0) {
            func_1502F948(actor);
        }
    }
    func_15030468();
    if (gamePaused == 0) {
        func_1507C22C(0);
    }
    D_800C3E70 = 0;
}



extern u8 D_800D121C;
extern u8 cutsceneTrackedActorsOnly;
extern u8 cutsceneUntrackedActorsVisible;
extern s32 maxPlayerIndex;
s32 cutsceneActorHasTrack(void *);
void *func_1510D970(s32, s32, s32, s32, s32);

void func_1502C1A4(void) {
    s32 index;
    s32 needed;
    s32 active;
    s32 model;
    u8 *effect;
    Game58F80Actor *actor;

    actor = (Game58F80Actor *)&actors; do { // LAYOUT: the actors la shares the loop-head line with the hoisted cutscene/maxPlayerIndex addresses
        active = actor->active;
        if (active != 0) {
            model = actor->model;
            needed = 0;
            if (actor->kind != 3 && model != 0xFF &&
                actor->field123 == 0 && (actor->flags66 & 0x10) != 0x10 &&
                actor->field160 != 0 && actor->owner65 == 0 &&
                (cutsceneTrackedActorsOnly == 0 || cutsceneUntrackedActorsVisible != 0 || cutsceneActorHasTrack(actor) != 0) &&
                (actor->field88 == 0 || actor->fieldCC >= -150)) {
                index = 0;
                if (maxPlayerIndex >= 0) {
                    do {
                        if (actorViewOpacity((u8 *)actor, index) != 0) {
                            needed = 1;
                        }
                        index++;
                    } while (maxPlayerIndex >= index);
                }
            }
            if (needed != 0) {
                if (actor->effect2D4 == 0) {
                    s32 texture;
                    s32 shadowFlags;
                    if (actor->model == 0x4D) {
                        texture = 2;
                        shadowFlags = 1;
                    } else {
                        texture = 0;
                        shadowFlags = 0;
                    }
                    effect = func_1510D970(0, (s32)actor, texture, 0, shadowFlags);
                    actor->effect2D4 = effect;
                }
            } else {
                effect = actor->effect2D4;
                if (effect != 0) {
                    effectNodeDestroy(effect);
                    actor->effect2D4 = 0;
                }
            }
        }
        actor++;
    } while (actor != (Game58F80Actor *)&D_800D121C);
}
extern u8 drawBufferIndex;
extern s16 actorMatrixCount;
extern void *actorMatrixBuffers[];
void func_150A9984(void *, u16);
extern s32 actorMatrixCursor;
extern s32 D_800C3E8C;

void actorMatricesReset(void) {
    actorMatrixCursor = (s32)actorMatrixBuffers[drawBufferIndex];
    D_800C3E8C = actorMatrixCursor;
    actorMatrixCount = 0;
}
extern u8 D_800CC406[];

u8 func_1502C3BC(s32 index) {
    u8 texture;

    texture = D_800CC406[index * 0x32C];
    if ((s32)texture >= 0x46) {
        texture = 0xB;
    }
    return texture;
}
typedef struct Game58F80Sprite {
    s16 x, y, z;
    s16 width, height;
    u8 alpha, green, blue, mode;
    void *output;
} Game58F80Sprite;
s32 spriteLoadTexture();
void *spriteDrawWorld(void *, s16 *);
extern u8 D_800873D0[];
extern u8 D_80087408[];
extern u8 *effectTextureResources[];

void *func_1502C408(void *arg0, s32 arg1) {
    Game58F80Sprite sprite;
    s32 width;
    s32 height;
    s32 texture;
    u8 scale;
    s16 angle;
    s32 alpha;
    s32 pad54;
    s32 pad50;

    if (gamePaused != 0) {
        return arg0;
    }
    alpha = (&actors + arg1 * 0x32C)[7];
    scale = (&actors + arg1 * 0x32C)[0x122];
    angle = *(s16 *)((&actors + arg1 * 0x32C) + 0x60);
    if (alpha == 0) {
        return arg0;
    }
    width = scale * 19;
    height = width;
    if (*(s32 *)(&actors + arg1 * 0x32C) == 3) {
        width = scale * 15;
        height = width;
    }
    texture = func_1502C3BC(arg1);
    { Game58F80Command *g = arg0; arg0 = g + 1; g->first = 0xDE000000; g->second = (u32)D_800873D0; }
    { Game58F80Command *g = arg0; arg0 = g + 1; g->first = 0xE7000000; g->second = 0; }
    if (1) {} // FAKE: uopt block start before the second call; the values live across func_1502C3BC are reloaded right after it (Q1865)
    arg0 = (void *)spriteLoadTexture(arg0, effectTextureResources[texture], angle, &sprite, 0, 0, 0, 2, 3);
    sprite.mode = 0;
    sprite.alpha = alpha;
    sprite.width = width;
    sprite.height = height;
    sprite.x = (s32)*(f32 *)((&actors + arg1 * 0x32C) + 0x14);
    sprite.y = (s32)(*(f32 *)((&actors + arg1 * 0x32C) + 0x18) + (f32)(scale / 2));
    sprite.z = (s32)*(f32 *)((&actors + arg1 * 0x32C) + 0x1C);
    arg0 = spriteDrawWorld(arg0, &sprite.x);
    ((Game58F80Command *)arg0)->first = 0xDE000000; ((Game58F80Command *)arg0)->second = (u32)D_80087408;
    return (Game58F80Command *)arg0 + 1;
}

typedef struct Game58F80ActorC608 {
    u8 pad0[7];
    u8 field_7;
    u8 pad8[0x58];
    s16 field_60;
    s16 field_62;
} Game58F80ActorC608;


void func_1502C608(s32 index) {
    s32 limit;
    s16 pos;
    s16 delta;

    if (gamePaused == 0) {
        pos = ((Game58F80ActorC608 *)((u8 *)&actors + index * 0x32C))->field_60;
        delta = ((Game58F80ActorC608 *)((u8 *)&actors + index * 0x32C))->field_62;
        if (((Game58F80ActorC608 *)((u8 *)&actors + index * 0x32C))->field_7 != 0) {
            limit = effectTextureResources[func_1502C3BC(index)][4] << 8;
            pos += delta;
            if (pos >= limit) {
                pos -= limit;
            } else if (pos < 0) {
                pos += limit;
            }
            ((Game58F80ActorC608 *)((u8 *)&actors + index * 0x32C))->field_60 = pos;
        }
    }
}
typedef struct Game58F80LodActor {
    u8 pad0[5];
    u8 kind;
    u8 pad6[0xE];
    f32 x;
    f32 y;
    f32 z;
    u8 pad20[0x1C];
    f32 scale;
    u8 pad40[0x188];
    u8 lod;
    u8 locked;
    u8 pad1CA[0xFA];
    u8 *models;
    u8 modelCount;
} Game58F80LodActor;

typedef struct Game58F80LodView {
    u8 pad0[0x2F8];
    f32 x;
    f32 y;
    f32 z;
    u8 pad304[0x69C];
} Game58F80LodView;

extern Game58F80LodView *cameras;
extern f32 D_80096DE0;
extern f32 D_80096DE4;
extern u8 multiplayerActive;
extern u8 cutsceneState;
void actorAssignModel(s32, s32, s32);

/* Semantic role: actor_update_distance_representation.
 * With override +1C9 zero, choose from the automatic prefix by view distance,
 * subject to kind, state, actor +3C and count checks; record applied ordinal +1C8.
 * These conditions do not establish unconditional distance bands.
 * See docs/evidence/assets/naming/actor_representation_selection_semantics.md.
 */
void actorUpdateDistanceRepresentation(s32 index, s16 viewIndex, s32 mode) {
    Game58F80LodView *view;
    f32 delta;
    f32 distance;
    s32 selected;
    s32 maximum;
    s32 model;
    f32 ranges[4];
    u8 modelId;
    Game58F80LodActor *actor;

    actor = (Game58F80LodActor *)((u32)&actors + index * 0x32C);
    view = cameras + viewIndex;
    if (actor->locked == 0 && actor->kind != 7) {
        ranges[0] = 500.0f;
        ranges[1] = D_80096DE0;
        ranges[2] = D_80096DE4;
        ranges[3] = 2000.0f;
        maximum = actor->modelCount - 1;
        if (maximum != -1) {
            model = actorGetOverrideOrBaseModel(actor);
            delta = view->x - actor->x;
            distance = delta * delta;
            delta = view->y - actor->y;
            delta *= delta;
            distance += delta;
            delta = view->z - actor->z;
            delta *= delta;
            distance += delta;
            if (distance < ranges[0] * ranges[0]) {
                selected = 0;
            } else if (distance < ranges[1] * ranges[1]) {
                selected = 1;
            } else if (distance < ranges[2] * ranges[2]) {
                selected = 2;
            } else if (distance < ranges[3] * ranges[3]) {
                selected = 3;
            } else {
                selected = 4;
            }
            if (selected >= 2 && actor->scale < 3.0f) {
                selected--;
            }
            if (model != 0) {
                if (model == 0x5A && selected == 0) {
                    selected = 1;
                }
            } else if (multiplayerActive != 0) {
                selected = 1;
            }
            if (cutsceneState == 1) {
                selected = 0;
            }
            if (maximum < selected) {
                selected = maximum;
                if (maximum < 0) {
                    selected = 0;
                }
            }
            if (selected != -1 && selected != actor->lod) {
                modelId = actor->models[selected];
                actorAssignModel(index, modelId, 0);
                actor->lod = selected;
            }
        }
    }
}

typedef struct Game58F80RenderChild {
    u8 pad0[0x2C];
    s32 kind;
} Game58F80RenderChild;
typedef struct Game58F80RenderActor {
    u8 pad0[0x74], hiddenViews, pad75[0xB2], view127, pad128[0xA0];
    u8 lod, pad1C9[0xB];
    s32 model;
    u8 pad1D8[0x140];
    Game58F80RenderChild *child;
} Game58F80RenderActor;

void actorUpdateDistanceRepresentation(s32, s16, s32);
void func_1502D54C(s32, void *);
void func_1502D630(struct127 *, s32 *, s32);
void *actorEmitModelDisplayLists(Game58F80Command *, s32, void *, s32, s32, s32 *, s32, s32);
u8 actorGetOverrideOrLastAutomaticModel(void *, s32 *);
extern void *levelSettings;
extern s32 gfxListBuffers[], gfxListCommandLimit, D_800DF7C0;
extern u8 D_800DF7C4;

#define RENDER_ACTOR(index) ((Game58F80RenderActor *)(&actors + (index) * 0x32C))
s32 func_1502C974(s32 dl, s32 index, s32 view, s32 mode, s32 wrap) {
    s32 selected;
    s32 opacity;
    s32 color[4];
    s32 mask;
    s32 model;
    s32 original;
    s32 exceeded;

    original = dl;
    if (cutsceneTrackedActorsOnly != 0 && cutsceneUntrackedActorsVisible == 0 &&
        cutsceneActorHasTrack(RENDER_ACTOR(index)) == 0) {
        return dl;
    }
    mask = 1 << view;
    if (mask == (RENDER_ACTOR(index)->hiddenViews & mask)) {
        return dl;
    }
    if (actorViewOpacity((u8 *)RENDER_ACTOR(index), view) == 0) {
        return dl;
    }
    if (RENDER_ACTOR(index)->model == 0) {
        return dl;
    }
    if (mode != 4 && mode != 5 && mode != 3) {
        actorUpdateDistanceRepresentation(index, view, mode);
        selected = RENDER_ACTOR(index)->lod;
    } else {
        actorGetOverrideOrLastAutomaticModel(RENDER_ACTOR(index), &selected);
    }
    func_1502D54C(index, color);
    if (*(s16 *)((u8 *)levelSettings + 0x3E) != 0) {
        func_1502D630((struct127 *)RENDER_ACTOR(index), color, view);
    } else {
        color[3] = 0xFF;
    }
    opacity = actorViewOpacity((u8 *)RENDER_ACTOR(index), view);
    if (opacity < 0xFF && RENDER_ACTOR(index)->child != NULL && RENDER_ACTOR(index)->child->kind == 0x100 &&
        view != RENDER_ACTOR(index)->view127) {
        opacity = 0xFF;
    }
    if (mode == 4) {
        opacity = (opacity * D_800DF7C4) >> 8;
        model = D_800DF7C0;
    } else {
        model = RENDER_ACTOR(index)->model;
    }
    dl = (s32)actorEmitModelDisplayLists((void *)dl, index, (void *)view, model, opacity, color, mode, wrap);
    exceeded = (gfxListCommandLimit < ((dl - gfxListBuffers[drawBufferIndex]) >> 3)) ? 1 : 0;
    if (exceeded) {
        return original;
    }
    return dl;
}

void func_1502EC34(u8 *, s32 *, s32 *, s32 *, s32 *);
extern u8 viewPrimColor[];
extern u8 viewEnvColor[];

void func_1502CC34(u8 *actor, s32 view, s32 opacity, s32 *color, s32 *primR, s32 *primG, s32 *primB, s32 *envR, s32 *envG, s32 *envB, s32 *fogR, s32 *fogG, s32 *fogB, s32 *fogA) {
    s32 offset;
    u8 *first;
    u8 *second;

    offset = view * 3;
    first = viewPrimColor + offset;
    *primR = first[0];
    second = viewEnvColor + offset;
    *primG = first[1];
    *primB = first[2];
    *envR = second[0];
    *envG = second[1];
    *envB = second[2];
    *fogR = 0;
    *fogG = 0;
    *fogB = 0;
    *fogA = color[3];
    if (actor[0xA4] != 0) {
        func_1502EC34(actor, fogR, fogG, fogB, fogA);
    }
}
/* Semantic role: actor_emit_model_display_lists.
 * Prepares the selected actor model and emits parts not suppressed by +0x94.
 * Mode 3 uses the secondary table; other modes use the primary table.
 * Also performs render-state setup and actor/model usage updates.
 * See docs/evidence/assets/naming/actor_model_display_list_semantics.md.
 */
#define SHL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
s32 func_1503DA9C(void *, s32, s32, s32);
void *func_1502F01C(Game58F80Command *, s32);
void *func_1502F9FC(Game58F80Command *, s32);
void func_1502FD70(void *);
s32 func_15030F94(s32, void *, s32, s32);
s32 lightsBuildViewCommands(s32, s32, s32, s32, s32, s32, s32, s32, s32, void *, s32, s32, s32, s32);
void func_151EFE88(void *);
extern u8 D_80082FC0[];
extern u8 D_80083140[];
extern u8 D_800832C0[];
extern u8 D_800C3E98[];
extern u8 D_C3E98[];
extern u32 *modelDisplayLists[];
extern u16 modelDisplayListCounts[];
extern u32 *modelAlternateDisplayLists[];
extern u8 D_800D9900;
extern u8 D_800D9E28[];
extern s32 defaultLightActive;
extern u8 fogColor[];

void *actorEmitModelDisplayLists(Game58F80Command *dl, s32 index, void *view, s32 matrix, s32 opacity, s32 *color, s32 pass, s32 wrap) {
    u8 *actor;
    s32 i;
    s32 lod;
    s32 model;
    s32 colorSetup;
    s32 enabled;
    s32 flags;
    s32 fogMode;
    s32 kind;
    s32 primR, primG, primB;
    s32 envR, envG, envB;
    s32 fogR, fogG, fogB, fogA;
    s32 bufferIndex;

    actor = &actors + index * 0x32C;
    model = actor[4];
    if ((pass == 3) || (pass == 4) || (pass == 5)) {
        model = actorGetOverrideOrLastAutomaticModel(actor, &lod);
    } else {
        lod = actor[0x1C8];
    }
    if (func_1503DA9C(actor, model, lod, (pass == 3) ? 0 : 1) != 0) {
        return dl;
    }
    bufferIndex = drawBufferIndex;
    if (((s32 (*)[2])(actor + 0x28C))[lod][bufferIndex] == 0) {
        return dl;
    }
    if (wrap != 0) {
        { Game58F80Command *g = dl++; g->first = 0xDE000000; g->second = (u32)D_80084160; }
    } else {
        { Game58F80Command *g = dl++; g->first = 0xE7000000; g->second = 0; }
    }
    dl = func_1502F9FC(func_1502F01C(dl, index), index);
    { Game58F80Command *g = dl++; g->first = 0xDB06000C; g->second = matrix; }
    { Game58F80Command *g = dl++; g->first = 0xDB060004; g->second = ((s32 (*)[2])(actor + 0x28C))[lod][bufferIndex] - 0x38; }
    func_1502CC34(actor, (s32)view, opacity, color, &primR, &primG, &primB, &envR, &envG, &envB, &fogR, &fogG, &fogB, &fogA);
    if (pass == 5) {
        { Game58F80Command *g = dl++; g->first = 0xDB060020; g->second = (u32)D_800832C0; }
    } else if (pass == 3) {
        { Game58F80Command *g = dl++; g->first = 0xDB060020; g->second = (u32)D_800832C0; }
    } else if (opacity < 0xFF) {
        { Game58F80Command *g = dl++; g->first = 0xDB060020; g->second = (u32)D_80082FC0; }
    } else {
        { Game58F80Command *g = dl++; g->first = 0xDB060020; g->second = (u32)D_80083140; }
    }
    { Game58F80Command *g = dl++; g->first = 0xD9FFF9FF; g->second = 0; }
    if (pass == 0) {
        { Game58F80Command *g = dl++; g->first = 0xD9FFFFFF; g->second = 0x200; }
    } else {
        { Game58F80Command *g = dl++; g->first = 0xD9FFFFFF; g->second = 0x400; }
    }
    enabled = 1;
    fogMode = *(s16 *)((u8 *)levelSettings + 0x3E);
    kind = actor[0x66] & 0xC;
    if (kind == 0xC) {
        { Game58F80Command *g = dl++; g->first = 0xD9FFFFFF; g->second = 0x20000; }
        { Game58F80Command *g = dl++; g->first = 0xD9BFFFFF; g->second = 0; }
    } else if (kind != 8) {
        { Game58F80Command *g = dl++; g->first = 0xD9BDFFFF; g->second = 0; }
        enabled = 0;
    } else if (defaultLightActive != 0) {
        { Game58F80Command *g = dl++; g->first = 0xD9FFFFFF; g->second = 0x420000; }
    } else {
        { Game58F80Command *g = dl++; g->first = 0xD9BDFFFF; g->second = 0; }
        enabled = 0;
    }
    if (pass == 3) {
        { Game58F80Command *g = dl++; g->first = 0xD9BDFFFF; g->second = 0; }
        enabled = 0;
    }
    if (enabled) {
        flags = (actor[0x2FE] == 0) ? 0xA : 2;
        if (D_800D9900 != 0) {
            flags |= 8;
        }
        dl = (Game58F80Command *)lightsBuildViewCommands((s32)dl, (s32)view, (s32)*(f32 *)(actor + 0x14), (s32)*(f32 *)(actor + 0x18), (s32)*(f32 *)(actor + 0x1C), *(s32 *)(actor + 0x184), ((s32 *)(actor + 0x304))[(s32)view], actor[0x301], *(s32 *)(actor + 0x314) + drawBufferIndex * 8, actor + 0x302, 2, (s32)(actor + 0x1DD), flags, (s32)D_800D9E28);
    }
    colorSetup = -1;
    for (i = 0; i < modelDisplayListCounts[model]; i++) {
        if (!(*(s32 *)(actor + 0x94) & (1 << i))) {
            if (!(*(s32 *)(actor + 0x98) & (1 << i))) {
                if (colorSetup != 0) {
                    { Game58F80Command *g = dl++; g->first = 0xE7000000; g->second = 0; }
                    colorSetup = 0;
                    if (fogMode == 0) {
                        { Game58F80Command *g = dl++; g->first = 0xF8000000; g->second = (SHL(fogR, 24, 8) | SHL(fogG, 16, 8) | SHL(fogB, 8, 8) | SHL(fogA, 0, 8)); }
                    } else {
                        { Game58F80Command *g = dl++; g->first = 0xF8000000; g->second = (SHL(fogColor[0], 24, 8) | SHL(fogColor[1], 16, 8) | SHL(fogColor[2], 8, 8) | SHL(fogA, 0, 8)); }
                    }
                    { Game58F80Command *g = dl++; g->first = 0xFA00F200; g->second = (SHL(primR, 24, 8) | SHL(primG, 16, 8) | SHL(primB, 8, 8) | SHL(0, 0, 8)); }
                    { Game58F80Command *g = dl++; g->first = 0xFB000000; g->second = (SHL(envR, 24, 8) | SHL(envG, 16, 8) | SHL(envB, 8, 8) | SHL(opacity, 0, 8)); }
                }
            } else if (colorSetup != 1) {
                { Game58F80Command *g = dl++; g->first = 0xE7000000; g->second = 0; }
                { Game58F80Command *g = dl++; g->first = 0xF8000000; g->second = 0xFF; }
                { Game58F80Command *g = dl++; g->first = 0xFA00F200; g->second = 0; }
                { Game58F80Command *g = dl++; g->first = 0xFB000000; g->second = 0xFF; }
                colorSetup = 1;
            }
            if (pass == 3) {
                if (modelAlternateDisplayLists[model] != 0) {
                    { Game58F80Command *g = dl++; g->first = 0xDE000000; g->second = modelAlternateDisplayLists[model][i]; }
                    continue;
                }
            } else {
                func_151EFE88(D_800C3E98);
                { Game58F80Command *g = dl++; g->first = 0xDA380003; g->second = (u32)D_C3E98; }
                { Game58F80Command *g = dl++; g->first = 0xDE000000; g->second = modelDisplayLists[model][i]; }
            }
        }
    }
    func_1502FD70(actor);
    actor[0x2FE] = 1;
    if (pass == 0) {
        dl = (Game58F80Command *)func_15030F94((s32)dl, actor, (s32)view, 1);
    }
    if (wrap != 0) {
        { Game58F80Command *g = dl++; g->first = 0xDE000000; g->second = (u32)D_80084190; }
    }
    if (pass == 0) {
        { Game58F80Command *g = dl++; g->first = 0xD9FFFDFF; g->second = 0x400; }
    }
    return dl;
}
void func_1502D54C(s32 index, void *color) {
    s32 *c = color;
    u8 *p = &actors + index * 0x32C;

    if ((p[0x66] & 0xC) == 4) {
        c[0] = (p[0x1E0] + p[0x1DD]) / 2;
        c[1] = (p[0x1E1] + p[0x1DE]) / 2;
        c[2] = (p[0x1E2] + p[0x1DF]) / 2;
        c[0] = 0xFF - c[0];
        c[1] = 0xFF - c[1];
        c[2] = 0xFF - c[2];
        return;
    }
    c[2] = 0xFF;
    c[1] = 0xFF;
    c[0] = 0xFF;
}
void func_150A7A00(void *, f32, f32, f32, f32 *, f32 *, f32 *, f32 *);
extern f32 D_80096DE8;
extern f32 D_80096DEC;
extern f32 D_80096DF0;
extern f32 D_80096DF4;
extern u8 spriteViewProjections[];
extern f32 farClipDistance;
extern f32 nearClipDistance;
extern u16 D_800DD2E8;
extern u16 D_800DD2EC;

void func_1502D630(struct127 *actor, s32 *color, s32 view) {
    f32 far;
    f32 near;
    f32 step;
    f32 first;
    f32 last;
    f32 x;
    f32 y;
    f32 z;
    f32 w;
    f32 amount;

    if (farClipDistance != 0.0f) {
        first = 1.0f / farClipDistance;
    } else {
        first = D_80096DE8;
    }
    if (nearClipDistance != 0.0f) {
        last = 1.0f / nearClipDistance;
    } else {
        last = D_80096DEC;
    }
    step = (first - last) * D_80096DF0;
    near = (f32)(u32)D_800DD2E8 * step + last;
    far = (f32)(u32)D_800DD2EC * step + last;
    func_150A7A00(spriteViewProjections + (view << 6), actor->x_position,
                 actor->y_position, actor->z_position, &x, &y, &z, &w);
    w = (w != 0.0f) ? 1.0f / w : D_80096DF4;
    if (w < 0) {
        amount = 0;
    } else if (w >= far) {
        amount = 0;
    } else if (w <= near) {
        amount = 1.0f;
    } else {
        amount = (w - far) / (near - far);
    }
    color[3] = (1.0f - amount) * 255.0f;
}

void func_10004514(s32, s32, s32, s32);
void func_1000480C(s32, s32, s32);

#if 0 /* CONKER_DEFERRED_CANDIDATE func_1502D824 CURRENT (1975) */
void func_1502D824(void *model, s32 actorAddress, s32 output) {
    u8 *actor;
    u8 *base;
    u8 *row;
    u8 *fields;
    s32 passes;
    s32 index;
    s32 wrap;
    s32 width;
    s32 frame;
    s32 divisor;
    s32 source;
    u32 length;
    u8 misalignment;
    f32 position;
    f32 limit;
    f32 last;

    actor = (u8 *)actorAddress;
    base = model;
    passes = 1;
    if (actor != 0) {
        if (*(u16 *)(actor + 0x84) == 0xFFFF) actorResetAnimationState(actor);
        base = *(u8 **)(actor + 0x2D0);
    }
    if (base != 0) {
        if (*(s16 *)(base + 0x3C) > 0) passes = 2;
        index = 0;
        if (passes > 0) {
            row = base;
            do {
                width = row[0x45];
                wrap = 0;
                fields = base + index * 4;
                if (width == 0) {
                    base[index + 0x38] = 0;
                } else {
                    source = *(s32 *)(fields + 0x28);
                    if (source != 0) {
                        position = *(f32 *)(fields + 8);
                        limit = *(f32 *)(fields + 0x18);
                        output = ((u32)(output + 15) >> 4) << 4;
                        length = width * 2;
                        frame = (s32)position;
                        if (limit <= (f32)frame) frame = (s32)(limit - 1.0f);
                        divisor = row[0x48] + 1;
                        if (divisor >= 2) {
                            last = limit - 1.0f;
                            if (last <= (f32)frame) {
                                frame = (s32)((last + (f32)(divisor - 1)) / (f32)divisor);
                            } else {
                                frame /= divisor;
                            }
                        }
                        source = (u32)source + (u32)width * (u32)frame;
                        misalignment = source & 3;
                        source -= misalignment;
                        if (limit <= position + 1.0f) {
                            wrap = 1;
                            length = width;
                        } else {
                            base[index + 0x38] = width;
                        }
                        length += misalignment;
                        *(s32 *)(fields + 0x30) = misalignment + output;
                        if (length < 200U) func_1000480C(source, output, length);
                        else func_10004514(source, output, (length + 15) & ~15U, 1);
                        output += length;
                        if (wrap != 0) {
                            source = *(s32 *)(fields + 0x28);
                            misalignment = source & 1;
                            length = misalignment + width;
                            output = ((u32)(output + 15) >> 4) << 4;
                            source -= misalignment;
                            if (length < 200U) func_1000480C(source, output, length);
                            else func_10004514(source, output, (length + 15) & ~15U, 1);
                            base[index + 0x38] = (output + misalignment) - *(s32 *)(fields + 0x30);
                            output += length;
                        }
                    }
                }
                index++;
                row += 0x1D0;
            } while (index != passes);
        }
    }
}
#endif /* CONKER_DEFERRED_CANDIDATE func_1502D824 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_58F80/func_1502D824.s")

extern u16 modelMatrixCounts[];

s32 func_1502DB20(s32 model) {
    switch (model) {
        case MODEL_WISE_GUY:
        case MODEL_TEDIZ_VARIANT_2:
        case 0x82:
        case MODEL_UGA_BUGA:
        case MODEL_SURF_PUNK_SUNGLASSES:
        case MODEL_CONKER_BLACK_OUTFIT:
        case MODEL_WEASEL_BLACK_HELMET_AND_UNIFORM:
        case MODEL_VILLAGER_BROWN_HAT:
        case MODEL_VILLAGER_STRIPED_BONNET:
        case MODEL_ZOMBIE_DARK_SUIT:
        case MODEL_ZOMBIE_PURPLE_DRESS:
        case MODEL_TEDIZ_BROAD_SHOULDERED_VARIANT:
        case MODEL_GREGG_THE_GRIM_REAPER_HOODED:
        case MODEL_GREGG_THE_GRIM_REAPER_WITHOUT_ROBE:
            return modelMatrixCounts[model] - 4;
        default:
            return modelMatrixCounts[model];
    }
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_58F80/func_1502DB84.s")

extern s32 renderPlayerIndex;
extern u8 currentActorIndex;
extern f32 D_80096EF8;
extern f32 D_80096EFC;
extern s32 D_800CC4A4;
void func_1502DB84(f32 *, s32);
void *findOwnedActor(void *, s32);
void func_150A9B0C(f32 *, f32, f32, f32, f32, f32, f32);
extern void func_10023A10(void *, void *, s32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

typedef struct D4KActorC8 {
    u8 pad0[0xC8];
    f32 unkC8;
} D4KActorC8;

void func_1502DF38(s32 index, s32 storeInList) {
    f32 matrix[4][4];
    struct127 *actor;
    struct127 *parent;
    f32 (*rows)[4];
    u8 *link;
    s32 draw;
    s32 best;
    s32 i;
    s32 j;
    s32 value;
    f32 init;
    f32 scale;

    actor = &GAME58F80_ACTORS[index];
    if (actor->xz_scale == 0.0f) {
        init = D_80096EF8;
        actor->xz_scale = init;
        actor->unk154 = init;
    }
    init = D_80096EFC;
    if (actor->y_scale == 0.0f) {
        actor->y_scale = init;
        actor->unk158 = init;
    }
    if ((actor->pad66 & 0x20) == 0x20) {
        draw = 0;
    } else {
        draw = 1;
    }
    if (actor->playerData != 0 && ((u8 *)actor->playerData)[0x197] != 0) {
        draw = 0;
    }
    if ((1 << index) & D_800C3E74) {
        draw = 0;
    }
    if (actor->id == 0x8A) {
        parent = findOwnedActor(actor, 0);
        if (parent != 0) {
            link = (u8 *)parent->playerData;
            if (link != 0 && link[0x197] != 0) {
                draw = 0;
            }
        }
    }
    if (draw != 0) {
        if ((actor->hiddenFromPlayerMask & 0xF) == 0xF) {
            return;
        }
        best = 0;
        for (i = 0; i <= renderPlayerIndex; i++) {
            value = actorViewOpacity((u8 *)actor, i);
            if (best < value) {
                best = value;
            }
        }
        if (best == 0) {
            return;
        }
    }
    currentActorIndex = index;
    if (actor->linkedActorSlot != 0 && (actor->unk101 & 0x10) == 0) {
        s32 slot = actor->linkedActorSlot - 1;

        rows = (f32 (*)[4])*(s32 *)((u8 *)&D_800CC4A4 + slot * 0x32C);
        if (rows == 0) {
            return;
        }
        rows = (f32 (*)[4])((u8 *)rows + (actor->unk5C << 6));
        if ((actor->unk101 & 4) == 0) {
            for (i = 0; i < 3; i++) {
                if (i == 1) {
                    scale = actor->y_scale;
                } else {
                    scale = actor->xz_scale;
                }
                for (j = 0; j < 3; j++) {
                    matrix[i][j] = rows[i][j] * scale;
                }
                matrix[i][3] = 0.0f;
                matrix[3][i] = rows[3][i];
            }
            matrix[3][3] = 1.0f;
        } else {
            for (i = 0; i < 3; i++) {
                scale = sqrtf(rows[i][0] * rows[i][0] + rows[i][1] * rows[i][1] + rows[i][2] * rows[i][2]);
                if (i == 1) {
                    scale = actor->y_scale / scale;
                } else {
                    scale = actor->xz_scale / scale;
                }
                for (j = 0; j < 3; j++) {
                    matrix[i][j] = rows[i][j] * scale;
                }
                matrix[i][3] = 0.0f;
                matrix[3][i] = rows[3][i];
            }
            matrix[3][3] = 1.0f;
        }
    } else {
        func_150A9B0C(&matrix[0][0], actor->pitchDegrees, actor->yawDegrees, actor->rollDegrees, actor->xz_scale, actor->y_scale, actor->xz_scale);
        if ((actor->unk101 & 0x10) != 0) {
            link = &actors + actor->linkedActorSlot * 0x32C;
            parent = (struct127 *)link - 1;
            rows = (f32 (*)[4])parent->matrices;
            if (rows == 0) {
                matrix[3][0] = 0;
                matrix[3][1] = 0;
                matrix[3][2] = 0;
            } else {
                rows = (f32 (*)[4])((u8 *)rows + (actor->unk5C << 6));
                matrix[3][0] = rows[3][0];
                matrix[3][1] = rows[3][1];
                matrix[3][2] = rows[3][2];
            }
        } else {
            parent = actor;
            matrix[3][0] = actor->x_position;
            matrix[3][1] = actor->y_position + actor->y_scale * ((D4KActorC8 *)actor)->unkC8;
            matrix[3][2] = actor->z_position;
        }
        if (parent->unk2D0 != 0 && *(s32 *)((u8 *)parent->unk2D0 + 0x28) == 0) {
            matrix[3][1] += (f32)parent->unkCC;
        }
    }
    if (storeInList != 0) {
        value = actorMatrixCursor; // FAKE: value (the visibility maximum above) is reused for the matrix slot address; a separate local changes the allocation (fdiff 1)
        actor->matrices = (struct255 *)value;
        func_10023A10(&matrix[0][0], (void *)value, 0x40);
        actorMatrixCursor += 0x40;
        actorMatrixCount = (u16)actorMatrixCount + 1;
    } else {
        func_1502DB84(&matrix[0][0], index);
    }
}

void actorMatricesFlush(void) {
    if ((u16)actorMatrixCount != 0) {
        func_150A9984(actorMatrixBuffers[drawBufferIndex], (u16)actorMatrixCount);
    }
    matricesAreFixedPoint = 1;
}

extern u16 activePlayerMask;
extern u8 viewFloatMatrices[];
extern s32 renderViews;
extern u8 D_800C3660;
extern f32 D_80096F00;
extern void *modelInfoTable[];
s32 func_1503F904(void *, s32, s32);
void func_1502E9FC(s32, s32);
void func_1506160C(u8 *, u8, u8, u8, u8);
s32 func_150A6360(s32, void *, f32, f32, f32, f32, f32, f32);

void func_1502E4C4(s32 index) {
    struct127 *actor;
    s32 mask;
    s32 id;
    s32 maxHit;
    f32 radius;
    f32 height;
    f32 yoff;
    f32 minDist;
    s32 i;
    s32 failed;
    s32 limit;
    s32 hit;
    s32 value;
    f32 xz;
    s32 old;
    f32 y;
    s32 action;
    u16 kind;
    s32 temp;

    mask = 1;
    actor = (struct127 *)((u32)&actors + index * 0x32C);
    id = actor->id;
    if (actor->unk5 == 7) {
        actor->hiddenFromPlayerMask &= ~0xF;
        return;
    }
    temp = actor->hiddenFromPlayerMask; // FAKE: temp holds the old mask and is reused for the player index below; a separate local changes the allocation (fdiff 1)
    actor->hiddenFromPlayerMask = temp | 0xF;
    old = temp;
    if ((cutsceneTrackedActorsOnly == 0 || cutsceneUntrackedActorsVisible != 0 || cutsceneActorHasTrack(actor) != 0) &&
        ((temp = actor->playerIndex) == 0xFF || (activePlayerMask & (1 << temp))) &&
        (actor->unk101 & 1) != 1 && actor->unk7 != 0) {
        if (actor->linkedActorSlot != 0) {
            actor->hiddenFromPlayerMask = GAME58F80_ACTORS[actor->linkedActorSlot - 1].hiddenFromPlayerMask;
            return;
        }
        radius = (f32)(u32)*(u16 *)((u8 *)modelInfoTable[id] + 0xE);
        xz = actor->xz_scale;
        radius = radius * xz;
        y = actor->y_scale;
        height = (f32)(u32)*(u16 *)((u8 *)modelInfoTable[id] + 0xE) * y;
        yoff = (f32)(*(s16 *)((u8 *)modelInfoTable[id] + 0x10) + actor->unkCC) * y;
        *(f32 *)((u8 *)actor + 0x270) = radius;
        value = *(u16 *)((u8 *)actor + 0x10);
        if (cutsceneState == 1 && D_800C3660 == 0) {
            value = 0;
        }
        maxHit = 0;
        if (actor->unk101 & 0x80) {
            minDist = 0.0f;
        } else {
            kind = *(u16 *)((u8 *)modelInfoTable[id] + 0x3E);
            if (kind == 0) {
                minDist = (f32)actor->unkE4;
            } else if (kind == 1) {
                minDist = 0.0f;
            } else {
                minDist = (f32)(u32)kind * xz;
            }
        }
        i = 0;
        if (maxPlayerIndex >= 0) {
            do {
                s32 view = renderViews + i * 0x180;
                u8 *clip = viewFloatMatrices + i * 0x40;

                failed = 0;
                if ((*(u8 **)((u8 *)cameras + i * 0x9A0 + 0x3D4))[0x197] != 0) {
                    limit = 100000;
                } else {
                    limit = value;
                }
                hit = func_150A6360(view, clip, actor->x_position, actor->y_position + yoff, actor->z_position, radius, height, D_80096F00);
                if (hit == 0) {
                    failed = 1;
                } else {
                    if (hit < 0) {
                        hit = -hit;
                    }
                    if (maxHit < hit) {
                        maxHit = hit;
                    }
                    if ((actor->pad66 & 0x80) != 0x80 && (f32)hit <= minDist && cutsceneState != 1) {
                        failed = 1;
                    }
                }
                if (failed == 0) {
                    if (limit != 0 && i != index) {
                        if (limit < hit) {
                            action = 8;
                        } else {
                            action = 9;
                        }
                        func_1506160C((u8 *)actor, action, 0, 0, i);
                    } else {
                        actor->unkE.ub[1] |= (1 << i) * 0x10;
                        func_1506160C((u8 *)actor, 9, 0, 0, i);
                        action = -1;
                    }
                    if ((actor->unkF8 & 0x800000) && action != 8 && cutsceneState != 1 && func_1503F904(actor, i, old) != 0) {
                        failed = 1;
                    }
                } else {
                    action = 10;
                }
                if (action != -1) {
                    func_1506160C((u8 *)actor, action, 1, 0, i);
                }
                if (failed == 0) {
                    actor->hiddenFromPlayerMask &= ~mask;
                }
                if (actorViewOpacity((u8 *)actor, i) == 0) {
                    actor->hiddenFromPlayerMask |= mask;
                }
                mask *= 2;
            } while (maxPlayerIndex >= ++i);
        }
        func_1502E9FC((s32)actor, maxHit);
        if (*(u8 **)((u8 *)actor + 0x318) != 0 && (*(s32 *)(*(u8 **)((u8 *)actor + 0x318) + 0x2C) == 0x10000 || (*(u8 **)((u8 *)actor + 0x31C))[0x197] != 0)) {
            actor->hiddenFromPlayerMask |= 1 << index;
        }
        if (cutsceneState != 1) {
            if (*((u8 *)actor + 0x2FC) != 0) {
                actor->hiddenFromPlayerMask |= *((u8 *)actor + 0x2FC);
            }
        }
    }
}
void func_1502E9FC(s32 actor, s32 maxHit) {
}
void func_1502EA0C(u8 *actor, s32 red, s32 green, s32 blue, s32 alpha, s32 rate) {
    actor[0xA4] = 4;
    actor[0xA5] = 0;
    actor[0xA6] = rate;
    *(s32 *)(actor + 0xA0) = (alpha << 0x18) | (red << 0x10) | (green << 8) | blue;
    actor[0xA7] = 0xFF;
}
void func_1502EA50(u8 *actor) {
    actor[0xA4] = 5;
}
void func_1502EA60(u8 *actor, s32 rate) {
    actor[0xA4] = 2;
    actor[0xA5] = 0xFF;
    actor[0xA6] = rate;
}
void func_1502EA7C(u8 *actor, s32 rate) {
    actor[0xA4] = 3;
    actor[0xA5] = 0xFF;
    actor[0xA6] = rate;
}
void func_1502EA98(void *actor, s32 red, s32 green, s32 blue, s32 alpha, s32 startFull, s32 rate) {
    u8 mode;

    mode = *(u8 *)((u8 *)actor + 0xA4);
    if ((mode != 6) && (mode != 7)) {
        if (startFull != 0) {
            *(u8 *)((u8 *)actor + 0xA5) = 0xFF;
        } else {
            *(s8 *)((u8 *)actor + 0xA5) = 0;
        }
        *(s32 *)((u8 *)actor + 0xA0) = (s32) ((alpha << 0x18) | (red << 0x10) | (green << 8) | blue);
        *(s8 *)((u8 *)actor + 0xA6) = (s8) rate;
    }
    *(u8 *)((u8 *)actor + 0xA4) = 6U;
}
extern s32 frameTicks;

void func_1502EAFC(void *actor) {
    switch (*(u8 *)((u8 *)actor + 0xA4)) {
    case 2:
    case 3: {
        s32 step = *(u8 *)((u8 *)actor + 0xA6) * frameTicks;
        u8 level = *(u8 *)((u8 *)actor + 0xA5);

        if (step < (s32) level) {
            *(u8 *)((u8 *)actor + 0xA5) = (u8) (level - step);
        } else {
            *(u8 *)((u8 *)actor + 0xA5) = 0U;
        }
    }
        break;
    case 5: {
        s32 decay = frameTicks * 0xA;
        u8 level = *(u8 *)((u8 *)actor + 0xA7);

        if (decay < (s32) level) {
            *(u8 *)((u8 *)actor + 0xA7) = (u8) (level - decay);
        } else {
            *(u8 *)((u8 *)actor + 0xA4) = 0U;
        }
    }
        /* fallthrough */
    case 4:
        *(u8 *)((u8 *)actor + 0xA5) += *(u8 *)((u8 *)actor + 0xA6) * frameTicks;
        break;
    case 6: {
        s32 step = *(u8 *)((u8 *)actor + 0xA6) * frameTicks;
        u8 level = *(u8 *)((u8 *)actor + 0xA5);

        if ((s32) level < (0xFF - step)) {
            *(u8 *)((u8 *)actor + 0xA5) = (u8) (level + step);
        } else {
            *(u8 *)((u8 *)actor + 0xA5) = 0xFFU;
        }
        *(u8 *)((u8 *)actor + 0xA4) = 7U;
    }
        break;
    case 7: {
        s32 step = *(u8 *)((u8 *)actor + 0xA6) * frameTicks;
        u8 level = *(u8 *)((u8 *)actor + 0xA5);

        if (step < (s32) level) {
            *(u8 *)((u8 *)actor + 0xA5) = (u8) (level - step);
        } else {
            *(u8 *)((u8 *)actor + 0xA4) = 0U;
        }
    }
        break;
    }
}
f32 func_15047C00(f32);

void func_1502EC34(u8 *actor, s32 *outRed, s32 *outGreen, s32 *outBlue, s32 *outAlpha) {
    f32 value;
    u32 packed;

    switch (actor[0xA4]) {
    case 1:
        *outRed = actor[0xA5];
        *outGreen = actor[0xA6];
        *outBlue = actor[0xA7];
        packed = *(u32 *)(actor + 0xA0);
        if (packed >= 0x100U) {
            value = *(f32 *)packed;
            value = value < 0.0f ? 0.0f : (value > 255.0f ? 255.0f : value);
            *outAlpha = (s32)(value * 2.55f);
            return;
        }
        *outAlpha = packed;
        return;
    case 2:
    case 3:
        *outRed = 0;
        *outGreen = 0;
        *outBlue = 0;
        *outAlpha = actor[0xA5];
        if (actor[0xA4] == 3) {
            *outAlpha = 0xFF - *outAlpha;
        }
        return;
    case 4:
    case 5: {
        s32 alpha;

        alpha = (*(s32 *)(actor + 0xA0) >> 24) & 0xFF;
        *outRed = (*(s32 *)(actor + 0xA0) >> 16) & 0xFF;
        *outGreen = (*(s32 *)(actor + 0xA0) >> 8) & 0xFF;
        *outBlue = *(u32 *)(actor + 0xA0) & 0xFF;
        value = func_15047C00((f32)(u32)actor[0xA5] * 0.024543693f);
        *outAlpha = (s32)((f32)alpha + (64.0f * ((value + 1.0f) * 0.5f)));
        *outAlpha += ((0xFF - *outAlpha) * (0xFF - actor[0xA7])) >> 8;
    } break;
    case 6:
    case 7: {
        s32 alpha;

        alpha = (*(s32 *)(actor + 0xA0) >> 24) & 0xFF;
        *outRed = (*(s32 *)(actor + 0xA0) >> 16) & 0xFF;
        *outGreen = (*(s32 *)(actor + 0xA0) >> 8) & 0xFF;
        *outBlue = *(u32 *)(actor + 0xA0) & 0xFF;
        *outAlpha = 0xFF - ((actor[0xA5] * alpha) >> 8);
    } break;
    }
}
extern u8 D_800CC33A[];

s32 actorNormalizeBlinkControl(s32 index, s32 slot) {
    s32 v = D_800CC33A[(index * 0x32C) + slot];
    s32 r;
    if (v >= 2) {
        if (v >= 4) {
            r = 2;
        } else {
            r = v - 2;
        }
    } else {
        r = v;
    }
    return r;
}
void func_1507E3C0(void *);

void actorUpdateBlinkCode(s32 index) {
    u8 state;
    s32 i;

    for (i = 0; i != 2; i++) {
        if (((Game58F80Actor *)&actors)[index].field6C[i] >= 10) {
            continue;
        }
        state = actorNormalizeBlinkControl(index, i);
        if (state == 0) {
            if (((Game58F80Actor *)&actors)[index].field6C[i] > 0) {
                ((Game58F80Actor *)&actors)[index].field6C[i]--;
            }
        } else if (state == 1) {
            if (((Game58F80Actor *)&actors)[index].field6C[i] < 2) {
                ((Game58F80Actor *)&actors)[index].field6C[i]++;
            }
        } else {
            ((Game58F80Actor *)&actors)[index].field6C[i] = 1;
        }
    }
    func_1507E3C0(&((Game58F80Actor *)&actors)[index]);
}
typedef struct Game58F80TileExtent {
    u32 words[2];
    u16 width;
    u16 height;
} Game58F80TileExtent;

typedef struct Game58F80TileCommand {
    u32 word0;
    u32 word1;
} Game58F80TileCommand;

extern Game58F80TileExtent *modelTextureEntries[];

u8 *actorGetExpressionRecord(void *, s32);
extern void *modelInfoTable[];

void *func_1502F01C(Game58F80Command *gdl, s32 index) {
    s32 kind;
    u8 selected[2];
    u8 *actor;
    u8 *record;
    s32 i;
    Game58F80TileExtent *tiles;
    s32 values[2];

    actor = &actors + index * 0x32C;
    kind = actor[4];
    record = 0;
    for (i = 0; i != 2; i++) {
        u8 selection = actor[i + 0x6C];

        if (selection >= 10) {
            selected[i] = selection - 10;
        } else {
            u8 animation;

            selected[i] = ((u8 (*)[3])((u8 *)modelInfoTable[kind] + 8))[i][selection];
            animation = actor[0x6F];
            if (animation && record == 0) {
                record = actorGetExpressionRecord(actor, animation);
            }
            if (record != 0) {
                values[0] = record[0];
                values[1] = record[1];
                if (record != 0) {
                    if (values[i] != ((u8 *)modelInfoTable[kind])[i * 3 + 10]) {
                        if (actor[i + 0x6C] == 0) {
                            selected[i] = values[i];
                        }
                    } else {
                        selected[i] = values[i];
                    }
                }
            }
        }
    }
    tiles = modelTextureEntries[actor[4]];
    if (tiles != 0) {
        { Game58F80Command *g = gdl++; g->first = 0xDB060018; g->second = tiles[selected[0]].words[0]; }
        { Game58F80Command *g = gdl++; g->first = 0xDB06001C; g->second = tiles[selected[1]].words[0]; }
        { Game58F80Command *g = gdl++; g->first = 0xDB060028; g->second = tiles[actor[0x68]].words[0]; }
        { Game58F80Command *g = gdl++; g->first = 0xDB06002C; g->second = tiles[actor[0x69]].words[0]; }
    }
    return gdl;
}


typedef struct Game58F80LinkActor {
    s32 active;
    u8 pad4[3];
    u8 field7;
    u8 field8;
    u8 field9;
    u8 fieldA;
    u8 fieldB[4];
    u8 fieldF;
    u8 pad10[4];
    f32 field14;
    f32 field18;
    f32 field1C;
    f32 field20;
    u8 pad24[0x18];
    f32 field3C;
    f32 field40;
    u8 pad44[0x18];
    s32 field5C;
    u8 pad60[5];
    u8 owner65;
    u8 pad66[0x10];
    u16 field76;
    u16 field78;
    u16 field7A;
    u8 pad7C[0x85];
    u8 flags101;
    u8 pad102[0x7E];
    f32 field180;
    u8 pad184[0x50];
    f32 (*transforms)[4][4];
    u8 pad1D8[0x154];
} Game58F80LinkActor;

void func_1502F264(s32 index) {
    Game58F80LinkActor *actor = (Game58F80LinkActor *)((u32)&actors + index * 0x32C);
    Game58F80LinkActor *parent;
    f32 (*transform)[4][4];
    u8 *src;
    u8 *dst;
    s32 i;

    if (actor->owner65 != 0) {
        parent = &((Game58F80LinkActor *)&actors)[actor->owner65 - 1];
        if ((actor->flags101 & 2) != 2) {
            transform = parent->transforms;
            if (transform == NULL) {
                actor->field14 = parent->field14;
                actor->field18 = parent->field18;
                actor->field1C = parent->field1C;
            } else {
                transform += actor->field5C;
                actor->field14 = (*transform)[3][0];
                actor->field18 = (*transform)[3][1];
                actor->field1C = (*transform)[3][2];
            }
            actor->field180 = parent->field180;
            actor->field20 = -4.0f;
            if (!(actor->flags101 & 0x20)) {
                actor->field76 = parent->field76;
                actor->field3C = parent->field3C;
                actor->field40 = parent->field40;
                actor->field76 = parent->field76;
                actor->field7A = parent->field7A;
                actor->field78 = parent->field78;
            }
            if (!(actor->flags101 & 0x40)) {
                actor->field7 = parent->field7;
                actor->field8 = parent->field8;
                actor->field9 = parent->field9;
                actor->fieldA = parent->fieldA;
                actor->fieldF = parent->fieldF;
                for (i = 0, src = (u8 *)parent, dst = (u8 *)actor; i <= maxPlayerIndex; i++, src++, dst++) { // FAKE: parallel src/dst byte cursors; indexing fieldB[i] changes the loop (fdiff 1)
                    dst[0xB] = src[0xB];
                }
            }
        }
    }
}

void func_1502F490(struct127 *, f32 *, f32 *, f32 *, s32);
extern u8 D_800D121C;

void func_1502F3C8(void) {
    s32 i;

    for (i = 0; i < 25; i++) {
        if (GAME58F80_ACTORS[i].interaction_state == 0) {
            continue;
        }
        if (GAME58F80_ACTORS[i].supportActorSlot == 0) {
            continue;
        }
        GAME58F80_ACTORS[i].y_position = GAME58F80_ACTORS[i].unk180;
        func_1502F490(&GAME58F80_ACTORS[GAME58F80_ACTORS[i].supportActorSlot - 1], &GAME58F80_ACTORS[i].x_position, &GAME58F80_ACTORS[i].y_position, &GAME58F80_ACTORS[i].z_position, *(u16 *)((u8 *)&GAME58F80_ACTORS[i] + 0x19E));
        if (GAME58F80_ACTORS[i].y_position < GAME58F80_ACTORS[i].unk180) {
            GAME58F80_ACTORS[i].y_position = GAME58F80_ACTORS[i].unk180;
        } else {
            GAME58F80_ACTORS[i].unk180 = GAME58F80_ACTORS[i].y_position;
        }
    }
}
typedef struct {
    u32 start;
    s32 count;
    s32 index;
} Game58F80Seg;

typedef struct {
    s32 offset[3];
} Game58F80Tri;

extern Game58F80Tri *modelSupportTriangles[];
extern s32 modelStreamBase[];
extern u16 D_800C5EF8[];
extern Game58F80Seg *modelVertexSegments[];
void matrixTransformPoint(void *, f32, f32, f32, f32 *, f32 *, f32 *);

void func_1502F490(struct127 *actor, f32 *x, f32 *y, f32 *z, s32 triangle) {
    f32 delta[3];
    f32 hit[3];
    s32 idx[3];
    s32 j;
    s32 k;
    s32 found;
    s32 model;
    u8 *mtx;
    s16 *verts[3];
    f32 tri[2][3][3];
    f32 e1[2][3];
    f32 e2[2][3];
    s32 i;
    f32 u;
    f32 v;

    model = actor->id;
    if (modelSupportTriangles[model] == NULL) {
        return;
    }
    for (i = 0; i < 3; i++) {
        verts[i] = (s16 *)(modelSupportTriangles[model][triangle].offset[i] + modelStreamBase[model]);
    }
    j = 0;
    found = 0;
    do {
        if (j == D_800C5EF8[model]) {
            return;
        }
        for (i = 0; i < 3; i++) {
            if (!((1 << i) & found)) {
                if ((u32)verts[i] >= modelVertexSegments[model][j].start &&
                    (u32)verts[i] < modelVertexSegments[model][j].start + modelVertexSegments[model][j].count * 16) {
                    found = (1 << i) | found;
                    idx[i] = modelVertexSegments[model][j].index;
                }
            }
        }
        j++;
    } while (found != 7);
    if (*(u8 **)((u8 *)actor + 0x1D8) == NULL || *(u8 **)((u8 *)actor + 0x1D4) == NULL) {
        return;
    }
    mtx = *(u8 **)((u8 *)actor + 0x1D8);
    for (i = 0; i < 2; i++) {
        if (i == 1) {
            mtx = *(u8 **)((u8 *)actor + 0x1D4);
        }
        for (k = 0; k < 3; k++) {
            matrixTransformPoint(mtx + (idx[k] << 6), verts[k][0], verts[k][1], verts[k][2],
                          &tri[i][k][0], &tri[i][k][1], &tri[i][k][2]);
        }
    }
    for (i = 0; i < 2; i++) {
        for (k = 0; k < 3; k++) {
            e1[i][k] = tri[i][1][k] - tri[i][0][k];
            e2[i][k] = tri[i][2][k] - tri[i][0][k];
        }
    }
    delta[0] = *x - tri[0][0][0];
    delta[1] = *y - tri[0][0][1];
    delta[2] = *z - tri[0][0][2];
    u = e1[0][0] * e2[0][2] - e1[0][2] * e2[0][0];
    if (u != 0.0f) {
        u = (delta[0] * e2[0][2] - delta[2] * e2[0][0]) / u;
    } else {
        u = -100.0f;
    }
    if (u < 0.0f || u > 1.0f) {
        return;
    }
    if (e2[0][2] != 0.0f) {
        v = (delta[2] - u * e1[0][2]) / e2[0][2];
    } else {
        v = -100.0f;
    }
    if (v < 0.0f || v > 1.0f) {
        return;
    }
    for (i = 0; i < 3; i++) {
        hit[i] = u * e1[1][i] + e2[1][i] * v;
    }
    delta[1] = u * e1[0][1] + e2[0][1] * v;
    *x += hit[0] + tri[1][0][0] - delta[0] - tri[0][0][0];
    *y += hit[1] + tri[1][0][1] - delta[1] - tri[0][0][1];
    *z += hit[2] + tri[1][0][2] - delta[2] - tri[0][0][2];
}
extern void *func_10003C40(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern void func_10023A10(void *arg0, void *arg1, s32 arg2);

void func_1502F948(struct127 *actor) {
    s32 id;
    void *buffer;

    if ((actor->unkF8 & 0x4000) == 0 ||
        *(s32 *)((u8 *)actor + 0x264) == 0 ||
        actor->matrices == 0) {
        return;
    }
    id = actor->id;
    if (*(void **)((u8 *)actor + 0x1D8) == 0) {
        buffer = func_10003C40(modelMatrixCounts[id] << 6, 1, 1, 2);
        *(void **)((u8 *)actor + 0x1D8) = buffer;
        if (buffer == 0) {
            return;
        }
    }
    func_10023A10(actor->matrices, *(void **)((u8 *)actor + 0x1D8), modelMatrixCounts[id] << 6);
}
void *func_150C3160(void *, void *);

typedef struct D4KTileActor {
    u8 pad0[4];
    u8 kind;
    u8 pad5[0x275];
    s16 tileS[2];
    s16 tileT[2];
    u8 pad282[0xAA];
} D4KTileActor;

void *func_1502F9FC(Game58F80Command *gdl, s32 index) {
    D4KTileActor *actor;
    s32 kind;
    s32 tile;
    s32 i;
    Game58F80TileExtent *extent;
    s32 uls, ult, lrs, lrt;

    actor = &((D4KTileActor *)&actors)[index];
    kind = actor->kind;
    if (kind == 0x89 || kind == 0xBA) {
        return func_150C3160(gdl, actor);
    }
    if (kind == 0) {
        tile = 14;
    } else if (kind == 0x96) {
        tile = 7;
    } else if (kind == 0x28) {
        tile = 4;
    } else if (kind == 1 || kind == 2 || kind == 3 || kind == 4) {
        tile = 5;
    } else {
        tile = 0;
    }
    if (modelTextureEntries[kind] != 0) {
        for (i = 0; i != 2; i++) {
            extent = &modelTextureEntries[kind][tile];
            uls = (u16)(((D4KTileActor *)&actors)[index].tileS[i] + 2); // FAKE: re-reads the tile words through the global table instead of actor; going through actor changes codegen (fdiff 1)
            ult = (u16)(((D4KTileActor *)&actors)[index].tileT[i] + 2); // FAKE: same re-read of the tile words through the global table
            lrs = (u16)(extent->width * 4 - 2);
            lrt = (u16)(extent->height * 4 - 2);
            { Game58F80Command *g = gdl++; g->first = SHL(0xF2, 24, 8) | SHL((u16)uls, 12, 12) | SHL((u16)ult, 0, 12); g->second = SHL(5 - i, 24, 3) | SHL((u16)lrs, 12, 12) | SHL((u16)lrt, 0, 12); } // FAKE: (u16) on the already-16-bit operands emits one as1-deleted and-0xFFFF per term; each burns the ring register the target skips (Q1512, Q0374)
        }
    }
    return gdl;
}
extern u16 modelAnimationCounts[];
extern void *modelDataTable[];
void actorStartAnimation(void *, u16, f32, f32, f32, f32, s32);

/* Semantic role: actor_apply_representation_override.
 * Zero returns; 0xFF clears the override and applies entry zero. Other selectors
 * apply a changed, in-range one-based entry, then check routes and expression.
 * Rejected nonzero selectors remain stored and still inhibit automatic choice.
 * See docs/evidence/assets/naming/actor_representation_selection_semantics.md.
 */
void actorApplyRepresentationOverride(struct127 *actor) {
    s32 next;
    void *old;
    s32 selection;

    if (actor->representationOverride == 0) {
        return;
    }
    old = modelDataTable[actor->id];
    if (actor->representationOverride == 0xFF) {
        actor->representationOverride = 0;
        next = 0;
    } else {
        next = actor->representationOverride - 1;
        if (next >= actor->unk2C9 || next == ((u8 *)actor)[0x1C8]) {
            return;
        }
    }
    selection = (*(u8 **)((u8 *)actor + 0x2C4))[next];
    actorAssignModel(((u8 *)actor - &actors) / 0x32C, selection, 0);
    ((u8 *)actor)[0x1C8] = next;
    if (cutsceneState == 1) {
        cutsceneTrackedActorsOnly = 0;
    }
    if (old != modelDataTable[selection]) {
        if (actor->animationIndex.uh >= modelAnimationCounts[selection]) {
            actor->animationIndex.uh = 0xFFFF;
            actorStartAnimation(actor, 0, 1.0f, 0.0f, 0.0f, 0.0f, 0);
        } else {
            s32 anim = actor->animationIndex.uh;

            actor->animationIndex.uh = 0xFFFF;
            actorStartAnimation(actor, anim, 1.0f, 0.0f, 0.0f, 0.0f, 0);
        }
    }
    if (cutsceneState == 1) {
        cutsceneTrackedActorsOnly = 1;
    }
    actorRestoreDefaultExpression(actor);
}extern u8 extendedMemoryActive;
extern s32 currentLevel;
extern u8 modelUnloadCountdowns;

typedef struct {
    u8 pad0[0x2E];
    u8 timer;
} Sub_1502FD70;

typedef struct {
    u8 pad0[4];
    u8 id;
    u8 pad5[0x144 - 5];
    Sub_1502FD70 *sub;
} Actor_1502FD70;

void func_1502FD70(void *rawActor) {
    Actor_1502FD70 *actor = rawActor;
    u8 id = actor->id;
    u8 *slot;

    if ((extendedMemoryActive == 0) && (currentLevel == 0x1D)) {
        (&modelUnloadCountdowns)[id] = 2;
        return;
    }
    slot = &(&modelUnloadCountdowns)[id];
    if (*slot != 0xFF) {
        if (actor->sub != NULL) {
            if (actor->sub->timer != 0xFF) {
                if (actor->sub->timer != 0) {
                    if (*slot < actor->sub->timer * 30) {
                        *slot = actor->sub->timer * 30;
                    }
                } else {
                    goto set3;
                }
            }
        } else {
set3:
            *slot = 3;
        }
    }
}
