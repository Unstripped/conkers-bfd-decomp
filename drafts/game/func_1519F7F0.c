// func_1519F7F0 (src/game/game_1CC440.c): stage 6: full=6 text=0 reloc=6 shape=6; text-identical in D9H copy; only diff = the 3 owned literals 0.0001f/20000.0f/-9500.0f at D_800A8CF4/CF8/CFC (TU .rodata+4/+8/+0xC) -> needs __game_rodata_1cc440_payload_size 0x4 -> 0x10
typedef struct D9HTrailVelocity {
    f32 x;
    f32 z;
} D9HTrailVelocity;

typedef struct D9HTrailPoint {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 z;
    /* 0x08 */ f32 y;
    /* 0x0C */ f32 width;
    /* 0x10 */ s16 size;
    /* 0x12 */ s16 delay;
    /* 0x14 */ s16 alpha;
    /* 0x16 */ s16 phase;
    /* 0x18 */ s16 life;
    /* 0x1A */ u8 pad1A[2];
    /* 0x1C */ D9HTrailVelocity velocity;
} D9HTrailPoint;

typedef struct D9HTrailEffect {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ Vec3f position;
    /* 0x1C */ u8 pad1C[2];
    /* 0x1E */ u16 flags;
    /* 0x20 */ s32 mode;
    /* 0x24 */ u8 pad24;
    /* 0x25 */ u8 capacity;
    /* 0x26 */ u8 pad26[6];
    /* 0x2C */ s8 count;
    /* 0x2D */ s8 tail;
    /* 0x2E */ s8 head;
    /* 0x2F */ u8 pad2F[0x31];
    /* 0x60 */ f32 groundY;
    /* 0x64 */ u8 pad64[0x30];
    /* 0x94 */ D9HTrailPoint *points;
    /* 0x98 */ Game1CC440Config *config;
} D9HTrailEffect;

typedef struct D9HLookup {
    Game1CC440Node *node;
    u8 mode;
} D9HLookup;

s32 func_1519F7F0(D9HTrailEffect *effect) {
    Game1CC440Config *config;
    D9HTrailPoint *base;
    struct127 *actor;
    Game1CC440Node *node;
    Game1CC440Attachments *slots;
    Game1CC440State *spawned;
    s32 found;
    s32 ok;
    f32 inv;
    D9HLookup lookup;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 stepX;
    f32 tStep;
    f32 width;
    Vec3f pos;
    f32 inv2;
    f32 t;
    f32 diff;
    f32 stepY;
    f32 stepZ;
    f32 widthStep;
    D9HTrailVelocity vel;
    s32 index;
    s32 prevIndex;
    D9HTrailPoint *prev;

    config = effect->config;
    base = effect->points;
    node = config->owner;
    actor = node->field18;
    if (actor->interaction_state == 0) {
        return 0;
    }
    if (actor->matrices == NULL) {
        return 0;
    }
    if (actor->unique_id != node->field1C) {
        return 0;
    }
    found = 0;
    if (!(effect->flags & 4)) {
        if (func_1519EF90(config, effect->mode, &effect->position) != 0) {
            config->position = effect->position;
            found = 1;
            effect->flags |= 4;
        } else {
            return 1;
        }
    }
    if (found == 0 && func_1519EF90(config, effect->mode, &effect->position) == 0) {
        func_1519F48C((Game1CC440State *)effect);
        slots = &((Game1CC440AttachmentOwner *)config->owner)->attachments;
        lookup.node = config->owner;
        lookup.mode = effect->mode;
        spawned = effectTimedCreateNoDraw(300, -1, 11, 0, 6, 8, 0xFF, 0);
        if (spawned != NULL) {
            func_10022EC0((u8 *)spawned + 0x28, &lookup, 8);
        }
        if (effect->mode == 6) {
            slots->field4 = spawned;
        } else {
            slots->fieldC = spawned;
        }
        return 1;
    }
    config->field20 = actor->x_position;
    config->field24 = actor->z_position;
    dx = effect->position.x - config->position.x;
    dy = effect->position.y - config->position.y;
    dz = effect->position.z - config->position.z;
    if (0.0001f < fabsf(dx) || 0.0001f < fabsf(dy) || 0.0001f < fabsf(dz)) {
        inv = sqrtf(dx * dx + dy * dy + dz * dz);
        config->fieldC += inv * config->field8;
        inv = 1.0f / inv;
    }
    if (config->fieldC > 1.0f) {
        inv2 = 1.0f / config->fieldC;
        t = config->field1C + frameDelta;
        tStep = t * inv2;
        pos = config->position;
        width = config->field38 + config->field3C * t;
        diff = config->field38 - width;
        if (effect->mode == 7) {
            vel.x = -dz * inv * config->field4C;
            vel.z = dx * inv * config->field4C;
        } else {
            vel.x = dz * inv * config->field4C;
            vel.z = -dx * inv * config->field4C;
        }
        index = effect->head - 1;
        if (index < 0) {
            index = effect->capacity - 1;
        }
        stepX = dx * inv2;
        stepY = dy * inv2;
        stepZ = dz * inv2;
        widthStep = diff * inv2;
        if (index != effect->tail && effect->count != 0) {
            prevIndex = index - 1;
            if (prevIndex < 0) {
                prevIndex = effect->capacity - 1;
            }
            prev = &base[prevIndex];
            prev->velocity.x = (prev->velocity.x + vel.x) * 0.5f;
            prev->velocity.z = (prev->velocity.z + vel.z) * 0.5f;
        }
        do {
            D9HTrailPoint *point;

            ok = 1;
            point = &base[effect->head];
            point->velocity = vel;
            point->x = pos.x;
            point->z = pos.z;
            point->life = config->field2E;
            point->width = width;
            point->size = config->field30;
            point->delay = config->field32;
            point->alpha = 0xFF;
            point->phase = config->field28;
            config->field28 += config->field44 + randomU32() % (config->field45 + 1);
            point->x += point->velocity.x * t;
            point->z += point->velocity.z * t;
            {
                Vec3f probe;

                probe.x = point->x;
                if (actor->groundY < -9500.0f) {
                    probe.y = actor->y_position + 100.0f;
                } else {
                    probe.y = actor->groundY + 100.0f;
                }
                probe.z = point->z;
                if (20000.0f < fabsf(probe.x) || 20000.0f < fabsf(probe.z)) {
                    ok = 0;
                } else if (func_15045800(&probe, 0, probe.y - 200.0f, &effect->groundY) != 0) {
                    point->y = effect->groundY;
                } else {
                    ok = 0;
                }
            }
            if (ok) {
                effect->head++;
                if (effect->head == effect->capacity) {
                    effect->head = 0;
                }
                effect->count++;
                if (effect->head == effect->tail) {
                    effect->tail++;
                    if (effect->tail == effect->capacity) {
                        effect->tail = 0;
                    }
                    effect->count--;
                }
            }
            pos.x += stepX;
            pos.y += stepY;
            pos.z += stepZ;
            width += widthStep;
            t -= tStep;
            config->fieldC -= 1.0f;
        } while (config->fieldC > 1.0f);
        config->position = pos;
        config->field1C = t;
    }
    return 1;
}
