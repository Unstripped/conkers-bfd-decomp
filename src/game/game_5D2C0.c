#include "types.h"
#include "game_functions.h"

typedef struct Game5D2C0Command {
    u32 w0;
    u32 w1;
} Game5D2C0Command;

typedef struct GameCoreNode {
    u8 owner;
    u8 type;
    u8 index;
    u8 visible;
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
    Game5D2C0Command **field_24;
    void *field_28;
    void *field_2C;
    void *field_30;
    void *field_34;
    s32 field_38;
    s32 field_3C;
    f32 scale;
    f32 *field_44;
    Game6C960Actor *field_48;
    void *field_4C;
    void *field_50;
    struct GameCoreNode *next;
    struct GameCoreNode *previous;
} GameCoreNode;
extern GameCoreNode *coreNodeHead;

GameCoreNode *coreNodeFind(struct127 *actor, s32 type, s32 occurrence);
void func_15031A50(GameCoreNode *node, struct127 *actor);
void func_15031C14(GameCoreNode *node);
s32 func_15030310(struct127 *actor, s32 type, s32 occurrence);

/*
 * Reviewed source unit: src/game/game_5D2C0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_core_state_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_15030468
 * - func_15031FC8
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

void func_1510CE60(s32, s32, s32, s32, void *);
void displayListRelocate(s32, s32 *);
s32 func_1502B6BC(u32 *, s32, s32 *, s32, s32, s32);
extern u8 displayListRefCounts[];
extern s32 displayListDependencies[];
extern s32 *displayListObjects[];

s32 func_1502FE10(s32 asset, void *lists, void *count, void **data, void *arg4, s32 arg5, s32 arg6) {
    s32 *header;
    s32 i;

    if (displayListRefCounts[asset] == 0) {
        header = (s32 *)func_1502B6BC(0, 0, 0, 2, 9, asset);
        if (header == 0) {
            return 1;
        }
        *(s32 *)lists = header[0];
        *(u8 *)count = (u32)header[1] >> 2;
        for (i = 0; i < *(u8 *)count; i++) {
            (*(s32 **)lists)[i] += (s32)header;
            func_1510CE60((*(s32 **)lists)[i], 0, 1, 0x3E, &displayListDependencies[asset]);
            displayListRelocate((*(s32 **)lists)[i], header);
        }
        displayListObjects[asset] = header;
    } else {
        header = displayListObjects[asset];
        *(s32 *)lists = header[0];
        *(u8 *)count = (u32)header[1] >> 2;
    }
    displayListRefCounts[asset] += 1;
    *data = (u8 *)header + 0x18;
    if (arg4 != 0) {
        *(s32 *)arg4 = header[4];
    }
    if (arg5 != 0) {
        *(s32 *)arg5 = header[2];
        if (arg6 != 0) {
            *(u32 *)arg6 = (u32)header[3] >> 4;
        }
    }
    return 0;
}

void *func_10003C40(s32, s32, s32, s32);
void func_10004074(s32);
void func_10023A10(void *, void *, s32);
s32 func_1503F62C(s32, s32, void *, void *, void **, void *, void *);

s32 func_1502FFD8(GameCoreNode *node, struct127 *actor) {
    void *sp3C;
    s32 kind;
    s32 size;

    if (node->field_24 == 0) {
        if (node->mode == -1) {
            if (func_1502FE10(node->type, &node->field_24, &node->field_14,
                              &sp3C, &node->field_30, 0, 0) != 0) {
                return 1;
            }
        } else {
            if (func_1503F62C(node->type, node->mode, &node->field_24, &node->field_14,
                              &sp3C, &node->field_30, &node->field_48) != 0) {
                return 1;
            }
        }
        kind = ((u8 *)actor)[0x66] & 0xC;
        size = (s32)((u32)node->field_24 - (u32)sp3C);
        if (!(node->flags & 0x10) && kind == 8 && node->field_30 != 0) {
            node->field_28 = func_10003C40(size, 1, 2, 2);
            if (node->field_28 == 0) {
                return 1;
            }
            node->field_2C = func_10003C40(size, 1, 2, 2);
            if (node->field_2C == 0) {
                func_10004074((s32)node->field_28);
                node->field_28 = 0;
                return 1;
            }
            func_10023A10(sp3C, node->field_28, size);
            func_10023A10(sp3C, node->field_2C, size);
            node->allocated = 1;
        } else {
            node->field_28 = sp3C;
            node->field_2C = sp3C;
        }
        node->loaded = 1;
    }
    return 0;
}
void func_100043B4(s32, s32);
void displayListRelease(s32);

void func_15030158(GameCoreNode *node, s32 immediate) {
    if (immediate == 0) {
        func_15031C14(node);
    }
    if (node->loaded != 0) {
        if (node->allocated != 0) {
            if (immediate != 0) {
                func_10004074((s32)node->field_28);
                func_10004074((s32)node->field_2C);
            } else {
                func_100043B4((s32)node->field_28, 4);
                func_100043B4((s32)node->field_2C, 4);
            }
        }
        if (node->field_48 != NULL) {
            func_1503F7B8(node->field_48);
        }
        displayListRelease(node->type);
    }
    if (*(s32 *)((u8 *)node + 0x34) != 0) {
        if (immediate != 0) {
            func_10004074(*(s32 *)((u8 *)node + 0x34));
        } else {
            func_100043B4(*(s32 *)((u8 *)node + 0x34), 4);
        }
    }
    if (node->field_44 != NULL) {
        func_10004074((s32)node->field_44);
    }
    if (*(s32 *)((u8 *)node + 0x4C) != 0) {
        if (immediate != 0) {
            func_10004074(*(s32 *)((u8 *)node + 0x4C));
        } else {
            func_100043B4(*(s32 *)((u8 *)node + 0x4C), 4);
        }
    }
    if (*(s32 *)((u8 *)node + 0x50) != 0) {
        if (immediate != 0) {
            func_10004074(*(s32 *)((u8 *)node + 0x50));
        } else {
            func_100043B4(*(s32 *)((u8 *)node + 0x50), 4);
        }
    }
    if (node == coreNodeHead) {
        coreNodeHead = node->next;
    }
    if (node->previous != NULL) {
        node->previous->next = node->next;
    }
    if (node->next != NULL) {
        node->next->previous = node->previous;
    }
    func_10004074((s32)node);
}

void func_150302F0(void *arg0, s32 arg1) {
    func_15030310(arg0, arg1, 0xFF);
}
/* Call context: func_15030158: unique active declaration in the allowed source */

s32 func_15030310(struct127 *actor, s32 type, s32 occurrence) {
    GameCoreNode *node;
    GameCoreNode *next;
    s32 found;

    if (actor->unique_id == 0) {
        return 0;
    }
    node = coreNodeHead;
    found = 0;
    while (node != NULL) {
        next = node->next;
        if (node->owner == actor->unique_id && type == node->tag) {
            if (occurrence != 0xFF && occurrence != 0) {
                occurrence--;
                node = next;
                continue;
            }
            found = 1;
            func_15030158(node, 0);
            if (occurrence == 0) {
                break;
            }
        }
        node = next;
    }
    return found;
}

s32 func_150303E4(struct127 *actor) {
    s32 found;
    GameCoreNode *next;
    GameCoreNode *node;

    if (actor->unique_id == 0) {
        return 0;
    }
    node = coreNodeHead;
    found = 0;
    if (node != 0) {
        do {
            next = node->next;
            if (actor->unique_id == *(u8 *)node) {
                found = 1;
                func_15030158(node, 0);
            }
            node = next;
        } while (next != 0);
    }
    return found;
}

extern s32 (*D_800841C0[])(GameCoreNode *, struct127 *);
extern u8 drawBufferIndex;
extern s32 frameTicks;
void * findActorByUniqueId(u8);
s32 func_15031070(void *node, void *actor, s32 *matrix, s32 *parentMatrix);
void func_150A7A48(void *, void *, void *);
void func_150A9B0C(void *, f32, f32, f32, f32, f32, f32);
void func_151EFEB8(void *, s32);
void func_150A7790(void *, s32);
void func_150A8050(void *, f32, f32, f32);
void func_1503F4B0(void *);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void func_15030468(void) {
    GameCoreNode *node;
    GameCoreNode *next;
    struct127 *actor;
    s32 kill;
    GameCoreNode *parent;
    s32 i;
    s32 j;
    f32 mtxA[4][4];
    f32 mtxB[4][4];
    f32 mtxC[4][4];
    f32 (*src)[4];
    s32 dst;
    f32 inv;
    f32 mtxD[4][4];
    s32 pass;
    s32 deferred;
    s32 unmatched;
    s32 matrix;
    s32 parentMatrix;

    deferred = 0;
    for (pass = 0; pass < 2; pass++) {
        if (pass == 1 && deferred == 0) {
            break;
        }
        node = coreNodeHead;
        while (node != NULL) {
            next = node->next;
            if (pass == 0) {
                if (node->child != 0) {
                    deferred = 1;
                    node = next;
                    continue;
                }
            } else if (node->child == 0) {
                node = next;
                continue;
            }
            kill = 0;
            actor = findActorByUniqueId(node->owner);
            node->field_5 = 1;
            if (actor == NULL) {
                func_15030158(node, 0);
                node = next;
                continue;
            }
            if (node->callback != 0) {
                kill = D_800841C0[node->callback](node, actor);
            }
            if (kill != 0) {
                func_15030158(node, 0);
                node = next;
                continue;
            }
            if (node->field_34 != NULL || node->field_48 != NULL) {
                if (*(s32 *)((u8 *)actor + 0x1D4) != 0) {
                    if (node->child) {
                        parent = coreNodeFind(actor, node->child, 0);
                        if (parent == NULL) {
                            func_15030158(node, 0);
                            node = next;
                            continue;
                        }
                        if (func_15031070(parent, actor, &matrix, &parentMatrix) == 0) {
                            func_15030158(node, 0);
                            node = next;
                            continue;
                        }
                        src = mtxD;
                        if (parent->field_48 != NULL) {
                            matrix += node->childOffset << 6;
                            func_151EFEB8(mtxD, matrix);
                            dst = (s32)mtxD;
                        } else {
                            func_151EFEB8(mtxD, matrix);
                        }
                    } else {
                        src = (f32 (*)[4])(*(s32 *)((u8 *)actor + 0x1D4) + (node->index << 6));
                    }
                    if (node->field_34 != NULL) {
                        dst = (s32)node->field_34;
                        dst += drawBufferIndex << 6;
                        if (node->field_44 != NULL) {
                            for (i = 0; i < 3; i++) {
                                inv = 1.0f / sqrtf(src[i][0] * src[i][0] + src[i][1] * src[i][1] + src[i][2] * src[i][2]);
                                for (j = 0; j < 3; j++) {
                                    mtxA[i][j] = src[i][j] * inv;
                                }
                                mtxA[i][3] = 0.0f;
                                mtxA[3][i] = src[3][i];
                            }
                            mtxA[3][3] = 1.0f;
                            func_150A9B0C(mtxB, node->field_44[3], node->field_44[4], node->field_44[5],
                                          node->scale, node->scale, node->scale);
                            mtxB[3][0] = node->field_44[0];
                            mtxB[3][1] = node->field_44[1];
                            mtxB[3][2] = node->field_44[2];
                            mtxB[0][3] = 0.0f;
                            mtxB[1][3] = 0.0f;
                            mtxB[2][3] = 0.0f;
                            mtxB[3][3] = 1.0f;
                            func_150A7A48(mtxB, mtxA, mtxC);
                            func_150A7790(mtxC, dst);
                        } else if (node->field_16 == 4) {
                            for (i = 0; i < 3; i++) {
                                inv = sqrtf(src[i][0] * src[i][0] + src[i][1] * src[i][1] + src[i][2] * src[i][2]);
                                if (i == 1) {
                                    inv = node->scale / inv;
                                } else {
                                    inv = node->scale / inv;
                                }
                                for (j = 0; j < 3; j++) {
                                    mtxA[i][j] = src[i][j] * inv;
                                }
                                mtxA[i][3] = 0.0f;
                                mtxA[3][i] = src[3][i];
                            }
                            mtxA[3][3] = 1.0f;
                            if (node->field_22 != 0) {
                                f32 rot[4][4];
                                f32 out[4][4];

                                func_150A8050(rot, 0.0f, 0.0f, node->field_22 * 0.0054931640625f);
                                func_150A7A48(rot, mtxA, out);
                                func_150A7790(out, dst);
                            } else {
                                func_150A7790(mtxA, dst);
                            }
                        } else {
                            src[0][3] = 0.0f;
                            src[1][3] = 0.0f;
                            src[2][3] = 0.0f;
                            src[3][3] = 1.0f;
                            if (node->field_22 != 0) {
                                f32 rot[4][4];
                                f32 out[4][4];

                                func_150A8050(rot, 0.0f, 0.0f, node->field_22 * 0.0054931640625f);
                                func_150A7A48(rot, src, out);
                                func_150A7790(out, dst);
                            } else {
                                func_150A7790(src, dst);
                            }
                        }
                    }
                } else {
                    src = NULL;
                    dst = 0;
                }
            }
            if (node->field_48 != NULL) {
                if (node->field_34 != NULL) {
                    ((s32 *)&node->field_48->matrix0)[drawBufferIndex] = dst;
                } else {
                    ((s32 *)&node->field_48->matrix0)[drawBufferIndex] = (s32)src;
                }
                func_1503F4B0(node->field_48);
            }
            if (node->x != 0) {
                unmatched = 1;
                for (i = 0; i < 3; i++) {
                    if ((&node->x)[i] != 0 && actor->animationIndex.uh == (&node->x)[i]) {
                        unmatched = 0;
                        break;
                    }
                }
                if (unmatched) {
                    func_15030158(node, 0);
                    node = next;
                    continue;
                }
            }
            if (node->field_1C != 0xFFFF) {
                if (node->field_1C) {
                    if (frameTicks < node->field_1C) {
                        node->field_1C -= frameTicks;
                    } else {
                        node->field_1C = 0;
                    }
                } else {
                    func_15030158(node, 0);
                }
            }
            node = next;
        }
    }
}


GameCoreNode *func_15030AF4(struct127 *actor, s32 type, s32 index, s32 flags,
                           s32 arg4, s32 arg5, s32 arg6, s32 tag,
                           s32 callback, u16 *position, s32 mode, s32 child,
                           s32 childOffset) {
    GameCoreNode *node;
    GameCoreNode *next;
    s32 failed;
    s32 owner;

    owner = actor->unique_id;
    if (owner == 0) {
        return 0;
    }
    if (!(flags & 8)) {
        node = coreNodeHead;
        while (node != 0) {
            next = node->next;
            if ((owner == node->owner) && (tag == node->tag) &&
                (type == node->type)) {
                return 0;
            }
            node = next;
        }
    }
    node = func_10003C40(0x5C, 1, 0, 2);
    if (node == 0) {
        return 0;
    }
    failed = 0;
    if (coreNodeHead != 0) {
        coreNodeHead->previous = node;
    }
    node->next = coreNodeHead;
    node->previous = 0;
    coreNodeHead = node;
    node->owner = actor->unique_id;
    node->type = type;
    node->index = index;
    node->field_24 = 0;
    node->field_28 = 0;
    node->field_2C = 0;
    node->field_30 = 0;
    node->visible = 0xFF;
    node->field_44 = 0;
    node->flags = flags;
    node->tag = tag;
    node->scale = 1.0f;
    node->callback = callback;
    node->field_38 = 0;
    node->field_3C = 0;
    node->allocated = 0;
    node->loaded = 0;
    node->field_18 = 0;
    node->field_1A = 0;
    node->x = position[0];
    node->y = position[1];
    node->z = position[2];
    node->mode = mode;
    node->field_48 = 0;
    node->field_15 = arg4;
    node->field_16 = arg5;
    node->child = child;
    node->childOffset = childOffset;
    node->field_13 = 0;
    node->field_4C = 0;
    node->field_50 = 0;
    node->field_5 = 0;
    node->field_22 = 0;
    if ((arg5 == 4) || (flags & 4)) {
        node->field_34 = func_10003C40(0x80, 1, 2, 2);
        if (node->field_34 == 0) {
            failed = 1;
        }
    } else {
        node->field_34 = 0;
    }
    if (arg6 == 0) {
        node->field_1C = 0xFFFF;
    } else {
        node->field_1C = arg6;
    }
    if (failed == 0) {
        failed |= func_1502FFD8(node, actor);
    }
    if (failed != 0) {
        func_15030158(node, 1);
        return 0;
    }
    func_15031A50(node, actor);
    return node;
}

void func_15030D54(GameCoreNode *node, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6) {
    f32 *temp_v0;

    temp_v0 = (f32 *)func_10003C40(0x18, 1, 0, 2);
    node->field_44 = temp_v0;
    if (temp_v0 != 0) {
        (node->field_44)[0] = arg1;
        (node->field_44)[1] = arg2;
        (node->field_44)[2] = arg3;
        (node->field_44)[3] = arg4;
        (node->field_44)[4] = arg5;
        (node->field_44)[5] = arg6;
        if (node->field_34 == 0) {
            node->field_34 = func_10003C40(0x80, 1, 2, 2);
        }
    }
}
/* Call context: findActorByUniqueId: unique active project prototype */
s32 func_150311C4(Game5D2C0Command *, u8 *, u8 *, s32, s32);

s32 func_15030E08(s32 dl, s32 view, s32 arg2) {
    s32 alpha;
    s32 mask;
    void *next;
    void *actor;
    void *node;

    node = coreNodeHead;
    while (node != 0) {
        next = *(void **)((u8 *)node + 0x54);
        if (*(u8 *)((u8 *)node + 3) == 0) {
            node = next;
            continue;
        }
        actor = findActorByUniqueId(*(u8 *)node);
        if ((actor == 0) || (*(s32 *)((u8 *)actor + 0x1D4) == 0) || (mask = 1 << view, (mask == (*(u8 *)((u8 *)actor + 0x74) & mask)))) {
            node = next;
            continue;
        }
        if (arg2 == 2) {
            if (*(u8 *)((u8 *)actor + 5) != 7) {
                node = next;
                continue;
            }
        } else {
            alpha = func_1506196C(actor, view);
            if (arg2 == 1) {
                if (!(*(u8 *)((u8 *)node + 4) & 2) && (alpha == 0xFF) && (*(u8 *)((u8 *)actor + 5) != 1)) {
                    node = next;
                    continue;
                }
            } else if ((*(u8 *)((u8 *)node + 4) & 2) || (alpha < 0xFF) || (*(u8 *)((u8 *)actor + 5) == 1)) {
                node = next;
                continue;
            }
        }
        dl = func_150311C4((Game5D2C0Command *)dl, node, actor, view, 0);
        node = next;
    }
    return dl;
}
/* Call context: func_150311C4: unique active project prototype */

s32 func_15030F94(s32 dl, void *actor, s32 view, s32 arg3) {
    void *next;
    void *node;

    if ((actor == 0) || (*(s32 *)((u8 *)actor + 0x1D4) == 0) || (*(u8 *)((u8 *)actor + 0x3B) == 0)) {
        return dl;
    }
    node = coreNodeHead;
    while (node != 0) {
        next = *(void **)((u8 *)node + 0x54);
        if ((*(u8 *)((u8 *)actor + 0x3B) != *(u8 *)node) || (*(u8 *)((u8 *)node + 3) == 0)) {
            node = next;
            continue;
        }
        dl = func_150311C4((Game5D2C0Command *)dl, node, actor, view, arg3);
        node = next;
    }
    return dl;
}

s32 func_15031070(void *node, void *actor, s32 *matrix, s32 *parentMatrix) {
    if (*(u8 **)((u8 *)node + 0x48) != 0) {
        if ((*(u8 **)((u8 *)node + 0x48))[0x3F6] == 0) {
            return 0;
        }
        *matrix = ((s32 *)(*(u8 **)((u8 *)node + 0x48) + 0x3E8))[drawBufferIndex];
        *parentMatrix = ((s32 *)(*(u8 **)((u8 *)node + 0x48) + 0x3E0))[drawBufferIndex];
    } else if (*(s32 *)((u8 *)node + 0x34) != 0) {
        *matrix = *(s32 *)((u8 *)node + 0x34) + (drawBufferIndex << 6);
        *parentMatrix = (((u8 *)node)[2] << 6) + *(s32 *)((u8 *)actor + 0x1D4);
    } else if (*(u16 *)((u8 *)node + 0x1E)) {
        void *parent = coreNodeFind(actor, *(u16 *)((u8 *)node + 0x1E), 0);

        if (parent == 0) {
            return 0;
        }
        if (func_15031070(parent, actor, matrix, parentMatrix) == 0) {
            return 0;
        }
        *matrix += *(u16 *)((u8 *)node + 0x20) << 6;
    } else {
        *matrix = *(s32 *)((u8 *)actor + 0x1D4);
        *matrix += ((u8 *)node)[2] << 6;
        *parentMatrix = *matrix;
    }
    return 1;
}
#define SHL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
void func_1502CC34(u8 *, s32, s32, s32 *, s32 *, s32 *, s32 *, s32 *, s32 *, s32 *, s32 *, s32 *, s32 *, s32 *);
void func_1502D54C(s32, void *);
void func_1502D630(void *, s32 *, s32);
void func_150832AC(u8 *);
s32 textureResourceLoad(s32, s32 *, s32, s32);
s32 lightsBuildViewCommands(s32, s32, s32, s32, s32, s32, s32, s32, s32, void *, s32, s32, s32, s32);
u32 *func_1515E544(u32 *, s32, u8, u8, s32);
Game5D2C0Command *func_15035D6C(Game5D2C0Command *, u8 *, s32, s32, s32);
extern u8 D_80082FC0[];
extern u8 D_80083140[];
extern u8 *levelSettings;
extern s32 gfxListBuffers[];
extern s32 gfxListCommandLimit;
extern u8 actors[];
extern u8 D_800D9E28[];
extern s32 defaultLightActive;
extern u8 fogColor[];

s32 func_150311C4(Game5D2C0Command *dl, u8 *arg1, u8 *arg2, s32 view, s32 alternate) {
    s32 matrix;
    s32 parent;
    s32 scale;
    s32 enabled;
    s32 status;
    s32 fogMode;
    s32 kind;
    s32 primR, primG, primB;
    s32 envR, envG, envB;
    s32 fogR, fogG, fogB, fogA;
    s32 alpha;
    s32 exceeded;
    s32 color[4];
    s32 created;
    s32 original;
    s32 flags;
    s32 i;
    s32 segment;

    original = (s32)dl;
    if (arg1[5] == 0) {
        return (s32)dl;
    }
    { Game5D2C0Command *g = dl++; g->w0 = 0xE7000000; g->w1 = 0; }
    alpha = arg1[3];
    scale = func_1506196C(arg2, view);
    if (scale != 0xFF) {
        alpha = (scale * alpha) >> 8;
    }
    if (alpha < 0xFF) {
        { Game5D2C0Command *g = dl++; g->w0 = 0xDB060020; g->w1 = (u32)D_80082FC0; }
    } else {
        { Game5D2C0Command *g = dl++; g->w0 = 0xDB060020; g->w1 = (u32)D_80083140; }
    }
    if (func_15031070(arg1, arg2, &matrix, &parent) == 0) {
        return (s32)dl;
    }
    func_1502D54C((arg2 - actors) / 0x32C, color);
    if (*(s16 *)(levelSettings + 0x3E) != 0) {
        func_1502D630(actors + ((arg2 - actors) / 0x32C) * 0x32C, color, view);
    } else {
        color[3] = 0xFF;
    }
    func_1502CC34(arg2, view, alpha, color, &primR, &primG, &primB, &envR, &envG, &envB, &fogR, &fogG, &fogB, &fogA);
    enabled = 1;
    fogMode = *(s16 *)(levelSettings + 0x3E);
    kind = arg2[0x66] & 0xC;
    if (kind == 0xC) {
        { Game5D2C0Command *g = dl++; g->w0 = 0xD9FFFFFF; g->w1 = 0x20000; }
        { Game5D2C0Command *g = dl++; g->w0 = 0xD9BFFFFF; g->w1 = 0; }
    } else if (kind != 8 && !(arg1[4] & 1)) {
        { Game5D2C0Command *g = dl++; g->w0 = 0xD9BDFFFF; g->w1 = 0; }
        enabled = 0;
    } else if (defaultLightActive != 0) {
        { Game5D2C0Command *g = dl++; g->w0 = 0xD9FFFFFF; g->w1 = 0x420000; }
    } else {
        { Game5D2C0Command *g = dl++; g->w0 = 0xD9BDFFFF; g->w1 = 0; }
        enabled = 0;
    }
    if (enabled) {
        if (((s32 *)(arg2 + 0x304))[view] == 0) {
            func_150832AC(arg2);
            created = 1;
        } else {
            created = 0;
        }
        if (((s32 *)(arg2 + 0x304))[view] != 0) {
            flags = (arg2[0x2FD] != 0 || created) ? 0xA : 2;
            if (arg2[5] != 5 && arg2[0x302] != 0 && (arg2[0x66] & 0xC) && !created) {
                dl = (Game5D2C0Command *)func_1515E544((u32 *)dl, ((s32 *)(arg2 + 0x304))[view], arg2[0x301], arg2[0x302], *(s32 *)(arg2 + 0x314) + drawBufferIndex * 8);
            } else {
                dl = (Game5D2C0Command *)lightsBuildViewCommands((s32)dl, view, (s32)*(f32 *)(arg2 + 0x14), (s32)*(f32 *)(arg2 + 0x18), (s32)*(f32 *)(arg2 + 0x1C), *(s32 *)(arg2 + 0x184), ((s32 *)(arg2 + 0x304))[view], arg2[0x301], *(s32 *)(arg2 + 0x314) + drawBufferIndex * 8, arg2 + 0x302, 2, (s32)(arg2 + 0x1DD), flags, (s32)D_800D9E28);
            }
        }
    }
    if (fogMode == 0) {
        { Game5D2C0Command *g = dl++; g->w0 = 0xF8000000; g->w1 = (SHL(fogR, 24, 8) | SHL(fogG, 16, 8) | SHL(fogB, 8, 8) | SHL(fogA, 0, 8)); }
    } else {
        { Game5D2C0Command *g = dl++; g->w0 = 0xF8000000; g->w1 = (SHL(fogColor[0], 24, 8) | SHL(fogColor[1], 16, 8) | SHL(fogColor[2], 8, 8) | SHL(fogA, 0, 8)); }
    }
    { Game5D2C0Command *g = dl++; g->w0 = 0xF8000000; g->w1 = (SHL(fogR, 24, 8) | SHL(fogG, 16, 8) | SHL(fogB, 8, 8) | SHL(fogA, 0, 8)); }
    { Game5D2C0Command *g = dl++; g->w0 = 0xFA00F200; g->w1 = (SHL(primR, 24, 8) | SHL(primG, 16, 8) | SHL(primB, 8, 8) | SHL(0, 0, 8)); }
    { Game5D2C0Command *g = dl++; g->w0 = 0xFB000000; g->w1 = (SHL(envR, 24, 8) | SHL(envG, 16, 8) | SHL(envB, 8, 8) | SHL(alpha, 0, 8)); }
    { Game5D2C0Command *g = dl++; g->w0 = 0xDB06000C; g->w1 = matrix; }
    { Game5D2C0Command *g = dl++; g->w0 = 0xDB060004; g->w1 = ((s32 *)(arg1 + 0x28))[drawBufferIndex]; }
    if (*(u16 *)(arg1 + 0x18)) {
        segment = textureResourceLoad(*(u16 *)(arg1 + 0x18), &status, 0x3E, 0);
        { Game5D2C0Command *g = dl++; g->w0 = 0xDB060018; g->w1 = segment; }
    }
    if (*(u16 *)(arg1 + 0x1A)) {
        segment = textureResourceLoad(*(u16 *)(arg1 + 0x1A), &status, 0x3E, 0);
        { Game5D2C0Command *g = dl++; g->w0 = 0xDB06001C; g->w1 = segment; }
    }
    if (alternate == 0) {
        { Game5D2C0Command *g = dl++; g->w0 = 0xD9FFFFFF; g->w1 = 0x400; }
        for (i = 0; i < arg1[0x14]; i++) {
            if (!(arg1[0x13] & (1 << i))) {
                { Game5D2C0Command *g = dl++; g->w0 = 0xDE000000; g->w1 = (*(s32 **)(arg1 + 0x24))[i]; }
            }
        }
    } else {
        { Game5D2C0Command *g = dl++; g->w0 = 0xD9FFFFFF; g->w1 = 0x200; }
        dl = func_15035D6C(dl, arg1, envR, envG, envB);
    }
    exceeded = (gfxListCommandLimit < (((s32)dl - gfxListBuffers[drawBufferIndex]) >> 3)) ? 1 : 0;
    if (exceeded) {
        return original;
    }
    return (s32)dl;
}

void func_1503192C(struct127 *actor, s32 type, s32 visible, s32 index) {
    GameCoreNode *node;

    node = coreNodeFind(actor, type, index);
    if (node != 0) {
        node->visible = (u8) visible;
    }
}

GameCoreNode *coreNodeFind(struct127 *actor, s32 type, s32 occurrence) {
    s32 key;
    GameCoreNode *node;
    GameCoreNode *next;

    key = actor->unique_id;
    if (key == 0) {
        return 0;
    }
    node = coreNodeHead;
    while (node != 0) {
        next = node->next;
        if ((key == node->owner) && (type == node->tag)) {
            if (occurrence != 0) {
                occurrence--;
                node = next;
                continue;
            }
            return node;
        }
        node = next;
    }
    return 0;
}
GameCoreNode *func_150319CC(s32 type, struct127 *actor) {
    u8 key;
    GameCoreNode *next;
    GameCoreNode *node;

    if (actor != 0) {
        node = coreNodeHead;
        if (node != 0) {
            key = actor->unique_id;
            do {
                next = node->next;
                if ((key == *(u8 *)node) && (type == node->tag)) {
                    return node;
                }
                node = next;
            } while (next != 0);
        }
    }
    node = coreNodeHead;
    if (node != 0) {
        do {
            next = node->next;
            if (type == node->tag) {
                return node;
            }
            node = next;
        } while (next != 0);
    }
    return 0;
}
s32 func_150859AC(s16, s16);
void func_150D5440(void *, u8, s32);
void func_150D3360(void *, u8, s32);
void func_151001B4();
s32 lightEffectCreateActorPulse(void *, u8, s32);
void func_151BD828(void *, u8, s32);
extern s32 D_80090228;
extern s32 D_8009022C;

void func_15031A50(GameCoreNode *node, struct127 *actor) {
    s32 type = node->type;
    u8 *player;

    switch (type) {
    case 0x37:
        func_151001B4(actor);
        break;
    case 0x5A:
        player = (u8 *)actor->playerData;
        if (player != 0) {
            *(u16 *)(player + 0x1A6) += 0xAA;
        }
        break;
    case 0x90:
        actor->unk9C |= 0x70;
        break;
    case 0x8F:
        actor->unk9C |= 0xE00;
        break;
    case 0x49:
        lightEffectCreateActorPulse(actor, 0xFF, 1);
        break;
    case 0x5D:
        func_150D3360(actor, 0xFF, 1);
        func_150D5440(actor, 0xFF, 1);
        break;
    case 0x3D:
        func_151BD828(actor, 0xFF, 1);
        break;
    case 0x1D:
        func_151D74B0(actor, 0, 2, 0xFF, 1);
        break;
    case 0x5E:
    case 0x85:
        actor->unk9C |= 0x6000;
        break;
    case 0x8D:
        if (func_150859AC(0, 6) < 0x64) {
            node->field_18 = D_80090228;
        } else {
            node->field_18 = D_8009022C;
        }
        break;
    case 0x82:
        func_151D74B0(actor, 6, -1, 0xFF, 1);
        break;
    }
}
typedef struct {
    void *object;
    u8 id;
} GameCoreMessage;

void func_1000FD38(void *, void *, s32);
s32 func_15033BDC();
void func_15100180(void *);
void func_151027E8(void *);
void func_15147D64(void *, u8);
void func_151BD7F4(void *);
void func_151D4668(void *);
void func_151D747C(void *);

void func_15031C14(GameCoreNode *node) {
    struct127 *actor;
    GameCoreMessage first;
    GameCoreMessage second;

    actor = findActorByUniqueId(node->owner);
    if (actor != 0) {
        switch (node->type) {
        case 0x5A:
            if (actor->playerData != 0) {
                *(u16 *)((u8 *)actor->playerData + 0x1A6) -= 0xAA;
            }
            break;
        case 0x90:
            actor->unk9C &= ~0x70;
            break;
        case 0x8F:
            actor->unk9C &= ~0xE00;
            break;
        case 0x37:
        case 0x4B:
        case 0x4C:
            func_1000FD38((void *)&func_15033BDC, node, (s32)actor);
            if (node->type == 0x37) {
                func_15100180(actor);
            }
            break;
        case 0x49:
            first.object = actor;
            first.id = actor->unique_id;
            lightBroadcastMessage(0x10, 0x29, (s32)&first);
            break;
        case 0x5D:
            second.object = actor;
            second.id = actor->unique_id;
            func_15147D64((s32 *)(s32)&second, 0x2E);
            func_151494E0((s32 *)(s32)&second, 0x2F);
            break;
        case 0x3D:
            func_151BD7F4(actor);
            break;
        case 0x1A:
        case 0x1B:
        case 0x5F:
        case 0x65:
        case 0x66:
            func_151D4668(actor);
            break;
        case 0x1D:
        case 0x82:
            func_151D747C(actor);
            break;
        case 0x5E:
        case 0x85:
            actor->unk9C &= ~0x6000;
            break;
        }
        switch (node->tag) {
        case 0x16:
        case 0x63:
        case 0x89:
            func_151027E8(actor);
            func_151D4668(actor);
            break;
        }
    }
}
extern s32 D_800902BC[];

s32 func_15031E2C(GameCoreNode *node, s32 arg1) {
    s32 step;

    step = node->field_38;
    if (step >= 3) {
        step = 5 - step;
    }
    node->field_18 = (s16)D_800902BC[step];
    node->field_38 = node->field_38 + 1;
    if (node->field_38 >= 6) {
        node->field_38 = 0;
    }
    return 0;
}
extern f32 D_800970DC;

s32 func_15031E7C(GameCoreNode *node, struct127 *actor) {
    struct197 *object;
    Game5D2C0Command *commands;
    f32 factor;
    f32 progress;
    u32 index;
    s32 count;

    object = actor->unk2D0;
    if (object == 0) {
        return 0;
    }
    commands = *node->field_24;
    if (commands == 0) {
        return 0;
    }
    if (actor->animationIndex.uh == 0x55) {
        factor = 1.0f;
    } else if (actor->animationIndex.uh == 0x56) {
        factor = 0.0f;
    } else {
        progress = object->unk8;
        if ((progress >= 0.0f) && (progress <= 120.0f)) {
            factor = progress * D_800970DC;
            factor = 1.0f - factor;
        } else {
            factor = 0.0f;
        }
    }
    index = 0;
    count = 4;
    do {
        count--;
        while (*(s8 *)&commands[index].w0 != -14) {
            index++;
        }
        if (count != 0) {
            index++;
        }
    } while (count != 0);
    commands[index].w0 = (((s32)(25.0f * factor + 2.0f)) & 0xFFF) | 0xF2002000;
    return 0;
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_5D2C0/func_15031FC8.s")

s32 func_150331B8(GameCoreNode *node, struct127 *actor) {
    struct197 *anim;
    Game6C960Actor *state;
    s32 animation;
    f32 animEnd;

    anim = actor->unk2D0;
    state = node->field_48;
    if (state == NULL) {
        return 0;
    }
    animation = actor->unk2E4 & 0xFF;
    if (animation != 0xFF) {
        func_1503F5B8(state, 0, animation, 1.0f, 0.0f, 1);
    }
    if (anim != NULL) {
        node->field_48->animTime = anim->unk8;
        state = node->field_48;
        animEnd = state->animEnd;
        if (animEnd <= state->animTime) {
            state->animTime = animEnd - 1.0f;
        }
    }
    return 0;
}

s32 func_1503327C(GameCoreNode *node, s32 arg1) {
    void *state;

    state = node->field_48;
    if (state == 0) {
        return 0;
    }
    if ((*(u16 *)((u8 *)state + 4) & 0x8000) != 0x8000) {
        func_1503F5B8(state, 0, 0, 1.0f, 0.0f, 1);
        state = node->field_48;
    }
    if ((*(f32 *)((u8 *)state + 0x18) - 1.0f) <= *(f32 *)((u8 *)state + 8)) {
        return 1;
    }
    return 0;
}
extern u8 D_800C35EA;

s32 func_15033328(GameCoreNode *node, struct127 *actor) {
    if (D_800C35EA == 1) {
        return 0;
    }
    if ((actor->in_water == 0) && (actor->groundY < actor->unk180)) {
        if (node->field_38 > frameTicks) {
            node->field_38 = (s32) (node->field_38 - frameTicks);
            return 0;
        }
        return 1;
    }
    node->field_38 = 0x1E;
    return 0;
}
extern f32 D_80097B68;

s32 func_150333A8(GameCoreNode *node, struct127 *actor) {
    struct126 *player;

    if (D_800C35EA == 1) {
        return 0;
    }
    if (actor->in_water != 0) {
        player = actor->playerData;
        if (player != 0) {
            player->actionState = 0;
        }
        return 1;
    }
    if ((D_80097B68 != actor->groundY) && (actor->y_position < (actor->groundY + 300.0f))) {
        node->visible = 0;
    } else {
        node->visible = 0xFF;
    }
    return 0;
}

s32 func_15033440(GameCoreNode *node, struct127 *actor) {
    u8 type;

    type = node->type;
    switch (type) {
    case 0x27:
    case 0x35:
        if (actor->unk5 == 5) {
            node->index = 0;
            node->field_22 = (s16)(node->field_22 + (frameTicks * 0xAAA));
        }
        break;
    case 0x29:
        if (actor->unk5 == 5) {
            node->index = 0;
        }
        break;
    }
    return 0;
}
s32 func_150334B8(GameCoreNode *node, struct127 *actor) {
    s32 temp_a3;
    s32 temp_t0;
    s32 temp_t2;
    s32 temp_t4;
    s32 temp_v0;
    s32 index;
    s32 delta;
    s32 var_t1;
    s32 var_t3;
    u8 *commands;
    s32 var_v1;
    u8 *entry;

    commands = 0;
    var_v1 = 0;
    delta = 0;
    if (node->type == 0x37) {
        var_v1 = 4;
        delta = -0x64;
        commands = (void *)(*(s32 *)node->field_24);
    }
    if (commands != 0) {
        index = 0;
        if (var_v1 != 0) {
            do {
                var_v1 -= 1;
                if (*(s8 *)((index << 3) + (s32)commands) != -0xE) {
                    do {
                        index += 1;
                    } while (*(s8 *)((index << 3) + (s32)commands) != -0xE);
                }
                if (var_v1 != 0) {
                    index += 1;
                }
            } while (var_v1 != 0);
        }
        entry = commands;
        entry += index << 3;
        var_v1 = *(s32 *)((u8 *)entry);
        temp_a3 = *(s32 *)((u8 *)entry + 4);
        temp_t0 = ((temp_a3 >> 0xC) & 0xFFF) + 2;
        temp_t2 = var_t1 = ((var_v1 >> 0xC) & 0xFFF) + delta;
        temp_t4 = var_t3 = var_v1 & 0xFFF;
        if (temp_t2 >= temp_t0) {
            var_t1 = temp_t2 - temp_t0;
        }
        if (var_t1 < 0) {
            var_t1 += temp_t0;
        }
        temp_v0 = (temp_a3 & 0xFFF) + 2;
        if (temp_t4 >= temp_v0) {
            var_t3 = temp_t4 - temp_v0;
        }
        if (var_t3 < 0) {
            var_t3 += temp_v0;
        }
        *(s32 *)((u8 *)entry) = (s32) (((var_t1 & 0xFFF) << 0xC) | 0xF2000000 | (var_t3 & 0xFFF));
    }
    return 0;
}
void decomposeMatrix(u8 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void matrixInverseRigid(u8 *, void *);
s32 actorStartActionList(s32, s32, f32, s32);

void *func_150335C8(void *source, void *actor, s32 type, s32 index, s32 arg4, s32 arg5) {
    GameCoreNode *sp164;
    u8 sp124[0x40];
    f32 spE4[16];
    f32 spA4[16];
    u8 sp64[0x40];
    f32 sp60;
    f32 sp5C;
    f32 sp58;
    u32 sp54;
    u32 sp50;
    u32 sp4C;
    f32 sp48;
    f32 sp44;
    f32 sp40;
    f32 temp_fv0;
    GameCoreNode *temp_v0;

    if (*(s32 *)((u8 *)actor + 0x1D4) == 0) {
        return 0;
    }
    temp_v0 = (GameCoreNode *)actorStartActionList((s32)actor, type, 1.0f, 0);
    sp164 = temp_v0;
    if (temp_v0 != 0) {
        temp_v0->index = (s8) index;
        temp_v0->scale = (f32) *(f32 *)((u8 *)source + 0x14C);
        if (arg4 != 0) {
            temp_v0->field_16 = (u8) (temp_v0->field_16 & 0xFFFB);
        } else {
            temp_v0->field_16 = (u8) (temp_v0->field_16 | 4);
        }
        func_151EFEB8(sp124, *(s32 *)((u8 *)actor + 0x1D4) + (index << 6));
        matrixInverseRigid(sp124, spE4);
        temp_fv0 = *(f32 *)((u8 *)source + 0x14C);
        func_150A9B0C(spA4, *(f32 *)((u8 *)source + 0xB8), *(f32 *)((u8 *)source + 0x40), *(f32 *)((u8 *)source + 0xC4), temp_fv0, *(f32 *)((u8 *)source + 0x150), temp_fv0);
        spA4[12] = *(f32 *)((u8 *)source + 0x14);
        spA4[13] = *(f32 *)((u8 *)source + 0x18);
        spA4[14] = *(f32 *)((u8 *)source + 0x1C);
        spA4[3] = 0.0f;
        spA4[7] = 0.0f;
        spA4[11] = 0.0f;
        spA4[15] = 1.0f;
        func_150A7A48(spA4, spE4, sp64);
        decomposeMatrix(sp64, (s32) &sp60, (s32) &sp5C, (s32) &sp58, (s32) &sp48, (s32) &sp44, (s32) &sp40, (s32) &sp54, (s32) &sp50, (s32) &sp4C);
        if (arg5 != 0) {
            sp58 = 0.0f;
            sp5C = 0.0f;
            sp60 = 0.0f;
        }
        func_15030D54(sp164, sp60, sp5C, sp58, sp48, sp44, sp40);
        return sp164;
    }
    return 0;
}
s32 func_1503378C(GameCoreNode *node, struct127 *actor) {
    u16 state;

    state = actor->animationIndex.uh;
    if ((node->type == 0x11) && ((state == 0x3E) || (state == 0x3D) || (state == 0x41) || (state == 0xD9) || (state == 0x138) || (state == 0x139))) {
        return 0;
    }
    return 1;
}
extern s32 D_800902FC[];

s32 func_150337E4(GameCoreNode *node, s32 arg1) {
    node->field_38 += frameTicks;
    if (node->field_38 >= 0x10) {
        node->field_38 = 0;
        node->field_3C ^= 1;
    }
    node->field_18 = D_800902FC[node->field_3C];
    return 0;
}
void func_151026BC(void *, s32, s32, s32, s32, s32);

s32 func_15033838(GameCoreNode *node, struct127 *actor) {
    s32 mode;
    s32 valid;
    struct126 *object;
    struct126 *object2;

    valid = 0;
    if (node->tag == 0x16) {
        mode = 4;
        if (actor->animationIndex.uh == 0x165) {
            valid = 1;
        }
    } else if (node->tag == 0x89) {
        mode = 6;
        if ((actor->animationIndex.uh == 0x221 || actor->animationIndex.uh == 0x223 ||
             actor->animationIndex.uh == 0x31B) &&
            actor->playerData->unk198 == 2) {
            valid = 1;
        }
    } else {
        mode = 5;
        if (actor->animationIndex.uh == 0x157) {
            valid = 1;
        }
    }
    if (node->field_38 == 0) {
        if ((valid != 0) &&
            ((object = actor->playerData, object->aimMode != 0) || (mode == 6)) &&
            ((*(u16 *)((u8 *)object + 0x8A) & 0x2000) == 0x2000) &&
            (object->aimCooldown == 0)) {
            node->field_38 = 1;
            func_151026BC(actor, -1, mode, 1, 0xFF, 1);
        }
    } else if ((valid == 0) ||
               (object2 = actor->playerData,
                ((*(u16 *)((u8 *)object2 + 0x8A) & 0x2000) == 0)) ||
               ((object2->aimMode == 0) && (mode != 6))) {
        node->field_38 = 0;
        func_151027E8(actor);
    }
    return 0;
}
extern u8 slowMotionDivisor;

s32 func_150339C8(GameCoreNode *node, struct127 *actor) {
    func_150334B8(node, actor);
    if (D_800C35EA != 1) {
        if (slowMotionDivisor != 0) {
            if (node->field_3C != 0) {
                func_1000FD38((void *)&func_15033BDC, node, (s32)actor);
            }
            node->field_3C = 0;
        } else if (node->field_3C == 0) {
            node->field_3C = func_1000FA64(
                0x448, (s16)(s32)actor->x_position,
                (s16)(s32)actor->y_position,
                (s16)(s32)actor->z_position,
                0x7D00, 0x3E8, 0x1F4, (void *)&func_15033BDC,
                (s32)node, (s32)actor, 0, 0) | 0x80000000;
        }
    }
    return 0;
}
void func_1508B20C(f32, f32, f32, s32);
extern u8 multiplayerActive;

s32 func_15033AD8(GameCoreNode *node, struct127 *actor) {
    s32 timer;

    if (multiplayerActive != 0) {
        func_1508B20C(actor->x_position,
                      actor->y_position,
                      actor->z_position, 0x44610000);
    }
    if (node->field_38 == 0) {
        timer = node->field_3C;
        if (timer < 0x1E) {
            node->field_3C = timer + frameTicks;
        } else {
            node->field_3C = func_1000FA64(
                0x513, (s16)(s32)actor->x_position,
                (s16)(s32)actor->y_position,
                (s16)(s32)actor->z_position,
                0x7D00, 0x3E8, 0x1F4, &func_15033BDC,
                (s32)node, (s32)actor, 0, 0);
            node->field_38 = 0x513;
        }
    }
    return 0;
}
typedef struct {
    u8 pad_0;
    u8 type;
    u8 pad_2[0x36];
    s32 sound;
    s32 handle;
} GameCoreSoundOwner;

typedef struct {
    u8 pad_0[0x19C];
    u16 timer;
} GameCoreSoundChild;

typedef struct {
    s32 active;
    u8 pad_4[0x10];
    f32 x;
    f32 y;
    f32 z;
    u8 pad_20[0x64];
    u16 kind;
    u8 pad_86[0x296];
    GameCoreSoundChild *child;
} GameCoreSoundActor;

typedef struct {
    u8 pad_0[2];
    s16 x;
    s16 y;
    s16 z;
    u8 pad_8[0x10];
    GameCoreSoundOwner *owner;
    GameCoreSoundActor *actor;
    u8 pad_20[4];
    u16 sound;
} GameCoreSoundHandle;

void func_10010FFC(s32, s32, s32, s32, s32, void *);
void func_100111C8(s32, void *);

s32 func_15033BDC(GameCoreSoundHandle *arg0, s32 arg1, s32 *arg2,
                  s32 arg3, s32 arg4, s32 arg5, s16 *arg6) {
    GameCoreSoundOwner *owner;
    GameCoreSoundActor *actor;
    GameCoreSoundChild *child;
    s32 sound;
    s32 previousSound;
    u16 handle;

    owner = arg0->owner;
    actor = arg0->actor;
    if ((owner != 0) && (actor != 0) && (actor->active != 0)) {
        arg0->x = (s16)(s32)actor->x;
        arg0->y = (s16)(s32)actor->y;
        arg0->z = (s16)(s32)actor->z;
        if (*arg2 != 0) {
            if (owner->type == 0x37) {
                u16 kind;

                previousSound = owner->sound;
                kind = actor->kind;
                sound = -1;
                if ((kind != (previousSound & 0xFFFF)) && (kind == 0x15F)) {
                    sound = (randomU32() & 3) + 0x444;
                }
                if (sound != -1) {
                    func_10010FFC(0, sound, 0x5DC0, 0, 0, actor);
                }
                owner->sound = actor->kind;
            } else {
                child = actor->child;
                if ((child != 0) && (child->timer < 0x78) && (owner->sound == 0x513)) {
                    owner->sound = 0x3A1;
                    owner->handle = func_1000FA64(
                        0x3A1, (s16)(s32)actor->x, (s16)(s32)actor->y,
                        (s16)(s32)actor->z, 0x7D00, 0x3E8, 0x1F4,
                        (void *)&func_15033BDC, (s32)owner, (s32)actor, 0, 0);
                    return 1;
                }
            }
            return 0;
        }
        if (owner->type == 0x37) {
            handle = arg0->sound;
            if (handle != 0) {
                func_100111C8(handle, arg0);
                arg0->sound = 0;
            }
            *arg6 = 0;
            return 0;
        }
    }
    return 1;
}
s32 func_15033E00(s32 arg0, struct127 *actor) {
    if (actor->unk5 == 3) {
        return 1;
    }
    return 0;
}

s32 func_15033E28(struct127 *actor, void **nodes) {
    s32 count;
    GameCoreNode *next;
    GameCoreNode *node;

    count = 0;
    if (coreNodeHead == 0) {
        return 0;
    }
    node = coreNodeHead;
    if (coreNodeHead != 0) {
        do {
            next = node->next;
            if (actor->unique_id == *(u8 *)node) {
                nodes[count] = node;
                count += 1;
            }
            node = next;
        } while (next != 0);
    }
    return count;
}

GameCoreNode *func_15033E84(struct127 *actor) {
    GameCoreNode *next;
    GameCoreNode *node;

    node = coreNodeHead;
    while (node != 0) {
        next = node->next;
        if (node->owner == actor->unique_id) {
            return node;
        }
        node = next;
    }
    return 0;
}
void func_15033EC4(s32 idA, s32 idB) {
    GameCoreNode *next;
    GameCoreNode *node;

    node = coreNodeHead;
    if (node != NULL) {
        do {
            next = node->next;
            if (idA == node->owner) {
                node->owner = idB;
            } else if (idB == node->owner) {
                node->owner = idA;
            }
            node = next;
        } while (next != NULL);
    }
}

s32 func_15033F0C(s32 arg0, struct127 *actor) {
    void *player;

    if (D_800C35EA == 1) {
        return 0;
    }
    player = actor->playerData;
    if ((player != 0) && (*(u8 *)((u8 *)player + 0x78) != 9) && (*(u8 *)((u8 *)player + 0x11A) != 3)) {
        *(u8 *)((u8 *)player + 0x11A) = 0U;
        return 1;
    }
    return 0;
}
s32 func_15033F70(s32 arg0, struct127 *actor) {
    u8 mode;
    void *player;

    if (D_800C35EA == 1) {
        return 0;
    }
    player = actor->playerData;
    if (player != 0) {
        mode = *(u8 *)((u8 *)player + 0x78);
        if ((mode != 0xC) && (mode != 0x16) && (*(u8 *)((u8 *)player + 0x11A) != 3)) {
            *(u8 *)((u8 *)player + 0x11A) = 0U;
            return 1;
        }
    }
    return 0;
}
