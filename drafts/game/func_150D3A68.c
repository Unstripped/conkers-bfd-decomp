// func_150D3A68 (src/game/game_100810.c): stage 5: full=7 text=7 reloc=0 shape=5; frame 0x88 + regs match (index reused for sample address, position = &arg0->position expression, light ternary, track-then-samples order); remaining: beq operand order v0,a1 vs a1,v0 at the two track->state != oldState tests, and two eager 'lw t0,0x84(sp)' reload placements (after func_15143E64 and before the final b)
typedef struct Game100810Beam {
    u8 pad0[0x34];
    Vec3f start;
    Vec3f end;
    u8 pad4C[0xC];
    s32 flags;
} Game100810Beam;

typedef struct Game100810Track {
    u8 *id;
    u8 slot, state;
    u8 pad6[2];
    void *handle;
    Game100810Beam *beams[2];
    f32 field14, field18;
} Game100810Track;

typedef struct Game100810Sample {
    Vec3f position;
    f32 length;
    f32 weight;
} Game100810Sample;

typedef struct Game100810Follower {
    u8 pad0, field01;
    u8 pad2[0xA];
    u8 field0C;
    u8 pad0D[3];
    Vec3f position;
    u8 pad1C[2];
    u16 flags;
    u8 pad20[5];
    u8 capacity;
    u8 pad26[6];
    s8 count, head, tail;
    u8 pad2F[0x65];
    Game100810Sample *samples;
    Game100810Track *track;
} Game100810Follower;

extern s32 frameTicks;
extern u8 actors;
extern void **D_800BE728;
extern f32 D_800A0A04;
extern f32 D_800A0A08;
extern f32 D_800A0A0C;
extern Vec3f D_800A5480;
void func_150D4D58(Vec3f *arg0, Vec3f *arg1, f32 arg2, u8 arg3, s32 arg4);

s32 func_150D3A68(Game100810Follower *arg0) {
    Game100810Track *track;
    Game100810Sample *samples;
    u8 *actor;
    s32 handle;
    Vec3f previous;
    Vec3f delta;
    f32 length;
    Vec3f direction;
    f32 *light;
    s32 oldState;
    s32 index;
    s32 lean;
    u8 *velocity;

    track = arg0->track;
    samples = arg0->samples;
    actor = track->id;
    handle = (s32)track->handle;
    if (*(s32 *)actor == 0 || track->slot != actor[0x3B]) {
        return 0;
    }
    if (frameTicks > 0) {
        previous = arg0->position;
        switch (func_150D4AE0(&arg0->position.x, &direction.x, actor, handle)) {
        case 0:
            if (track->beams[0] != NULL) {
                track->beams[0]->flags &= ~2;
            }
            if (track->beams[1] != NULL) {
                track->beams[1]->flags &= ~2;
            }
            arg0->flags &= ~4;
            return 1;
        case 1:
            if (!(arg0->flags & 4)) {
                previous = arg0->position;
            }
            arg0->flags |= 4;
            if (track->beams[0] != NULL) {
                track->beams[0]->start = arg0->position;
                track->beams[0]->end = direction;
                track->beams[0]->flags &= ~4;
                track->beams[0]->flags |= 2;
            }
            if (track->beams[1] != NULL) {
                track->beams[1]->start = arg0->position;
                track->beams[1]->end = direction;
                track->beams[1]->flags &= ~4;
                track->beams[1]->flags |= 2;
            }
            break;
        case 2:
            if (!(arg0->flags & 4)) {
                previous = arg0->position;
            }
            arg0->flags |= 4;
            if (track->beams[0] != NULL) {
                track->beams[0]->flags &= ~2;
            }
            if (track->beams[1] != NULL) {
                track->beams[1]->flags &= ~2;
            }
            break;
        default:
            break;
        }
        delta.x = arg0->position.x - previous.x;
        delta.y = arg0->position.y - previous.y;
        delta.z = arg0->position.z - previous.z;
        {
            length = func_15143E64(&delta);
            index = arg0->tail * 0x14 + (s32)samples;
            ((Game100810Sample *)index)->position = arg0->position;
            ((Game100810Sample *)index)->length = length;
            ((Game100810Sample *)index)->weight = 100.0f;
        }
        arg0->tail++;
        if (arg0->tail == arg0->capacity) {
            arg0->tail = 0;
        }
        arg0->count++;
        if (arg0->tail == arg0->head) {
            arg0->head++;
            if (arg0->head == arg0->capacity) {
                arg0->head = 0;
            }
            arg0->count--;
        }
        if (*(u8 **)(actor + 0x31C) != NULL) {
            light = (track->beams[1] != NULL) ? (f32 *)((u8 *)track->beams[1] + 0x170) : NULL;
            oldState = track->state;
            if (*(*(u8 **)(actor + 0x31C) + 0x84) != 0) {
                if (*(f32 *)(actor + 0x44) > 6.0f) {
                    track->state = 0;
                } else if (*(f32 *)(actor + 0x44) > 3.0f) {
                    track->state = 1;
                } else {
                    track->state = 2;
                }
            } else {
                index = ((actor - &actors) / 0x32C) & 0xFF;
                if (index >= 4) {
                    track->state = 1;
                } else {
                    lean = *(s8 *)((u8 *)D_800BE728[index] + 3);
                    if (lean >= 0x15) {
                        track->state = 0;
                    } else if (lean < -0x14) {
                        track->state = 2;
                    } else {
                        track->state = 1;
                    }
                }
            }
            if (track->state == 0) {
                if (light != NULL) {
                    light[1] = D_800A0A04;
                }
                track->field18 = 50.0f;
                if (track->state != oldState) {
                    if (func_1515C0F8((struct Game1890A0State *)actor, &velocity) == 0) {
                        velocity = (u8 *)&D_800A5480;
                    }
                    func_150D4D58(&arg0->position, (Vec3f *)velocity, *(f32 *)(actor + 0x40), arg0->field0C, arg0->field01);
                }
            } else if (track->state == 2) {
                if (light != NULL) {
                    light[1] = D_800A0A08;
                }
                track->field18 = 10.0f;
                if (track->state != oldState) {
                }
            } else {
                track->field18 = 20.0f;
                if (light != NULL) {
                    light[1] = 1.0f;
                }
            }
        }
    }
    track->field14 = track->field14 + (track->field18 - track->field14) * D_800A0A0C;
    return 1;
}
