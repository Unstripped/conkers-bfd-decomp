#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1944C0.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_state_callback_helper_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_15167C58
 * - func_15167E0C
 * - func_15168118
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */


extern u8 effectKindTable;

typedef struct Game1944C0Struct115 { void (*unk0)(void *); u8 pad4[0x14]; void (*unk18)(void); u8 pad1C[0x18]; } struct115;

void func_15167010(void) {
    struct115 *var_s0;
    struct115 *end;
    void (*func)(void);
    s32 pad; // FAKE: unused local forces the third saved register (s2) of the original frame

    var_s0 = (struct115 *)&effectKindTable;
    end = (struct115 *)((u32)var_s0 + 0x1484);
    pad = 0;
    for (;;) {
        func = (void (*)(void))var_s0->unk18;
        if (func != 0) {
            func();
        }
        var_s0++;
        pad ^= 0; // FAKE: no-op xor keeps the pad local live across the loop
        if ((u32)var_s0 >= (u32)end) {
            break;
        }
    }
}
extern void (*D_8008CB64)(void);
extern void (*D_8008CB70)(void);

void func_1516706C(void) {
    void (**var_s0)(void);
    void (**var_s1)(void);
    void (*temp_v0)(void);

    var_s1 = (var_s0 = &D_8008CB64, &D_8008CB70); // FAKE: comma expression assigns both table pointers in one statement
    do {
        temp_v0 = *var_s0;
        if (temp_v0 != 0) {
            temp_v0();
        }
        var_s0++;
    } while (var_s0 != var_s1);
}
struct Game1944C0Node;

typedef struct Game1944C0ProcessNode {
    u8 pad0[8];
    struct Game1944C0Node *next;
} Game1944C0ProcessNode;

typedef struct Game1944C0CallbackEntry {
    void (*callback)(struct Game1944C0Node *);
    u8 pad4[0x30];
} Game1944C0CallbackEntry;

extern struct Game1944C0Node *effectListHeads[][104];
extern s8 effectTraversalDepth;
extern struct Game1944C0Node *effectTraversalNext[];

void func_151670C0(void) {
    struct Game1944C0Node *node;
    s32 column;
    s32 row;

    for (row = 0; row < 2; row++) {
        for (column = 0; column < 0x65; column++) {
            if (((Game1944C0CallbackEntry *)&effectKindTable)[column].callback != 0) {
                node = effectListHeads[row][column];
                effectTraversalDepth++;
                while (node != 0) {
                    effectTraversalNext[effectTraversalDepth] = ((Game1944C0ProcessNode *)node)->next;
                    ((Game1944C0CallbackEntry *)&effectKindTable)[column].callback(node);
                    node = effectTraversalNext[effectTraversalDepth];
                }
                effectTraversalDepth--;
            }
        }
    }
}
typedef struct Game1944C0CallbackEntry2 {
    void (*callback0)(struct Game1944C0Node *);
    void (*callback1)(struct Game1944C0Node *);
    u8 pad8[0x2C];
} Game1944C0CallbackEntry2;

void func_151671E8(void) {
    struct Game1944C0Node *node;
    s32 column;
    s32 row;

    for (row = 0; row < 2; row++) {
        for (column = 0; column < 0x65; column++) {
            if (((Game1944C0CallbackEntry2 *)&effectKindTable)[column].callback1 != 0) {
                node = effectListHeads[row][column];
                effectTraversalDepth++;
                while (node != 0) {
                    effectTraversalNext[effectTraversalDepth] = ((Game1944C0ProcessNode *)node)->next;
                    ((Game1944C0CallbackEntry2 *)&effectKindTable)[column].callback1(node);
                    node = effectTraversalNext[effectTraversalDepth];
                }
                effectTraversalDepth--;
            }
        }
    }
}
typedef struct Game1944C0UpdateEntry {
    u8 pad0[0xC];
    void (*update)(struct Game1944C0Node *);
    u8 pad10[0x24];
} Game1944C0UpdateEntry;

f32 func_15047D60(f32);
f32 func_15047C00(f32);
extern s32 maxPlayerIndex;
extern struct108 *cameras;
extern f32 D_800DD1D0[2];
extern f32 cameraAngleSine[];
extern f32 cameraAngleCosine[];

void effectsUpdateAll(void) {
    struct Game1944C0Node *node;
    s32 column;
    s32 row;

    {
        s32 i;
        f32 angle;

        for (i = 0; i < maxPlayerIndex + 1; i++) {
            angle = cameras[i].viewYawRadians;
            cameraAngleSine[i] = func_15047D60(angle);
            cameraAngleCosine[i] = func_15047C00(angle);
        }
        angle = cameras->viewYawRadians;
        D_800DD1D0[0] = func_15047D60(angle);
        D_800DD1D0[1] = func_15047C00(angle);
    }
    for (column = 0; column < 0x68; column++) {
        for (row = 0; row < 2; row++) {
            if (effectListHeads[row][column] != 0 && ((Game1944C0UpdateEntry *)&effectKindTable)[column].update != 0) {
                node = effectListHeads[row][column];
                effectTraversalDepth++;
                while (node != 0) {
                    effectTraversalNext[effectTraversalDepth] = ((Game1944C0ProcessNode *)node)->next;
                    ((Game1944C0UpdateEntry *)&effectKindTable)[column].update(node);
                    node = effectTraversalNext[effectTraversalDepth];
                }
                effectTraversalDepth--;
            }
        }
    }
}
typedef struct Game74F8Command {
    u32 w0, w1;
} Game74F8Command;
typedef struct Game74F8Entry {
    u8 pad0[8];
    s32 (*draw)(s32, struct Game1944C0Node *, s16);
    u8 padC[4];
    s32 startList;
    s32 (*pre)(s32, s32, s32, s16);
    u8 pad18[8];
    s32 (*post)(s32, s32, s16);
    s32 endList;
    u8 pad28[8];
    s8 mode;
    u8 pad31[3];
} Game74F8Entry;
void effectGroupColumnRange(s32, s32 *, s32 *);
extern s32 activityCode;
extern u8 identityMtx[];
extern u8 drawBufferIndex;
extern s32 gfxListBuffers[];
extern s32 gfxListCommandLimit;
extern s8 D_800D2DAB;
extern u32 effectCachedTexture;
extern s32 D_800DD1B4, D_800DD1B8;
extern s16 effectCachedTextureMode, effectCachedCombineKey;
extern s16 effectCachedPrimRed, effectCachedPrimGreen, effectCachedPrimBlue, effectCachedPrimAlpha;
extern s16 effectCachedEnvRed, effectCachedEnvGreen, effectCachedEnvBlue, effectCachedEnvAlpha;
extern s16 D_800DD1F8;
extern s32 effectCachedGeometrySet, effectCachedGeometryClear;
extern s16 effectCachedPrimMinLevel, effectCachedPrimLodFrac;
extern s32 effectCachedTextureClamp, effectCachedTextureOriginS, effectCachedTextureOriginT, effectCachedTextureSprite, effectCachedOtherModeHi, effectCachedOtherModeLo;
extern s32 D_800DD220, D_800DD224, D_800DD228;

s32 effectsDrawGroup(s32 displayList, s32 group, s16 arg2, s32 row) {
    s32 column;
    s32 start;
    s32 end;
    struct Game1944C0Node **head;
    struct Game1944C0Node *node;
    Game74F8Command *command;
    s32 mark0;
    s32 prev;
    s32 mark1;
    s32 overflowed;
    s32 overflow;

    { Game74F8Command *command = (Game74F8Command *)displayList; displayList += 8; command->w0 = 0xDA380003; command->w1 = (u32)identityMtx; }
    effectGroupColumnRange(group, &start, &end);
    for (column = start; column < end; column++) {
        if (((Game74F8Entry *)&effectKindTable)[column].draw != NULL) {
            head = &effectListHeads[row][column];
            if (*head != NULL) {
                activityCode = (column & 0xFFFFFF) | 0x07000000;
                overflowed = 0;
                if (((Game74F8Entry *)&effectKindTable)[column].mode == 0) {
                    mark0 = displayList;
                }
                if (((Game74F8Entry *)&effectKindTable)[column].mode == 1) {
                    mark1 = displayList;
                }
                D_800D2DAB = 0;
                D_800DD228 = 0;
                D_800DD220 = 0;
                D_800DD224 = 2;
                effectCachedTexture = -1;
                D_800DD1B4 = -1;
                D_800DD1B8 = -1;
                effectCachedTextureMode = 0;
                effectCachedCombineKey = 0;
                effectCachedPrimRed = effectCachedPrimGreen = effectCachedPrimBlue = effectCachedPrimAlpha = -1;
                effectCachedEnvRed = effectCachedEnvGreen = effectCachedEnvBlue = effectCachedEnvAlpha = -1;
                D_800DD1F8 = 0;
                effectCachedGeometrySet = 0;
                effectCachedGeometryClear = 0;
                effectCachedPrimMinLevel = -1;
                effectCachedPrimLodFrac = -1;
                effectCachedTextureClamp = -1;
                effectCachedTextureOriginS = -1;
                effectCachedTextureOriginT = -1;
                effectCachedTextureSprite = 0;
                effectCachedOtherModeHi = 0;
                effectCachedOtherModeLo = 0;
                if (((Game74F8Entry *)&effectKindTable)[column].startList != 0) {
                    { Game74F8Command *command = (Game74F8Command *)displayList; displayList += 8; command->w0 = 0xDE000000; command->w1 = ((Game74F8Entry *)&effectKindTable)[column].startList; }
                }
                if (((Game74F8Entry *)&effectKindTable)[column].pre != NULL) {
                    displayList = ((Game74F8Entry *)&effectKindTable)[column].pre(displayList, column, row, arg2);
                }
                { Game74F8Command *command = (Game74F8Command *)displayList; displayList += 8; command->w0 = 0xD9FDFFFF; command->w1 = 0; }
                node = *head;
                if (((Game74F8Entry *)&effectKindTable)[column].mode == 1) {
                    effectTraversalDepth++;
                    while (node != NULL) {
                        effectTraversalNext[effectTraversalDepth] = ((Game1944C0ProcessNode *)node)->next;
                        prev = displayList;
                        displayList = ((Game74F8Entry *)&effectKindTable)[column].draw(displayList, node, arg2);
                        overflow = (gfxListCommandLimit < ((displayList - gfxListBuffers[drawBufferIndex]) >> 3)) ? 1 : 0;
                        if (overflow != 0) {
                            overflowed = 1;
                            displayList = prev;
                        }
                        node = effectTraversalNext[effectTraversalDepth];
                    }
                    effectTraversalDepth--;
                } else {
                    effectTraversalDepth++;
                    while (node != NULL) {
                        effectTraversalNext[effectTraversalDepth] = ((Game1944C0ProcessNode *)node)->next;
                        displayList = ((Game74F8Entry *)&effectKindTable)[column].draw(displayList, node, arg2);
                        node = effectTraversalNext[effectTraversalDepth];
                    }
                    effectTraversalDepth--;
                }
                if (((Game74F8Entry *)&effectKindTable)[column].endList != 0) {
                    { Game74F8Command *command = (Game74F8Command *)displayList; displayList += 8; command->w0 = 0xDE000000; command->w1 = ((Game74F8Entry *)&effectKindTable)[column].endList; }
                }
                if (((Game74F8Entry *)&effectKindTable)[column].post != NULL) {
                    displayList = ((Game74F8Entry *)&effectKindTable)[column].post(displayList, column, arg2);
                }
                if (overflowed != 0) {
                    overflow = (gfxListCommandLimit < ((displayList - gfxListBuffers[drawBufferIndex]) >> 3)) ? 1 : 0;
                    if (overflow != 0) {
                        command = (Game74F8Command *)displayList; displayList += 8; command->w0 = 0xD9FFFFFF; command->w1 = 1;
                        return mark1;
                    }
                }
                if (((Game74F8Entry *)&effectKindTable)[column].mode == 0) {
                    overflow = (gfxListCommandLimit < ((displayList - gfxListBuffers[drawBufferIndex]) >> 3)) ? 1 : 0;
                    if (overflow != 0) {
                        command = (Game74F8Command *)displayList; displayList += 8; command->w0 = 0xD9FFFFFF; command->w1 = 1;
                        return mark0;
                    }
                }
                activityCode = 0;
            }
        }
    }
    { Game74F8Command *command = (Game74F8Command *)displayList; displayList += 8; command->w0 = 0xD9FFFFFF; command->w1 = 1; }
    return displayList;
}
typedef struct Game1944C0AllocatedEffect {
    s8 field_0;
    s8 field_1;
    u8 pad2[0xA];
    u8 field_C;
} Game1944C0AllocatedEffect;

Game1944C0AllocatedEffect *func_10003C6C(s32, s32, s32, s32, u8);
void effectListInsert(void *, s32);

void *func_15167A68(s32 column, s32 row, s32 size, s32 arg3, u8 arg4, u8 arg5) {
    Game1944C0AllocatedEffect *effect;
    Game1944C0AllocatedEffect *result;
    Game1944C0AllocatedEffect *sp24; // FAKE: second copy of effect spilled across the call, result reloaded from it

    effect = func_10003C6C(size, 1, arg3, 0, arg5);
    result = effect;
    if (effect != 0) {
        effect->field_1 = row;
        sp24 = effect;
        effectListInsert(result, column);
        result = sp24;
        result->field_C = arg4;
    }
    return result;
}

typedef struct Game1944C0Effect28 {
    u8 pad0[0x10];
    u8 payload[0x18];
} Game1944C0Effect28;

void func_10023A10(void *, void *, s32);

void func_15167AD8(void *arg0, u8 arg1, s32 arg2) {
    Game1944C0Effect28 *effect;

    effect = func_15167A68(3, arg2, sizeof(*effect), 0, arg1, 1);
    if (effect != 0) {
        func_10023A10(arg0, effect->payload, sizeof(effect->payload));
        effect->payload[0x13] = 0xFF;
    }
}
typedef void (*Game1944C0EffectCallback)(void);
extern Game1944C0EffectCallback D_8008CA20[];

typedef struct Game1944C0AnimatedEffect {
    u8 pad0[0x10];
    u8 *data;
    s16 frame;
    s16 step;
    u8 pad18[0xA];
    s8 fade;
    u8 alpha;
    u8 callback;
} Game1944C0AnimatedEffect;
void func_15167B44(void *arg0)
{
  typedef struct
  {
    u8 pad[4];
    u8 frameCount;
  } Inner;
  typedef struct
  {
    u8 pad0[0x10];
    Inner *animation;
    s16 frame;
    s16 frameStep;
    u8 pad18[0xA];
    s8 fadeRate;
    u8 alpha;
    u8 callbackIndex;
  } Local;
  Local *a = arg0;
  s8 v1;
  u32 v0;
  s16 a2;
  if (a->callbackIndex != 0)
  {
    ((void (*)(void *))D_8008CA20[a->callbackIndex])(a);
  }
  v1 = a->fadeRate;
  if (v1 > 0)
  {
    v0 = a->alpha;
    if (v1 < ((s32) v0))
    {
      a->alpha = v0 - v1;
    }
    else
    {
      a->frame = a->animation->frameCount << 8;
    }
  }
  else
    if (v1 < 0)
  {
    a2 = a->frame;
    if ((a2 / 256) >= (a->animation->frameCount - 1))
    {
      if ((v1 && v1) && v1) // FAKE: dead (v1 && v1) && v1 test colours v1 across the branch
      {
      }
      v0 = a->alpha;
      if ((-v1) < ((s32) v0))
      {
        a->alpha = v0 - (-v1);
        a->frame = a2 - a->frameStep;
      }
    }
  }
  a->frame = a->frame + a->frameStep;
  if ((a->frame / 256) >= ((s32) a->animation->frameCount))
  {
    effectNodeDestroy((struct102 *) a);
  }
}
typedef struct {
    u8 pad0[0x10];
    s32 **table;
    s16 frame;
    u8 pad16[2];
    s16 values[5];
    s8 field22;
    u8 field23;
} Game1944C0RenderInput;

typedef struct {
    s32 word0;
    s32 word1;
} Game1944C0Flags;

typedef struct {
    s32 mode;
    u8 pad04[4];
    s32 value;
    u8 pad0C[8];
    s16 values[5];
    u8 field1E;
    u8 pad1F[2];
    s8 field21;
} Game1944C0RenderLocals;

s32 effectGfxSetTexture(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
void *effectGfxSetOtherMode(void *, s32, s32, u8 *);
void *spriteDrawWorld(void *, s16 *);
extern Game1944C0Flags renderModePresets[];

s32 func_15167C58(s32 gdl, Game1944C0RenderInput *obj, u16 view) {
    s32 **table;
    Game1944C0RenderLocals locals;

    if (view) {} // FAKE: dead read of view advances the ugen scratch ring by one
    locals.value = 1;
    table = obj->table; gdl = effectGfxSetTexture(gdl, (s32)table, obj->frame << 8, 2, 0x100, 0x100, // LAYOUT: one line puts lh frame before lw table
                                             (*table)[obj->frame >> 8], 5, (s32)locals.values,
                                             (u8 *)&locals.value, 3);
    locals.values[0] = obj->values[0];
    locals.values[1] = obj->values[1];
    locals.values[2] = obj->values[2];
    locals.values[3] = obj->values[3];
    locals.values[4] = obj->values[4];
    locals.field1E = obj->field23;
    locals.field21 = 0;
    if (obj->field22 != 0xFF) {
        locals.mode = 3;
    } else if (obj->field22 == 0xFF) {
        locals.mode = 9;
    }
    gdl = (s32)effectGfxSetOtherMode((void *)gdl, 0x2C00,
                             renderModePresets[locals.mode].word0 | renderModePresets[locals.mode].word1 | 4,
                             (u8 *)&locals.value);
    return (s32)spriteDrawWorld((void *)gdl, locals.values);
}
/* Call context: func_10023A10: unique active project prototype */

void *func_15167D84(void *arg0, s32 arg1, s32 arg2, s8 arg3, u8 arg4, s32 arg5) {
    void *v0 = func_15167A68(arg1 == 0 ? 5 : 0x42, arg5, arg2 + 0x50, 0, arg4, 1);

    if (v0 == 0) {
        return v0;
    }
    func_10023A10(arg0, (u8 *)v0 + 0x10, 0x38);
    ((s8 *)v0)[0x48] = arg3;
    return v0;
}
extern Game1944C0EffectCallback D_8008C9C8[];
extern s32 frameTicks;

typedef struct Game1944C0MovingEffect {
    u8 pad00[0x10];
    u8 *data;
    u8 pad14[8];
    s16 frame, step;
    s16 x, y, z;
    s16 vx, vz;
    u8 pad2A[2];
    u8 fx, fz, fy;
    s8 callback;
    s16 vy, gravity;
    u8 pad34[4];
    s16 lifetime;
    s8 fade;
    u8 pad3B[4];
    u8 alpha;
    u8 pad40[4];
    u16 flags;
    u8 pad46[2];
    s8 endCallback;
} Game1944C0MovingEffect;

void func_15167E0C(Game1944C0MovingEffect *arg0) {
    s32 value;
    u8 expired;
    s32 packedX;
    s32 delta;
    s32 maximum;
    s32 speed;
    s32 flags;
    Game1944C0EffectCallback callback;

    expired = 0;
    if (arg0->lifetime != 0x7FFF) {
        arg0->lifetime -= frameTicks;
        if (arg0->lifetime < 0) {
            arg0->lifetime = 0;
            expired = 1;
        }
    }
    if (arg0->fade > 0) {
        if (arg0->fade < arg0->alpha) {
            arg0->alpha -= arg0->fade;
        } else {
            arg0->lifetime = 0;
            expired = 1;
        }
    }
    if (arg0->callback != -1) {
        callback = D_8008C9C8[arg0->callback];
        if (callback != 0) callback();
    }
    if (arg0->lifetime != 0) {
        arg0->vy += arg0->gravity;
        value = arg0->y;
        value = (value << 8) | arg0->fy;
        delta = arg0->vy * frameTicks;
        value += delta;
        arg0->y = value >> 8;
        value = (u8)value;
        arg0->fy = value;
        packedX = arg0->x;
        packedX = (packedX << 8) | arg0->fx;
        delta = arg0->vx * frameTicks;
        packedX += delta;
        arg0->x = packedX >> 8;
        packedX = (u8)packedX;
        arg0->fx = packedX;
        value = arg0->z;
        value = (value << 8) | arg0->fz;
        delta = arg0->vz * frameTicks;
        value += delta;
        arg0->z = value >> 8;
        value = (u8)value;
        arg0->fz = value;
        speed = arg0->step;
        if (speed != 0) {
            maximum = (arg0->data[4] << 8) - 1;
            arg0->frame += speed * frameTicks;
            if (maximum < arg0->frame) {
                flags = arg0->flags;
                if (flags & 0x20) {
                    arg0->lifetime = 0;
                    expired = 1;
                } else {
                    arg0->flags = flags | 0x80;
                    if (arg0->flags & 2) {
                        arg0->frame = maximum - arg0->frame % maximum;
                        arg0->step = -arg0->step;
                    } else {
                        do {
                            arg0->frame -= maximum;
                        } while (maximum < arg0->frame);
                    }
                }
            } else if (arg0->frame < 0) {
                flags = arg0->flags;
                if (flags & 0x40) {
                    arg0->lifetime = 0;
                    expired = 1;
                } else if (flags & 2) {
                    arg0->frame = -arg0->frame % maximum;
                    arg0->step = -speed;
                } else {
                    do {
                        arg0->frame += maximum;
                    } while (arg0->frame < 0);
                }
            }
        }
    } else {
        expired = 1;
    }
    if (expired != 0) {
        if (arg0->endCallback != -1) D_8008CA20[arg0->endCallback]();
        effectNodeDestroy(arg0);
    }
}
#ifdef NON_MATCHING
typedef struct D3STexture {
    s32 *frames;
    u8 pad4[6];
    u8 type;
} D3STexture;

typedef struct D3SRenderObj {
    u8 pad0[0x10];
    D3STexture *texture;
    u32 renderMode;
    s32 yawOffset;
    s16 frame;
    u8 pad1E[2];
    s16 values[3];
    u8 pad26[0xE];
    s16 scaleX;
    s16 scaleY;
    u8 pad38[4];
    u8 primRed, primGreen, primBlue, primAlpha;
    u8 envRed, envGreen, envBlue;
    u8 pad43;
    u16 flags;
} D3SRenderObj;

typedef struct D3SRenderLocals {
    s32 mode;
    u8 pad4[7];
    u8 changed;
    u8 padC[8];
    s16 values[5];
    u8 pad1E[3];
    u8 flags;
} D3SRenderLocals;

f32 fabsf(f32);
#pragma intrinsic(fabsf)
s32 *effectGfxSetGeometryMode(s32 *, s32, s32);
s32 *effectGfxSetCombine(s32 *, u8, u8 *);
void *effectGfxSetPrimColor(void *, s32, s32, s32, s32, s32, s32, u8 *);
void *effectGfxSetEnvColor(void *, s32, s32, s32, s32, u8 *);
extern s32 textureLutMode;
extern f32 D_800A6CA0;
extern f32 D_800A6CA4;
extern u8 D_800907FC[];
extern u8 D_8009053C[];

s32 func_15168118(s32 gdl, D3SRenderObj *obj, s16 view) {
    D3STexture *texture;
    D3SRenderLocals locals;
    s32 *frames;
    s32 frameData;
    s32 value;
    f32 angle;
    struct108 *camera;
    s32 base;
    s32 red, green, blue;
    u8 primRed, primGreen, primBlue, primAlpha;

    locals.flags = 0;
    if (obj->flags & 4) {
        locals.flags = 1;
    }
    if (obj->flags & 8) {
        locals.flags |= 2;
    }
    locals.changed = 1;
    texture = obj->texture;
    frames = texture->frames;
    if (frames < (s32 *)0x10000000) {
        frameData = (s32)frames;
    } else {
        frameData = frames[obj->frame >> 8];
    }
    gdl = effectGfxSetTexture(gdl, (s32)texture, obj->frame << 8, 2, 0x100, 0x100, frameData, 5,
                        (s32)locals.values, &locals.changed, 3);
    locals.values[0] = obj->values[0];
    locals.values[1] = obj->values[1];
    locals.values[2] = obj->values[2];
    value = obj->scaleX;
    if (value < 0) {
        angle = fabsf(cameras[view].viewYawDegrees + (f32)(obj->yawOffset & 0xFF) * 1.40625f);
        while (angle >= 360.0f) {
            angle -= 360.0f;
        }
        if (angle >= 180.0f) {
            angle -= 180.0f;
        }
        if (angle >= 90.0f) {
            angle = 180.0f - angle;
        }
        value = (f32)value * angle * D_800A6CA0;
        if (value < 0x400) {
            value = 0x400;
        }
    }
    locals.values[3] = value;
    value = obj->scaleY;
    if (value < 0) {
        camera = &cameras[view];
        base = (obj->scaleX < 0) ? 0 : obj->scaleX;
        value = fabsf(camera->unk388) * (f32)(base + value) * D_800A6CA4 - (f32)value;
    }
    locals.values[4] = value;
    if (obj->flags & 0x100) {
        u8 preset;
        u8 combineMode;

        preset = obj->renderMode;
        combineMode = (obj->renderMode & 0xFFFF0000) >> 16;
        gdl = (s32)effectGfxSetGeometryMode((s32 *)gdl, 5, 0);
        gdl = (s32)effectGfxSetCombine((s32 *)gdl, combineMode, &locals.changed);
        gdl = (s32)effectGfxSetOtherMode((void *)gdl, ((obj->flags & 0x200) ? 0x100000 : 0) | textureLutMode | 0x2000 | 0xC00 | 0x80 | 0x20,
                                 renderModePresets[preset].word0 | renderModePresets[preset].word1 | 4, &locals.changed);
    } else {
        u8 type;
        s32 pad; // FAKE: frame (two bottom words of the 0xA8 frame)

        type = obj->texture->type;
        if (type != 5) {
            gdl = (s32)effectGfxSetCombine((s32 *)gdl, 0xD, &locals.changed);
            gdl = (s32)effectGfxSetOtherMode((void *)gdl, textureLutMode | 0x2000 | 0xC00 | 0x80 | 0x20,
                                     renderModePresets[3].word0 | renderModePresets[3].word1 | 4, &locals.changed);
        } else if (type == 3) {
            gdl = (s32)effectGfxSetCombine((s32 *)gdl, 0xE, &locals.changed);
            gdl = (s32)effectGfxSetOtherMode((void *)gdl, textureLutMode | 0x2000 | 0xC00 | 0x80 | 0x20,
                                     renderModePresets[3].word0 | renderModePresets[3].word1 | 4, &locals.changed);
        } else if (obj->flags & 0x10) {
            gdl = (s32)effectGfxSetCombine((s32 *)gdl, 0xD, &locals.changed);
            gdl = (s32)effectGfxSetOtherMode((void *)gdl, textureLutMode | 0x2000 | 0xC00 | 0x80 | 0x20,
                                     renderModePresets[18].word0 | renderModePresets[18].word1 | 4, &locals.changed);
        } else {
            gdl = (s32)effectGfxSetCombine((s32 *)gdl, 0xF, &locals.changed);
            gdl = (s32)effectGfxSetOtherMode((void *)gdl, textureLutMode | 0x100000 | 0x2000 | 0xC00 | 0x80 | 0x20,
                                     renderModePresets[17].word0 | renderModePresets[17].word1 | 4, &locals.changed);
        }
    }
    primGreen = obj->primGreen;
    primBlue = obj->primBlue;
    primAlpha = obj->primAlpha;
    primRed = obj->primRed;
    gdl = (s32)effectGfxSetPrimColor((void *)gdl, 1, 0, primRed, primGreen, primBlue, primAlpha, &locals.changed);
    if (obj->flags & 1) {
        red = obj->envRed;
        green = obj->envGreen;
        blue = obj->envBlue;
    } else if (obj->texture == (D3STexture *)D_800907FC) {
        red = 0x80;
        green = 0x80;
        blue = 0xFF;
    } else if (obj->texture == (D3STexture *)D_8009053C) {
        red = 0xFF;
        green = 0xFF;
        blue = 0xFF;
    } else {
        red = 0;
        green = 0;
        blue = 0;
    }
    return (s32)spriteDrawWorld(effectGfxSetEnvColor((void *)gdl, red, green, blue, 0, &locals.changed), locals.values);
}
#else

#pragma GLOBAL_ASM("asm/nonmatchings/game_1944C0/func_15168118.s")
#endif
extern u8 *effectTextureResources[];

void func_1516865C(u8 *arg0, u8 arg1, u8 arg2, u8 arg3, u8 arg4) {
    u8 *cursor;
    u8 **table;
    s32 index;
    s16 value0;
    s16 value1;
    s16 value2;
    s16 value3;
    s16 temp;

    table = effectTextureResources;
    value0 = 0x2000;
    value2 = (s16)((*(u16 *)(table[arg0[0xA0]] + 8) + 0x100) << 5);
    value1 = 0x2000;
    value3 = (s16)((*(u16 *)(table[arg0[0xA0]] + 6) + 0x100) << 5);
    index = 0;
    cursor = arg0;
    do {
        index++;
        cursor += 0x40;
        *(s16 *)(cursor - 0x2A) = 0;
        cursor[-0x24] = arg1;
        cursor[-0x23] = arg2;
        cursor[-0x22] = arg3;
        cursor[-0x21] = arg4;
        *(s16 *)(cursor - 0x1A) = 0;
        cursor[-0x14] = arg1;
        cursor[-0x13] = arg2;
        cursor[-0x12] = arg3;
        cursor[-0x11] = arg4;
        *(s16 *)(cursor - 0xA) = 0;
        cursor[-4] = arg1;
        cursor[-3] = arg2;
        cursor[-2] = arg3;
        cursor[-1] = arg4;
        *(s16 *)(cursor - 0x3A) = 0;
        cursor[-0x34] = arg1;
        cursor[-0x33] = arg2;
        cursor[-0x32] = arg3;
        cursor[-0x31] = arg4;
    } while (index != 2);
    if (*(u16 *)(arg0 + 0x98) & 0x80) {
        value2 = 0x2000;
        value0 = (s16)((*(u16 *)(table[arg0[0xA0]] + 8) + 0x100) << 5);
    }
    if (*(u16 *)(arg0 + 0x98) & 0x100) {
        value3 = 0x2000;
        value1 = (s16)((*(u16 *)(table[arg0[0xA0]] + 6) + 0x100) << 5);
    }
    *(s16 *)(arg0 + 0x68) = value1;
    *(s16 *)(arg0 + 0x7A) = value0;
    *(s16 *)(arg0 + 0x78) = value3;
    temp = *(s16 *)(arg0 + 0x68);
    *(s16 *)(arg0 + 0x28) = temp;
    *(s16 *)(arg0 + 0x58) = temp;
    *(s16 *)(arg0 + 0x18) = temp;
    *(s16 *)(arg0 + 0x5A) = value2;
    *(s16 *)(arg0 + 0x88) = 0;
    temp = *(s16 *)(arg0 + 0x7A);
    *(s16 *)(arg0 + 0x3A) = temp;
    *(s16 *)(arg0 + 0x6A) = temp;
    *(s16 *)(arg0 + 0x2A) = temp;
    *(s16 *)(arg0 + 0x9C) = 0;
    *(s16 *)(arg0 + 0x9E) = 0;
    temp = *(s16 *)(arg0 + 0x78);
    *(s16 *)(arg0 + 0x38) = temp;
    *(s16 *)(arg0 + 0x48) = temp;
    *(s16 *)(arg0 + 8) = temp;
    temp = *(s16 *)(arg0 + 0x5A);
    *(s16 *)(arg0 + 0x1A) = temp;
    *(s16 *)(arg0 + 0x4A) = temp;
    *(s16 *)(arg0 + 0xA) = temp;
}
typedef struct Game1944C0EffectB8 {
    u8 pad0[0x10];
    u8 payload[0xA8];
} Game1944C0EffectB8;

Game1944C0EffectB8 *func_15168800(void *arg0, u8 arg1, s32 arg2) {
    Game1944C0EffectB8 *effect;

    effect = func_15167A68(0xE, arg2, sizeof(*effect), 1, arg1, 1);
    if (effect == 0) {
        return 0;
    }
    func_10023A10(arg0, effect->payload, sizeof(effect->payload));
    return effect;
}
typedef struct Game168870State {
    u8 pad00[0x98];
    s16 progress;
    s16 speed;
    u8 pad9C[0xC];
    u16 flags;
    u8 padAA[6];
    u8 descriptor;
    u8 padB1;
    s8 callback;
} Game168870State;

typedef void (*Game168870Callback)(void);
extern Game168870Callback D_8008C9C8[];

void func_15168870(Game168870State *arg0) {
    s32 speed;
    s32 maximum;
    s32 flags;
    Game168870Callback callback;

    speed = arg0->speed;
    if (speed != 0) {
        flags = effectTextureResources[arg0->descriptor][4];
        maximum = (flags << 8) - 1;
        arg0->progress = arg0->progress + speed * frameTicks;
        if (maximum < arg0->progress) {
            if (arg0->flags & 0x40) {
                arg0->progress = maximum - (arg0->progress % maximum);
                arg0->speed = -speed;
            } else if (arg0->flags & 4) {
                arg0->progress = -1;
            } else {
                do {
                    arg0->progress = arg0->progress - maximum;
                } while (maximum < arg0->progress);
            }
        } else if (arg0->progress < 0) {
            if (arg0->flags & 0x40) {
                arg0->progress = -arg0->progress % maximum;
                arg0->speed = -speed;
            } else if (arg0->flags & 4) {
                arg0->progress = -1;
            } else {
                do {
                    arg0->progress = arg0->progress + maximum;
                } while (arg0->progress < 0);
            }
        }
    }
    if (arg0->callback != -1) {
        callback = D_8008C9C8[arg0->callback];
        if (callback != 0) {
            callback();
        }
    }
    if (arg0->progress == -1) {
        effectNodeDestroy((u8 *)arg0);
    }
}
void func_15168A2C(void *node) {
    effectListMove(node, 0);
}
void effectListRemove(void *arg0);

typedef struct Game1944C0Node {
    u8 field_0;
    u8 field_1;
    u8 pad_2[2];
    struct Game1944C0Node *field_4;
    struct Game1944C0Node *field_8;
} Game1944C0Node;

extern Game1944C0Node *effectListHeads[][104];

void effectListInsert(void *arg0, s32 column) {
    Game1944C0Node **temp_v1;
    Game1944C0Node *node;
    s32 group;

    node = arg0;
    group = node->field_1;
    temp_v1 = &effectListHeads[group][column];
    node->field_8 = *temp_v1;
    if (node->field_8 != 0) {
        node->field_8->field_4 = node;
    }
    node->field_0 = column;
    node->field_4 = 0;
    *temp_v1 = node;
}
void effectListRemove(void *arg0) {
    u8 row;
    u8 column;
    Game1944C0Node **head;
    Game1944C0Node *next;
    Game1944C0Node *node;

    node = arg0;
    row = node->field_1;
    column = node->field_0;
    head = &effectListHeads[row][column];
    if (node == *head) {
        *head = node->field_8;
    }
    next = node->field_8;
    if (next != 0) {
        next->field_4 = node->field_4;
    }
    next = node->field_4;
    if (next != 0) {
        next->field_8 = node->field_8;
    }
}
void effectListMove(void *node, s32 column) {
    effectListRemove(node);
    effectListInsert(node, column);
}
typedef struct Local15168B44 { u8 pad0[0x14]; s32 unk14; u8 pad18[0x20]; s16 unk38; u8 pad3A[5]; u8 unk3F; } Local15168B44;

void func_15168B44(void *arg0)
{
  Local15168B44 *a;
  s32 v1;
  s32 new_var2;
  u16 t6;
  u16 hi;
  u8 a2;
  s32 new_var;
  s32 c0;
  s32 z0;
  s32 z1;
  s32 z2;
  s32 t9;
  s32 z3;
  s32 z4;
  s32 z5;
  s32 keep;
  a = arg0;
  hi = 0x1E;
  v1 = a->unk14;
  new_var2 = v1; // FAKE: redundant alias of v1 feeding the ^ 0 below
  t6 = ((u16) new_var2) ^ 0; // FAKE: alias plus ^ 0 on the low half keep andi t6 and addiu v0 in place (plain (u16) v1 gives 20)
  new_var = t6 - 1;
  if (t6 != 0)
  {
    c0 = v1;
    z0 = 0;
    z1 = 0;
    z2 = 0;
    z3 = 0;
    z4 = 0;
    z5 = 0;
    keep = new_var & 0xFFFF;
    new_var = keep * 0; // FAKE: zero redefinition keeps count - 1 coloured in v0 (removal gives 14)
    if (a) {} // FAKE: block split, if (1) also matches (removal gives 12)
    hi++; // FAKE: increment/decrement pair keeps hi a variable so li t8,0x1E sits at entry (removal gives 8)
    hi--; // FAKE: second half of the hi++ pair
    t9 = (v1 & 0xFFFF0000) | new_var;
    v1 = 0; // FAKE: dead store; with the * 0 chain it spends one ugen temp so the final or lands in t1 (removal gives 8)
    a->unk14 = t9;
    a->unk38 = hi;
    *((s32 *) (((s8 *) arg0) + 0x14)) = ((t9 | keep) | (((((((c0 * 0) | (z0 * 0)) | (z1 * 0)) | (z2 * 0)) | (z3 * 0)) | (z4 * 0)) | (z4 = z5 * 0))) & 0xFFFFFFFFu; // FAKE: * 0 chain spends one ugen temp (t0) so the or is t1 (removal gives 8); the raw arg0 + 0x14 store keeps the first unk14 store alive (Q0073)
    return;
  }
  hi = (u16) (v1 >> 16);
  v1 = a->unk3F;
  a2 = v1;
  if (hi < a2)
  {
    a->unk3F = a2 - hi;
    a->unk38 = 0x1E;
  }
  else
  {
    a->unk38 = 0;
  }
}
typedef void (*Game1944C0Callback)(void);
extern Game1944C0Callback D_8008CA20[];

void func_15168BAC(void *arg0) {
    u8 temp_v0;

    temp_v0 = *(u8 *)((u8 *)arg0 + 0xE4);
    if (temp_v0 != 0) {
        D_8008CA20[temp_v0]();
    }
}
typedef struct Game1944C0State {
    u8 pad0[0x40];
    void *active_effect;
} Game1944C0State;

typedef struct Game1944C0Effect {
    u8 pad0[0x90];
    u8 payload[0x60];
} Game1944C0Effect;

void func_10023A10(void *, void *, s32);

void func_15168BE4(Game1944C0State *arg0, u8 arg1, s32 arg2) {
    Game1944C0Effect *effect;

    if (arg0->active_effect != 0) {
        effect = func_15167A68(0x10, arg2, 0xF0, 1, arg1, 1);
        if (effect != 0) {
            func_10023A10(arg0, effect->payload, sizeof(effect->payload));
        }
    }
}
typedef struct Game1944C0Command {
    u32 w0, w1;
} Game1944C0Command;
typedef struct Game1944C0RenderState {
    u8 pad00[0x10];
    u8 matrices[2][0x40];
    f32 values90[3];
    f32 field9C, fieldA0, fieldA4;
    u8 padA8[0x18];
    f32 valuesC0[3];
    u8 padCC[4];
    s32 displayList;
    u8 padD4[0x11];
    u8 alpha, tile;
    u8 padE7[5];
    u8 kind, mode;
} Game1944C0RenderState;
void func_15043D90(s32, f32, f32, f32, f32, f32, f32, f32, f32, f32);

#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
void *func_15168C4C(Game1944C0Command *displayList, Game1944C0RenderState *arg1, s32 unused) {
    Game1944C0Command *result;
    s32 texture;
    u8 loaded;

    func_15043D90((s32)arg1->matrices[drawBufferIndex], arg1->field9C, arg1->fieldA0, arg1->fieldA4,
                   arg1->valuesC0[0], arg1->valuesC0[1], arg1->valuesC0[2],
                   arg1->values90[0], arg1->values90[1], arg1->values90[2]);
    { Game1944C0Command *command = displayList++; command->w0 = 0xE7000000; command->w1 = 0; }
    { Game1944C0Command *command = displayList++; command->w0 = 0xFA000000; command->w1 = _SHIFTL(0, 24, 8) | _SHIFTL(0, 16, 8) | _SHIFTL(0, 8, 8) | _SHIFTL(arg1->alpha, 0, 8); }
    effectCachedPrimAlpha = arg1->alpha;
    effectCachedPrimRed = effectCachedPrimGreen = effectCachedPrimBlue = 0;
    { Game1944C0Command *command = displayList++; command->w0 = 0xFB000000; command->w1 = 0; }
    { Game1944C0Command *command = displayList++; command->w0 = _SHIFTL(0xF2, 24, 8) | _SHIFTL(2, 12, 12) | _SHIFTL(arg1->tile, 0, 12); command->w1 = 0x7E0FE; }
    switch (arg1->kind) {
    case 1: texture = 0x552230; break;
    case 2: texture = 0x504A50; break;
    }
    loaded = 0;
    result = effectGfxSetOtherMode(displayList, 0x8ACA0, texture, &loaded);
    displayList = result;
    if (arg1->mode == 1) {
        { Game1944C0Command *command = displayList++; command->w0 = 0xFC123824; command->w1 = 0xFF73FFFF; }
    }
    { Game1944C0Command *command = displayList++; command->w0 = 0xDA380003; command->w1 = (u32)arg1->matrices[drawBufferIndex]; }
    { Game1944C0Command *command = displayList++; command->w0 = 0xDE000000; command->w1 = arg1->displayList; }
    return displayList;
}
void displayListRelocateWord(s32 *word, s32 delta) {
    s32 temp_v0;

    temp_v0 = *word;
    if (!(temp_v0 & 0x0F000000)) {
        *word = temp_v0 + delta;
    }
}
void displayListRelocate(s8 *commands, s32 offset) {
    s32 i;
    s8 *p;

    for (i = 0; commands[i << 3] != -0x21; i++) {
        p = commands + (i << 3);
        if ((*p == 1) || ((*p == -0x24) && (*(u8 *)(p + 3) == 0xE))) {
            displayListRelocateWord((s32 *)(p + 4), offset);
        }
    }
}
void displayListRebase(s8 *commands, s32 offset) {
    s32 i;
    s8 *p;

    for (i = 0; commands[i << 3] != -0x21; i++) {
        p = commands + (i << 3);
        if ((*p == 1) || ((*p == -0x24) && (*(u8 *)(p + 3) == 0xE))) {
            *(s32 *)(p + 4) &= 0xFFFFFF;
            *(s32 *)(p + 4) += offset;
        }
    }
}
void effectGroupColumnRange(s32 group, s32 *outStart, s32 *outEnd) {
    if (group == 0) {
        *outStart = 1;
        *outEnd = 0x41;
        return;
    }
    if (group == 1) {
        *outStart = 0x42;
        *outEnd = 0x4F;
        return;
    }
    if (group == 2) {
        *outStart = 0x50;
        *outEnd = 0x58;
        return;
    }
    if (group == 3) {
        *outStart = 0x59;
        *outEnd = 0x5C;
        return;
    }
    if (group == 5) {
        *outStart = 0x61;
        *outEnd = 0x63;
        return;
    }
    if (group == 6) {
        *outStart = 0x64;
        *outEnd = 0x65;
        return;
    }
    *outStart = 0x5D;
    *outEnd = 0x60;
}
void effectBroadcastColumnRange(s32 arg0, s32 arg1, s32 arg2, u8 arg3);

void effectBroadcastAll(s32 arg0, u8 arg1) {
    effectBroadcastColumnRange(0, 0x68, arg0, arg1);
}
typedef struct Game1944C0TraversalEntry {
    u8 pad0[0x1C];
    void (*callback)(Game1944C0Node *, s8 *, u8);
    u8 pad20[0x14];
} Game1944C0TraversalEntry;

void func_1516968C(void *, u8 *, u8);
void intRangeClamp(s32 *, s32 *, s32, s32);

void effectBroadcastColumnRange(s32 arg0, s32 arg1, s32 arg2, u8 arg3) {
    s32 row;
    s32 column;

    intRangeClamp(&arg0, &arg1, 2, 104);
    for (column = arg0; column < arg1; column++) {
        Game1944C0Node *node;

        for (row = 0; row < 2; row++) {
            if (((Game1944C0TraversalEntry *)&effectKindTable)[column].callback != 0) {
                node = effectListHeads[row][column];
                effectTraversalDepth++;
                while (node != 0) {
                    effectTraversalNext[effectTraversalDepth] = ((Game1944C0ProcessNode *)node)->next;
                    func_1516968C(node, (u8 *)arg2, arg3);
                    ((Game1944C0TraversalEntry *)&effectKindTable)[column].callback(node, (s8 *)arg2, arg3);
                    node = effectTraversalNext[effectTraversalDepth];
                }
                effectTraversalDepth--;
            } else {
                node = effectListHeads[row][column];
                effectTraversalDepth++;
                while (node != 0) {
                    effectTraversalNext[effectTraversalDepth] = ((Game1944C0ProcessNode *)node)->next;
                    func_1516968C(node, (u8 *)arg2, arg3);
                    node = effectTraversalNext[effectTraversalDepth];
                }
                effectTraversalDepth--;
            }
        }
    }
}

void func_1516968C(void *, u8 *, u8);


void effectBroadcastMessage(s32 *arg0, s32 arg1, u8 *arg2, u8 arg3) {
    s32 row;
    s32 i;
    Game1944C0Node *node;

    for (i = 0; i < arg1; i++) {
        for (row = 0; row < 2; row++) {
            if (((Game1944C0TraversalEntry *)&effectKindTable)[arg0[i]].callback != 0) {
                node = effectListHeads[row][arg0[i]];
                effectTraversalDepth++;
                while (node != 0) {
                    effectTraversalNext[effectTraversalDepth] = ((Game1944C0ProcessNode *)node)->next;
                    func_1516968C(node, arg2, arg3);
                    ((Game1944C0TraversalEntry *)&effectKindTable)[arg0[i]].callback(node, (s8 *)arg2, arg3);
                    node = effectTraversalNext[effectTraversalDepth];
                }
                effectTraversalDepth--;
            } else {
                node = effectListHeads[row][arg0[i]];
                effectTraversalDepth++;
                while (node != 0) {
                    effectTraversalNext[effectTraversalDepth] = ((Game1944C0ProcessNode *)node)->next;
                    func_1516968C(node, arg2, arg3);
                    node = effectTraversalNext[effectTraversalDepth];
                }
                effectTraversalDepth--;
            }
        }
    }
}

void effectBroadcastColumn(s32 arg0, void *arg1, u8 arg2) {
    Game1944C0Node *node;
    s32 row;

    if (arg0 >= 0x68) {
        arg0 = 0x67;
    }
    for (row = 0; row < 2; row++) {
        if (((Game1944C0TraversalEntry *)&effectKindTable)[arg0].callback != 0) {
            node = effectListHeads[row][arg0];
            effectTraversalDepth++;
            while (node != 0) {
                effectTraversalNext[effectTraversalDepth] = node->field_8;
                func_1516968C(node, (u8 *)arg1, arg2);
                ((Game1944C0TraversalEntry *)&effectKindTable)[arg0].callback(node, arg1, arg2);
                node = effectTraversalNext[effectTraversalDepth];
            }
            effectTraversalDepth--;
        } else {
            node = effectListHeads[row][arg0];
            effectTraversalDepth++;
            while (node != 0) {
                effectTraversalNext[effectTraversalDepth] = node->field_8;
                func_1516968C(node, (u8 *)arg1, arg2);
                node = effectTraversalNext[effectTraversalDepth];
            }
            effectTraversalDepth--;
        }
    }
}
void effectBroadcastObject(void *arg0, u8 arg1) {
    struct { void *object; u8 kind; } descriptor;

    descriptor.object = arg0;
    descriptor.kind = *(u8 *)((u8 *)arg0 + 0x3B);
    effectBroadcastAll((s32) &descriptor, arg1);
}

void effectBroadcastObjectColumn(s32 arg0, void *arg1, u8 arg2) {
    struct { void *object; u8 kind; } descriptor;

    descriptor.object = arg1;
    descriptor.kind = *(u8 *)((u8 *)arg1 + 0x3B);
    effectBroadcastColumn(arg0, &descriptor, arg2);
}
extern s8 D_800D2DAB;

s32 func_15169668(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    D_800D2DAB = 1;
    return arg0;
}
void func_1516968C(void *node, u8 *message, u8 messageType) {
    if (((messageType == 0xF) || (messageType == 0x10)) &&
        (*message == *(u8 *)((u8 *)node + 0xC))) {
        effectNodeDestroy(node);
    }
}
extern Game1944C0Node *effectTraversalNext[];
void effectIteratorSkip(struct102 *node) {
    s32 i;

    for (i = 0; i < effectTraversalDepth; i = (s8)(i + 1)) {
        if (node == ((void **)effectTraversalNext)[i]) {
            ((void **)effectTraversalNext)[i] = (void *)node->unk8;
        }
    }
}
typedef void (*Game1944C0DestroyCallback)(u8 *);

typedef struct Game1944C0DestroyRecord {
    Game1944C0DestroyCallback callback;
    u8 pad4[0x30];
} Game1944C0DestroyRecord;

extern Game1944C0DestroyRecord D_8008B4D0[];
extern Game1944C0DestroyRecord D_8008B4D4[];
void effectIteratorSkip(struct102 *);

void effectNodeDestroy(void *node) {
    Game1944C0DestroyCallback callback;
    u8 type;

    effectIteratorSkip(node);
    type = *(u8 *)node;
    if (type >= 2) {
        callback = D_8008B4D0[type].callback;
        if (callback != 0) {
            callback(node);
            return;
        }
        effectNodeDestroyDefault(node);
    }
}

void effectNodeDestroyFree(void *node) {
    Game1944C0DestroyCallback callback;

    effectIteratorSkip(node);
    callback = D_8008B4D4[*(u8 *)node].callback;
    if (callback != 0) {
        callback(node);
        return;
    }
    effectNodeFree(node);
}
void effectNodeDestroyDefault(void *node) {
    effectListMove(node, 1);
}
void func_10004074(void *arg0);

void effectNodeFree(void *node) {
    effectListRemove(node);
    func_10004074(node);
}
/* Call context: effectNodeDestroy: unique active declaration in the allowed source */

void effectOwnerLinkMessage(void *arg0, u8 messageType, s32 *arg2, u8 *arg3, u8 *arg4) {
    if (messageType == 0) {
        if ((*(s32 *)((u8 *)arg0) == *arg2) || (*(u8 *)((u8 *)arg0 + 4) == *arg3)) {
            effectNodeDestroy(arg4);
        }
    } else if (messageType == 0x2D) {
        s32 temp_v1 = *(s32 *)((u8 *)arg0);

        if (temp_v1 == *arg2) {
            *arg2 = *(s32 *)((u8 *)arg0 + 4);
            *arg3 = *(u8 *)((u8 *)arg0 + 9);
        } else if (*(s32 *)((u8 *)arg0 + 4) == *arg2) {
            *arg2 = temp_v1;
            *arg3 = *(u8 *)((u8 *)arg0 + 8);
        }
    }
}
