// func_150FA1B8 (src/game/game_127060.c): stage 5: full=128 text=112 reloc=2 shape=6; D10I first agent pass: same frame 0xA8, saved set, instruction count and stack layout; literal 1.3060001f (D_800A1D94, 0x3FA72B03); params pointers defined from the object load (&group->first[i]->params, Q2134 has_ilod) stay variables; loop 2 needs its own u8 counter j (fixed loops 2/3 registers). Remaining: loop-1 objects take v0 where the target has a2 (v0 unused in loop 1), so 12/-5/group shift (a2/a3/t2 vs a3/t2/t3) and the ugen ring after it; tried one object variable, block-local objects, direct loads (reloads), phantom params in loop 1
typedef struct {
    u8 pad0[0x48];
    f32 width, height;
    u8 pad50[8];
    u8 flags;
} Game127060FirstParams;
typedef struct {
    u8 pad0[0x34];
    Vec3f position, direction;
    u8 pad4C[0xC4];
    Game127060FirstParams params;
} Game127060First;
typedef struct { u8 pad0[4]; f32 size; } Game127060SecondParams;
typedef struct {
    u8 pad0[0x34];
    Vec3f position, direction;
    u8 pad4C[0xC];
    u32 flags;
    u8 pad5C[0x114];
    Game127060SecondParams params;
} Game127060Second;
typedef struct {
    s32 active;
    u8 pad4[0x37];
    u8 generation;
    u8 pad3C[0x198];
    s32 transform;
} Game127060Owner;
typedef struct {
    Game127060Owner *owner;
    u8 generation;
    u8 pad5[3];
    Game127060First *first[2];
    Game127060Second *second[2];
} Game127060Group;
typedef struct {
    u8 pad0[0xE];
    s16 age;
    u8 pad10[0x18];
    Game127060Group group;
} Game127060Effect;

void matrixTransformOffsets(f32 **, f32 **, s32, s32);
extern Vec3f D_800A1CCC, D_800A1CD8, D_800A1CE4, D_800A1CF0;

void func_150FA1B8(Game127060Effect *effect) {
    Game127060Group *group;
    Game127060Owner *owner;
    Vec3f positions[2];
    Vec3f directions[2];
    u8 i;
    f32 *sources[4];
    f32 *targets[4];
    u8 j;
    Game127060First *first;
    Game127060Second *second;
    Game127060FirstParams *firstParams;
    Game127060SecondParams *secondParams;
    s32 pad[3];

    group = &effect->group;
    owner = group->owner;
    if (!owner->active || owner->generation != group->generation) {
        effect->age = -1;
        return;
    }
    if (owner->transform != 0) {
        sources[0] = &D_800A1CCC.x;
        sources[1] = &D_800A1CD8.x;
        sources[2] = &D_800A1CE4.x;
        sources[3] = &D_800A1CF0.x;
        targets[0] = &positions[0].x;
        targets[1] = &positions[1].x;
        targets[2] = &directions[0].x;
        targets[3] = &directions[1].x;
        matrixTransformOffsets(sources, targets, owner->transform + 0x40, 4);
        for (i = 0; i < 2; i++) {
            first = group->first[i];
            if (first != NULL) {
                first->params.flags |= 1;
                first->position = positions[i];
                first->direction = directions[i];
            }
            second = group->second[i];
            if (second != NULL) {
                second->flags |= 2;
                second->flags &= ~4;
                second->position = positions[i];
                second->direction = directions[i];
            }
        }
    } else {
        for (j = 0; j < 2; j++) {
            if (group->first[j] != NULL) {
                firstParams = &group->first[j]->params;
                firstParams->flags &= ~1;
            }
            if (group->second[j] != NULL) {
                group->second[j]->flags &= ~2;
            }
        }
    }
    for (i = 0; i < 2; i++) {
        if (group->first[i] != NULL) {
            firstParams = &group->first[i]->params;
            if (effect->age < 10) {
                firstParams->width = 0.0f;
                firstParams->height = 0.0f;
            } else {
                firstParams->width = 6.0f;
                firstParams->height = 15.0f;
            }
        }
        if (group->second[i] != NULL) {
            secondParams = &group->second[i]->params;
            if (effect->age < 10) {
                secondParams->size = 0.0f;
            } else {
                secondParams->size = 1.3060001f;
            }
        }
    }
}
