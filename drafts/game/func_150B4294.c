// func_150B4294 (src/game/game_E1280.c): stage 6: full=4 text=4 reloc=0 shape=0; only 4x 'addu v0,s3,tN' operand order in loop entry updates (target base-first). Rule: named local diff = target4C - start40 (ilod in sum -> var web coloured before expression cands; replaces padA FAKE, frame 0xA0) + deltaStep = frameDelta * inverse (frameDelta ilod cand coloured f0, invisible) + second start40 read (ilod cand f12 invisible) => inverse f2, diff f14, counter ilod f16 like target; compares respelled head==capacity, head==tail, tail==capacity. (u8*)entries+head*0x24 respell regresses FP.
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
            entry = &entries[arg0->head];
            entry->velocity10 = entry->velocity10 + state->gravity * delta;
            entry = &entries[arg0->head];
            entry->position.x = entry->position.x + entry->velocityC * delta;
            entry = &entries[arg0->head];
            entry->position.y = entry->position.y + entry->velocity10 * delta;
            entry = &entries[arg0->head];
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
