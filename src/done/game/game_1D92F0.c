#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1D92F0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 */

typedef struct Game1D92F0Surface {
    u8 pad0[4];
    f32 normal[3];
    u8 pad10[0xC];
    u8 flags;
} Game1D92F0Surface;

typedef struct Game1D92F0Selection {
    s8 first, firstStyle, second, secondStyle, third;
} Game1D92F0Selection;

typedef struct Game1D92F0Range {
    f32 radius;
    s16 base;
    u16 range;
} Game1D92F0Range;

typedef struct Game1D92F0Impact {
    f32 scale;
    s16 duration;
    u8 pad6[2];
    f32 magnitude;
} Game1D92F0Impact;

typedef struct Game1D92F0Payload {
    Game1D92F0Surface *surface;
    s32 allocatorArg;
    u8 kind;
} Game1D92F0Payload;

extern Game1D92F0Selection D_800A9020[];
extern Game1D92F0Range D_800A9040[], D_800A9158[];
extern Game1D92F0Impact D_800A925C[];
u8 func_151D8E20(void);
void func_1514C678(f32, f32, f32, f32, s16, s16, s16, u8, s32, f32, void *, u8);
void func_151DBE80(u8, f32, f32, s16, void *, void *, u8, u8, u8, s32);

void func_151ABE40(Vec3f *position, Game1D92F0Surface *surface,
                   s32 selectionIndex, u8 arg3, s32 allocatorArg) {
    Game1D92F0Selection *selection;
    u8 kind;

    kind = func_151D8E20();
    if (surface != 0) {
        selection = &D_800A9020[selectionIndex];
        if (selection->first != -1) {
            Game1D92F0Payload firstPayload;

            firstPayload.surface = surface;
            firstPayload.allocatorArg = allocatorArg;
            firstPayload.kind = kind;
            {
                Game1D92F0Range *first = &D_800A9040[selection->first];

                func_1514C678(position->x, position->y, position->z, first->radius, 0, 0xFF,
                             (randomU32() % (first->range + 1)) + first->base,
                             0xB, selectionIndex, 0.0f, &firstPayload, arg3);
            }
        }
        if (selection->second != -1) {
            Game1D92F0Payload secondPayload;

            secondPayload.surface = surface;
            secondPayload.allocatorArg = allocatorArg;
            secondPayload.kind = kind;
            {
                Game1D92F0Range *second = &D_800A9158[selection->second];

                func_1514C678(position->x, position->y, position->z, second->radius, 0, 0xFF,
                             (randomU32() % (second->range + 1)) + second->base,
                             0xC, selectionIndex, 0.0f, &secondPayload, arg3);
            }
        }
        if ((selection->third != -1) && (surface->flags & 1)) {
            Game1D92F0Impact *impact = &D_800A925C[selection->third];

            func_151DBE80(kind, impact->scale, impact->magnitude, impact->duration,
                         position, surface->normal, 0x96, 0, arg3, allocatorArg);
        }
    }
}
typedef struct {
    u8 alphaBase, alphaRange;
    s16 pitchBase;
    u16 pitchRange;
    u8 pad06[2];
    f32 speedBase, speedRange;
    s32 fadeBase, fadeRange;
    s16 lifeBase;
    u16 lifeRange;
    f32 sizeBase, sizeRange, growthBase, growthRange, chance;
} Game1D92F0ParticleStyle;

typedef struct {
    Vec3f position;
    s16 life, enabled;
    s32 active;
    u8 field14, fade, pad16[2];
} Game1D92F0Spawn;

typedef struct {
    f32 size;
    Vec3f velocity;
    f32 growth, height;
    u8 flags, mode, blue, alpha;
    u8 pad1C[4];
} Game1D92F0Motion;

typedef struct {
    s32 words[7];
    u8 callback, endCallback, pad1E[2];
} Game1D92F0Flags;

extern Game1D92F0ParticleStyle D_800A9068[];
extern u8 D_800AB3F4[], D_800AB404[];
f32 randomUnitFloat(void);

s32 func_151AC078(s32 arg0, s32 arg1, f32 x, f32 y, f32 z,
                   s32 arg5, s32 arg6, s32 arg7, s32 yaw, s32 arg9,
                   s32 arg10, s32 selectionIndex, s32 arg12, Game1D92F0Payload *payload,
                   u8 arg14) {
    Game1D92F0ParticleStyle *style;
    Game1D92F0Spawn spawn;
    Game1D92F0Motion motion;
    f32 roll;
    Game1D92F0Flags flags;
    f32 sineYaw;
    f32 cosineYaw;
    f32 speed;
    f32 horizontal;
    f32 vertical;
    s16 pitch;
    f32 sinePitch;
    f32 cosinePitch;
    u32 random;
    s32 firstFlag;
    s32 secondFlag;

    {
        s32 colorFlag;

        style = &D_800A9068[D_800A9020[selectionIndex].firstStyle];
        sineYaw = byteAngleSin(yaw);
        cosineYaw = byteAngleSin(yaw - 0x40);
        flags.words[0] = 0;
        flags.words[1] = 1;
        flags.words[2] = 0x160600;
        flags.words[3] = 1;
        flags.words[4] = 0x10;
        flags.words[5] = 0x80;
        flags.words[6] = 0x20;
        flags.callback = 0;
        flags.endCallback = 9;
        spawn.active = 1;
        spawn.enabled = 1;
        spawn.position.y = y;
        motion.height = y;
        spawn.position.x = x;
        spawn.position.z = z;
        motion.mode = D_800AB3F4[payload->kind];
        motion.blue = 0xFF;
        colorFlag = D_800AB404[payload->kind] != 0 ? 0x20 : 0;
        motion.flags = colorFlag | 8;
    }
    roll = randomUnitFloat();
    if (roll < style->chance) {
        motion.flags |= 3;
        firstFlag = 6;
        secondFlag = 2;
    } else {
        firstFlag = 0;
        secondFlag = 0;
        motion.flags &= ~3;
    }
    random = randomU32();
    motion.alpha = random % (style->alphaRange + 1) + style->alphaBase;
    random = randomU32();
    pitch = random % (style->pitchRange + 1) + style->pitchBase;
    sinePitch = byteAngleSin(pitch);
    cosinePitch = byteAngleSin(pitch - 0x40);
    speed = randomUnitFloat() * style->speedRange + style->speedBase;
    horizontal = speed * sinePitch;
    motion.velocity.x = horizontal * cosineYaw;
    vertical = -speed * cosinePitch;
    motion.velocity.y = vertical;
    motion.velocity.z = horizontal * sineYaw;
    random = randomU32();
    spawn.fade = random % (style->fadeRange + 1) + style->fadeBase;
    random = randomU32();
    spawn.life = random % (style->lifeRange + 1) + style->lifeBase;
    motion.size = randomUnitFloat() * style->sizeRange + style->sizeBase;
    motion.growth = randomUnitFloat() * style->growthRange + style->growthBase;
    func_15147DA0(&spawn, &motion, 0, 1, 8, 0, firstFlag, secondFlag, 0, 0, 0,
                  &flags, (s32)payload->surface, arg14, payload->allocatorArg);
    return 1;
}
s32 func_151AC3CC(void *effect) {
    s32 fade;
    u8 *state;

    state = *(u8 **)((u8 *)effect + 0x98);
    fade = *(s16 *)((u8 *)effect + 0x1C);
    fade *= 8;
    if (fade >= 0x100) {
        fade = 0xFF;
    }
    if (fade < state[0x1B]) {
        state[0x1B] = fade;
    }
    return 1;
}
u8 func_151D8E20(void);
void particleSplatSpawn(u8, f32, s32, s32, f32 *, s32, s32, s32, s32, s32, s32);

typedef struct Game1D92F0Entry {
    f32 x;
    u8 pad_4[4];
    f32 z;
    u8 pad_C[8];
} Game1D92F0Entry;

s32 func_151AC408(void *effect, s32 arg1, s32 arg2, s32 arg3,
                  f32 y, s32 arg5) {
    Game1D92F0Entry *source;
    u8 *state;
    f32 position[3];
    u8 kind;

    source = *(Game1D92F0Entry **)((u8 *)effect + 0x94);
    state = *(u8 **)((u8 *)effect + 0x98);
    position[0] = source[*(s8 *)((u8 *)effect + 0x2D)].x;
    position[1] = y;
    position[2] = source[*(s8 *)((u8 *)effect + 0x2D)].z;
    kind = func_151D8E20();
    if (randomU32() & 1) {
        particleSplatSpawn(kind, *(f32 *)state * 6.0f, state[0x1B], arg5,
                       position, (randomU32() % 41U) + 0x50, 1, 1, 0,
                       *(u8 *)((u8 *)effect + 0xC), *(u8 *)((u8 *)effect + 1));
    } else {
        func_151DAB58(kind, *(f32 *)state * 1.5f, state[0x1B],
                       position, 1, *(u8 *)((u8 *)effect + 0xC),
                       *(u8 *)((u8 *)effect + 1));
    }
    state[0x20] = 4;
    return 1;
}
