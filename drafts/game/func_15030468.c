// func_15030468 (src/game/game_5D2C0.c): stage 3: full=116 text=121 reloc=0 shape=41; frame 0x2D0 and callee-saved set (s0-s7,fp,fs0-fs2) match, CFG matches, but 4 insns short (16832 vs 16848 file bytes). Remaining: (1) dst (target s5, home 0x1EC) stays memory-resident: uopt colours 4 IV constants (&mtxA[0][3] twice, 6, &mtxA[0][1]) first and splits dst; in target loop2's end constant is rematerialised (addiu t5,sp,0x280 per iteration) and dst gets s5; (2) next's spill store is hoisted above the pass test (target stores in each successor: bnezl delay + b/sw pair); (3) outer pass loop exit LFTR'd to li at,2/bne (target slti/bnez, Q0849/Q1224: later def keeps slti); (4) timer block wants a v0 timer copy (beq v1,at; move v0,v1) and states loop a separate a1 flag, but any block-scoped local pushes the frame to 0x2D8 (lower area already holds 11 uopt temp words vs target's 11 incl. those locals). Tried: declaration orders (no effect), dst pointer types/positions, matrices!=0 arm order (fixed layout), result/remove merged into one kill flag (fixes frame), timer variants.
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

void func_15030158(GameCoreNode *node, s32 immediate);

extern s32 (*D_800841C0[])(GameCoreNode *, struct127 *);
extern u8 drawBufferIndex;
extern s32 frameTicks;
void * findActorByUniqueId(u8);
s32 func_15031070(void *node, void *actor, s32 *matrix, s32 *parentMatrix);
void func_150A7A48(void *, void *, void *);
void func_150A9B0C(void *, f32, f32, s32, f32, f32, f32);
void func_151EFEB8(void *, s32);
void func_150A7790(void *, void *);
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
    void *dst;
    f32 inv;
    f32 mtxD[4][4];
    s32 pass;
    s32 deferred;
    f32 len;
    s32 matrix;
    s32 parentMatrix;

    deferred = 0;
    for (pass = 0; pass < 2; pass++) {
        if (pass == 1 && deferred == 0) {
            return;
        }
        node = coreNodeHead;
        while (node != NULL) {
            next = node->next;
            kill = 0;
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
                    if (node->child != 0) {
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
                            dst = mtxD;
                            func_151EFEB8(mtxD, matrix);
                        } else {
                            func_151EFEB8(mtxD, matrix);
                        }
                    } else {
                        src = (f32 (*)[4])(*(s32 *)((u8 *)actor + 0x1D4) + (node->index << 6));
                    }
                    if (node->field_34 != NULL) {
                        dst = (u8 *)node->field_34 + (drawBufferIndex << 6);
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
                            func_150A9B0C(mtxB, node->field_44[3], node->field_44[4], *(s32 *)&node->field_44[5],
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
                                len = sqrtf(src[i][0] * src[i][0] + src[i][1] * src[i][1] + src[i][2] * src[i][2]);
                                if (i == 1) {
                                    inv = node->scale / len;
                                } else {
                                    inv = node->scale / len;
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
                    dst = NULL;
                }
            }
            if (node->field_48 != NULL) {
                if (node->field_34 != NULL) {
                    ((void **)&node->field_48->matrix0)[drawBufferIndex] = dst;
                } else {
                    ((s32 *)&node->field_48->matrix0)[drawBufferIndex] = (s32)src;
                }
                func_1503F4B0(node->field_48);
            }
            if (node->x != 0) {
                kill = 1;
                for (i = 0; i < 3; i++) {
                    if ((&node->x)[i] != 0 && actor->animationIndex.uh == (&node->x)[i]) {
                        kill = 0;
                        break;
                    }
                }
                if (kill) {
                    func_15030158(node, 0);
                    node = next;
                    continue;
                }
            }
            if (node->field_1C != 0xFFFF) {
                if (node->field_1C != 0) {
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
