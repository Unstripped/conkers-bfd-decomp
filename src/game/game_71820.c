#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_71820.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_core_state_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_15044660
 * - func_15044B78
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

extern s32 D_800CBD9C;

typedef struct Game71820Node {
    struct Game71820Node *next;
    s16 lifetime;
    s16 x;
    s16 y;
    s16 z;
    u8 updateIndex;
    u8 triggerIndex;
    u8 delay;
    u8 padF;
} Game71820Node;

extern Game71820Node *D_800CBE00;
extern s32 frameTicks;
extern s32 (*D_80085E80[])(Game71820Node *);
extern void (*D_80085E8C[])(void);
void *func_10003C40(s32, s32, s32, s32);
void func_100043B4(void *, s32);
f32 fabsf(f32);
#pragma intrinsic(fabsf)

typedef struct Game71820Bounds {
    u8 pad0[0x114];
    s16 vertical_offset;
    s16 horizontal_extent;
    s16 depth_extent;
} Game71820Bounds;

typedef struct Game71820Global {
    u8 pad0[0x14];
    f32 x;
    f32 y;
    f32 z;
    u8 pad20[0xD8];
    u32 flagsF8;
    u8 padFC[0x179];
    u8 status275;
    u8 pad276[0xA6];
    Game71820Bounds *bounds;
} Game71820Global;

typedef struct Game71820Volume {
    u8 pad0[6];
    s16 x;
    s16 y;
    s16 z;
    u8 padC[4];
    s16 depth;
    s16 width;
    s16 height;
    u8 type;
    u8 pad17;
    s16 *positionSource;
    s16 *sizeSource;
} Game71820Volume;

extern u8 actors[];

void func_15044370(void) {
    D_800CBD9C = 0;
}
extern u8 D_80089120;
extern u8 D_80089123;
extern u8 D_800CBDD3;
extern f32 D_800CBDF4;
extern f32 D_800CBDF8;
extern u8 D_800DBE62;
void func_1510F800(s32);
void func_15044660(Game71820Global *, f32, f32, f32);
s32 func_150AB1F0(f32, f32, f32, Game71820Global *, s32);
void func_150AC3E4(f32, f32, f32, Game71820Global *, s32);

s32 func_15044380(f32 x, f32 y, f32 z, Game71820Global *actor, s32 arg4, s32 arg5) {
    s32 index;
    s32 total;
    s32 saved_mode;
    u8 *active;

    D_800CBDF4 = -32768.0f;
    D_800CBDF8 = -32768.0f;
    total = 0;
    actor->status275 = 0;
    func_15044660(actor, x, y, z);
    saved_mode = D_800CBDD3;
    for (active = &D_80089123, index = 3; index >= 0; index--, active--) {
        if (*active == 1 && (index != 3 || !(actor->flagsF8 & 0x200))) {
            func_1510F800(index);
            if (D_800DBE62 == 0) continue;
            total += func_150AB1F0(x, y, z, actor, arg4);
        }
    }
    active = &D_80089120;
    index = 0;
    if (arg5 != 0) {
        do {
            if (*active == 1) {
                func_1510F800(index);
                if (D_800DBE62 != 0) {
                    func_150AC3E4(x, y, z, actor, 0);
                }
            }
            index++;
            active++;
        } while (index != 3);
    }
    func_1510F800(0);
    D_800CBDD3 = saved_mode;
    return total;
}

void func_1504452C(s32 *sources, void *output, f32 sine, f32 cosine, f32 originX, f32 originY, f32 originZ, s32 offset) {
    s16 *vertex;
    f32 x;
    f32 z;
    f32 y;
    s32 i;

    for (i = 0; i < 3; i++) {
        vertex = (s16 *)(sources[i] + offset);
        x = (f32)vertex[0] - originX;
        y = (f32)vertex[1] - originY;
        z = (f32)vertex[2] - originZ;
        ((f32 (*)[3])output)[i][1] = y;
        ((f32 (*)[3])output)[i][0] = x * cosine + z * sine;
        ((f32 (*)[3])output)[i][2] = z * cosine - x * sine;
    }
}
void func_15044658(void) {

}
void func_1507C3E0(void *, s16 *, s16 *, s16 *);
extern s8 playerActorCount;
extern f32 D_800CBDD8;
extern f32 D_800CBDDC;

#if 0 /* CONKER_DEFERRED_CANDIDATE func_15044660 CURRENT (1370) */
void func_15044660(Game71820Global *arg0, f32 arg1, f32 arg2, f32 arg3) {
    struct {
        volatile s32 prior_index;
        u8 pad4[6];
        s16 depth;
        s16 width;
        s16 height;
    } work;
    s32 index;
    s32 kind;

    func_1507C3E0(arg0, &work.height, &work.width, &work.depth);
    kind = *(s32 *)arg0;
    if (kind == 0x2D || kind == 0x2E || kind == 0x2C) {
        index = work.prior_index;
        D_800CBDDC = 0.0f;
        D_800CBDD8 = (f32)work.height;
    } else {
        index = ((u8 *)arg0 - actors) / 0x32C;
        work.height = (s16)(s32)((f32)work.height + fabsf(arg2 - arg0->y));
    }
    if (arg0->pad0[5] == 5) {
        D_800CBDDC = 0.0f;
        D_800CBDD8 = (f32)work.height;
        return;
    }
    if (arg0->pad20[0x8D] != 0) {
        D_800CBDD8 = (f32)work.height;
        D_800CBDDC = (f32)(work.height >> 1);
        return;
    }
    kind = arg0->pad0[4];
    if (kind == 0x53) {
        D_800CBDD8 = (f32)work.height;
        D_800CBDDC = (f32)(work.height >> 1);
        return;
    }
    if (kind == 0x28) {
        D_800CBDD8 = (f32)(work.height - 20);
        D_800CBDDC = 20.0f + D_800CBDD8 * 0.5f;
        return;
    }
    if (index >= 0 && index < playerActorCount && *(f32 *)((u8 *)arg0 + 0x28) != 0.0f) {
        D_800CBDD8 = (f32)work.height;
        D_800CBDDC = (f32)(work.height >> 1);
        return;
    }
    if (kind == 0x25) {
        kind = work.height / 2;
        D_800CBDD8 = (f32)(work.height - kind);
        D_800CBDDC = (f32)kind + D_800CBDD8 * 0.5f;
        return;
    }
    D_800CBDD8 = (f32)work.height;
    D_800CBDDC = (f32)(work.height >> 1);
}
#endif /* CONKER_DEFERRED_CANDIDATE func_15044660 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_71820/func_15044660.s")

void *func_15044964(s32, s32, s32, void *, s32, s32, s32, s32);

void *func_150448D0(s32 lifetime, void *delay, s32 triggerIndex, s32 depth, s32 width, s32 height, s32 type, s32 positionSource, s32 sizeSource) {
    Game71820Volume *volume;

    volume = func_15044964(0x20, 1, lifetime, delay, triggerIndex, 0, 0, 0);
    if (volume == 0) {
        return 0;
    }
    volume->depth = (s16)depth;
    volume->width = (s16)width;
    volume->height = (s16)height;
    volume->type = (s8)type;
    volume->positionSource = (s16 *)positionSource;
    volume->sizeSource = (s16 *)sizeSource;
    return volume;
}
void *func_15044964(s32 size, s32 updateIndex, s32 lifetime, void *delay, s32 triggerIndex, s32 x, s32 y, s32 z) {
    Game71820Node *node;
    Game71820Node *head;
    Game71820Node *current;
    Game71820Node *next;

    node = func_10003C40(size, 1, 0, 0);
    if (node == 0) {
        return 0;
    }
    node->next = 0;
    node->lifetime = lifetime;
    node->updateIndex = updateIndex;
    node->triggerIndex = triggerIndex;
    node->delay = (s32)delay;
    node->x = x;
    node->y = y;
    node->z = z;
    head = D_800CBE00;
    if (head == 0) {
        D_800CBE00 = node;
    } else {
        current = head;
        next = current->next;
        while (next != 0) {
            current = next;
            next = next->next;
        }
        current->next = node;
    }
    return node;
}
void func_15044A28(void) {
    Game71820Node *current;
    Game71820Node *previous;
    Game71820Node *next;
    s32 timer;
    s32 work;
    s32 delay;

    current = D_800CBE00;
    previous = 0;
    while (current != 0) {
        delay = current->delay;
        work = current->updateIndex;
        next = current->next;
        if (delay == 0) {
            if (D_80085E80[work](current) != 0) {
                D_80085E8C[current->triggerIndex]();
            }
        } else {
            work = delay - frameTicks;
            if (work < 0) {
                work = 0;
            }
            current->delay = work;
        }
        timer = current->lifetime;
        if (timer != -1) {
            timer -= frameTicks;
            if (timer <= 0) {
                if (previous == 0) {
                    D_800CBE00 = current->next;
                } else {
                    previous->next = current->next;
                }
                func_100043B4(current, 2);
            } else {
                current->lifetime = timer;
                previous = current;
            }
        } else {
            previous = current;
        }
        current = next;
    }
}
#if 0 /* CONKER_DEFERRED_CANDIDATE func_15044B78 CURRENT (4435) */
s32 func_15044B78(Game71820Volume *arg0) {
    Game71820Global *global;
    f32 delta_x;
    f32 adjusted_y;
    f32 delta_z;
    f32 angle_sin;
    f32 angle_cos;
    f32 rotated_x;
    f32 rotated_z;
    s32 vertical_offset;
    s32 horizontal_extent;
    s32 depth_extent;
    s32 result;

    global = (Game71820Global *)actors;
    horizontal_extent = global->bounds->horizontal_extent;
    vertical_offset = global->bounds->vertical_offset >> 1;
    depth_extent = global->bounds->depth_extent;
    delta_x = global->x - arg0->x;
    adjusted_y = (global->y - arg0->y) + vertical_offset;
    delta_z = global->z - arg0->z;
    angle_sin = func_15048A40(arg0->type);
    angle_cos = func_150489B0(arg0->type, arg0);
    rotated_z = (delta_z * angle_cos) + (delta_x * angle_sin);
    rotated_x = (delta_x * angle_cos) - (delta_z * angle_sin);
    result = 0;
    if ((fabsf(adjusted_y) < (f32)(arg0->height + vertical_offset)) &&
        (fabsf(rotated_x) < (f32)(arg0->width + horizontal_extent)) &&
        (fabsf(rotated_z) < (f32)(arg0->depth + depth_extent))) {
        result = 1;
    }
    return result;
}
#endif /* CONKER_DEFERRED_CANDIDATE func_15044B78 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_71820/func_15044B78.s")

void func_15044CE4(Game71820Volume *volume) {
    s32 extent;

    volume->x = volume->positionSource[0];
    volume->y = volume->positionSource[1];
    volume->z = volume->positionSource[2];
    extent = *volume->sizeSource / 32;
    volume->depth = extent;
    volume->width = extent;
    volume->height = extent;
    func_15044B78(volume);
}
void func_1505D1C4(f32, f32, f32, s32, s32, u16, s32, s32);

s32 func_15044D40(Game71820Volume *volume) {
    s32 sp1C;

    sp1C = 0;
    func_1505D1C4((f32)volume->x, (f32)volume->y,
                  (f32)volume->z, volume->depth,
                  0xFF, 0, 0, sp1C);
    return 0;
}
s32 func_1505D024(void *arg0, s32 arg1, u16 arg2, s32 arg3);

void func_15044DA0(void) {
    if ((actors[0x104] == 0) && (actors[0x125] == 0)) {
        func_1505D024(actors, 5, *(u16 *)(actors + 0x7A), -1);
    }
}
/* Call context: func_1505D024: unique active project prototype */
extern u8 D_800C35EA;

void func_15044DE8(void) {
    if ((actors[0x104] == 0) && (actors[0x125] == 0) && (D_800C35EA != 1)) {
        func_1505D024(actors, 4, *(u16 *)(actors + 0x7A), -1);
    }
}
void func_15044E40(void) {
    if ((actors[0x104] == 0) && (actors[0x125] == 0)) {
        func_1505D024(actors, 0x40, *(u16 *)(actors + 0x7A), -1);
    }
}
void func_15044E88(void) {
    if ((actors[0x104] == 0) && (actors[0x125] == 0)) {
        func_1505D024(actors, 1, *(u16 *)(actors + 0x7A), -1);
    }
}

typedef struct Game71820Candidate {
    s32 height;
    s32 *sources;
    s32 index;
    s32 padC;
} Game71820Candidate;

s32 func_150A3A70(s32, s32);
void func_1510F800(s32);
extern f32 D_80098D40;
extern f32 D_80098D44;
extern f32 D_80098D48;
extern f32 D_80098D4C;
extern Game71820Candidate groundHits[];
extern u8 *collisionTriangles;
extern s32 **triangleAttributes;
extern f32 D_800DBE68;
extern f32 D_800DBE6C;
extern f32 D_800DBE70;
extern f32 D_800DBE74;
s32 func_150A4FA0(s32, s32);

s32 func_15044ED0(Vec3f *position, f32 limitY, Game71820Hit *hit) {
    s32 count;
    s32 best;
    s32 scan_index;
    f32 height;

    if (limitY < position->y) {
        hit->flags &= ~2;
        return 0;
    }
    hit->height = D_80098D40;
    best = -1;
    func_1510F800(0);
    count = func_150A3A70((s32)position->x, (s32)position->z);
    scan_index = 0;
    if (count > 0) {
        Game71820Candidate *scan = groundHits;

        do {
            height = (f32)scan->height * 0.00390625f;
            if ((position->y <= height) && (height < hit->height)) {
                best = scan_index;
                hit->height = height;
            }
            scan_index++;
            scan++;
        } while (scan_index < count);
    }
    if (best != -1) {
        Game71820Candidate *candidate;
        u32 index;
        s32 *source;
        u32 copy_index;
        u8 *output;
        s32 offset;

        candidate = &groundHits[best];
        source = candidate->sources;
        copy_index = 0;
        output = (u8 *)hit;
        index = candidate->index;
        offset = index * 0x10;
        for (; copy_index != 3; copy_index++, output += 6) {
            s16 *point = (s16 *)(source[copy_index] + offset);
            *(s16 *)(output + 4) = point[0];
            *(s16 *)(output + 6) = point[1];
            *(s16 *)(output + 8) = point[2];
        }
        {
            s32 diff = ((u8 *)candidate->sources - collisionTriangles) / 12;
            hit->object = (s32)triangleAttributes[diff];
        }
        hit->flags |= 5;
        hit->active = 1;
        hit->field20 = 0;
        if (hit->height <= limitY) {
            hit->flags |= 2;
            return 1;
        }
        return 0;
    }
    hit->flags &= ~2;
    return 0;
}
s32 func_150450CC(Vec3f *position, f32 limitY, Game71820Hit *hit) {
    s32 count;
    s32 best;
    s32 scan_index;
    f32 height;

    if (position->y < limitY) {
        hit->flags &= ~2;
        return 0;
    }
    hit->height = D_80098D44;
    best = -1;
    func_1510F800(0);
    D_800DBE68 = position->x;
    D_800DBE6C = position->y;
    D_800DBE70 = position->z;
    D_800DBE74 = limitY;
    count = func_150A3A70((s32)position->x, (s32)position->z);
    scan_index = 0;
    if (count > 0) {
        Game71820Candidate *scan = groundHits;

        do {
            height = (f32)scan->height * 0.00390625f;
            if ((height <= position->y) && (hit->height < height)) {
                best = scan_index;
                hit->height = height;
            }
            scan_index++;
            scan++;
        } while (scan_index < count);
    }
    if (best != -1) {
        Game71820Candidate *candidate;
        u32 index;
        s32 *source;
        u32 copy_index;
        u8 *output;
        s32 offset;
        s32 **objects;

        candidate = &groundHits[best];
        source = candidate->sources;
        copy_index = 0;
        output = (u8 *)hit;
        index = candidate->index;
        offset = index * 0x10;
        for (; copy_index != 3; copy_index++, output += 6) {
            s16 *point = (s16 *)(source[copy_index] + offset);
            *(s16 *)(output + 4) = point[0];
            *(s16 *)(output + 6) = point[1];
            *(s16 *)(output + 8) = point[2];
        }
        objects = triangleAttributes;
        if (objects) {
            s32 diff = (u8 *)candidate->sources - collisionTriangles;
            hit->object = (s32)objects[diff / 12];
        } else {
            hit->object = 0;
        }
        hit->flags |= 7;
        hit->active = 1;
        hit->field20 = 0;
        if (limitY <= hit->height) {
            hit->flags |= 2;
            return 1;
        }
        return 0;
    }
    hit->flags &= ~2;
    return 0;
}
s32 func_15044ED0(Vec3f *, f32, Game71820Hit *); /* extern */
s32 func_150470B0(Vec3f *, f32, Game71820Hit *);

s32 func_1504530C(Vec3f *position, f32 limitY, Game71820Hit *hit) {
    /* func_150470B0 returns only 0, 1, or 2. */
    switch (func_150470B0(position, limitY, hit)) {
    case 0:
        return func_15044ED0(position, limitY, hit);
    case 1:
        return 0;
    case 2:
        return 1;
    }
}
s32 func_15045384(Vec3f *position, f32 limitY, Game71820Hit *hit) {
    s32 count;
    s32 best;
    s32 scan_index;
    f32 height;

    if (limitY < position->y) {
        hit->flags &= ~2;
        return 0;
    }
    hit->height = D_80098D48;
    best = -1;
    func_1510F800(3);
    count = func_150A4FA0((s32)position->x, (s32)position->z);
    scan_index = 0;
    if (count > 0) {
        Game71820Candidate *scan = groundHits;

        do {
            height = (f32)scan->height * 0.00390625f;
            if ((position->y <= height) && (height < hit->height)) {
                best = scan_index;
                hit->height = height;
            }
            scan_index++;
            scan++;
        } while (scan_index < count);
    }
    if (best != -1) {
        Game71820Candidate *candidate;
        s32 *source;
        u32 copy_index;
        u8 *output;
        s32 offset;
        s32 flags;
        s32 updated_flags;
        s32 active;

        candidate = &groundHits[best];
        source = candidate->sources;
        offset = candidate->index;
        copy_index = 0;
        output = (u8 *)hit;
        for (; copy_index != 3; copy_index++, output += 6) {
            s16 *point = (s16 *)(source[copy_index] + offset);
            *(s16 *)(output + 4) = point[0];
            *(s16 *)(output + 6) = point[1];
            *(s16 *)(output + 8) = point[2];
        }
        hit->object = 0;
        hit->flags |= 6;
        hit->active = 4;
        hit->field20 = 0;
        if (hit->height <= limitY) {
            hit->flags |= 2;
            return 1;
        }
        return 0;
    }
    hit->flags &= ~2;
    return 0;
}
s32 func_1504554C(Vec3f *position, f32 limitY, Game71820Hit *hit) {
    s32 count;
    s32 best;
    s32 scan_index;
    f32 height;

    if (position->y < limitY) {
        hit->flags &= ~2;
        return 0;
    }
    hit->height = D_80098D4C;
    best = -1;
    func_1510F800(3);
    count = func_150A4FA0((s32)position->x, (s32)position->z);
    scan_index = 0;
    if (count > 0) {
        Game71820Candidate *scan = groundHits;

        do {
            height = (f32)scan->height * 0.00390625f;
            if ((height <= position->y) && (hit->height < height)) {
                best = scan_index;
                hit->height = height;
            }
            scan_index++;
            scan++;
        } while (scan_index < count);
    }
    if (best != -1) {
        Game71820Candidate *candidate;
        s32 *source;
        u32 copy_index;
        u8 *output;
        s32 offset;
        s32 flags;
        s32 updated_flags;
        s32 active;

        candidate = &groundHits[best];
        source = candidate->sources;
        offset = candidate->index;
        copy_index = 0;
        output = (u8 *)hit;
        for (; copy_index != 3; copy_index++, output += 6) {
            s16 *point = (s16 *)(source[copy_index] + offset);
            *(s16 *)(output + 4) = point[0];
            *(s16 *)(output + 6) = point[1];
            *(s16 *)(output + 8) = point[2];
        }
        hit->object = 0;
        hit->flags |= 6;
        hit->active = 4;
        hit->field20 = 0;
        if (limitY <= hit->height) {
            hit->flags |= 2;
            return 1;
        }
        return 0;
    }
    hit->flags &= ~2;
    return 0;
}
s32 func_150A6500(s16, s16, s32, u16);
void func_1510F800(s32);

void func_15045714(Vec3f *position, u16 arg1, s32 *arg2, s32 arg3) {
    func_1510F800(2);
    *arg2 = func_150A6500((s16)(s32)position->x, (s16)(s32)position->z, arg3, arg1);
}
s32 func_15045F8C(Vec3f *, f32, void *, Game71820Hit *); /* extern */

s32 func_15045780(Vec3f *position, u16 arg1, f32 limitY, Game71820Hit *hit) {
    s32 sp1C;
    s32 sp18;

    if (position->y < limitY) {
        hit->flags &= ~2;
        return 0;
    }
    func_15045714(position, arg1, &sp1C, (s32) &sp18);
    return func_15045F8C(position, limitY, &sp18, hit);
}
s32 func_15045780(Vec3f *, u16, f32, Game71820Hit *); /* extern */
s32 func_15047004(Vec3f *, f32, Game71820Hit *);

s32 func_15045800(Vec3f *position, u16 arg1, f32 limitY, Game71820Hit *hit) {
    /* func_15047004 returns only 0, 1, or 2. */
    switch (func_15047004(position, limitY, hit)) {
    case 0:
        return func_15045780(position, arg1, limitY, hit);
    case 1:
        return 0;
    case 2:
        return 1;
    }
}
typedef struct Game71820Surface {
    u8 pad0[0x40];
    s32 default_material;
    s32 *materials;
    u8 pad48[0x10];
    u16 first_triangle;
    u8 pad5A[0x15];
    u8 flags;
    u8 pad70[0x30];
} Game71820Surface;

s32 func_150A43E0(s32, s32, s32, void *);
void func_150A44F0(s32, void *, s32);
extern f32 D_80098D58;
extern u8 D_800D3830[];
extern s32 placedObjects;

extern f32 D_80098D50;
extern u8 D_800D37E0[];

u8 func_15045880(Vec3f *position, f32 limitY, s32 *set, Game71820Hit *hit) {
    s32 count;
    s32 best;
    s32 scan_index;
    f32 height;

    hit->height = D_80098D50;
    best = -1;
    func_150A44F0(*set, D_800D37E0, 0);
    count = func_150A43E0((s32)position->x, (s32)position->z, *set, D_800D37E0);
    scan_index = 0;
    if (count > 0) {
        Game71820Candidate *scan = groundHits;
        do {
            height = (f32)scan->height * 0.00390625f;
            if ((position->y <= height) && (height < hit->height)) {
                best = scan_index;
                hit->height = height;
            }
            scan_index++;
            scan++;
        } while (scan_index < count);
    }
    if (best != -1) {
        Game71820Candidate *candidate;
        s32 *source;
        s32 copy_index;
        s32 *copy_source;
        u8 *output;
        s32 offset;
        s32 *materials;
        u32 surface_index;

        candidate = &groundHits[best];
        source = candidate->sources;
        offset = candidate->index;
        copy_index = 0;
        output = (u8 *)hit;
        copy_source = source;
        for (; copy_index != 3; copy_index++, copy_source++, output += 6) {
            s16 *point = (s16 *)(*copy_source + offset);
            *(s16 *)(output + 4) = point[0];
            *(s16 *)(output + 6) = point[1];
            *(s16 *)(output + 8) = point[2];
        }
        surface_index = candidate->padC;
        hit->field20 = surface_index * 0xA0 + placedObjects;
        materials = ((Game71820Surface *)hit->field20)->materials;
        if (materials != 0) {
            s32 triangle_index = ((u8 *)source - collisionTriangles) / 12 - ((Game71820Surface *)hit->field20)->first_triangle;
            hit->object = materials[triangle_index];
        } else {
            hit->object = ((Game71820Surface *)hit->field20)->default_material;
        }
        hit->flags |= 6;
        {
            u32 index = candidate->padC;

            if ((((Game71820Surface *)(placedObjects + index * 0xA0))->flags & 0x80) == 0x80) {
                hit->flags |= 1;
            }
        }
        hit->active = 2;
        if (hit->height <= limitY) {
            hit->flags |= 2;
            return 1;
        }
        return 0;
    }
    hit->flags &= ~2;
    return 0;
}
extern f32 D_80098D54;

u8 func_15045AE4(Vec3f *position, f32 limitY, s32 *set, Game71820Hit *hit) {
    s32 count;
    s32 best;
    s32 scan_index;
    f32 height;

    hit->height = D_80098D54;
    best = -1;
    func_150A44F0(*set, D_800D37E0, 0);
    count = func_150A43E0((s32)position->x, (s32)position->z, *set, D_800D37E0);
    scan_index = 0;
    if (count > 0) {
        Game71820Candidate *scan = groundHits;
        do {
            height = (f32)scan->height * 0.00390625f;
            if ((height <= position->y) && (hit->height < height)) {
                best = scan_index;
                hit->height = height;
            }
            scan_index++;
            scan++;
        } while (scan_index < count);
    }
    if (best != -1) {
        Game71820Candidate *candidate;
        s32 *source;
        s32 copy_index;
        s32 *copy_source;
        u8 *output;
        s32 offset;
        s32 *materials;
        u32 surface_index;

        candidate = &groundHits[best];
        source = candidate->sources;
        offset = candidate->index;
        copy_index = 0;
        output = (u8 *)hit;
        copy_source = source;
        for (; copy_index != 3; copy_index++, copy_source++, output += 6) {
            s16 *point = (s16 *)(*copy_source + offset);
            *(s16 *)(output + 4) = point[0];
            *(s16 *)(output + 6) = point[1];
            *(s16 *)(output + 8) = point[2];
        }
        surface_index = candidate->padC;
        hit->field20 = surface_index * 0xA0 + placedObjects;
        materials = ((Game71820Surface *)hit->field20)->materials;
        if (materials != 0) {
            s32 triangle_index = ((u8 *)source - collisionTriangles) / 12 - ((Game71820Surface *)hit->field20)->first_triangle;
            hit->object = materials[triangle_index];
        } else {
            hit->object = ((Game71820Surface *)hit->field20)->default_material;
        }
        hit->flags |= 6;
        {
            u32 index = candidate->padC;

            if ((((Game71820Surface *)(placedObjects + index * 0xA0))->flags & 0x80) == 0x80) {
                hit->flags |= 1;
            }
        }
        hit->active = 2;
        if (limitY <= hit->height) {
            hit->flags |= 2;
            return 1;
        }
        return 0;
    }
    hit->flags &= ~2;
    return 0;
}

s32 func_15045D48(Vec3f *position, f32 limitY, s32 *set, Game71820Hit *hit) {
    s32 count;
    s32 best;
    s32 scan_index;
    f32 height;

    hit->height = D_80098D58;
    best = -1;
    func_150A44F0(*set, D_800D3830, 0);
    count = func_150A43E0((s32)position->x, (s32)position->z, *set, D_800D3830);
    scan_index = 0;
    if (count > 0) {
        Game71820Candidate *scan = groundHits;
        do {
            height = (f32)scan->height * 0.00390625f;
            if ((position->y <= height) && (height < hit->height)) {
                best = scan_index;
                hit->height = height;
            }
            scan_index++;
            scan++;
        } while (scan_index < count);
    }
    if (best != -1) {
        Game71820Candidate *candidate;
        s32 *source;
        s32 copy_index;
        s32 *copy_source;
        s32 surface_index;
        u8 *output;
        s32 offset;
        s32 *materials;

        candidate = &groundHits[best];
        source = candidate->sources;
        offset = candidate->index;
        copy_index = 0;
        output = (u8 *)hit;
        copy_source = source;
        for (; copy_index != 3; copy_index++, copy_source++, output += 6) {
            s16 *point = (s16 *)(*copy_source + offset);
            *(s16 *)(output + 4) = point[0];
            *(s16 *)(output + 6) = point[1];
            *(s16 *)(output + 8) = point[2];
        }
        surface_index = candidate->padC;
        hit->field20 = surface_index * 0xA0 + placedObjects;
        materials = ((Game71820Surface *)hit->field20)->materials;
        if (materials != 0) {
            s32 triangle_index = ((u8 *)source - collisionTriangles) / 12 - ((Game71820Surface *)hit->field20)->first_triangle;
            *(s32 *)((u8 *)hit + 0x18) = materials[triangle_index];
        } else {
            *(s32 *)((u8 *)hit + 0x18) = ((Game71820Surface *)hit->field20)->default_material;
        }
        hit->flags |= 6;
        if ((((Game71820Surface *)hit->field20)->flags & 0x80) == 0x80) {
            hit->flags |= 1;
        }
        hit->active = 3;
        if (hit->height <= limitY) {
            hit->flags |= 2;
            return 1;
        }
        return 0;
    }
    hit->flags &= ~2;
    return 0;
}
extern f32 D_80098D5C;

s32 func_15045F8C(Vec3f *position, f32 limitY, void *set, Game71820Hit *hit) {
    s32 count;
    s32 best;
    s32 scan_index;
    f32 height;

    hit->height = D_80098D5C;
    best = -1;
    func_150A44F0(*(s32 *)set, D_800D3830, 0);
    count = func_150A43E0((s32)position->x, (s32)position->z, *(s32 *)set, D_800D3830);
    scan_index = 0;
    if (count > 0) {
        Game71820Candidate *scan = groundHits;
        do {
            height = (f32)scan->height * 0.00390625f;
            if ((height <= position->y) && (hit->height < height)) {
                best = scan_index;
                hit->height = height;
            }
            scan_index++;
            scan++;
        } while (scan_index < count);
    }
    if (best != -1) {
        Game71820Candidate *candidate;
        s32 *source;
        s32 copy_index;
        s32 *copy_source;
        s32 surface_index;
        u8 *output;
        s32 offset;
        s32 *materials;

        candidate = &groundHits[best];
        source = candidate->sources;
        offset = candidate->index;
        copy_index = 0;
        output = (u8 *)hit;
        copy_source = source;
        for (; copy_index != 3; copy_index++, copy_source++, output += 6) {
            s16 *point = (s16 *)(*copy_source + offset);
            *(s16 *)(output + 4) = point[0];
            *(s16 *)(output + 6) = point[1];
            *(s16 *)(output + 8) = point[2];
        }
        surface_index = candidate->padC;
        hit->field20 = surface_index * 0xA0 + placedObjects;
        materials = ((Game71820Surface *)hit->field20)->materials;
        if (materials != 0) {
            s32 triangle_index = ((u8 *)source - collisionTriangles) / 12 - ((Game71820Surface *)hit->field20)->first_triangle;
            *(s32 *)((u8 *)hit + 0x18) = materials[triangle_index];
        } else {
            *(s32 *)((u8 *)hit + 0x18) = ((Game71820Surface *)hit->field20)->default_material;
        }
        hit->flags |= 6;
        if ((((Game71820Surface *)hit->field20)->flags & 0x80) == 0x80) {
            hit->flags |= 1;
        }
        hit->active = 3;
        if (limitY <= hit->height) {
            hit->flags |= 2;
            return 1;
        }
        return 0;
    }
    hit->flags &= ~2;
    return 0;
}
u8 func_15045880(Vec3f *, f32, s32 *, Game71820Hit *);
s32 func_15045D48(Vec3f *, f32, s32 *, Game71820Hit *);

s32 func_150461D0(Vec3f *position, u16 arg1, f32 limitY, Game71820Hit *hit) {
    s32 first_set;
    s32 second_set;
    Game71820Hit first_hit;
    Game71820Hit second_hit;
    u8 first_result;
    u8 second_result;

    if (limitY < position->y) {
        hit->flags &= ~2;
        return 0;
    }
    first_hit = *hit;
    second_hit = *hit;
    func_15045714(position, arg1, &first_set, (s32)&second_set);
    first_result = func_15045880(position, limitY, &first_set, &first_hit);
    second_result = func_15045D48(position, limitY, &second_set, &second_hit);
    if (first_result && second_result) {
        if (first_hit.height < second_hit.height) {
            *hit = first_hit;
            return 1;
        }
        *hit = second_hit;
        return 1;
    }
    if (first_result != 0) {
        *hit = first_hit;
        return 1;
    }
    if (second_result != 0) {
        *hit = second_hit;
        return 1;
    }
    if (first_hit.height < second_hit.height) {
        *hit = first_hit;
    } else {
        *hit = second_hit;
    }
    hit->flags &= ~2;
    return 0;
}
u8 func_15045AE4(Vec3f *, f32, s32 *, Game71820Hit *);

s32 func_15046460(Vec3f *position, u16 arg1, f32 limitY, Game71820Hit *hit) {
    s32 first_set;
    s32 second_set;
    Game71820Hit first_hit;
    Game71820Hit second_hit;
    u8 first_result;
    u8 second_result;

    if (position->y < limitY) {
        hit->active = 0;
        hit->field20 = 0;
        hit->flags &= ~2;
        return 0;
    }
    first_hit = *hit;
    second_hit = *hit;
    func_15045714(position, arg1, &first_set, (s32)&second_set);
    first_result = func_15045AE4(position, limitY, &first_set, &first_hit);
    second_result = func_15045F8C(position, limitY, &second_set, &second_hit);
    if (first_result && second_result) {
        if (second_hit.height < first_hit.height) {
            *hit = first_hit;
            return 1;
        }
        *hit = second_hit;
        return 1;
    }
    if (first_result != 0) {
        *hit = first_hit;
        return 1;
    }
    if (second_result != 0) {
        *hit = second_hit;
        return 1;
    }
    if (second_hit.height < first_hit.height) {
        *hit = first_hit;
    } else {
        *hit = second_hit;
    }
    hit->flags &= ~2;
    return 0;
}
s32 func_150461D0(Vec3f *, u16, f32, Game71820Hit *);

s32 func_150466F8(Vec3f *position, u16 arg1, f32 limitY, Game71820Hit *hit) {
    Game71820Hit first_hit;
    Game71820Hit second_hit;
    u8 first_result;
    u8 second_result;

    if (limitY < position->y) {
        hit->flags &= ~2;
        return 0;
    }
    first_hit = *hit;
    second_hit = *hit;
    first_result = func_150461D0(position, arg1, limitY, &first_hit);
    second_result = func_15044ED0(position, limitY, &second_hit);
    if (first_result != 0 && second_result != 0) {
        if (first_hit.height < second_hit.height) {
            *hit = first_hit;
            return 1;
        }
        *hit = second_hit;
        return 1;
    }
    if (first_result != 0) {
        *hit = first_hit;
        return 1;
    }
    if (second_result != 0) {
        *hit = second_hit;
        return 1;
    }
    if (first_hit.height < second_hit.height) {
        *hit = first_hit;
    } else {
        *hit = second_hit;
    }
    hit->flags &= ~2;
    return 0;
}
s32 func_15046460(Vec3f *, u16, f32, Game71820Hit *);
s32 func_150450CC(Vec3f *, f32, Game71820Hit *);

s32 func_1504697C(Vec3f *position, u16 arg1, f32 limitY, Game71820Hit *hit) {
    Game71820Hit first_hit;
    Game71820Hit second_hit;
    u8 first_result;
    u8 second_result;

    if (position->y < limitY) {
        hit->flags &= ~2;
        return 0;
    }
    first_hit = *hit;
    second_hit = *hit;
    first_result = func_15046460(position, arg1, limitY, &first_hit);
    second_result = func_150450CC(position, limitY, &second_hit);
    if (first_result != 0 && second_result != 0) {
        if (second_hit.height < first_hit.height) {
            *hit = first_hit;
            return 1;
        }
        *hit = second_hit;
        return 1;
    }
    if (first_result != 0) {
        *hit = first_hit;
        return 1;
    }
    if (second_result != 0) {
        *hit = second_hit;
        return 1;
    }
    if (second_hit.height < first_hit.height) {
        *hit = first_hit;
    } else {
        *hit = second_hit;
    }
    hit->flags &= ~2;
    return 0;
}
s32 func_150466F8(Vec3f *, u16, f32, Game71820Hit *);              /* extern */

s32 func_15046C00(Vec3f *position, u16 arg1, f32 limitY, Game71820Hit *hit) {
    /* func_150470B0 returns only 0, 1, or 2. */
    switch (func_150470B0(position, limitY, hit)) {
    case 0:
        return func_150466F8(position, arg1, limitY, hit);
    case 1:
        return 0;
    case 2:
        return 1;
    }
}
s32 func_1504697C(Vec3f *, u16, f32, Game71820Hit *);              /* extern */

s32 collisionFindGround(Vec3f *position, u16 arg1, f32 limitY, Game71820Hit *hit) {
    /* func_15047004 returns only 0, 1, or 2. */
    switch (func_15047004(position, limitY, hit)) {
    case 0:
        return func_1504697C(position, arg1, limitY, hit);
    case 1:
        return 0;
    case 2:
        return 1;
    }
}
s32 func_15046D00(Vec3f *position, u16 arg1, f32 limitY, Game71820Hit *hit) {
    Game71820Hit first_hit;
    Game71820Hit second_hit;
    u8 first_result;
    u8 second_result;

    if (position->y < limitY) {
        hit->flags &= ~2;
        return 0;
    }
    first_hit = *hit;
    second_hit = *hit;
    first_result = func_1504697C(position, arg1, limitY, &first_hit);
    second_result = func_1504554C(position, limitY, &second_hit);
    if (first_result != 0 && second_result != 0) {
        if (second_hit.height < first_hit.height) {
            *hit = first_hit;
            return 1;
        }
        *hit = second_hit;
        return 1;
    }
    if (first_result != 0) {
        *hit = first_hit;
        return 1;
    }
    if (second_result != 0) {
        *hit = second_hit;
        return 1;
    }
    if (second_hit.height < first_hit.height) {
        *hit = first_hit;
    } else {
        *hit = second_hit;
    }
    hit->flags &= ~2;
    return 0;
}
s32 func_15046D00(Vec3f *, u16, f32, Game71820Hit *);              /* extern */

s32 func_15046F84(Vec3f *position, u16 arg1, f32 limitY, Game71820Hit *hit) {
    /* func_15047004 returns only 0, 1, or 2. */
    switch (func_15047004(position, limitY, hit)) {
    case 0:
        return func_15046D00(position, arg1, limitY, hit);
    case 1:
        return 0;
    case 2:
        return 1;
    }
}
extern s32 func_150A3FC4(f32, f32, s32, void *, f32 *);

s32 func_15047004(Vec3f *position, f32 limitY, Game71820Hit *hit) {
    f32 surfaceY;

    if ((hit->flags & 4) &&
        (func_150A3FC4(position->x, position->z, 0, hit->points, &surfaceY) != 0)) {
        if ((limitY <= surfaceY) && (surfaceY <= position->y)) {
            hit->height = surfaceY;
            hit->flags |= 2;
            return 2;
        }
        return 1;
    }
    return 0;
}
s32 func_150470B0(Vec3f *position, f32 limitY, Game71820Hit *hit) {
    f32 surfaceY;

    if ((hit->flags & 4) &&
        (func_150A3FC4(position->x, position->z, 0, hit->points, &surfaceY) != 0)) {
        if ((surfaceY <= limitY) && (position->y <= surfaceY)) {
            hit->height = surfaceY;
            hit->flags |= 2;
            return 2;
        }
        return 1;
    }
    return 0;
}
typedef struct Game71820Triangle {
    s16 points[9];
} Game71820Triangle;

typedef struct Game71820CollisionState {
    u8 pad0[0x14];
    f32 x;
    f32 y;
    f32 z;
    u8 pad20[0xD8];
    s32 flags;
    u8 padFC[0x84];
    f32 height;
    s32 object;
    u8 pad188[4];
    Game71820Triangle triangle;
    u8 pad19E[2];
    u16 index;
} Game71820CollisionState;

s32 func_15145C90(s32);

void collisionHitFromState(Game71820Hit *hit, Game71820CollisionState *state) {
    s32 index;
    u16 id;

    hit->height = state->height;
    if (state->flags & 0x200000) {
        s16 x;
        s16 y;
        s16 z;

        x = state->x;
        y = state->height;
        z = state->z;
        hit->points[0] = x + 1000;
        hit->points[1] = y;
        hit->points[2] = z + 1000;
        hit->points[3] = x - 1000;
        hit->points[4] = y;
        hit->points[5] = z;
        hit->points[6] = x + 1000;
        hit->points[7] = y;
        hit->points[8] = z - 1000;
    } else {
        *(Game71820Triangle *)hit->points = state->triangle;
    }
    hit->object = state->object;
    hit->flags = 6;
    id = state->index;
    index = id - 1;
    if (id != 0) {
        s32 active;

        hit->active = 2;
        hit->field20 = index * 0xA0 + placedObjects;
        if (func_15145C90(index) != 0) {
            active = 1;
        } else {
            active = 0;
        }
        hit->flags |= active;
    } else {
        hit->active = 1;
        hit->field20 = 0;
        hit->flags |= 1;
    }
}
typedef struct Game71820HalfBlock18 { u16 h[9]; } Game71820HalfBlock18;
void func_150472C0(Game71820Hit *hit, void *source) {
    hit->height = *(f32 *)((u8 *)source + 0xC);
    *(Game71820HalfBlock18 *)hit->points = *(Game71820HalfBlock18 *)((u8 *)source + 0x44);
    hit->object = *(s32 *)((u8 *)source + 0x60);
    hit->flags = ((*(u8 *)((u8 *)source + 0x59) == 1) ? 1 : 0) | ((*(u8 *)((u8 *)source + 0x59) == 1) ? 2 : 0) | ((*(u8 *)((u8 *)source + 0x59) == 1) ? 4 : 0);
    hit->active = (*(u8 *)((u8 *)source + 0x59) == 1) ? 1 : 0;
    hit->field20 = *(s32 *)((u8 *)source + 0x5C);
}
typedef struct {
    f32 elements[16];
} Game71820Matrix;

void func_150A7BC0(Game71820Matrix *);
f32 func_10026530(f32);

void func_15047390(Game71820Matrix *matrix, f32 xEye, f32 yEye, f32 zEye, f32 xAt, f32 yAt, f32 zAt, f32 xUp, f32 yUp, f32 zUp) {
    f32 x;
    f32 y;
    f32 z;
    f32 side_x;
    f32 side_y;
    f32 side_z;
    f32 len;
    f32 mag;

    func_150A7BC0(matrix);
    x = xAt - xEye;
    y = yAt - yEye;
    z = zAt - zEye;
    mag = func_10026530((x * x) + (y * y) + (z * z));
    if (mag == 0.0f) {
        mag = 0.001f;
    }
    len = -1.0f / mag;
    x *= len;
    y *= len;
    z *= len;
    side_x = (yUp * z) - (zUp * y);
    side_y = (zUp * x) - (xUp * z);
    side_z = (xUp * y) - (yUp * x);
    mag = func_10026530((side_x * side_x) + (side_y * side_y) + (side_z * side_z));
    if (mag == 0.0f) {
        mag = 0.001f;
    }
    len = 1.0f / mag;
    side_x *= len;
    side_y *= len;
    side_z *= len;
    xUp = (y * side_z) - (z * side_y);
    yUp = (z * side_x) - (x * side_z);
    zUp = (x * side_y) - (y * side_x);
    mag = func_10026530((xUp * xUp) + (yUp * yUp) + (zUp * zUp));
    if (mag == 0.0f) {
        mag = 0.001f;
    }
    len = 1.0f / mag;
    xUp *= len;
    yUp *= len;
    zUp *= len;
    matrix->elements[0] = side_x;
    matrix->elements[4] = side_y;
    matrix->elements[8] = side_z;
    matrix->elements[12] = -((xEye * side_x) + (yEye * side_y) + (zEye * side_z));
    matrix->elements[1] = xUp;
    matrix->elements[5] = yUp;
    matrix->elements[9] = zUp;
    matrix->elements[13] = -((xEye * xUp) + (yEye * yUp) + (zEye * zUp));
    matrix->elements[2] = x;
    matrix->elements[6] = y;
    matrix->elements[10] = z;
    matrix->elements[14] = -((xEye * x) + (yEye * y) + (zEye * z));
    matrix->elements[3] = 0.0f;
    matrix->elements[7] = 0.0f;
    matrix->elements[11] = 0.0f;
    matrix->elements[15] = 1.0f;
}

void func_15047390(Game71820Matrix *, f32, f32, f32, f32, f32, f32, f32, f32, f32);
void func_150A7790(void *, s32);

void func_15047688(s32 arg0, f32 xEye, f32 yEye, f32 zEye, f32 xAt, f32 yAt, f32 zAt, f32 xUp, f32 yUp, f32 zUp) {
    Game71820Matrix matrix;

    func_15047390(&matrix, xEye, yEye, zEye, xAt, yAt, zAt, xUp, yUp, zUp);
    func_150A7790(&matrix, arg0);
}
/* Call context: func_150A7BC0: unique active project prototype */
void func_150A7BC0(Game71820Matrix *);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
void func_15047700(Game71820Matrix *, s32, f32, f32, f32, f32, f32, f32, f32, f32, f32);

#define MIN(a, b) (((a) < (b)) ? (a) : (b))
#define FTOFRAC8(x) ((s32)MIN(((x) * (128.0f)), 127.0f) & 0xFF)
void func_15047700(Game71820Matrix *matrix, s32 lookAt, f32 xEye, f32 yEye, f32 zEye, f32 xAt, f32 yAt, f32 zAt, f32 xUp, f32 yUp, f32 zUp) {
    f32 len;
    f32 xLook;
    f32 yLook;
    f32 zLook;
    f32 xRight;
    f32 yRight;
    f32 zRight;

    func_150A7BC0(matrix);
    xLook = xAt - xEye;
    yLook = yAt - yEye;
    zLook = zAt - zEye;
    if (xLook == 0.0f && yLook == 0.0f && zLook == 0.0f) {
        xLook = 0.0f;
        yLook = 0.0f;
        zLook = 1.0f;
    }
    len = -1.0f / sqrtf(xLook * xLook + yLook * yLook + zLook * zLook);
    xLook *= len;
    yLook *= len;
    zLook *= len;

    xRight = yUp * zLook - zUp * yLook;
    yRight = zUp * xLook - xUp * zLook;
    zRight = xUp * yLook - yUp * xLook;
    len = xRight * xRight + yRight * yRight + zRight * zRight;
    if (len != 0.0f) {
        len = 1.0f / sqrtf(len);
        xRight *= len;
        yRight *= len;
        zRight *= len;
    } else {
        xRight = 1.0f;
        yRight = 0.0f;
        zRight = 0.0f;
    }

    xUp = yLook * zRight - zLook * yRight;
    yUp = zLook * xRight - xLook * zRight;
    zUp = xLook * yRight - yLook * xRight;
    len = xUp * xUp + yUp * yUp + zUp * zUp;
    if (len != 0.0f) {
        len = 1.0f / sqrtf(len);
        xUp *= len;
        yUp *= len;
        zUp *= len;
    } else {
        xUp = 0.0f;
        yUp = 1.0f;
        zUp = 0.0f;
    }

    ((s8 *)lookAt)[8] = FTOFRAC8(xRight);
    ((s8 *)lookAt)[9] = FTOFRAC8(yRight);
    ((s8 *)lookAt)[10] = FTOFRAC8(zRight);
    ((s8 *)lookAt)[0x18] = FTOFRAC8(xUp);
    ((s8 *)lookAt)[0x19] = FTOFRAC8(yUp);
    ((s8 *)lookAt)[0x1A] = FTOFRAC8(zUp);
    ((u8 *)lookAt)[0] = 0;
    ((u8 *)lookAt)[1] = 0;
    ((u8 *)lookAt)[2] = 0;
    ((u8 *)lookAt)[3] = 0;
    ((u8 *)lookAt)[4] = 0;
    ((u8 *)lookAt)[5] = 0;
    ((u8 *)lookAt)[6] = 0;
    ((u8 *)lookAt)[7] = 0;
    ((u8 *)lookAt)[0x10] = 0;
    ((u8 *)lookAt)[0x11] = 0x80;
    ((u8 *)lookAt)[0x12] = 0;
    ((u8 *)lookAt)[0x13] = 0;
    ((u8 *)lookAt)[0x14] = 0;
    ((u8 *)lookAt)[0x15] = 0x80;
    ((u8 *)lookAt)[0x16] = 0;
    ((u8 *)lookAt)[0x17] = 0;

    matrix->elements[0] = xRight;
    matrix->elements[4] = yRight;
    matrix->elements[8] = zRight;
    matrix->elements[12] = -(xEye * xRight + yEye * yRight + zEye * zRight);
    matrix->elements[1] = xUp;
    matrix->elements[5] = yUp;
    matrix->elements[9] = zUp;
    matrix->elements[13] = -(xEye * xUp + yEye * yUp + zEye * zUp);
    matrix->elements[2] = xLook;
    matrix->elements[6] = yLook;
    matrix->elements[10] = zLook;
    matrix->elements[14] = -(xEye * xLook + yEye * yLook + zEye * zLook);
    matrix->elements[3] = 0.0f;
    matrix->elements[7] = 0.0f;
    matrix->elements[11] = 0.0f;
    matrix->elements[15] = 1.0f;
}
void func_15047B80(s32 arg0, s32 lookAt, f32 xEye, f32 yEye, f32 zEye, f32 xAt, f32 yAt, f32 zAt, f32 xUp, f32 yUp, f32 zUp) {
    Game71820Matrix matrix;

    func_15047700(&matrix, lookAt, xEye, yEye, zEye, xAt, yAt, zAt, xUp, yUp, zUp);
    func_150A7790(&matrix, arg0);
}
