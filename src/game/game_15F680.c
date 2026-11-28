#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_15F680.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_clipping_resource_families.md
 *
 * TODO: Implement these source-unit functions:
 * - func_151321D0
 * - func_15132B80
 * - func_15133894
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct Game15F680TransformState {
    u8 pad0[0x10];
    f32 field10;
    f32 field14;
    f32 field18;
    f32 field1C;
    f32 field20;
    f32 field24;
    f32 field28;
    f32 field2C;
    f32 field30;
    f32 field34;
    f32 field38;
    f32 field3C;
    f32 field40;
    f32 field44;
    f32 field48;
    f32 field4C;
    f32 field50;
    f32 field54;
    f32 field58;
    f32 field5C;
    s32 flags60;
    s16 lifetime64;
    u16 field66;
    u8 field68;
    u8 pad69[3];
    s32 field6C;
    u8 alpha70;
    u8 update71;
    u8 secondary72;
    u8 field73;
    u8 field74;
    u8 field75;
    u8 cleanup76;
    u8 special77;
    u8 field78;
    u8 field79;
    u8 field7A;
    u8 pad7B;
    s32 field7C;
    u8 field80;
    u8 pad81;
    s16 threshold82;
    s16 rate84;
    u8 pad86[0x8A];
    f32 field110;
    u8 pad114[0x18];
    u8 field12C;
    u8 field12D;
    u8 pad12E[2];
    void *field130;
    f32 origin[3];
    f32 field140;
    f32 field144;
    u8 flags148;
    u8 phase149;
    s8 angle14A;
} Game15F680TransformState;

void func_15142838(s32, f32, f32, f32, f32, f32, f32, f32, f32);

typedef s32 (*Game15F680Update)(Game15F680TransformState *);
typedef void (*Game15F680Cleanup)(Game15F680TransformState *);
extern Game15F680Update D_800898B0[];
extern Game15F680Update D_80089914[];
extern Game15F680Update D_80089988[];
extern Game15F680Cleanup D_8008997C[];
extern s32 frameTicks;
s32 func_1514672C(f32 *);

#if 0 /* CONKER_DEFERRED_CANDIDATE func_151321D0 CURRENT (260) */
void func_151321D0(Game15F680TransformState *arg0) {
    s32 alpha;
    u8 dead;
    s16 remaining;

    dead = 0;
    if (((arg0->flags60 &= 0xFFDFFFFF) & 0x10) && (arg0->flags148 & 0x18)) {
        if (D_80089988[arg0->special77](arg0) == 0) {
            dead = 1;
        }
    } else if (arg0->update71 != 0) {
        if (D_800898B0[arg0->update71](arg0) == 0) {
            dead = 1;
        }
    }
    if (arg0->secondary72 != 0 && dead == 0) {
        if (D_80089914[arg0->secondary72](arg0) == 0) {
            dead = 1;
        }
    }
    if ((arg0->flags60 & 0x80) && dead == 0) {
        arg0->lifetime64 = (u32)arg0->lifetime64 - (u32)frameTicks;
        if (arg0->lifetime64 < 0) {
            dead = 1;
        }
    }
    if ((arg0->flags60 & 0x2000) && dead == 0) {
        remaining = arg0->lifetime64;
        if (remaining < arg0->threshold82) {
            alpha = remaining * arg0->rate84;
            if (alpha < arg0->alpha70) {
                arg0->alpha70 = alpha;
            }
        }
    }
    if (dead == 0 && !(arg0->flags60 & 0x80000)) {
        dead = func_1514672C(&arg0->field38) == 0;
    }
    if (dead != 0) {
        if (arg0->cleanup76 != 0) {
            D_8008997C[arg0->cleanup76](arg0);
        }
        effectNodeDestroy(arg0);
    }
}
#endif /* CONKER_DEFERRED_CANDIDATE func_151321D0 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_15F680/func_151321D0.s")
extern void (*D_800899B0[])(void);

void func_151323AC(Game15F680TransformState *effect) {
    u8 var_v0;

    if (effect->flags60 & 0x100) {
        var_v0 = effect->field68;
    } else {
        var_v0 = 0;
    }
    D_800899B0[var_v0]();
}
extern void (*D_800899D4[])(void);

void func_151323F8(Game15F680TransformState *effect) {
    u8 var_v0;

    if (effect->flags60 & 0x100) {
        var_v0 = effect->field68;
    } else {
        var_v0 = 0;
    }
    D_800899D4[var_v0]();
}
typedef struct Game15F680ListNode {
    void *resource;
    struct Game15F680ListNode *next;
    struct Game15F680ListNode *prev;
    u16 index;
    u8 active;
} Game15F680ListNode;

typedef struct {
    u8 pad0[0x66];
    u16 index;
    u8 pad68[0x24];
    Game15F680ListNode *node;
} Game15F680Owner;

void func_100043B4(void *, s32);
void func_151325C8(void *);
extern Game15F680ListNode *D_800DC460;
extern Game15F680ListNode *D_800DC464;
extern s16 D_800DC468[];
extern s32 D_800DC63C;
extern u8 D_800DC640[];

void func_15132444(Game15F680Owner *owner) {
    Game15F680ListNode *node;

    D_800DC63C--;
    D_800DC468[owner->index]--;
    if (D_800DC468[owner->index] == 0) {
        if (owner->node->active != 0) {
            D_800DC468[owner->index] = 1;
        } else {
            func_1510D630(*(struct Game13AAE0ValueList **) (D_800DC640 + (owner->index * 4)));
            node = owner->node;
            if (node->prev == 0) {
                D_800DC460 = node->next;
                if (D_800DC460 != 0) {
                    D_800DC460->prev = 0;
                } else {
                    D_800DC464 = 0;
                }
            } else {
                node->prev->next = node->next;
                node = owner->node;
                if (node->next != 0) {
                    node->next->prev = node->prev;
                } else {
                    D_800DC464 = node->prev;
                }
            }
            func_100043B4(owner->node->resource, 4);
            func_100043B4(owner->node, 4);
        }
    }
    func_151325C8(owner);
}
void func_15132444(Game15F680Owner *);

void func_15132570(void *arg0) {
    func_15132444(arg0);
    func_15169804(arg0);
}
void func_1513259C(void *arg0) {
    func_15132444(arg0);
    func_15169824(arg0);
}
void func_100043B4(void *, s32);
extern s32 maxPlayerIndex;

void func_151325C8(void *arg0) {
    s32 i;

    for (i = 0; i <= maxPlayerIndex; i++) {
        if (((s32 *)((u8 *)arg0 + 0x154))[i] != 0) {
            func_100043B4((void *)((s32 *)((u8 *)arg0 + 0x154))[i], 4);
        }
    }
    if (*(s32 *)((u8 *)arg0 + 0x164) != 0) {
        func_100043B4((void *)*(s32 *)((u8 *)arg0 + 0x164), 4);
    }
}
typedef struct {
    u8 pad0[0x34];
    Vec3f velocity;
    u8 pad40[0x10];
    s32 flags;
    u8 pad54[2];
    u16 index;
} Game15F680Source;

typedef struct {
    f32 unk0;
    u8 pad4[0x14];
    s32 unk18;
    s8 unk1C;
    s8 unk1D;
    u8 pad1E[2];
    s32 unk20;
} Game15F680Params;

typedef struct {
    u8 pad0[0x10];
    u8 copy[0x50];
    s32 flags;
    u8 pad64[0x28];
    Game15F680ListNode *node;
    u8 pad90[0x80];
    Game15F680Params params;
    f32 unk134;
    f32 unk138;
    f32 unk13C;
    f32 speed;
    f32 unk144;
    s8 unk148;
    s8 unk149;
    u8 pad14A[2];
    s32 unk14C;
    s8 unk150;
    u8 pad151[3];
    void *resources[4];
    void *unk164;
    s32 unk168;
} Game15F680Instance;

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
extern f32 D_800A3868;
extern u8 multiplayerActive;
extern s32 currentLevel;
void *func_10003C40(s32, s32, s32, s32);
void func_10004074(void *);
void *func_10022EC0(void *, const void *, u32);
s32 func_151336A8(s32, Game15F680ListNode *, void *);
void *func_1515D480(s32);
void effectListRemove(void *);

void *func_1513264C(Game15F680Source *src, s32 arg1, s32 arg2, Game15F680Params *params, s32 extraSize, u8 arg5,
                    s32 row) {
    Game15F680Instance *obj;
    Game15F680ListNode *node;
    s32 i;

    if (D_800DC63C >= 0x12D) {
        return NULL;
    }
    obj = func_15167A68((src->flags & 0x4000) ? 0x48 : 0x19, row, extraSize + 0x170, 1, arg5, (src->flags & 0x400000) ? 2 : 1);
    if (obj == NULL) {
        return NULL;
    }
    if (D_800DC468[src->index] == 0) {
        node = func_10003C40(0x10, 1, 2, (src->flags & 0x400000) ? 2 : 1);
        if (node == NULL) {
            effectListRemove(obj);
            func_10004074(obj);
            return NULL;
        }
        if (func_151336A8(src->index, node, obj) != 0) {
            node->next = D_800DC460;
            if (node->next != NULL) {
                node->next->prev = node;
            } else {
                D_800DC464 = node;
            }
            D_800DC460 = node;
            node->prev = NULL;
            node->index = src->index;
            if (src->flags & 0x100000) {
                if (currentLevel == 0x3B || currentLevel == 6 || currentLevel == 0x13 || multiplayerActive != 0 ||
                    currentLevel == 2) {
                    node->active = 0;
                } else {
                    node->active = 1;
                }
            } else {
                node->active = 0;
            }
        } else {
            effectListRemove(obj);
            func_10004074(obj);
            func_10004074(node);
            return NULL;
        }
    } else {
        s32 count;

        node = D_800DC460;
        count = 100;
        while (node->index != src->index) {
            count--;
            node = node->next;
            if (count <= 0) {
                break;
            }
        }
        if (count <= 0) {
            effectListRemove(obj);
            func_10004074(obj);
            return NULL;
        }
    }
    D_800DC468[src->index]++;
    obj->node = node;
    func_10022EC0(obj->copy, src, 0x7C);
    obj->unk149 = 0;
    obj->unk134 = 0.0f;
    obj->unk138 = 0.0f;
    obj->unk13C = 0.0f;
    obj->speed = sqrtf(src->velocity.x * src->velocity.x + src->velocity.y * src->velocity.y + src->velocity.z * src->velocity.z);
    obj->unk148 = 0;
    obj->unk144 = 1.0f;
    if (params != NULL) {
        obj->params = *params;
    } else {
        obj->params.unk0 = D_800A3868;
        obj->params.unk20 = 0;
        obj->params.unk1D = 0;
        obj->params.unk1C = 0;
        obj->params.unk18 = 0;
    }
    D_800DC63C++;
    obj->unk150 = 0;
    obj->unk14C = arg1;
    obj->unk168 = arg2;
    for (i = 0; i < 4; i++) {
        obj->resources[i] = NULL;
    }
    obj->unk164 = NULL;
    if (arg1 != 0) {
        for (i = 0; i <= maxPlayerIndex; i++) {
            obj->resources[i] = func_1515D480(arg1);
        }
        obj->unk164 = func_1515D440();
    }
    obj->flags &= ~0x200000;
    return obj;
}
void *func_1513264C(Game15F680Source *, s32, s32, Game15F680Params *, s32, u8, s32);

void *func_15132A4C(void *arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5) {
    return func_1513264C(arg0, arg1, arg2, 0, arg3, arg4, arg5);
}
typedef s32 (*Game15F680Callback)(void *, void *);
extern Game15F680Callback D_8008998C[];
extern u8 drawBufferIndex;

void func_15132A88(Game15F680TransformState *effect) {
    s32 temp_a0;
    s32 temp_v0;
    s32 temp_v0_2;

    effect->flags60 &= ~0x200000;
    if (!(effect->flags60 & 0x20000) && (!(effect->flags60 & 0x400) || ((temp_a0 = effect->field6C) == 0) || func_151464B8((s16 *)temp_a0) == 0)) {
        temp_v0 = *(u32 *)&effect->flags60;
        if (temp_v0 & 0x80000) {
            effect->flags60 = temp_v0 | 0x200000;
            return;
        }
        temp_v0_2 = D_8008998C[effect->field78]((u8 *)effect + (drawBufferIndex << 6) + 0x90, effect);
        if (temp_v0_2 == -1) {
            effectNodeDestroy(effect);
            return;
        }
        if (temp_v0_2 == 0) {
            effect->flags60 &= 0xFFFBFFFF;
            return;
        }
        effect->flags60 |= 0x240000;
    }
}

s32 *func_15142B7C(s32 *, s32, s32);
void *func_15142C10(void *, s32, s32, s32, s32, u8 *);
s32 func_151462C8(s32, u8 *, u8, u8 *, u8, s16, f32 *, u8, s32);
typedef s32 *(*Game15F680Draw)(s32 *, Game15F680TransformState *, s32);
extern Game15F680Draw D_800899A4[];
extern u8 D_80083740;
extern u8 D_800838C0;

#if 0 /* CONKER_DEFERRED_CANDIDATE func_15132B80 CURRENT (3377) */
s32 *func_15132B80(s32 *arg0, Game15F680TransformState *arg1, s32 arg2) {
    u8 enabled;
    s32 *first;
    s32 *second;
    s32 *cursor;
    s32 flags;
    s32 blend;
    s32 lighting;
    s32 set1;
    s32 set2;
    s32 clear1;
    s32 clear2;
    s32 textured;
    s8 callback;

    flags = arg1->flags60;
    if (!(flags & 0x200000)) {
        return arg0;
    }
    if (flags & 0x20000) {
        return arg0;
    }
    if (!(flags & 0x40000)) {
        return arg0;
    }
    enabled = 1;
    if ((s32)arg1->alpha70 < 0xFF) {
        arg0[0] = 0xDB060020;
        arg0[1] = (s32)&D_80083740;
        cursor = arg0 + 2;
    } else {
        arg0[0] = 0xDB060020;
        arg0[1] = (s32)&D_800838C0;
        cursor = arg0 + 2;
    }
    if (arg1->flags60 & 0x10000) {
        callback = *(s8 *)((u8 *)arg1 + 0x79);
        if (callback != -1) {
            cursor = D_800899A4[callback](cursor, arg1, (s16)arg2);
        }
    }
    cursor = func_15142C10(cursor, 0, 0, 0, arg1->alpha70, &enabled);
    flags = arg1->flags60;
    blend = flags & 0x800;
    lighting = flags & 0x1000;
    if (blend != 0) set1 = 0x20000;
    else set1 = 0;
    set2 = 0;
    if (lighting != 0) set2 = 0x400000;
    if (blend != 0) clear1 = 0;
    else clear1 = 0x20000;
    if (lighting != 0) clear2 = 0;
    else clear2 = 0x400000;
    cursor = func_15142B7C(cursor, set2 | set1 | 5 | 0x200000,
                         clear2 | clear1 | 0x600 | 0x10000 | 0x40000 | 0x80000);
    flags = arg1->flags60;
    if (flags & 0x800) {
        if (flags & 0x1000) textured = 1;
        else textured = 0;
        cursor = (s32 *)func_151462C8((s32)cursor, (u8 *)arg1 + 0x14C,
            *(u8 *)((u8 *)arg1 + 0x7A), *(s32 *)((u8 *)arg1 + 0x7C),
            *(u8 *)((u8 *)arg1 + 0x80), (s16)arg2,
            (u8 *)arg1 + 0x38, textured, *(s32 *)((u8 *)arg1 + 0x128));
    }
    first = cursor;
    first[0] = 0xDA380003;
    cursor += 2;
    first[1] = (s32)((u8 *)arg1 + (drawBufferIndex << 6) + 0x90);
    second = cursor;
    second[0] = 0xDE000000;
    cursor += 2;
    second[1] = ***(s32 ***)((u8 *)arg1 + 0x8C);
    return cursor;
}
#endif /* CONKER_DEFERRED_CANDIDATE func_15132B80 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_15F680/func_15132B80.s")
void *func_10022EC0(void *, const void *, u32);
s32 func_15046C80(f32 *, u16, f32, void *);
f32 func_150484A0(f32, f32);
s32 func_15044380(f32, f32, f32, void *, s32, s32);
extern f32 frameDelta;
extern f32 D_800A386C;
extern f32 D_800A3870;
extern s32 (*D_80089934[])(void *, f32, f32, f32, f32, void *);
extern s32 (*D_80089970[])(void *, f32, f32, f32, f32);
extern s32 (*D_80089974[])(void *, void *, f32, f32, f32);

typedef struct {
    s16 v[9];
} Game15F680Surface;

typedef struct {
    s32 type;
    u8 pad04[0x10];
    Vec3f pos;
    u8 pad20[8];
    f32 scale28;
    u8 pad2C[0xB8];
    s16 heightE4;
    s16 heightE6;
    u8 padE8[0x10];
    s32 fieldF8;
    u8 padFC[0x50];
    f32 scale14C;
    f32 scale150;
    u8 pad154[0x2C];
    f32 floor180;
    u8 pad184[4];
    s32 field188;
    Game15F680Surface surface;
    u8 pad19E[0x192];
} Game15F680Probe;

s32 func_15132DDC(Game15F680TransformState *effect) {
    Vec3f prior;
    Vec3f test;
    Game15F680Probe probe;
    f32 speed;

    if (effect->flags60 & 7) {
        func_10022EC0(&prior, &effect->field38, 0xC);
    }
    if (effect->flags60 & 8) {
        effect->field48 += effect->field5C * frameDelta;
    }
    if (effect->flags60 & 0x20) {
        effect->field38 += effect->field44 * frameDelta;
        effect->field3C += effect->field48 * frameDelta;
        effect->field40 += effect->field4C * frameDelta;
    }
    if (effect->flags60 & 0x40) {
        effect->field20 += effect->field50 * frameDelta;
        effect->field24 += effect->field54 * frameDelta;
        effect->field28 += effect->field58 * frameDelta;
    }
    if (effect->flags60 & 7) {
        test.x = effect->field38;
        test.y = prior.y;
        test.z = effect->field40;
        if (func_15046C80(&test.x, 0, effect->field3C - effect->field10, &effect->field110) != 0) {
            if (effect->field12D == 1 || (effect->field12D == 2 && (effect->field12C & 1))) {
                effect->flags148 |= 1;
                if (effect->flags60 & 0x10) {
                    speed = sqrtf(*(f32 *)((u8 *)effect + 0x4C) * *(f32 *)((u8 *)effect + 0x4C) + (*(f32 *)((u8 *)effect + 0x48) * *(f32 *)((u8 *)effect + 0x48) + *(f32 *)((u8 *)effect + 0x44) * *(f32 *)((u8 *)effect + 0x44)));
                    if (speed > 1.0f) {
                        effect->flags148 |= 8;
                        effect->field140 = speed;
                        effect->field144 = 1.0f / speed;
                    }
                }
                if (effect->field73 != 0 &&
                    D_80089934[effect->field73](effect, prior.x, prior.y, prior.z,
                                                   effect->field110, (u8 *)effect + 0x114) == 0) {
                    return 0;
                }
                if (effect->flags60 & 0x10) {
                    func_10022EC0(effect->origin, &effect->field38, 0xC);
                }
            }
            if (effect->field12D == 3) {
                effect->flags148 |= 2;
                if (effect->field74 != 0 &&
                    D_80089970[effect->field74](effect, prior.x, prior.y, prior.z,
                                                   effect->field110) == 0) {
                    return 0;
                }
            }
        }
        if (effect->flags60 & 4) {
            probe.type = 4;
            probe.pos.x = effect->field38;
            probe.pos.y = effect->field3C;
            probe.pos.z = effect->field40;
            probe.field188 = 0;
            probe.surface = *(Game15F680Surface *)((u8 *)effect + 0x114);
            probe.scale28 = 1.0f;
            probe.scale14C = 1.0f;
            probe.heightE4 = effect->field10;
            probe.scale150 = 1.0f;
            probe.heightE6 = effect->field10;
            if (effect->field12C & 2) {
                probe.floor180 = effect->field110;
            } else {
                probe.floor180 = D_800A386C;
            }
            probe.fieldF8 = 0;
            if (func_15044380(prior.x, prior.y, prior.z, &probe, 0, 0) != 0) {
                effect->flags148 |= 4;
                if (effect->flags60 & 0x10) {
                    speed = sqrtf(*(f32 *)((u8 *)effect + 0x4C) * *(f32 *)((u8 *)effect + 0x4C) + (*(f32 *)((u8 *)effect + 0x48) * *(f32 *)((u8 *)effect + 0x48) + *(f32 *)((u8 *)effect + 0x44) * *(f32 *)((u8 *)effect + 0x44)));
                    if (speed > 1.0f) {
                        effect->flags148 |= 0x10;
                        effect->field140 = speed;
                        effect->field144 = 1.0f / speed;
                        effect->angle14A = func_150484A0(probe.pos.x - effect->field38, probe.pos.z - effect->field40) * D_800A3870;
                    }
                }
                if (effect->field75 != 0 &&
                    D_80089974[effect->field75](effect, &probe, prior.x, prior.y, prior.z) == 0) {
                    return 0;
                }
                if (effect->flags60 & 0x10) {
                    func_10022EC0(effect->origin, &effect->field38, 0xC);
                }
            }
        }
    }
    return 1;
}
void *func_10022EC0(void *, const void *, u32);

s32 func_151332DC(Game15F680TransformState *effect) {
    s32 pad;
    f32 amplitude;
    f32 cosine;
    f32 sine;

    effect->field2C = 1.0f;
    effect->field30 = 1.0f;
    effect->field34 = 1.0f;
    if (effect->flags60 & 0x40) {
        effect->field20 += effect->field50 * frameDelta;
        effect->field24 += effect->field54 * frameDelta;
        effect->field28 += effect->field58 * frameDelta;
    }
    effect->phase149 += (s32)(576.0f * effect->field144) * frameTicks;
    if (effect->phase149 < 0x80) {
        amplitude = byteAngleSin((u8)(effect->phase149 - 0x40));
        amplitude = (1.0f - effect->field14) * (1.0f - effect->field144) * amplitude;
        if (effect->flags148 & 8) {
            effect->field2C *= 1.0f + amplitude;
            effect->field30 *= 1.0f - amplitude;
            effect->field34 *= 1.0f + amplitude;
            effect->field3C = effect->origin[1] - amplitude * effect->field10;
        }
        if (effect->flags148 & 0x10) {
            cosine = byteAngleSin((u8)(effect->angle14A - 0x40));
            sine = byteAngleSin((u8)effect->angle14A);
            effect->field2C *= 1.0f - amplitude;
            effect->field30 *= 1.0f + amplitude;
            effect->field34 *= 1.0f - amplitude;
            effect->field38 = effect->origin[0] - (amplitude * effect->field10) * sine;
            effect->field40 = effect->origin[2] + (amplitude * effect->field10) * cosine;
return_active: // FAKE: unreferenced label splits the block so the return value is set in the branch delay slot
            return 1;
        }
    } else {
        func_10022EC0(&effect->field38, effect->origin, 0xC);
        effect->phase149 = 0;
        effect->flags148 &= 0xFFE7;
    }
    return 1;
}

s32 func_15133510(void *arg0, Game15F680TransformState *effect) {
    func_151424F4(arg0, effect->field18, effect->field1C, effect->field20,
        effect->field24, effect->field28, effect->field2C, effect->field30,
        effect->field34, effect->field38, effect->field3C, effect->field40);
    return 1;
}
void func_151B9660(void *);
typedef void (*Game15F680EventCallback)(void *, void *, u8);
extern Game15F680EventCallback D_800899F8[];

void func_15133588(Game15F680TransformState *effect, void *message, u8 messageType) {
    Game15F680EventCallback callback;
    s32 index;

    if (messageType == 0x1B && effect->field66 == 0x22) {
        func_151B9660(effect);
    }
    if (messageType == 0x2D) {
        s32 *ids = (s32 *)message;
        s32 cur = ids[0];

        if (cur == *(s32 *)((u8 *)effect + 0x7C)) {
            effect->field7C = ids[1];
            effect->field80 = ((u8 *)ids)[9];
        } else if (ids[1] == *(s32 *)((u8 *)effect + 0x7C)) {
            effect->field7C = cur;
            effect->field80 = ((u8 *)ids)[8];
        }
    } else if (messageType == 0) {
        s32 cur = *(s32 *)message;

        if (cur == *(s32 *)((u8 *)effect + 0x7C) ||
            *(u8 *)((u8 *)effect + 0x80) == *(u8 *)((u8 *)message + 4)) {
            effect->field7C = 0;
            effect->field80 = 0;
        }
    }
    index = (effect->flags60 & 0x100) ? effect->field68 : 0;
    callback = D_800899F8[index];
    if (callback != 0) {
        callback(effect, message, messageType);
    }
}
s32 *func_1502B6BC(u32 *, s32, s32 *, s32, s32, s32);
s32 func_1510CE60(s32, s32, s32, s32, void *);
void func_15168E54(s8 *, s32);
extern s32 D_800A3880[];
extern u8 D_800DC640[];

/*
 * Descriptive role: model_resource_load_by_lookup_selector.
 * Maps arg0 through D_800A3880 to bank09, loads and relocates the model
 * resource, writes its base through arg1, and prepares its first display
 * list. Returns zero for a null load, otherwise one; downstream allocation
 * success is not checked here. No local selector bounds check is performed.
 */
s32 func_151336A8(s32 arg0, Game15F680ListNode *arg1, void *arg2) {
    u32 sp2C;
    s32 sp28;

    arg1->resource = func_1502B6BC(&sp2C, 0, &sp28, 2, 9, D_800A3880[arg0]);
    if (arg1->resource == NULL) {
        return 0;
    }
    func_1510CE60(*(s32 *)arg1->resource, 0, 1, 0x3E, D_800DC640 + arg0 * 4);
    func_15168E54(*(s8 **)arg1->resource, (s32)arg1->resource);
    return 1;
}

s32 func_15133760(s32 arg0, Game15F680TransformState *arg1) {
    func_15142838(arg0, arg1->field18, arg1->field1C, arg1->field20,
                  arg1->field24, arg1->field28, arg1->field38,
                  arg1->field3C, arg1->field40);
    return 1;
}

s32 func_151337C0(void *arg0) {
    f32 *rate = &frameDelta;

    *(f32 *)((u8 *)arg0 + 0x38) += *(f32 *)((u8 *)arg0 + 0x44) * *rate;
    *(f32 *)((u8 *)arg0 + 0x3C) += (*(f32 *)((u8 *)arg0 + 0x48) * *rate) + (*(f32 *)((u8 *)arg0 + 0x5C) * *rate * *rate * 0.5f);
    *(f32 *)((u8 *)arg0 + 0x40) += *(f32 *)((u8 *)arg0 + 0x4C) * *rate;
    *(f32 *)((u8 *)arg0 + 0x48) += *(f32 *)((u8 *)arg0 + 0x5C) * *rate;
    *(f32 *)((u8 *)arg0 + 0x20) += *(f32 *)((u8 *)arg0 + 0x50) * *rate;
    *(f32 *)((u8 *)arg0 + 0x24) += *(f32 *)((u8 *)arg0 + 0x54) * *rate;
    *(f32 *)((u8 *)arg0 + 0x28) += *(f32 *)((u8 *)arg0 + 0x58) * *rate;
    return 1;
}
s32 func_151337C0(void *);
s32 func_15046C80(f32 *, u16, f32, void *);
typedef s32 (*Game15F680MotionCallback)(void *, f32, f32, f32, f32, void *);
extern Game15F680MotionCallback D_80089934[];

#if 0 /* CONKER_DEFERRED_CANDIDATE func_15133894 CURRENT (15) */
s8 func_15133894(void *arg0) {
    s8 result;
    Vec3f prior;
    Vec3f test;
    s32 var_v1;
    u8 *temp_a0;
    u8 *state;

    state = arg0;
    result = 1;
    prior = *(Vec3f *)(state + 0x38);
    func_151337C0(arg0);
    if ((*(s32 *)(state + 0x60) & 1) && state[0x73] &&
        (*(f32 *)(state + 0x3C) < prior.y)) {
        test.x = *(f32 *)(state + 0x38);
        test.y = *(f32 *)(state + 0x10) + prior.y;
        test.z = *(f32 *)(state + 0x40);
        if (func_15046C80(&test.x, 0,
                          *(f32 *)(state + 0x3C) - *(f32 *)(state + 0x10),
                          state + 0x110) != 0) {
            temp_a0 = *(u8 **)(state + 0x130);
            var_v1 = 0;
            if ((temp_a0 != 0) && ((temp_a0[0x4F] & 0x60) == 0x40)) {
                var_v1 = 1;
            }
            if (var_v1 == 0) {
                result = D_80089934[state[0x73]](
                    arg0, prior.x, prior.y, prior.z,
                    *(f32 *)(state + 0x110), state + 0x114);
            }
        }
    }
    return result;
}
#endif /* CONKER_DEFERRED_CANDIDATE func_15133894 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_15F680/func_15133894.s")
s32 func_151339D4(Game15F680TransformState *effect, s32 arg1, s32 arg2, s32 arg3, f32 arg4) {
    f32 temp_fv0;

    effect->field3C = effect->field10 + arg4;
    temp_fv0 = effect->field14;
    effect->field44 = effect->field44 * temp_fv0;
    effect->field48 = effect->field48 * -temp_fv0;
    effect->field4C = effect->field4C * temp_fv0;
    effect->field50 = effect->field50 * temp_fv0;
    effect->field54 = effect->field54 * temp_fv0;
    effect->field58 = effect->field58 * temp_fv0;
    return 1;
}
s32 func_15133A50(Game15F680TransformState *effect, s32 arg1, s32 arg2, s32 arg3, f32 arg4) {
    effect->field3C = effect->field10 + arg4;
    effect->field44 = 0.0f;
    effect->field48 = 0.0f;
    effect->field4C = 0.0f;
    effect->field50 = 0.0f;
    effect->field54 = 0.0f;
    effect->field58 = 0.0f;
    return 1;
}
void func_150A7790(void *, s32);
extern u8 D_800C3E90;

s32 func_15133A94(void *arg0, void *arg1) {
    f32 matrix[18];
    u8 *temp_v1;
    u8 *temp_v0;

    temp_v0 = *(u8 **)((u8 *)arg1 + 0x7C);
    if ((temp_v0 == 0) || (*(s32 *)temp_v0 == 0) ||
        (*(u8 *)(temp_v0 + 4) == 0xFF) ||
        (*(u8 *)((u8 *)arg1 + 0x80) != *(u8 *)(temp_v0 + 0x3B))) {
        return -1;
    }
    temp_v1 = *(u8 **)(temp_v0 + 0x1D4);
    if (temp_v1 == 0) {
        return 0;
    }
    if ((*(u8 *)(temp_v0 + 0x74) & 0xF) == 0xF) {
        return 0;
    }
    if (D_800C3E90 != 0) {
        func_10022EC0(arg0,
                      ((u8 (*)[0x40])temp_v1)[*(u8 *)((u8 *)arg1 + 0x170)],
                      0x40);
    } else {
        func_10022EC0(matrix,
                      ((u8 (*)[0x40])temp_v1)[*(u8 *)((u8 *)arg1 + 0x170)],
                      0x40);
        matrix[3] = 0.0f;
        matrix[7] = 0.0f;
        matrix[11] = 0.0f;
        matrix[15] = 1.0f;
        func_150A7790(matrix, (s32)arg0);
    }
    return 1;
}
f32 fabsf(f32);
#pragma intrinsic(fabsf)

s32 func_15133B98(void *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, s32 arg5) {
    f32 temp_ft1;
    f32 temp_ft5;

    temp_ft5 = *(f32 *)((u8 *)arg0 + 0x14);
    *(f32 *)((u8 *)arg0 + 0x3C) = (f32) (*(f32 *)((u8 *)arg0 + 0x10) + arg4);
    *(f32 *)((u8 *)arg0 + 0x44) = (f32) (*(f32 *)((u8 *)arg0 + 0x44) * temp_ft5);
    *(f32 *)((u8 *)arg0 + 0x48) = (f32) (*(f32 *)((u8 *)arg0 + 0x48) * -temp_ft5);
    *(f32 *)((u8 *)arg0 + 0x4C) = (f32) (*(f32 *)((u8 *)arg0 + 0x4C) * temp_ft5);
    *(f32 *)((u8 *)arg0 + 0x50) = (f32) (*(f32 *)((u8 *)arg0 + 0x50) * temp_ft5);
    *(f32 *)((u8 *)arg0 + 0x54) = (f32) (*(f32 *)((u8 *)arg0 + 0x54) * temp_ft5);
    *(f32 *)((u8 *)arg0 + 0x58) = (f32) (*(f32 *)((u8 *)arg0 + 0x58) * temp_ft5);
    temp_ft1 = fabsf(*(f32 *)((u8 *)arg0 + 0x48));
    if (temp_ft1 < 4.0f) {
        *(f32 *)((u8 *)arg0 + 0x44) = 0.0f;
        *(s32 *)((u8 *)arg0 + 0x60) = (s32) (*(s32 *)((u8 *)arg0 + 0x60) & ~0x69);
        *(f32 *)((u8 *)arg0 + 0x48) = 0.0f;
        *(f32 *)((u8 *)arg0 + 0x4C) = 0.0f;
        *(f32 *)((u8 *)arg0 + 0x50) = 0.0f;
        *(f32 *)((u8 *)arg0 + 0x54) = 0.0f;
        *(f32 *)((u8 *)arg0 + 0x58) = 0.0f;
        *(f32 *)((u8 *)arg0 + 0x5C) = 0.0f;
    }
    return 1;
}
s32 func_15133B98(void *, f32, f32, f32, f32, s32);
s32 func_10010F88(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);

s32 func_15133C58(void *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, s32 arg5) {
    func_15133B98(arg0, arg1, arg2, arg3, arg4, arg5);
    if (func_150ADA20() & 1) {
        func_10010F88((func_150ADA20() % 9U) + 0x2DE, 0x2EE0U, 0, 0, 0,
                      arg1, arg2, arg3, 0x1F4, 0x3E8);
    }
    return 1;
}
s32 func_15133D20(void *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, s32 arg5) {
    func_15133B98(arg0, arg1, arg2, arg3, arg4, arg5);
    if (func_150ADA20() & 1) {
        func_10010F88((func_150ADA20() % 10U) + 0x1B8, 0x5DC0U, 0, 0, 0,
                      (s32)arg1, (s32)arg2, (s32)arg3, 0x1F4, 0x3E8);
    }
    return 1;
}
void func_15133DE8(Game15F680TransformState *effect, s32 *message, u8 messageType) {
    s32 temp_v0;

    if (messageType == 0) {
        temp_v0 = *message;
        if ((temp_v0 == effect->field7C) ||
            (*((u8 *)message + 4) == *(u8 *)((u8 *)effect + 0x80))) {
            effectNodeDestroy(effect);
        }
    }
}
void func_15169260(void *, s32, s32, u8);
typedef struct {
    s32 field0;
    s32 field4;
} Func15133E3CData;
extern Func15133E3CData D_800A3860;

void func_15133E3C(s32 arg0, u8 arg1) {
    Func15133E3CData sp18;

    sp18 = D_800A3860;
    func_15169260(&sp18, 2, arg0, arg1);
}
/* Call context: func_15133EEC: unique active project prototype */
s32 func_15133EEC(s32, u16, u8, s32);

void func_15133E84(s32 arg0, void *arg1, s32 arg2) {
    func_15133EEC(arg0, *(u16 *)((u8 *)arg1 + 0x170), *(u8 *)((u8 *)arg1 + 0x172), *(s32 *)((u8 *)arg1 + 0x174));
}
/* Call context: func_15133EEC: unique active project prototype */

void func_15133EB8(s32 arg0, void *arg1, s32 arg2) {
    func_15133EEC(arg0, *(u16 *)((u8 *)arg1 + 0x174), *(u8 *)((u8 *)arg1 + 0x176), *(s32 *)((u8 *)arg1 + 0x178));
}
typedef struct Game15F680TextureCommand {
    s32 *source;
    u8 pad4[6];
    u8 mode;
    u8 count;
} Game15F680TextureCommand;

typedef struct Game15F680TextureLocals {
    s32 offset;
    u8 pad4[6];
    u8 count;
    u8 mode;
} Game15F680TextureLocals;

s32 func_1510D0EC(s32, s32 *, s32, s32);
extern Game15F680TextureCommand D_80090B60[];

typedef struct Game15F680Command {
    u32 w0;
    u32 w1;
} Game15F680Command;

#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
s32 func_15133EEC(s32 displayList, u16 entry, u8 arg2, s32 arg3) {
    s32 source;
    u8 mode;
    u8 count;
    s32 result;
    s32 offset;

    source = *D_80090B60[entry].source;
    mode = D_80090B60[entry].mode;
    count = D_80090B60[entry].count;
    result = func_1510D0EC(source, &offset, arg3, 0);
    { Game15F680Command *command = (Game15F680Command *)displayList; displayList += sizeof(Game15F680Command); command->w0 = _SHIFTL(0xDB, 24, 8) | _SHIFTL(6, 16, 8) | _SHIFTL(arg2 * 4, 0, 16); command->w1 = result; }
    if (mode == 2) {
        { Game15F680Command *command = (Game15F680Command *)displayList; displayList += sizeof(Game15F680Command); command->w0 = _SHIFTL(0xDB, 24, 8) | _SHIFTL(6, 16, 8) | _SHIFTL((arg2 + 1) * 4, 0, 16); command->w1 = result + offset - (count == 1 ? 0x200 : 0x20); }
    }
    return displayList;
}
s32 func_15133EEC(s32, u16, u8, s32);               /* extern */

s32 func_15133FD8(s32 displayList, u8 *effect, s32 unused) {
    s32 var_s0;
    u8 *temp_v0;
    u8 *records;
    u8 *count_ptr;
    s32 next_result;

    records = effect + 0x170;
    count_ptr = records; // FAKE: second pointer to the record count; *records as the loop bound changes the code
    var_s0 = 0;
    if (*records > 0) {
        do {
            temp_v0 = (u8 *)((s32)records + (var_s0 * 8));
            next_result = func_15133EEC(displayList, *(u16 *)((u8 *)temp_v0 + 4), *(u8 *)((u8 *)temp_v0 + 6), *(s32 *)((u8 *)temp_v0 + 8)); // FAKE: call result held in a local before arg0 is reassigned
            var_s0 = (u8)(var_s0 + 1);
            displayList = next_result;
        } while (var_s0 < *count_ptr);
    }
    return displayList;
}
