#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_E1280.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_audio_owner_emitters.md
 *
 * TODO: Implement these source-unit functions:
 * - func_150B4294
 * - func_150B4710
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct GameE1280State {
    u8 pad0[0x10];
    f32 x;
    f32 y;
    f32 z;
} GameE1280State;

void func_1000FC18(s32, s16, s16, s16, s32);
void func_15147D64(s32, u8);

void func_150B3DD0(void) {
    struct {
        s8 value;
        u8 pad[3];
    } packet;

    func_15147D64(0, 5);
    packet.value = 0;
    func_151494E0(&packet.value, 0x18);
    packet.value = 2;
    func_151494E0(&packet.value, 0x18);
    packet.value = 4;
    func_151494E0(&packet.value, 0x18);
    packet.value = 1;
    func_151494E0(&packet.value, 0x18);
    packet.value = 3;
    func_151494E0(&packet.value, 0x18);
    packet.value = 5;
    func_151494E0(&packet.value, 0x18);
}

void func_150B3E74(GameE1280State *arg0) {
    func_1000FC18(0x221, (s16)(s32)arg0->x, (s16)(s32)arg0->y,
                  (s16)(s32)arg0->z, 0xFA0);
    func_151478F4(arg0);
}
void func_150B3EE8(GameE1280State *arg0) {
    func_1000FC18(0x221, (s16)(s32)arg0->x, (s16)(s32)arg0->y,
                  (s16)(s32)arg0->z, 0xFA0);
    func_15147928(arg0);
}
void *func_10022EC0(void *, const void *, u32);
void *func_15147A80(void *, void *, s32, s32, s32, s32, s32, s32, s32, u8, s32);
extern u8 D_1000EF40[];

typedef struct {
    u8 copied[0x40];
    f32 combined_copy;
    f32 zero_a;
    u8 flag_a;
    f32 combined;
    u8 flag_b;
    f32 zero_b;
    Vec3f position;
    s16 mode;
    s16 subtype;
    s32 number;
    u8 pad6C;
    u8 color;
} GameE1280Packet;

void *func_150B3F5C(u8 *arg0, Vec3f *arg1, s16 arg2) {
    Vec3f *position = arg1;
    GameE1280Packet packet;
    void *result;

    func_10022EC0(&packet, arg0, 0x40);
    packet.flag_a = 0;
    packet.zero_a = 0.0f;
    packet.color = arg2;
    packet.subtype = 2;
    packet.mode = 0x1F4;
    packet.combined = *(f32 *)(arg0 + 0x18) + *(f32 *)(arg0 + 0x14);
    packet.zero_b = 0.0f;
    packet.flag_b = 0;
    packet.combined_copy = packet.combined;
    packet.position = *position;
    packet.number = 9;
    result = func_15147A80(&packet.position, (void *)0x58, 0x24,
                           7, 7, 7, 0, 0, 0, 0xFF, 1);
    if (result != 0) {
        func_1000FA64(0x221, position->x, position->y, position->z, 0x61A8, 0xFA0, 0x258,
                      D_1000EF40, 0, 0, 8, func_150ADA20() & 0x40);
        func_10022EC0(*(void **)((u8 *)result + 0x98), &packet, 0x58);
    }
    return result;
}
typedef struct GameE1280TimedEntry {
    Vec3f position;
    f32 velocityC;
    f32 velocity10;
    f32 velocity14;
    f32 velocity18;
    s16 state1C;
    s16 life1E;
    u8 pad20[4];
} GameE1280TimedEntry;

typedef struct GameE1280TimedState {
    u8 pad0[0xC];
    f32 speedC;
    u8 pad10[0xC];
    u8 flags1C;
    u8 pad1D[0xB];
    f32 speed28;
} GameE1280TimedState;

typedef struct GameE1280TimedObject {
    u8 pad0[0x25];
    u8 capacity;
    u8 pad26[6];
    s8 count;
    s8 tail;
    s8 head;
    u8 pad2F[0x25];
    Vec3f output;
    u8 pad60[0x34];
    GameE1280TimedEntry *entries;
    GameE1280TimedState *state;
} GameE1280TimedObject;

extern f32 frameDelta;
extern s32 frameTicks;

s32 func_150B40E8(GameE1280TimedObject *arg0) {
    GameE1280TimedState *state = arg0->state;
    GameE1280TimedEntry *entries = arg0->entries;
    GameE1280TimedEntry *entry;
    s32 index;
    s32 expired;

    if (arg0->count < 2 && (state->flags1C & 1)) {
        return 0;
    }
    index = arg0->head;
    if (index != arg0->tail) {
        do {
            index--;
            expired = 0;
            if (index < 0) {
                index = arg0->capacity - 1;
            }
            entry = (GameE1280TimedEntry *)((u8 *)entries + index * 0x24);
            entry->state1C = 0xFF;
            entry->life1E -= frameTicks;
            if (entry->life1E < 0) {
                expired = 1;
            }
            entry->velocity10 += state->speedC * frameDelta;
            entry->position.x += entry->velocityC * frameDelta;
            entry->position.y += entry->velocity10 * frameDelta;
            entry->position.z += entry->velocity14 * frameDelta;
            entry->velocity18 += state->speed28 * frameDelta;
            if (expired != 0 && index != arg0->tail) {
                do {
                    arg0->tail = arg0->tail + 1;
                    if (arg0->tail == arg0->capacity) {
                        arg0->tail = 0;
                    }
                    arg0->count--;
                } while (index != arg0->tail);
            }
        } while (index != arg0->tail);
    }
    if (arg0->count > 0) {
        arg0->output = ((GameE1280TimedEntry *)((u8 *)entries + arg0->tail * 0x24))->position;
    } else {
        arg0->output.x = 0.0f;
        arg0->output.y = 0.0f;
        arg0->output.z = 0.0f;
    }
    return 1;
}
typedef struct T1CEmitEntry {
    Vec3f position;
    f32 velocityC;
    f32 velocity10;
    f32 velocity14;
    f32 velocity18;
    s16 state1C;
    s16 life1E;
    u8 channel20;
    u8 pad21[3];
} T1CEmitEntry;

typedef struct T1CEmitState {
    Vec3f origin;
    f32 gravity;
    u8 jitter10;
    u8 pad11[3];
    f32 offset14;
    f32 amplitude18;
    u8 pad1C[4];
    f32 rate;
    u8 pad24[8];
    f32 value2C;
    u8 base30;
    u8 range31;
    u8 pad32[4];
    s16 life36;
    u8 pad38[4];
    f32 step;
    f32 start40;
    f32 counter;
    u8 channel48;
    u8 pad49[3];
    f32 target4C;
    u8 phase;
    u8 pad51[3];
    f32 accum;
} T1CEmitState;

typedef struct T1CEmitter {
    u8 pad0[0x10];
    Vec3f position;
    u8 pad1C[9];
    u8 capacity;
    u8 pad26[6];
    s8 count;
    s8 tail;
    s8 head;
    u8 pad2F[0x65];
    T1CEmitEntry *entries;
    T1CEmitState *state;
} T1CEmitter;

f32 func_150ADA68(void);
void func_150B5088(void *);

s32 func_150B4294(T1CEmitter *arg0) {
    T1CEmitState *state;
    T1CEmitEntry *entries;
    T1CEmitEntry *entry;
    f32 random;
    f32 diff;
    Vec3f velocity;
    f32 delta;
    f32 inverse;
    f32 value;
    f32 valueStep;
    f32 deltaStep;

    state = arg0->state;
    entries = arg0->entries;
    state->phase += func_150ADA20() % (state->jitter10 + 1) * frameTicks;
    state->target4C = func_151423D8(state->phase - 0x40) * state->amplitude18 + state->offset14;
    state->counter = state->counter + state->rate * frameDelta;
    if (state->counter > 1.0f) {
        inverse = 1.0f / state->counter;
        delta = frameDelta;
        velocity = state->origin;
        value = state->start40;
        deltaStep = frameDelta * inverse;
        diff = state->target4C - state->start40;
        valueStep = diff * inverse;
        do {
            state->accum = state->accum + state->step;
            if (state->accum > 1.0f) {
                func_150B5088(arg0);
            }
            entries[arg0->head].position = arg0->position;
            entries[arg0->head].velocityC = velocity.x * value;
            entries[arg0->head].velocity10 = velocity.y * value;
            entries[arg0->head].velocity14 = velocity.z * value;
            entries[arg0->head].velocity18 = state->value2C;
            entries[arg0->head].state1C = 0xFF;
            entries[arg0->head].life1E = state->life36;
            entries[arg0->head].channel20 = state->channel48;
            random = func_150ADA68();
            state->channel48 = state->channel48 + (state->base30 + random * state->range31);
            entry = &entries[0] + arg0->head; // FAKE: base-first addu (Q0813)
            entry->velocity10 = entry->velocity10 + state->gravity * delta;
            entry = &entries[0] + arg0->head; // FAKE: base-first addu (Q0813)
            entry->position.x = entry->position.x + entry->velocityC * delta;
            entry = &entries[0] + arg0->head; // FAKE: base-first addu (Q0813)
            entry->position.y = entry->position.y + entry->velocity10 * delta;
            entry = &entries[0] + arg0->head; // FAKE: base-first addu (Q0813)
            entry->position.z = entry->position.z + entry->velocity14 * delta;
            arg0->head = arg0->head + 1;
            if (arg0->head == arg0->capacity) {
                arg0->head = 0;
            }
            arg0->count = arg0->count + 1;
            if (arg0->head == arg0->tail) {
                arg0->tail = arg0->tail + 1;
                if (arg0->tail == arg0->capacity) {
                    arg0->tail = 0;
                }
                arg0->count = arg0->count - 1;
            }
            value = value + valueStep;
            delta = delta - deltaStep;
            state->counter = state->counter - 1.0f;
        } while (state->counter > 1.0f);
        state->start40 = value;
    }
    return 1;
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_E1280/func_150B4710.s")
void func_150B5060(void *arg0) {
    void *temp_v0;

    temp_v0 = *(void **)((u8 *)arg0 + 0x98);
    *(s8 *)((u8 *)arg0 + 0x30) = 0;
    *(u16 *)((u8 *)arg0 + 0x1E) = (u16) (*(u16 *)((u8 *)arg0 + 0x1E) & 0xFFFD);
    *(u8 *)((u8 *)temp_v0 + 0x1C) = (u8) (*(u8 *)((u8 *)temp_v0 + 0x1C) | 1);
}
f32 func_150ADA68(void);
extern u8 D_8009FBF0[];

typedef struct GameE1280TrailHeader {
    Vec3f position;
    s16 life;
    u16 flags;
    s32 kind;
    u8 unused14;
    u8 capacity;
    u8 unused16[6];
} GameE1280TrailHeader;

typedef struct GameE1280TrailParameters {
    f32 width;
    Vec3f velocity;
    f32 gravity;
    u8 unused14[4];
    u8 flags;
    u8 texture;
    u8 color;
    u8 alpha;
    u8 unused1C[4];
} GameE1280TrailParameters;

typedef struct GameE1280TrailStyle {
    s32 mode;
    s32 first;
    s32 second;
    s32 texture;
    s32 scale;
    s32 primary;
    s32 secondary;
    s8 colorMode;
    s8 alphaMode;
    u8 padding[2];
} GameE1280TrailStyle;

typedef struct GameE1280TrailPreset {
    f32 radius;
    f32 speed;
    f32 speedRange;
    f32 width;
    f32 widthRange;
    f32 gravity;
    f32 gravityRange;
    s16 life;
    s16 lifeRange;
    s16 capacity;
    s16 capacityRange;
} GameE1280TrailPreset;

void func_150B5088(void *arg0) {
    GameE1280TrailStyle style;
    u8 *state;
    GameE1280TrailHeader header;
    GameE1280TrailParameters parameters;
    f32 x;
    f32 y;
    f32 z;
    f32 speed;
    f32 cosine1;
    f32 sine1;
    f32 cosine2;
    f32 sine2;
    u8 angle1;
    u8 angle2;
    GameE1280TrailPreset *preset;

    state = *(u8 **)((u8 *)arg0 + 0x98);
    preset = (GameE1280TrailPreset *)(D_8009FBF0 + state[0x38] * 0x24);
    style.mode = 0;
    style.first = 1;
    style.second = 0x160600;
    style.texture = 3;
    style.scale = 0x10;
    style.primary = 0x80;
    style.secondary = 0x20;
    style.colorMode = 0;
    style.alphaMode = 9;
    header.flags = 1;
    parameters.texture = 6;
    parameters.color = state[0x24];
    parameters.flags = 8;
    parameters.alpha = (s8)*(s16 *)(state + 0x26);
    header.position = *(Vec3f *)((u8 *)arg0 + 0x10);
    do {
        speed = func_150ADA68() * preset->speedRange + preset->speed;
        angle1 = func_150ADA20() % 256;
        angle2 = func_150ADA20() % 256;
        cosine1 = func_151423D8(angle1 - 0x40);
        sine1 = func_151423D8(angle1);
        cosine2 = func_151423D8(angle2 - 0x40);
        sine2 = func_151423D8(angle2);
        x = *(f32 *)(state + 0) + preset->radius * sine2 * cosine1;
        y = *(f32 *)(state + 4) - preset->radius * cosine2;
        z = *(f32 *)(state + 8) + preset->radius * sine2 * sine1;
        header.capacity = func_150ADA20() % (u32)(preset->capacityRange + 1) + preset->capacity;
        header.life = func_150ADA20() % (u32)(preset->lifeRange + 1) + preset->life;
        parameters.width = func_150ADA68() * preset->widthRange + preset->width;
        parameters.gravity = func_150ADA68() * preset->gravityRange + preset->gravity;
        parameters.velocity.x = speed * x;
        parameters.velocity.y = speed * y;
        parameters.velocity.z = speed * z;
        func_15147DA0(&header, &parameters, 0, 1, 7, 0, 0, 0, 0, 0, 0,
                     &style, 0, *(u8 *)((u8 *)arg0 + 0xC), *(u8 *)((u8 *)arg0 + 1));
        *(f32 *)(state + 0x54) -= 1.0f;
    } while (*(f32 *)(state + 0x54) > 1.0f);
}
void func_150B538C(void *arg0, s32 arg1, u8 arg2) {
    if (arg2 == 5) {
        func_150B5060(arg0);
    }
}
