#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1B5CC0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_child_chain_render_lists.md
 *
 * TODO: Implement these source-unit functions:
 * - func_15188F84
 * - func_15189118
 * - func_151895F4
 * - func_151897A4
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

extern void *D_800DF7C8;
void *func_10003C40(s32, s32, s32, s32);
void func_10004074(s32);
void func_100226F0(void *, s32);
void func_15188A58(void *, void **);
void func_10023A10(void *, void *, s32);
extern void *D_800DF7CC;
extern u8 drawBufferIndex;

void func_15188810(void *owner, s32 timer, s32 arg2) {
    u8 *node;
    s32 count;
    s32 size;
    void *buffer;
    s32 pad;

    for (node = D_800DF7C8; node != 0; node = *(u8 **)(node + 0xC)) {
        if (owner == *(void **)(node + 0x10)) {
            if (*(s16 *)(node + 6) < timer) {
                *(s16 *)(node + 6) = timer;
            }
            *(s8 *)(node + 4) = arg2;
            return;
        }
    }

    node = func_10003C40(0x18, 1, 0, 0);
    if (node != 0) {
        count = func_1502DB20(*(u8 *)((u8 *)owner + 4));
        if (count == 0) {
            func_10004074((s32)node);
            return;
        }
        size = (count * 3) << 7;
        buffer = func_10003C40(size, 1, 1, 1);
        if (buffer == 0) {
            func_10004074((s32)node);
            return;
        }
        node[0] = 0;
        node[1] = 3;
        node[2] = 0;
        node[3] = 0x14;
        *(s8 *)(node + 4) = arg2;
        *(s16 *)(node + 6) = timer;
        *(void **)(node + 8) = buffer;
        *(void **)(node + 0x10) = owner;
        *(s32 *)(node + 0x14) = 0;
        func_100226F0(buffer, size);
        func_15188A58(node, &D_800DF7C8);
    }
}
void func_1518894C(s32 owner, s32 timer, s32 arg2) {
    u8 *node;
    void *buffer;

    for (node = D_800DF7CC; node != 0; node = *(u8 **)(node + 0xC)) {
        if (owner == *(s32 *)(node + 0x10)) {
            if (*(s16 *)(node + 6) < timer) {
                *(s16 *)(node + 6) = timer;
            }
            *(s8 *)(node + 4) = arg2;
            return;
        }
    }
    node = func_10003C40(0x14, 1, 0, 0);
    if (node != 0) {
        buffer = func_10003C40(0x180, 1, 1, 0);
        if (buffer == 0) {
            func_10004074((s32)node);
            return;
        }
        *(s8 *)node = 1;
        *(s8 *)(node + 1) = 3;
        *(s8 *)(node + 2) = 0;
        *(s8 *)(node + 3) = 0x14;
        *(s8 *)(node + 4) = arg2;
        *(s16 *)(node + 6) = timer;
        *(void **)(node + 8) = buffer;
        *(s32 *)(node + 0x10) = owner;
        func_100226F0(buffer, 0x180);
        func_15188A58(node, &D_800DF7CC);
    }
}
void func_15188A58(void *node, void **head) {
    void *first;
    void *last;
    void *next;

    *(s32 *)((u8 *)node + 0xC) = 0;
    first = *head;
    if (first != 0) {
        last = first;
        next = *(void **)((u8 *)first + 0xC);
        if (next != 0) {
            do {
                last = next;
                next = *(void **)((u8 *)next + 0xC);
            } while (next != 0);
        }
        *(void **)((u8 *)last + 0xC) = node;
        return;
    }
    *head = node;
}
extern void *D_800DF7C8;

void func_15188A9C(s32 owner) {
    void *node;

    node = D_800DF7C8;
    if (node != 0) {
        do {
            if (owner == *(s32 *)((u8 *)node + 0x10)) {
                *(s16 *)((u8 *)node + 6) = 0;
            }
            node = *(void **)((u8 *)node + 0xC);
        } while (node != 0);
    }
}
typedef struct Game1B5CC0Node {
    u8 pad0[8];
    s32 resource;
    struct Game1B5CC0Node *next;
    s32 key;
} Game1B5CC0Node;

void func_10004074(s32);
void func_100043B4();

void func_15188AD0(s32 key) {
    Game1B5CC0Node *next;
    Game1B5CC0Node *node;
    Game1B5CC0Node *previous;
    s32 target;
    Game1B5CC0Node *head;

    target = key;
    head = (Game1B5CC0Node *)D_800DF7C8;
    previous = 0;
    node = head;
    if (node != 0) {
        do {
            next = node->next;
            if (target == node->key) {
                if (previous == 0) {
                    D_800DF7C8 = next;
                } else {
                    previous->next = next;
                }
                func_100043B4(node->resource, 2);
                func_10004074((s32)node);
            } else {
                previous = node;
            }
            node = next;
        } while (next != 0);
    }
}
typedef struct Game1B5CC0Item {
    u8 type;
    u8 pad1[2];
    u8 fade;
    u8 pad4[2];
    s16 timer;
    u8 pad8[4];
    struct Game1B5CC0Item *next;
} Game1B5CC0Item;

extern void (*D_8008D580[])(Game1B5CC0Item *);
extern void (*D_8008D588[])(Game1B5CC0Item *);
extern s32 frameTicks;

void func_15188B74(s32 list) {
    Game1B5CC0Item **head;
    Game1B5CC0Item *node;
    Game1B5CC0Item *next;
    Game1B5CC0Item *previous;
    s32 fade;

    head = (Game1B5CC0Item **)&D_800DF7C8 + list;
    node = *head;
    previous = 0;
    if (node != 0) {
        do {
            next = node->next;
            if (node->timer != 0) {
                node->timer -= frameTicks;
            }
            if (node->timer < 0) {
                node->timer = 0;
            }
            D_8008D580[node->type](node);
            fade = node->fade;
            if (node->timer != 0) {
                if (fade != 0xFF) {
                    fade += frameTicks * 0x10;
                    if (fade >= 0x100) {
                        fade = 0xFF;
                    }
                    node->fade = fade;
                }
                previous = node;
            } else if (fade != 0) {
                fade -= frameTicks * 8;
                if (fade < 0) {
                    fade = 0;
                }
                if (fade == 0) {
                    if (previous == 0) {
                        *head = next;
                    } else {
                        previous->next = next;
                    }
                    D_8008D588[node->type](node);
                    func_10004074((s32)node);
                } else {
                    node->fade = fade;
                    previous = node;
                }
            }
            node = next;
        } while (next != 0);
    }
}
extern u8 identityMtx[];
extern void *(*D_8008D590[])(void *, void *, s16);

typedef struct Game1B5CC0Command {
    u32 w0;
    u32 w1;
} Game1B5CC0Command;

Game1B5CC0Command *func_15188D00(Game1B5CC0Command *commands, s32 list, s16 view) {
    u8 *node;

    node = ((u8 **)&D_800DF7C8)[list];
    if (node == 0) {
        return commands;
    }
    { Game1B5CC0Command *command = commands++; command->w0 = 0xDA380003; command->w1 = (u32)identityMtx; }
    { Game1B5CC0Command *command = commands++; command->w0 = 0xD9FFFFFF; command->w1 = 0x200004; }
    { Game1B5CC0Command *command = commands++; command->w0 = 0xD9EEFFFF; command->w1 = 0; }
    { Game1B5CC0Command *command = commands++; command->w0 = 0xE7000000; command->w1 = 0; }
    { Game1B5CC0Command *command = commands++; command->w0 = 0xE2001E01; command->w1 = 0; }
    { Game1B5CC0Command *command = commands++; command->w0 = 0xEC000000; command->w1 = 0xFF; }
    while (node != 0) {
        commands = D_8008D590[*node](commands, node, view);
        node = *(u8 **)(node + 0xC);
    }
    return commands;
}
void func_15188E48(u8 *node) {
    s32 n;
    s32 cur;
    s32 other;
    s32 i;
    s32 j;
    s32 count;
    s32 size;
    u8 *src;
    u8 *dst;

    count = node[1];
    n = func_1502DB20((*(u8 **)(node + 0x10))[4]);
    cur = drawBufferIndex * (n * count);
    other = (drawBufferIndex ^ 1) * (n * count);
    for (i = 0; i < count; i++) {
        size = n << 6;
        j = i + 1;
        if (count == j) {
            src = *(u8 **)(*(u8 **)(node + 0x10) + 0x1D4);
            if (src == NULL) {
                node[2] = 0;
                return;
            }
            dst = src;
        } else {
            dst = *(u8 **)(node + 8) + ((j * n + other) << 6);
        }
        src = *(u8 **)(node + 8) + ((i * n + cur) << 6);
        func_10023A10(dst, src, size);
    }
    if (node[1] != node[2]) {
        node[2]++;
    }
}
extern u8 **viewDrawLists;
extern u8 **placedObjectMatrixBuffers[];
extern u16 D_800DBEE8[];
extern s32 placedObjects;

typedef struct D5B2FrameCopy {
    u8 unk0;
    u8 count;    /* 0x01 */
    u8 progress; /* 0x02 */
    u8 pad3[5];
    u8 *frames;  /* 0x08: count 0x40-byte frames per draw buffer */
    u8 pad0C[4];
    s32 owner;   /* 0x10: placed object */
} D5B2FrameCopy;

void func_15188F84(u8 *node) {
    s32 count;
    s32 cur;
    s32 other;
    s32 i;
    s32 j;
    u8 *target;
    u8 *dst;
    D5B2FrameCopy *copy;
    s32 view;

    copy = (D5B2FrameCopy *)node;
    view = 0;
    count = copy->count;
    cur = drawBufferIndex * count;
    other = (drawBufferIndex ^ 1) * count;
    for (i = 0; i < D_800DBEE8[view]; i++) {
        if (copy->owner == *(u16 *)(*(&viewDrawLists)[view] + i * 4) * 0xA0 + placedObjects) {
            break;
        }
    }
    if (i == D_800DBEE8[view]) {
        copy->progress = 0;
        return;
    }
    target = *placedObjectMatrixBuffers[drawBufferIndex] + (*(u16 *)(*(&viewDrawLists)[view] + i * 4) << 6);
    for (i = 0; i < count; i++) {
        j = i + 1;
        if (count == j) {
            dst = target;
        } else {
            dst = copy->frames + ((i + other + 1) << 6);
        }
        func_10023A10(dst, copy->frames + ((cur + i) << 6), 0x40);
    }
    if (copy->progress != copy->count) {
        copy->progress++;
    }
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_1B5CC0/func_15189118.s")
void func_100043B4(s32 arg0, s32 arg1, void *arg2);

void func_151895A4(u8 *node) {
    func_100043B4(*(s32 *)(node + 8), 2, node);
}
void func_151895CC(u8 *node) {
    func_100043B4(*(s32 *)(node + 8), 2, node);
}
s32 func_1502C974(s32, s32, s32, s32, s32);
s32 func_1503DA9C(void *, s32, s32, s32);
u8 actorGetOverrideOrLastAutomaticModel(u8 *, s32 *);
extern u8 actors;
extern s32 D_800DF7C0;
extern s8 D_800DF7C4;

s32 func_151895F4(s32 arg0, u8 *arg1, s16 arg2) {
    s32 i;
    s32 count;
    s32 total;
    s32 stride;
    s32 frame;
    s32 value;
    s32 offset;
    s32 *model = &D_800DF7C0;
    s32 rate;
    s32 actor_index;
    s32 output;
    u8 scale;
    s32 step;
    s32 saved;

    count = arg1[2];
    if (!count) {
        return arg0;
    }
    func_1503DA9C(*(u8 **)(arg1 + 0x10),
                   actorGetOverrideOrLastAutomaticModel(*(u8 **)(arg1 + 0x10), &output), output, 1);
    scale = arg1[1];
    step = arg1[3];
    rate = func_1502DB20((*(u8 **)(arg1 + 0x10))[4]);
    stride = drawBufferIndex * rate * scale;
    actor_index = (*(u8 **)(arg1 + 0x10) - &actors) / 0x32C;
    total = arg1[2];
    if ((actor_index < 0) || (actor_index >= 0x19)) {
        return arg0;
    }
    saved = *(s32 *)(*(u8 **)(arg1 + 0x10) + 0x94);
    *(s32 *)(*(u8 **)(arg1 + 0x10) + 0x94) = *(s32 *)(arg1 + 0x14);
    for (i = 0; i < total; i++) {
        value = (step * (i * 0x20 + 0x60)) >> 8;
        frame = stride + i * rate;
        offset = frame << 6;
        *model = *(s32 *)(arg1 + 8) + offset;
        D_800DF7C4 = value;
        arg0 = func_1502C974(arg0, actor_index, arg2, 4, 1);
    }
    *(s32 *)(*(u8 **)(arg1 + 0x10) + 0x94) = saved;
    return arg0;
}
s32 placedObjectDraw(s32, void *, s32, s32, s32, s32);

s32 func_151897A4(s32 arg0, u8 *arg1, s16 arg2) {
    s32 i;
    s32 phase;
    s32 stride;
    s32 frame;
    s32 value;
    s32 offset;
    s32 texture;
    s32 step;
    s32 saved;
    s32 total;
    u8 scale;

    if (!arg1[2]) {
        return arg0;
    }
    total = arg1[2];
    scale = arg1[1];
    step = arg1[3];
    stride = drawBufferIndex * scale;
    saved = (*(u8 **)(arg1 + 0x10))[0x8A];
    for (i = 0, phase = step * 0x60; i < total; phase += step << 5, i++) {
        value = phase >> 8;
        (*(u8 **)(arg1 + 0x10))[0x8A] = value;
        frame = stride + i;
        offset = frame << 6;
        texture = *(s32 *)(arg1 + 8) + offset;
        arg0 = placedObjectDraw(arg0, *(void **)(arg1 + 0x10), texture, arg2, 0, 0);
    }
    (*(u8 **)(arg1 + 0x10))[0x8A] = saved;
    return arg0;
}
void func_151898C0(s32 owner, s32 value) {
    void *node;

    for (node = D_800DF7C8; node != 0; node = *(void **)((u8 *)node + 0xC)) {
        if (owner == *(s32 *)((u8 *)node + 0x10)) {
            *(s32 *)((u8 *)node + 0x14) = value;
            return;
        }
    }
}
