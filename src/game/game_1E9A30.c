#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1E9A30.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dense_pointer_families.md
 *
 * TODO: Implement these source-unit functions:
 * - func_151BC794
 * - func_151BDD8C
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

/* Object an effect follows (an actors[] entry): its first word stays nonzero while it exists. */
typedef struct Game1E9A30Actor {
    s32 alive;
    u8 field04;
    u8 pad05[0xF];
    Vec3f position;
    u8 pad20[0x3B - 0x20];
    u8 id;
    u8 pad3C[0x14C - 0x3C];
    f32 field14C;
    f32 field150;
} Game1E9A30Actor;

/* Message payload naming an actor (messages 0 and 0x3B): the actor and the id it had. */
typedef struct Game1E9A30Owner {
    void *object;
    u8 id;
} Game1E9A30Owner;

/* Reference an effect holds on its actor: valid while actor->alive is nonzero and actor->id still equals id. */
typedef struct Game1E9A30Link {
    Game1E9A30Actor *actor;
    u8 id;
} Game1E9A30Link;

/* Owner message 0x2D: a link to first now follows second, and a link to second follows first. */
typedef struct Game1E9A30OwnerSwap {
    void *first;
    void *second;
    u8 firstId;
    u8 secondId;
} Game1E9A30OwnerSwap;

typedef struct Game1E9A30LinkedNode {
    u8 pad00[0x40];
    Game1E9A30Link link;
} Game1E9A30LinkedNode;

typedef struct Game1E9A30BurstData {
    Game1E9A30Actor *owner;
    u8 id;
    u8 pad05[3];
    void *sparks[2];
    void *glows[2];
} Game1E9A30BurstData;

typedef struct Game1E9A30BurstNode {
    u8 pad00[0x28];
    Game1E9A30BurstData data;
} Game1E9A30BurstNode;

/* Node whose handler counts s16 age up by frameTicks (func_151BD750). */
typedef struct Game1E9A30AgedNode {
    u8 pad00[0x80];
    s16 age;
} Game1E9A30AgedNode;

/* Particle node created by func_151BD43C: it copies scale and owner into the node and follows the owner. */
typedef struct Game1E9A30ParticleNode {
    u8 pad00[0x4C];
    Vec3f position;
    u8 pad58[0xA8 - 0x58];
    f32 scale;
    u8 padAC[4];
    Game1E9A30Link owner;
} Game1E9A30ParticleNode;

s32 func_151BC580(Game1E9A30LinkedNode *node) {
    Game1E9A30Actor *actor;

    actor = node->link.actor;
    if (actor->alive == 0) {
        return 0;
    }
    return 1;
}

void func_151BC5A4(Game1E9A30LinkedNode *node, void *message, u8 messageType) {
    Game1E9A30Owner *gone;
    Game1E9A30OwnerSwap *swap;
    Game1E9A30Link *link;
    Game1E9A30Actor *actor;

    actor = node->link.actor;
    if (messageType == 0) {
        gone = message;
        if ((actor == gone->object) || (node->link.id == gone->id)) {
            effectNodeDestroy(node);
        }
    } else {
        link = &node->link;
        if (messageType == 0x2D) {
            swap = message;
            if (link->actor == swap->first) {
                link->actor = swap->second;
                link->id = swap->secondId;
            } else if (link->actor == swap->second) {
                link->actor = swap->first;
                link->id = swap->firstId;
            }
        }
    }
}
typedef struct Game1E9A30Trail {
    Vec3f position;
    s16 lifetime;
    u8 alpha;
    u8 pad_F;
    f32 texture;
} Game1E9A30Trail;

typedef struct Game1E9A30TrailNode {
    u8 pad00[0x10];
    Vec3f position;
    u8 pad1C[2];
    u16 flags;
    u8 pad20[5];
    u8 capacity;
    u8 pad26[6];
    s8 count;
    s8 tail;
    s8 head;
    u8 pad2F;
    s8 field30;
    u8 pad31[0x54 - 0x31];
    Vec3f tailPosition;
    u8 pad60[0x84 - 0x60];
    u8 doubleBuffer[0x10];
    Game1E9A30Trail *records;
    Game1E9A30Link *owner;
} Game1E9A30TrailNode;

extern s32 frameTicks;

s32 func_151BC64C(Game1E9A30TrailNode *node) {
    Game1E9A30Trail *entries;
    Game1E9A30Trail *entry;
    s32 cursor;
    s16 lifetime;
    s32 opacity;

    entries = node->records;
    if ((node->count < 2) && (node->flags & 8)) {
        return 0;
    }
    cursor = node->head;
    if (cursor != node->tail) {
        do {
            cursor--;
            if (cursor < 0) {
                cursor = node->capacity - 1;
            }
            entry = &entries[cursor];
            entry->lifetime -= frameTicks;
            lifetime = entry->lifetime;
            if (lifetime < 0) {
                if (cursor != node->tail) {
                    do {
                        node->tail++;
                        if (node->tail == node->capacity) {
                            node->tail = 0;
                        }
                        node->count--;
                    } while (cursor != node->tail);
                }
            } else if (lifetime < 0xA) {
                opacity = lifetime * 0x19;
                if (opacity < entry->alpha) {
                    entry->alpha = opacity;
                }
            }
        } while (cursor != node->tail);
    }
    if (node->count > 0) {
        node->tailPosition = entries[node->tail].position;
    } else {
        node->tailPosition.x = 0.0f;
        node->tailPosition.y = 0.0f;
        node->tailPosition.z = 0.0f;
    }
    return 1;
}
extern f32 D_800AA848;
extern f32 D_800AA84C;
extern f32 frameDelta;

#if 0 /* CONKER_DEFERRED_CANDIDATE func_151BC794 CURRENT (2670) */
s32 func_151BC794(u8 *arg0) {
    u8 *sp9C;
    s32 sp98;
    typedef struct { f32 x, y, z; } Point;
    Point delta;
    Point position;
    volatile f32 sp4C;
    f32 stepX;
    f32 stepY;
    f32 stepZ;
    f32 stepAngle;
    f32 temp_fs0;
    f32 temp_fv0;
    f32 temp_fv0_2;
    f32 temp_fv1;
    f32 temp_fv1_2;
    f32 var_fa1;
    f32 var_ft4;
    s8 temp_v1;
    u8 *temp_a2;
    u8 *temp_t3;
    u8 *temp_v0;
    u8 *temp_v0_2;

    temp_a2 = (void *)(*(void **)((u8 *)arg0 + 0x98));
    sp98 = *(s32 *)((u8 *)arg0 + 0x94);
    temp_v0 = (void *)(*(void **)((u8 *)temp_a2 + 0));
    if ((*(s32 *)((u8 *)temp_v0 + 0) == 0) || (*(u8 *)((u8 *)temp_a2 + 4) != *(u8 *)((u8 *)temp_v0 + 0x3B))) {
        *(u16 *)((u8 *)arg0 + 0x1E) = (u16) (*(u16 *)((u8 *)arg0 + 0x1E) | 8);
        return 1;
    }
    *(f32 *)((u8 *)arg0 + 0x10) = (f32) *(f32 *)((u8 *)temp_v0 + 0x14);
    *(f32 *)((u8 *)arg0 + 0x14) = (f32) *(f32 *)((u8 *)temp_v0 + 0x18);
    *(f32 *)((u8 *)arg0 + 0x18) = (f32) *(f32 *)((u8 *)temp_v0 + 0x1C);
    delta.x = *(f32 *)((u8 *)arg0 + 0x10) - *(f32 *)((u8 *)temp_a2 + 8);
    delta.y = *(f32 *)((u8 *)arg0 + 0x14) - *(f32 *)((u8 *)temp_a2 + 0xC);
    sp9C = temp_a2;
    delta.z = *(f32 *)((u8 *)arg0 + 0x18) - *(f32 *)((u8 *)temp_a2 + 0x10);
    temp_fv0 = vec3Length(&delta);
    *(f32 *)((u8 *)sp9C + 0x14) = (f32) (*(f32 *)((u8 *)sp9C + 0x14) + (temp_fv0 * D_800AA848 * frameDelta));
    temp_fv1 = *(f32 *)((u8 *)sp9C + 0x14);
    *(f32 *)((u8 *)sp9C + 0x1C) = (f32) (*(f32 *)((u8 *)sp9C + 0x1C) + (temp_fv0 * D_800AA84C));
    sp4C = temp_fv1;
    if (temp_fv1 > 1.0f) {
        temp_t3 = (void *)(sp9C + 8);
        temp_fv0_2 = 1.0f / sp4C;
        position = *(Point *)temp_t3;
        var_ft4 = *(f32 *)((u8 *)sp9C + 0x18) + frameDelta;
        temp_fv1_2 = *(f32 *)((u8 *)sp9C + 0x20);
        var_fa1 = temp_fv1_2;
        temp_fs0 = -(var_ft4 * temp_fv0_2);
        stepX = delta.x * temp_fv0_2;
        stepY = delta.y * temp_fv0_2;
        stepZ = delta.z * temp_fv0_2;
        stepAngle = (*(f32 *)((u8 *)sp9C + 0x1C) - temp_fv1_2) * temp_fv0_2;
        do {
            temp_v0_2 = (void *)((*(s8 *)((u8 *)arg0 + 0x2E) * 0x14) + sp98);
            *(Point *)temp_v0_2 = position;
            *(s16 *)((u8 *)temp_v0_2 + 0xC) = 0xC;
            *(s8 *)((u8 *)temp_v0_2 + 0xE) = 0x64;
            *(f32 *)((u8 *)temp_v0_2 + 0x10) = var_fa1;
            if (var_fa1 > 16384.0f) {
                do {
                    *(f32 *)((u8 *)temp_v0_2 + 0x10) = (f32) (*(f32 *)((u8 *)temp_v0_2 + 0x10) - 32768.0f);
                } while (*(f32 *)((u8 *)temp_v0_2 + 0x10) > 16384.0f);
            }
            *(s8 *)((u8 *)arg0 + 0x2E) = (s8) (*(s8 *)((u8 *)arg0 + 0x2E) + 1);
            if (*(u8 *)((u8 *)arg0 + 0x25) == *(s8 *)((u8 *)arg0 + 0x2E)) {
                *(s8 *)((u8 *)arg0 + 0x2E) = 0;
            }
            temp_v1 = *(s8 *)((u8 *)arg0 + 0x2D);
            *(s8 *)((u8 *)arg0 + 0x2C) = (s8) (*(s8 *)((u8 *)arg0 + 0x2C) + 1);
            if (temp_v1 == *(s8 *)((u8 *)arg0 + 0x2E)) {
                *(s8 *)((u8 *)arg0 + 0x2D) = (s8) (temp_v1 + 1);
                if (*(u8 *)((u8 *)arg0 + 0x25) == *(s8 *)((u8 *)arg0 + 0x2D)) {
                    *(s8 *)((u8 *)arg0 + 0x2D) = 0;
                }
                *(s8 *)((u8 *)arg0 + 0x2C) = (s8) (*(s8 *)((u8 *)arg0 + 0x2C) - 1);
            }
            var_fa1 += stepAngle;
            position.x += stepX;
            position.y += stepY;
            var_ft4 += temp_fs0;
            position.z += stepZ;
            *(f32 *)((u8 *)sp9C + 0x14) = (f32) (*(f32 *)((u8 *)sp9C + 0x14) - 1.0f);
        } while (*(f32 *)((u8 *)sp9C + 0x14) > 1.0f);
        *(Point *)temp_t3 = position;
        *(f32 *)((u8 *)sp9C + 0x20) = var_fa1;
        *(f32 *)((u8 *)sp9C + 0x18) = var_ft4;
    }
    return 1;
}
#endif /* CONKER_DEFERRED_CANDIDATE func_151BC794 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_1E9A30/func_151BC794.s")
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
void doubleBufferAcquire(void *, s16, s32, void **, u8 *);
s32 cameraGetPosition(s32);
s32 effectGfxSetTexture(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
Gfx *effectGfxSetEnvColor(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *effectGfxSetCombine(Gfx *, u8, u8 *);
Gfx *effectGfxSetGeometryMode(Gfx *, s32, s32);
Gfx *effectGfxSetOtherMode(Gfx *, s32, s32, u8 *);
extern u8 D_80090CD4[];
extern s32 renderModePresets[][2];
extern s32 textureLutMode;

Gfx *func_151BCA90(Game1E9A30TrailNode *node, Gfx *arg1, s16 cameraIndex) {
    Vtx_t *vtx;
    Game1E9A30Trail *records;
    Vec3f *camera;
    u8 flag;
    Vec3f next;
    Vec3f cur;
    Vec3f toCamera;
    Vec3f delta;
    Vec3f normal;
    s32 index;
    s32 previous;
    f32 lengthSquared;
    f32 scale;
    f32 nextTexture;
    f32 curTexture;
    s32 curAlpha;
    s32 nextAlpha;

    if (node->count >= 2) {
        doubleBufferAcquire(node->doubleBuffer, cameraIndex, (node->capacity * 2 + 10) * sizeof(Vtx_t), (void **)&vtx, NULL);
        if (vtx != NULL) {
            records = node->records;
            camera = (Vec3f *)cameraGetPosition(cameraIndex);
            flag = 1;
            arg1 = (Gfx *)effectGfxSetTexture((s32)arg1, (s32)D_80090CD4, 0, 0, 0, 0, 0x1F, 0, 0, &flag, 3);
            arg1 = effectGfxSetEnvColor(arg1, 0xFF, 0xFF, 0xFF, 0xFF, &flag);
            arg1 = effectGfxSetCombine(arg1, 0x4E, &flag);
            arg1 = effectGfxSetGeometryMode(arg1, 0x200005, 0x1F0600);
            arg1 = effectGfxSetOtherMode(arg1, textureLutMode | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20, renderModePresets[3][0] | renderModePresets[3][1], &flag);
            if (node->flags & 2) {
                index = node->head - 1;
                if (index < 0) {
                    index = node->capacity - 1;
                }
                cur = node->position;
                curAlpha = 0x80;
                curTexture = 0.0f;
            } else {
                previous = node->head - 1;
                if (previous < 0) {
                    previous = node->capacity - 1;
                }
                index = previous - 1;
                if (index < 0) {
                    index = node->capacity - 1;
                }
                cur = records[previous].position;
                curAlpha = records[previous].alpha;
                curTexture = records[previous].texture;
            }
            next = records[index].position;
            nextAlpha = records[index].alpha;
            nextTexture = records[index].texture;
            delta.x = cur.x - next.x;
            delta.y = cur.y - next.y;
            delta.z = cur.z - next.z;
            toCamera.x = cur.x - camera->x;
            toCamera.y = cur.y - camera->y;
            toCamera.z = cur.z - camera->z;
            normal.x = delta.y * toCamera.z - toCamera.y * delta.z;
            normal.y = delta.z * toCamera.x - toCamera.z * delta.x;
            normal.z = delta.x * toCamera.y - toCamera.x * delta.y;
            lengthSquared = normal.x * normal.x + normal.y * normal.y + normal.z * normal.z;
            if (lengthSquared == 0.0f) {
                normal.x = 0.0f;
                normal.y = 0.0f;
                normal.z = 0.0f;
            } else {
                scale = 35.0f / sqrtf(lengthSquared);
                normal.x *= scale;
                normal.y *= scale;
                normal.z *= scale;
            }
            vtx->ob[0] = cur.x + normal.x;
            vtx->ob[1] = cur.y + normal.y;
            vtx->ob[2] = cur.z + normal.z;
            vtx->tc[0] = curTexture;
            vtx->tc[1] = 0;
            vtx->cn[0] = 0xFF;
            vtx->cn[1] = 0xFF;
            vtx->cn[2] = 0xFF;
            vtx->cn[3] = curAlpha;
            vtx->flag = 0;
            vtx++;
            vtx->ob[0] = cur.x - normal.x;
            vtx->ob[1] = cur.y - normal.y;
            vtx->ob[2] = cur.z - normal.z;
            vtx->tc[0] = curTexture;
            vtx->tc[1] = 0x7FF;
            vtx->cn[0] = 0xFF;
            vtx->cn[1] = 0xFF;
            vtx->cn[2] = 0xFF;
            vtx->cn[3] = curAlpha;
            vtx->flag = 0;
            vtx++;
            do {
                delta.x = cur.x - next.x;
                delta.y = cur.y - next.y;
                delta.z = cur.z - next.z;
                toCamera.x = next.x - camera->x;
                toCamera.y = next.y - camera->y;
                toCamera.z = next.z - camera->z;
                normal.x = delta.y * toCamera.z - toCamera.y * delta.z;
                normal.y = delta.z * toCamera.x - toCamera.z * delta.x;
                normal.z = delta.x * toCamera.y - toCamera.x * delta.y;
                lengthSquared = normal.x * normal.x + normal.y * normal.y + normal.z * normal.z;
                if (lengthSquared == 0.0f) {
                    normal.x = 0.0f;
                    normal.y = 0.0f;
                    normal.z = 0.0f;
                } else {
                    scale = 35.0f / sqrtf(lengthSquared);
                    normal.x *= scale;
                    normal.y *= scale;
                    normal.z *= scale;
                }
                vtx->ob[0] = next.x + normal.x;
                vtx->ob[1] = next.y + normal.y;
                vtx->ob[2] = next.z + normal.z;
                vtx->tc[0] = nextTexture;
                vtx->tc[1] = 0;
                vtx->cn[0] = 0xFF;
                vtx->cn[1] = 0xFF;
                vtx->cn[2] = 0xFF;
                vtx->cn[3] = nextAlpha;
                vtx->flag = 0;
                vtx++;
                vtx->ob[0] = next.x - normal.x;
                vtx->ob[1] = next.y - normal.y;
                vtx->ob[2] = next.z - normal.z;
                vtx->tc[0] = nextTexture;
                vtx->tc[1] = 0x7FF;
                vtx->cn[0] = 0xFF;
                vtx->cn[1] = 0xFF;
                vtx->cn[2] = 0xFF;
                vtx->cn[3] = nextAlpha;
                vtx->flag = 0;
                vtx++;
                gSPVertex(arg1++, vtx - 4, 4, 0);
                gSP1Triangle(arg1++, 0, 1, 2, 0);
                gSP1Triangle(arg1++, 1, 3, 2, 0);
                previous = index;
                index--;
                if (index < 0) {
                    index = node->capacity - 1;
                }
                if (previous != node->tail) {
                    cur = next;
                    next = records[index].position;
                    nextAlpha = records[index].alpha;
                    nextTexture = records[index].texture;
                }
            } while (previous != node->tail);
        }
    }
    return arg1;
}
void func_151BD21C(Game1E9A30TrailNode *node, void *message, u8 messageType) {
    Game1E9A30Link *link;
    Game1E9A30Owner *gone;
    Game1E9A30OwnerSwap *swap;
    Game1E9A30Actor *current;

    link = node->owner;
    current = link->actor;
    if (messageType == 0) {
        gone = message;
        if ((current == gone->object) || (gone->id == link->id)) {
            u16 *flags = &node->flags; // FAKE: pointer to the flags word keeps the sh out of jr ra's delay slot

            node->field30 = 0;
            *flags |= 8;
        }
    } else if (messageType == 0x2D) {
        swap = message;
        if (link->actor == swap->first) {
            link->actor = swap->second;
            link->id = swap->secondId;
            return;
        }
        if (link->actor == swap->second) {
            link->actor = swap->first;
            link->id = swap->firstId;
        }
    }
}
s32 func_151BD2BC(Game1E9A30BurstNode *node) {
    Game1E9A30Actor *owner;

    owner = node->data.owner;
    if (owner->alive == 0) {
        return 0;
    }
    if (owner->id != node->data.id) {
        return 0;
    }
    return 1;
}
typedef struct {
    s16 copyValue;
    u8 pad02[2];
    u8 id;
    u8 pad05[3];
    void *object;
    s8 active;
    u8 pad0D[3];
    f32 x1;
    f32 y1;
    f32 z1;
    f32 x2;
    f32 y2;
    f32 z2;
    s8 field28;
    u8 pad29;
    s16 field2A;
    s16 field2C;
    s16 field2E;
    u8 pad30[2];
    s8 field32;
    s8 field33;
    s8 field34;
    u8 pad35[3];
    f32 scale;
    s8 field3C;
    s8 field3D;
    u8 pad3E[2];
} Game1E9A30Spawn;

void *func_10022EC0(void *, const void *, u32);
void *func_15134DAC(void *, s32);
extern f32 D_800AA850;

void func_151BD2F8(Game1E9A30Actor *actor, s32 unused1, s32 unused2) {
    Game1E9A30Spawn spawn;
    Game1E9A30AgedNode *result;

    if (actor != 0) {
        spawn.id = actor->id;
        spawn.object = actor;
        spawn.active = 1;
        spawn.x1 = 31.0f;
        spawn.y1 = -34.0f;
        spawn.z1 = -117.0f;
        spawn.x2 = 35.0f;
        spawn.y2 = -24.0f;
        spawn.z2 = -182.0f;
        spawn.scale = D_800AA850;
        spawn.field28 = 0;
        spawn.field2A = 0x32;
        spawn.field2C = 0x64;
        spawn.field2E = 0x12C;
        spawn.field32 = 4;
        spawn.field33 = 4;
        spawn.field34 = 3;
        spawn.field3C = 5;
        spawn.field3D = -1;
        spawn.copyValue = 0;
        result = func_15134DAC(&spawn.id, 2);
        if (result != 0) {
            func_10022EC0(&result->age, &spawn.copyValue, 2);
        }
        spawn.x1 = -spawn.x1;
        spawn.x2 = -spawn.x2;
        result = func_15134DAC(&spawn.id, 2);
        if (result != 0) {
            func_10022EC0(&result->age, &spawn.copyValue, 2);
        }
    }
}
s32 func_151BD42C(Game1E9A30AgedNode *node) {
    node->age = 0;
    return 1;
}
typedef struct Game1E9A30Particle {
    s32 flags, zero4;
    s16 texture, lifetime;
    s32 zeroC, zero10;
    u8 red, green, blue, alpha0, red1, green1, blue1;
    u8 alpha, maximum, kind;
    s16 duration, period, field22;
    f32 field24, width, height;
    f32 x, y, z;
    f32 originX, originY, originZ;
    f32 vx, vy, vz, rotation;
    s32 mode, unused5C;
    s8 field60, field61, field62, field63, field64, field65;
    u8 pad66[0xA];
} Game1E9A30Particle;


void *func_15130374(void *, u8, s32, u8, s32);
f32 randomUnitFloat(void);
extern f32 D_800AA854, D_800AA858, D_800AA85C;

typedef struct Game1E9A30Emitter {
    u8 pad00;
    u8 field01;
    u8 pad02[0xA];
    u8 field0C;
    u8 pad0D[0xF];
    u8 *owner;
    u8 pad20[0x54];
    f32 scale;
} Game1E9A30Emitter;

void func_151BD43C(Vec3f *from, Vec3f *to, s32 unused1, s32 unused2, f32 elapsed, Game1E9A30Emitter *emitter) {
    Game1E9A30Particle particle;
    f32 scale;
    void *spawned;
    Game1E9A30Owner owner;
    u8 *obj = emitter->owner; // FAKE: second name for arg5->owner, read once

    if ((obj[0x74] & 0xF) != 0xF) {
        particle.kind = 0x29;
        particle.texture = 0xE03;
        particle.flags = 0x200005;
        particle.zero4 = 0;
        particle.zeroC = 0;
        particle.zero10 = 0;
        particle.rotation = (randomUnitFloat() * 251.0f + 44.0f) * D_800AA854;
        particle.duration = 0x14;
        particle.period = 0xC;
        particle.mode = ((randomU32() & 1) ? 0x40 : 0) | (((randomU32() & 1) ? 0x80 : 0) | 7) | 0x8000 | 0x4000 | 0x1000 | 0x800 | 0x400 | 0x200;
        particle.field60 = 3;
        particle.field61 = 3;
        particle.field63 = -1;
        particle.field64 = -1;
        particle.field65 = 7;
        particle.field22 = 0x22;
        particle.red = 0xDD;
        particle.green = 0xD3;
        particle.blue = 0xCD;
        particle.alpha0 = 0xFF;
        particle.red1 = 0x57;
        particle.green1 = 0x55;
        particle.blue1 = 0x5A;
        scale = D_800AA858;
        particle.field24 = D_800AA85C;
        particle.alpha = randomU32() % 156U + 0x64;
        particle.maximum = 0xFF;
        particle.lifetime = randomU32() % 18U + 0x19;
        particle.width = particle.height = randomUnitFloat() * 53.0f + 49.0f;
        particle.vx = (to->x - from->x) * emitter->scale;
        particle.vy = (to->y - from->y) * emitter->scale;
        particle.vz = (to->z - from->z) * emitter->scale;
        particle.x = from->x - *(f32 *)(emitter->owner + 0x14);
        particle.y = from->y - *(f32 *)(emitter->owner + 0x18);
        particle.z = from->z - *(f32 *)(emitter->owner + 0x1C);
        particle.x += particle.vx * elapsed;
        particle.y += particle.vy * elapsed;
        particle.z += particle.vz * elapsed;
        owner.object = emitter->owner;
        owner.id = emitter->owner[0x3B];
        particle.field62 = 0x13;
        particle.originX = *(f32 *)(emitter->owner + 0x14);
        particle.originY = *(f32 *)(emitter->owner + 0x18);
        particle.originZ = *(f32 *)(emitter->owner + 0x1C);
        spawned = func_15130374(&particle, 1, 0x10, emitter->field0C, emitter->field01);
        if (spawned != NULL) {
            func_10022EC0((u8 *)spawned + 0xA8, &scale, 4);
            func_10022EC0((u8 *)spawned + 0xB0, &owner, 8);
        }
    }
}
extern f32 D_800AA860;
extern f32 D_800AA864;

f32 func_151BD750(Game1E9A30AgedNode *node) {
    s16 age;
    f32 result;

    age = node->age;
    result = (((f32) age * 2) * D_800AA860) + D_800AA864;
    node->age = age + frameTicks;
    return result;
}
/* Call context: func_1513170C: unique active project prototype */
s32 func_1513170C(u8 *, s32);

void func_151BD79C(Game1E9A30ParticleNode *node, s32 arg1) {
    Game1E9A30Actor *owner;

    owner = node->owner.actor;
    if ((owner->alive != 0) && (owner->field04 != 0xFF)) {
        node->position.x = owner->position.x;
        node->position.y = owner->position.y;
        node->position.z = owner->position.z;
    }
    func_1513170C((u8 *)node, arg1);
}

void func_151BD7F4(Game1E9A30Actor *actor) {
    Game1E9A30Owner message;

    message.object = actor;
    message.id = actor->id;
    func_151494E0(&message, 0x3B);
}
void *func_1513D2F0(void *, void *, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);
s32 func_151407D0(void *, u32, void *, u8, u8, u8, u8, s8, u8, s32);
extern u8 defaultVertexColors[];
extern Vec3f D_800A5480;



typedef struct Game1E9A30BurstSpark {
    void *owner;
    u8 id;
    u8 index;
    u8 pad06[2];
    f32 field08;
    f32 field0C;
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
    void *object;
    f32 field54;
    s8 field58;
    u8 pad59[3];
} Game1E9A30BurstSpark;

typedef struct Game1E9A30BurstEffect {
    u8 kind;
    u8 mode;
    s16 flags;
    s16 lifetime;
    u8 pad06[2];
    s32 field08;
    s32 field0C;
    u8 color[4];
    f32 field14;
    f32 field18;
    Vec3f field1C;
    Vec3f field28;
    f32 field34;
    f32 field38;
    f32 field3C;
    s32 field40;
    u8 field44;
    u8 field45;
    u8 field46;
    u8 field47;
    s32 field48;
    u8 field4C;
    u8 pad4D[0xB];
} Game1E9A30BurstEffect;

typedef struct Game1E9A30BurstGlowShape {
    f32 field00;
    f32 field04;
    f32 field08;
    f32 field0C;
    f32 field10;
    f32 field14;
    f32 field18;
    f32 field1C;
    f32 field20;
    s32 field24;
    s32 field28;
    s32 field2C;
    s32 field30;
    s32 field34;
    s32 field38;
    s32 field3C;
    s32 field40;
    s32 field44;
    f32 field48;
    s16 field4C;
    s16 field4E;
    s16 field50;
    s16 field52;
    u8 field54;
    u8 field55;
    u8 field56;
    u8 field57;
    u8 field58;
    s8 field59;
    u8 pad5A[2];
} Game1E9A30BurstGlowShape;

typedef struct Game1E9A30BurstGlow {
    s16 field00;
    u8 pad02[2];
    f32 field04;
    void *object;
    u8 index;
    u8 pad0D[3];
    void *owner;
    u8 id;
    u8 pad15[3];
} Game1E9A30BurstGlow;

void func_151BD828(Game1E9A30Actor *actor, u8 arg1, s32 arg2) {
    Game1E9A30BurstNode *object;
    Game1E9A30BurstData burst;
    Game1E9A30BurstData *data;

    burst.owner = actor;
    burst.id = actor->id;
    burst.sparks[0] = 0;
    burst.sparks[1] = 0;
    burst.glows[0] = 0;
    burst.glows[1] = 0;
    object = effectTimedCreate(0x12C, -1, 0x40, -1, 0, 0x33, 0x18, arg1, arg2);
    if (object != NULL) {
        data = &object->data;
        func_10022EC0(data, &burst, sizeof(burst));
        {
            Game1E9A30BurstSpark spark;
            Game1E9A30BurstEffect sparkEffect;

            spark.field58 = 0;
            spark.field54 = (actor->field14C + actor->field150) * 0.5f;
            spark.owner = actor;
            spark.id = actor->id;
            spark.field08 = 15.045272f;
            spark.field10 = 5.8676558f;
            spark.field18 = 12.111444f;
            spark.field0C = 0.396174f;
            spark.field24 = 0.0f;
            spark.field28 = 0.0f;
            spark.field38 = 0.0f;
            sparkEffect.field14 = 0.0f;
            sparkEffect.field18 = 0.0f;
            spark.field3C = 0.0f;
            spark.field48 = 1.0f;
            spark.field40 = 1.0f;
            spark.field4C = 1.0f;
            spark.field44 = 1.0f;
            spark.object = object;
            sparkEffect.kind = 0x5F;
            sparkEffect.mode = 8;
            sparkEffect.flags = 0x2203;
            sparkEffect.lifetime = 0x12C;
            sparkEffect.field08 = 0;
            sparkEffect.field0C = 0;
            sparkEffect.color[0] = 0xFF;
            sparkEffect.color[1] = 0xFF;
            sparkEffect.color[2] = 0xFF;
            sparkEffect.color[3] = 0xFF;
            spark.field14 = 0.1042563f;
            spark.field20 = 0.5197371f;
            spark.field1C = 0.34404588f;
            spark.field2C = 160.0f;
            spark.field30 = 95.0f;
            spark.field34 = 207.5f;
            sparkEffect.field1C = D_800A5480;
            sparkEffect.field28 = D_800A5480;
            sparkEffect.field34 = 1.0f;
            sparkEffect.field38 = 1.0f;
            sparkEffect.field3C = 1.0f;
            sparkEffect.field40 = 0x40EC0000;
            sparkEffect.field44 = 0;
            sparkEffect.field45 = 0xFF;
            sparkEffect.field46 = 0;
            sparkEffect.field47 = 7;
            sparkEffect.field48 = 0;
            for (spark.index = 0; spark.index < 2; spark.index++) {
                data->sparks[spark.index] = func_1513D2F0(&sparkEffect, defaultVertexColors, 0, 0x25, 0, 0x1D,
                    ((randomU32() & 1) ? 2 : 0) + 1, 0, 0, 0x5C, arg1, arg2);
                if (data->sparks[spark.index] != 0) {
                    func_10022EC0((u8 *)data->sparks[spark.index] + 0x110, &spark, sizeof(spark));
                }
            }
        }
        {
            Game1E9A30BurstGlowShape shape;
            Game1E9A30BurstEffect glowEffect;
            Game1E9A30BurstGlow glow;

            glow.field00 = 0;
            glow.field04 = 1.0f;
            glow.owner = actor;
            glow.object = object;
            glow.id = actor->id;
            shape.field00 = 50.3f;
            shape.field04 = 50.3f;
            shape.field08 = 30.9f;
            shape.field0C = 30.9f;
            shape.field10 = 0.1f;
            shape.field14 = 0.1f;
            shape.field1C = 0.7f;
            shape.field20 = 0.000001f;
            shape.field24 = -1;
            shape.field34 = -1;
            shape.field28 = -1;
            shape.field38 = -1;
            shape.field2C = -1;
            shape.field3C = -1;
            shape.field30 = -1;
            shape.field40 = -1;
            shape.field18 = 1.0f;
            shape.field44 = 0;
            shape.field48 = 1.0f;
            shape.field4C = 0;
            shape.field4E = 0;
            shape.field50 = 0;
            shape.field52 = 0;
            shape.field54 = 0;
            shape.field55 = 0;
            shape.field56 = 0;
            shape.field57 = 0;
            shape.field58 = 0xF;
            shape.field59 = -1;
            glowEffect.kind = 0x60;
            glowEffect.mode = 3;
            glowEffect.flags = 0x2203;
            glowEffect.lifetime = 0x12C;
            glowEffect.field08 = 0;
            glowEffect.field0C = 0;
            glowEffect.color[0] = 0xFF;
            glowEffect.color[1] = 0xFF;
            glowEffect.color[2] = 0xFF;
            glowEffect.color[3] = 0xFF;
            glowEffect.field14 = 100.0f;
            glowEffect.field18 = 100.0f;
            glowEffect.field1C = D_800A5480;
            glowEffect.field28 = D_800A5480;
            glowEffect.field34 = 1.0f;
            glowEffect.field38 = 1.0f;
            glowEffect.field3C = 1.0f;
            glowEffect.field40 = 0xCD2002;
            glowEffect.field44 = 0xFF;
            glowEffect.field45 = 0xFF;
            glowEffect.field46 = 0;
            glowEffect.field47 = 7;
            glowEffect.field48 = 0;
            glowEffect.field4C = 0xFF;
            for (glow.index = 0; glow.index < 2; glow.index++) {
                data->glows[glow.index] = (void *)func_151407D0(&shape, 0x78, &glowEffect, 0, 0x2A, 0, 0, -1, arg1, arg2);
                if (data->glows[glow.index] != 0) {
                    func_10022EC0((u8 *)data->glows[glow.index] + 0x170, &glow, sizeof(glow));
                }
            }
        }
    }
}
void matrixTransformOffsets(s32 *, s32 *, s32, s32);
extern Vec3i D_800AA778, D_800AA784, D_800AA790, D_800AA79C;
extern u16 **playerPadTable;
extern u8 actors[];

typedef struct { u8 pad0[0x48]; f32 width, height; u8 pad50[8]; u8 flags; } Game1E9A30TrailEffect;
typedef struct { u8 pad0[4]; f32 scale; } Game1E9A30SparkEffect;

#if 0 /* CONKER_DEFERRED_CANDIDATE func_151BDD8C CURRENT (1840) */
void func_151BDD8C(void *arg0) {
    s32 i;
    u8 *owner;
    Vec3i starts[2];
    Vec3i ends[2];
    s32 player;
    Vec3i *inputs[4];
    Vec3i *outputs[4];
    u8 *payload;
    u8 *entry;
    u8 *hiddenEntry;
    u8 *scaleEntry;
    u8 *object;
    u8 *secondObject;
    Game1E9A30TrailEffect *hiddenEffect;
    Game1E9A30TrailEffect *trailEffect;
    Game1E9A30SparkEffect *sparkEffect;

    owner = *(u8 **)((u8 *)arg0 + 0x28);
    payload = (u8 *)arg0 + 0x28;
    if ((*(s32 *)owner == 0) || (payload[4] != owner[0x3B])) {
        *(s16 *)((u8 *)arg0 + 0xE) = -1;
        return;
    }
    if ((*(s32 *)(owner + 0x1D4) != 0) && ((owner[0x74] & 0xF) != 0xF)) {
        inputs[0] = &D_800AA778;
        inputs[1] = &D_800AA784;
        inputs[2] = &D_800AA790;
        inputs[3] = &D_800AA79C;
        outputs[0] = &starts[0];
        outputs[1] = &starts[1];
        outputs[2] = &ends[0];
        outputs[3] = &ends[1];
        matrixTransformOffsets((s32 *)inputs, (s32 *)outputs, *(s32 *)(owner + 0x1D4) + 0x40, 4);
        i = 0;
        do {
            entry = payload + i * 4;
            object = *(u8 **)(entry + 8);
            if (object != NULL) {
                object[0x168] |= 1;
                *(Vec3i *)(object + 0x34) = starts[i];
                *(Vec3i *)(object + 0x40) = ends[i];
            }
            object = *(u8 **)(entry + 0x10);
            if (object != NULL) {
                *(s32 *)(object + 0x58) |= 2;
                *(s32 *)(object + 0x58) &= ~4;
                *(Vec3i *)(object + 0x34) = starts[i];
                *(Vec3i *)(object + 0x40) = ends[i];
            }
            i = (i + 1) & 0xFF;
        } while (i < 2);
    } else {
        i = 0;
        do {
            hiddenEntry = payload + i * 4;
            object = *(u8 **)(hiddenEntry + 8);
            if (object != NULL) {
                hiddenEffect = (Game1E9A30TrailEffect *)(object + 0x110);
                hiddenEffect->flags &= ~1;
            }
            object = *(u8 **)(hiddenEntry + 0x10);
            if (object != NULL) {
                *(s32 *)(object + 0x58) &= ~2;
            }
            i = (i + 1) & 0xFF;
        } while (i < 2);
    }
    player = (s32)(owner - actors) / 812;
    if (player < 4) {
        i = 0;
        do {
            scaleEntry = payload + i * 4;
            object = *(u8 **)(scaleEntry + 8);
            if (object != NULL) {
                trailEffect = (Game1E9A30TrailEffect *)(object + 0x110);
                if (*playerPadTable[(u8)player] & 0x8000) {
                    trailEffect->width = 6.0f;
                    trailEffect->height = 21.0f;
                } else {
                    trailEffect->width = 3.0f;
                    trailEffect->height = 8.0f;
                }
            }
            secondObject = *(u8 **)(scaleEntry + 0x10);
            if (secondObject != NULL) {
                sparkEffect = (Game1E9A30SparkEffect *)(secondObject + 0x170);
                if (*playerPadTable[(u8)player] & 0x8000) {
                    sparkEffect->scale = 1.5f;
                } else {
                    sparkEffect->scale = 1.0f;
                }
            }
            i = (i + 1) & 0xFF;
        } while (i < 2);
    }
}
#endif /* CONKER_DEFERRED_CANDIDATE func_151BDD8C */
#pragma GLOBAL_ASM("asm/nonmatchings/game_1E9A30/func_151BDD8C.s")
void effectOwnerLinkMessage(void *, u8, s32 *, u8 *, u8 *);

void func_151BE0AC(Game1E9A30BurstNode *node, Game1E9A30Owner *message, u8 messageType) {
    Game1E9A30BurstData *data;

    data = &node->data;
    if (messageType == 0x3B) {
        if (message->object == data->owner) {
            goto hit;
        }
        if (message->id == data->id) {
        hit:
            effectNodeDestroy(node);
        }
    } else {
        effectOwnerLinkMessage(message, messageType, (s32 *)&data->owner, &data->id, (u8 *)node);
    }
}

void func_151BE138(Game1E9A30BurstNode *node) {
    Game1E9A30BurstData *data;

    data = &node->data;
    if (data->sparks[0] != NULL) {
        effectNodeDestroy(data->sparks[0]);
    }
    if (data->sparks[1] != NULL) {
        effectNodeDestroy(data->sparks[1]);
    }
    if (data->glows[0] != NULL) {
        effectNodeDestroy(data->glows[0]);
    }
    if (data->glows[1] != NULL) {
        effectNodeDestroy(data->glows[1]);
    }
}

void func_151BE1B8(Game1E9A30BurstNode *node) {
    func_151BE138(node);
    func_1514933C(node);
}
void func_151BE1E4(Game1E9A30BurstNode *node) {
    func_151BE138(node);
    func_15149368(node);
}
