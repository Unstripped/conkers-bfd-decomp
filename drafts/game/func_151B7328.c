// func_151B7328 (src/game/game_1E37D0.c): stage 6: full=3 text=3 reloc=0 shape=0 (D8BQ, base f74181a2, park unchanged). D8 lever pass, all no change (only diff still 'lw a3,0xD0(sp)' for v1 after the first memcpy): struct holder {state} (same uopt candidate as the scalar), pointer-local scope for state+0x10, final store through *((T **)&initial - 1) (uopt folds the ilod into a lod of state's location, so it is still a state use: state's LR still reaches the end), s64-returning second memcpy (v1 is not added to bb3's forbidden set). Dead reads in bb3 make the whole LR s0 (+frame). Memory-resident state (state[1]) with the assignment-in-arg form loads state once in bb3 into a ugen ring temp (t1) and shrinks the frame by 8: the target's a3 is a coloured candidate carrying the memcpy a0 hint, so the target's state LR ended at bb3 while the end read 0xD0 (D6N/D7D rule). as1 levers (scopes, .loc ties, statement order) cannot touch it: it is a uopt split decision. Stop.
typedef struct Game1E37D0RingConfig {
    Vec3f position;
    s16 lifetime, count;
    s32 flags;
    s8 mode, kind;
} Game1E37D0RingConfig;

typedef struct Game1E37D0FourChoices {
    s32 values[4];
} Game1E37D0FourChoices;

extern Vec3f D_800A5480;
extern Game1E37D0FourChoices D_800AA460;
extern f32 D_800AA480;

Game1E37D0RingObject *func_151B7328(void *arg0, u8 arg1, u32 arg2, u8 arg3, s32 arg4) {
    s32 flags;
    Game1E37D0RingConfig config;
    Game1E37D0RingObject *result;
    Game1E37D0RingState initial;
    Game1E37D0RingState *state;
    Game1E37D0ParticleSpawn packet;
    Game1E37D0FourChoices choices;

    initial.linked = 0;
    *(s32 *)initial.pad4 = 0;
    initial.selector = arg1;
    config.kind = 0x14;
    config.position = D_800A5480;
    config.lifetime = 0x12C;
    config.count = 0x14;
    config.flags = 0x10;
    config.mode = 2;
    result = func_15147A80(&config, (void *)(arg2 + 0x10), 0x14, 0, 0xE, 0xE,
                           0, 0, 0, arg3, arg4);
    if (result != 0) {
        state = result->state;
        func_10022EC0(state, &initial, 0xC);
        *(void **)state->pad4 = (u8 *)state + 0x10;
        func_10022EC0((u8 *)state + 0x10, arg0, arg2);
        if (D_8008FB90[arg1](result, &result->position) == 0) {
            effectNodeDestroy(result);
            return 0;
        }
        choices = D_800AA460;
        packet.kind = choices.values[randomU32() & 3];
        packet.texture = 0x1303;
        packet.code = 0x200005;
        packet.zero4 = 0;
        packet.lifetime = 0x12C;
        packet.zeroC = 0;
        packet.zero10 = 0;
        packet.colors[0] = 0xFF;
        packet.colors[1] = 0xFF;
        packet.colors[2] = 0xFF;
        packet.colors[3] = 0xFF;
        packet.colors[4] = 0xFF;
        packet.colors[5] = 0xFF;
        packet.colors[6] = 0xFF;
        packet.colors[7] = 0xFF;
        packet.alpha = 0xFF;
        packet.sizeX = packet.sizeY = randomUnitFloat() * 800.0f + D_800AA480;
        *(Vec3f *)packet.position = config.position;
        *(Vec3f *)packet.velocity = D_800A5480;
        *(Vec3f *)packet.acceleration = D_800A5480;
        packet.width = 1;
        packet.height = 0xFF;
        packet.duration = 1;
        packet.zero54 = 0.0f;
        packet.scale = 1.0f;
        flags = ((randomU32() & 1) ? 0x40 : 0) | ((randomU32() & 1) ? 0x80 : 0);
        packet.flags = flags | 0x8000 | 0x4000 | 0x40000;
        packet.mode0 = 6;
        packet.mode1 = 5;
        packet.negative0 = -1;
        packet.negative1 = -1;
        packet.negative2 = -1;
        packet.zero65 = 0;
        packet.field5C = 0;
        packet.pad66[0] = 0xFF;
        state->linked = func_15130280(&packet, 1, 0, 0, arg3, arg4);
    }
    return result;
}
