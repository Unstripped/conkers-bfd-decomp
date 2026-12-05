#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_168A90.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_state_callback_helper_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_1513B5E0
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct Game168A90Allocated {
    u8 pad00[0x4C];
    s32 *source;
    s32 size;
    s32 value;
    void *first;
    u8 pad5C[0xC];
    void *second;
} Game168A90Allocated;

extern s32 maxPlayerIndex;
s32 *func_1502B6BC(u32 *, s32, s32 *, s32, s32, s32);
void textureResourceLoadDisplayList(s32, s32, s32, s32, void *);
void *func_10022EC0(void *, const void *, u32);

#if 0 /* CONKER_DEFERRED_CANDIDATE func_1513B5E0 CURRENT (2607) */
void *func_1513B5E0(s8 *arg0, u8 arg1, s32 arg2, u8 arg3, s32 arg4) {
    s32 *volatile sp70;
    s32 sp6C;
    s32 sp60;
    s32 sp5C;
    s32 sp50;
    s32 itemSize;
    s32 stride;
    s32 total;
    s32 kind;
    s32 index;
    u8 *first;
    u8 *entry;
    u8 *copySource;
    Game168A90Allocated *result;
    Game168A90Allocated *cursor;

    sp70 = func_1502B6BC(&sp60, 0, &sp5C, 2,
                          *(s32 *)(arg0 + 0x30), *(s32 *)(arg0 + 0x34));
    itemSize = *sp70 - (s32)sp70 - 0x28;
    stride = itemSize * 2;
    total = stride * (maxPlayerIndex + 1);
    kind = 0x38;
    if (arg1 & 0xFF) {
        kind = 0x54;
    }
    sp50 = stride;
    sp6C = total;
    result = func_15167A68(kind, arg4, arg2 + total + 0xF8,
                           2, (u8)arg3, 1);
    if (result == 0) {
        return 0;
    }
    sp50 = stride;
    func_10022EC0((u8 *)result + 0x10, arg0, 0x3C);
    cursor = result;
    result->source = sp70;
    index = 0;
    first = (u8 *)result + 0xF8;
    copySource = (u8 *)sp70 + 0x28;
    if (maxPlayerIndex + 1 > 0) {
        do {
            entry = first + itemSize;
            cursor->first = first;
            cursor->second = entry;
            func_10022EC0(first, copySource, itemSize);
            func_10022EC0(cursor->second, copySource, itemSize);
            index++;
            cursor = (Game168A90Allocated *)((u8 *)cursor + 4);
            first += sp50;
        } while (maxPlayerIndex >= index);
    }
    result->value = *sp70;
    result->size = sp6C;
    textureResourceLoadDisplayList(*sp70, 0, 1, 0x3E, 0);
    return result;
}
#endif /* CONKER_DEFERRED_CANDIDATE func_1513B5E0 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_168A90/func_1513B5E0.s")
typedef s32 (*Game168A90Callback)(void);

extern Game168A90Callback D_80089C18[];
extern s32 frameTicks;

void func_1513B798(void *effectNode) {
    typedef struct {
        u8 pad0[0x10];
        u8 flags;
        s8 callbackIndex;
        u8 pad12[2];
        s16 timer;
    } Local;
    Local *effect = effectNode;
    u8 expired = 0;

    if ((effect->flags & 1) != 0) {
        effect->timer -= frameTicks;
        if (effect->timer < 0) {
            expired = 1;
        }
    }
    if ((expired == 0) && (effect->callbackIndex != -1) && (D_80089C18[effect->callbackIndex]() == 0)) {
        expired = 1;
    }
    if (expired) {
        effectNodeDestroy(effectNode);
    }
}
typedef struct {
    u8 pad0[0x10];
    u8 flags;
    u8 pad11;
    s8 callback;
    u8 pad13[0x41];
    s32 displayList;
} Game168A90RenderState;

typedef s32 (*Game168A90RenderCallback)(void *, s16);

typedef struct {
    u32 word0;
    u32 word1;
} Game168A90Command;

extern Game168A90RenderCallback D_80089C28[];
extern u8 drawBufferIndex;

Game168A90Command *func_1513B83C(Game168A90Command *commands, Game168A90RenderState *effect, s16 view) {
    if ((effect->flags & 2) && !(*((u8 *)effect + 0x49) & (1 << view))) {
        return commands;
    }
    if (effect->callback != -1 && D_80089C28[effect->callback](effect, view) == 0) {
        return commands;
    }
    { Game168A90Command *command = commands++; command->word0 = 0xDA380003; command->word1 = (u32)((u8 *)effect + (drawBufferIndex << 6) + 0x78); }
    { Game168A90Command *command = commands++; command->word0 = 0xDB060004; command->word1 = *(s32 *)((u8 *)effect + (drawBufferIndex << 4) + (view * 4) + 0x58); }
    { Game168A90Command *command = commands++; command->word0 = 0xDE000000; command->word1 = effect->displayList; }
    return commands;
}
void func_150A7B80(void *);

s32 func_1513B968(s32 effect, s16 unused) {
    func_150A7B80(((u8 (*)[0x40])effect)[drawBufferIndex] + 0x78);
    return 1;
}
void func_100043B4(void *arg0, s32 arg1);

void func_1513B9A8(void *effect) {
    func_100043B4(((Game168A90Allocated *)effect)->source, 4);
    effectNodeDestroyDefault(effect);
}
void func_1513B9DC(void *effect) {
    func_100043B4(((Game168A90Allocated *)effect)->source, 4);
    effectNodeFree(effect);
}
typedef void (*Func_1513BA10)(void *);
extern Func_1513BA10 D_80089C44[];

void func_1513BA10(void *effect) {
    D_80089C44[*(u8 *)((u8 *)effect + 0x48)](effect);
}
extern Func_1513BA10 D_80089C54[];

void func_1513BA44(void *effect) {
    D_80089C54[*(u8 *)((u8 *)effect + 0x48)](effect);
}
void func_15109064(void *, void *, u8);
void func_151BA468(void *, void *, u8);

void func_1513BA78(void *effect, void *payload, u8 message) {
    switch (*(u8 *)((u8 *)effect + 0x48)) {
    case 1:
        func_15109064(effect, payload, message);
        return;
    case 2:
        func_151BA468(effect, payload, message);
        return;
    }
}
s32 func_1513BAD4(s32 unused1, s32 unused2) {
    return 0;
}
void *func_10022EC0(void *, const void *, u32);

typedef struct Game168A90SpawnParams {
    s8 field_00;
    s8 field_01;
    s8 field_02;
    u8 pad03;
    s16 field_04;
    u8 pad06[2];
    s32 field_08;
    s32 field_0C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s8 field_24;
    s8 field_25;
    u8 pad26[10];
    s32 field_30;
    s32 field_34;
    s8 field_38;
    u8 pad39[3];
} Game168A90SpawnParams;
void *func_1513B5E0(Game168A90SpawnParams *, u8, s32, u8, s32);

typedef struct Game168A90Vector5 {
    f32 scrollX;
    f32 scrollY;
    f32 wavePhase;
    f32 widthPhase;
    f32 heightPhase;
} Game168A90Vector5;

void *func_1513BAE8(void) {
    Game168A90Allocated *ret;
    Game168A90SpawnParams params;
    Game168A90Vector5 animation;

    params.field_01 = 2;
    params.field_02 = 5;
    params.field_04 = 0x12C;
    params.field_30 = 9;
    animation.scrollX = 0.0f;
    animation.scrollY = 0.0f;
    animation.widthPhase = 0.0f;
    animation.heightPhase = 0.0f;
    animation.wavePhase = 0.0f;
    params.field_00 = 0;
    params.field_34 = 0x1AE;
    params.field_08 = 1;
    params.field_0C = 0x220205;
    params.field_10 = 0x40600;
    params.field_24 = 0;
    params.field_25 = 0;
    params.field_14 = 1;
    params.field_18 = 0x36;
    params.field_1C = 0x80;
    params.field_20 = 0x20;
    params.field_38 = 3;
    ret = func_1513B5E0(&params, 1, 0x14, 0xFF, 1);
    if (ret != NULL) {
        if (ret->size != 0x1180) {
            effectNodeDestroy(ret);
        } else {
            func_10022EC0((u8 *)ret + ret->size + 0xF8, &animation, 0x14);
        }
    }
    return ret;
}
typedef struct { s32 first, count; } Game168A90Range;
typedef struct { s16 x, y, z, flag, u, v; u8 color[4]; } Game168A90Vertex;
extern Vec3f D_800A49C0[9];
extern Game168A90Range D_800A4A2C[9];
extern f32 D_800A4A74, D_800A4A78, D_800A4A7C, D_800A4A80;
f32 func_15047D60(f32);
s32 cameraGetPosition(s32);
f32 sqrtf(f32);
__pragma(1, sqrtf);

s32 func_1513BBFC(Game168A90Allocated *owner, s16 view) {
    Game168A90Vector5 *scroll;
    Vec3f *position;
    f32 width, height, wrapX, wrapY;
    s32 i, j;

    func_1513B968((s32)owner, view);
    scroll = (Game168A90Vector5 *)((u8 *)owner + owner->size + 0xF8);
    width = func_15047D60(scroll->widthPhase) * D_800A4A74 + D_800A4A78;
    height = func_15047D60(scroll->heightPhase) * D_800A4A7C + D_800A4A80;
    position = (Vec3f *)cameraGetPosition(view);
    wrapX = scroll->scrollX - (f32)(s32)(scroll->scrollX * 0.0009765625f) * 1024.0f;
    wrapY = scroll->scrollY - (f32)(s32)(scroll->scrollY * 0.0009765625f) * 1024.0f;
    for (i = 0; i < 9; i++) {
        f32 dx, dz, basisX, basisZ;

        dx = D_800A49C0[i].x - position->x;
        dz = D_800A49C0[i].z - position->z;
        if (dx != 0.0f || dz != 0.0f) {
            f32 inverse = 1.0f / sqrtf(dx * dx + dz * dz);
            basisX = dz * inverse;
            basisZ = -dx * inverse;
        } else {
            basisX = 1.0f;
            basisZ = 0.0f;
        }
        for (j = D_800A4A2C[i].first; j < D_800A4A2C[i].first + D_800A4A2C[i].count; j++) {
            Game168A90Vertex *vertex;
            f32 vx, vy, vz, deltaX, deltaY, deltaZ;

            vertex = *(Game168A90Vertex **)((u8 *)owner + drawBufferIndex * 16 + view * 4 + 0x58) + j;
            vx = vertex->x;
            vy = vertex->y;
            vz = vertex->z;
            deltaX = vx - D_800A49C0[i].x;
            deltaY = vy - D_800A49C0[i].y;
            deltaZ = vz - D_800A49C0[i].z;
            vertex->u = (deltaX * basisX + deltaZ * basisZ) * width - wrapX;
            vertex->v = deltaY * height - wrapY;
        }
    }
    return 1;
}

/* Call context: func_15047D60: unique active project prototype */
f32 func_15047D60(f32);
f32 wrapAngle(f32);                             /* extern */
extern f32 D_800A4A84;
extern f32 D_800A4A88;
extern f32 D_800A4A8C;
extern f32 D_800A4A90;
extern f32 D_800A4A94;
extern f32 frameDelta;

s32 func_1513BEB0(u8 *effect) {
    f32 wavePhase;
    u8 *scroll;

    scroll = effect;
    scroll += *(s32 *)((u8 *)effect + 0x50);
    scroll += 0xF8;
    *(f32 *)((u8 *)scroll + 8) = (f32) (*(f32 *)(scroll + 8) + (D_800A4A84 * frameDelta));
    wavePhase = wrapAngle(*(f32 *)((u8 *)scroll + 8));
    *(f32 *)((u8 *)scroll + 8) = wavePhase;
    *(f32 *)((u8 *)scroll) = (f32) (*(f32 *)((u8 *)scroll) + (D_800A4A88 * frameDelta));
    *(f32 *)((u8 *)scroll + 4) = (f32) (func_15047D60(wavePhase) * D_800A4A8C);
    *(f32 *)((u8 *)scroll + 0xC) = (f32) (*(f32 *)((u8 *)scroll + 0xC) + (D_800A4A90 * frameDelta));
    *(f32 *)((u8 *)scroll + 0x10) = (f32) (*(f32 *)((u8 *)scroll + 0x10) + (D_800A4A94 * frameDelta));
    *(f32 *)((u8 *)scroll + 0xC) = wrapAngle(*(f32 *)((u8 *)scroll + 0xC));
    *(f32 *)((u8 *)scroll + 0x10) = wrapAngle(*(f32 *)((u8 *)scroll + 0x10));
    if (*(f32 *)((u8 *)scroll) > 4096.0f) {
        do {
            *(f32 *)((u8 *)scroll) = (f32) (*(f32 *)((u8 *)scroll) - 4096.0f);
        } while (*(f32 *)((u8 *)scroll) > 4096.0f);
    }
    if (*(f32 *)((u8 *)scroll) < 0.0f) {
        do {
            *(f32 *)((u8 *)scroll) = (f32) (*(f32 *)((u8 *)scroll) + 4096.0f);
        } while (*(f32 *)((u8 *)scroll) < 0.0f);
    }
    if (*(f32 *)((u8 *)scroll + 4) > 4096.0f) {
        do {
            *(f32 *)((u8 *)scroll + 4) = (f32) (*(f32 *)((u8 *)scroll + 4) - 4096.0f);
        } while (*(f32 *)((u8 *)scroll + 4) > 4096.0f);
    }
    if (*(f32 *)((u8 *)scroll + 4) < 0.0f) {
        do {
            *(f32 *)((u8 *)scroll + 4) = (f32) (*(f32 *)((u8 *)scroll + 4) + 4096.0f);
        } while (*(f32 *)((u8 *)scroll + 4) < 0.0f);
    }
    return 1;
}
