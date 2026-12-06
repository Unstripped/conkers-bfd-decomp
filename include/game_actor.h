#ifndef CONKER_GAME_ACTOR_H
#define CONKER_GAME_ACTOR_H

#include "types.h"

/* Game6C960Actor is the 0x3F8-byte object func_1503F62C (game_6C960.c) allocates with
 * func_10003C40(0x3F8, ...) into its Game6C960Actor ** out parameter; game_215960.c passes
 * &object->actor to that same call and then stores matrices[0]/matrices[1] at 0x3E0/0x3E4 of it.
 * animTime/animEnd: func_1503327C reports done when (animEnd - 1.0f) <= animTime and
 * func_150331B8 clamps animTime to animEnd - 1.0f (game_5D2C0.c).
 */
typedef struct Game6C960Actor {
    u8 pad0[8];
    f32 animTime;
    u8 padC[0xC];
    f32 animEnd;
    u8 pad1C[0x45 - 0x1C];
    u8 field_45;
    u8 pad46[0x215 - 0x46];
    u8 field_215;
    u8 pad216[0x3E0 - 0x216];
    f32 *matrices[2]; /* indexed by drawBufferIndex (func_15030468, func_15031070, func_1503F4B0) */
    void *field_3E8;
    void *field_3EC;
    s32 field_3F0;
    u8 field_3F4;
    u8 field_3F5;
    u8 field_3F6;
} Game6C960Actor;

/* Game1E2180Actor: x, y, z are read at 0x14/0x18/0x1C by func_151945CC (game_1C1150.c) as the
 * effect position of the object passed to func_151B4CD0 (game_1E2180.c, which reads field3B).
 */
typedef struct Game1E2180Actor {
    u8 pad0[0x14];
    f32 x;
    f32 y;
    f32 z;
    u8 pad20[0x3B - 0x20];
    u8 field3B;
} Game1E2180Actor;

/* GameCoreNode: the per-actor model node list kept by game_5D2C0.c (coreNodeHead, linked by next/previous).
 * visible is the node alpha: func_15030AF4 sets 0xFF, func_150311C4 and func_15035808 scale by it.
 * field_4C holds one matrix buffer per drawBufferIndex (func_15035808 allocates count * 64 bytes).
 */
typedef struct GameCoreNode {
    u8 owner;
    u8 type;
    u8 index;
    u8 alpha;
    u8 flags;
    u8 field_5;
    u8 tag;
    u8 callback;
    u8 allocated;
    u8 loaded;
    u16 x;
    u16 y;
    u16 z;
    u8 pad_10[3];
    u8 field_13;
    u8 field_14;
    u8 field_15;
    u8 field_16;
    s8 mode;
    u16 field_18;
    u16 field_1A;
    u16 field_1C;
    u16 child;
    u16 childOffset;
    s16 field_22;
    struct Game5D2C0Command **field_24;
    void *field_28;
    void *field_2C;
    void *field_30;
    void *field_34;
    s32 field_38;
    s32 field_3C;
    f32 scale;
    f32 *field_44;
    Game6C960Actor *field_48;
    void *field_4C[2]; /* indexed by drawBufferIndex (func_15035808) */
    struct GameCoreNode *next;
    struct GameCoreNode *previous;
} GameCoreNode;

#endif
