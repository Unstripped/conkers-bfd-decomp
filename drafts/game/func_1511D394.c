// func_1511D394 (src/game/game_1483E0.c): stage 6: full=2 text=2 reloc=0 shape=0; frame/slots/uopt regs/schedule all match; only diff: target 'lhu v0,4(t0); sra t6,v0,8' vs ours 'lhu t5,4(t0); sra t6,t5,8' (angle load). '& 0xFFFF' (FAKE) on angle fixes the ugen ring shift but as1 renames the load to t5; plain 'angle = target->angle' keeps v0 but leaves ring offset by one (full=71). Need a construct where ugen loads into a ring temp then moves into angle's v0 (Q0374). Tried casts (u16)/(u32)/(s32), embedded assignment, comma, s16 views, else/NULL statement orders, loop1 spellings: none.
typedef struct M1483E0Pulse {
    f32 scale;
    f32 step;
    u16 offset;
    u16 amplitude;
    u8 phase_add;
    u8 padD;
    u16 t_amplitude;
    u8 phase_base;
    u8 phase;
    u8 pad12[2];
} M1483E0Pulse;

typedef struct M1483E0PulseTarget {
    u8 pad0[4];
    u16 angle;
} M1483E0PulseTarget;

typedef struct M1483E0PulseMesh {
    u8 pad00[0x16];
    u16 count;
    u8 pad18[8];
    Game1483E0UvVertex *buffers[2];
    Game1483E0UvVertex *source;
    u8 pad2C[0x10];
    s32 flags;
    u8 pad40[0x3C];
    s16 *coords;
    f32 velocity;
    f32 position;
    u8 pad88[2];
    u8 alpha;
} M1483E0PulseMesh;

extern M1483E0Pulse D_80089444[];

void func_1511D394(M1483E0PulseMesh *arg0) {
    M1483E0PulseTarget *target;
    void *object;
    s32 other;
    u8 phase_add;
    f32 t_scale;
    f32 s_scale;
    f32 diff;
    s32 s_offset;
    s32 amplitude;
    s32 offset;
    s32 t_delta;
    s32 i;
    s16 *coords;
    M1483E0Pulse *pulse;
    f32 scale;
    s32 first;
    s32 pad34;
    f32 step;
    s32 angle;
    s32 id;

    id = arg0->flags & 0xFF;
    object = func_151149AC(id);
    if (object == NULL) {
        return;
    }
    target = *(M1483E0PulseTarget **)((u8 *)object + 0x7C);
    if (target == NULL) {
        return;
    }
    pulse = &D_80089444[(arg0->flags >> 8) & 0xFF];
    amplitude = pulse->amplitude;
    offset = pulse->offset;
    phase_add = pulse->phase_add;
    scale = pulse->scale;
    step = pulse->step;
    t_delta = pulse->t_amplitude;
    if (arg0->coords == NULL) {
        arg0->coords = coords = func_10003C40(arg0->count * 2, 1, 0, 0);
        for (i = 0; i < arg0->count; i++) {
            coords[i] = arg0->source[i].s;
        }
        i = 0;
        pulse->phase = 0;
        first = 1;
    } else {
        coords = arg0->coords;
        first = 0;
        i = 0;
    }
    angle = target->angle & 0xFFFF;
    s_scale = (func_150489B0((angle >> 8) + phase_add) + 1.0f) * 0.5f;
    t_scale = (func_15048A40((angle >> 8) + phase_add) + 0.5f) * 0.5f;
    if (first) {
        arg0->position = s_scale;
        arg0->velocity = 0.0f;
    } else {
        diff = (s_scale - arg0->position) * scale;
        if (diff > 0.0f) {
            arg0->velocity += step;
            if (diff < arg0->velocity) {
                arg0->velocity = diff;
            }
        } else {
            arg0->velocity -= step;
            if (arg0->velocity < diff) {
                arg0->velocity = diff;
            }
        }
        arg0->position += arg0->velocity;
    }
    s_offset = arg0->position * amplitude;
    s_offset += offset;
    t_delta = t_delta * t_scale;
    if (arg0->buffers[D_800BE9C0][0].t > 0x800) {
        t_delta -= 0x800;
    }
    for (i = 0; i < arg0->count; i++) {
        arg0->buffers[D_800BE9C0][i].s = coords[i] - s_offset;
        other = D_800BE9C0 == 0;
        arg0->buffers[D_800BE9C0][i].t = arg0->buffers[other][i].t + t_delta;
    }
    pulse->phase += D_800BE9E4 * 2;
    arg0->alpha = (func_150489B0(pulse->phase + pulse->phase_base) + 1.0f) * 0.5f * 205.0f + 50.0f;
}
