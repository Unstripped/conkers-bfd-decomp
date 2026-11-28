// func_150D8FAC (src/game/game_105FC0.c): stage 3: full=106 text=112 reloc=4 shape=78 (310 vs 308 insns, frame 0x118 vs 0x110); R5C round5: block-scoped 'u16 flags = owner->sub->flags' (R5CFx prefix) fixed int ring phase + lhu v0 colouring (first temps t6 t5 t5 t7 now match target); left: frame +8 (3 extra unused temp words between int spills and FP spills), step f2 vs f16 and dvel products f12/f14/f16 vs f2/f12/f14 (step cand bit 153 adj 3.667 coloured before dvel products 217/220/223), early addiu: target v1=timer+32 early/v0=timer+20 in ratio block (swapping curPos/curVel copy order gives that but changes copy order), limit load order in flags arms
typedef struct R5CFxSub {
    u8 pad0[0x78];
    u8 mode;
    u8 pad79[0x11];
    u16 flags;
} R5CFxSub;
typedef struct R5CFxOwner {
    s32 active;
    u8 pad4[0x37];
    u8 kind;
    u8 pad3C[0x18E];
    u8 count;
    u8 pad1CB[0x151];
    R5CFxSub *sub;
} R5CFxOwner;
typedef struct R5CFxTimer {
    R5CFxOwner *owner;
    u8 kind;
    u8 pad5[0xF];
    Vec3f pos;
    Vec3f vel;
    f32 time;
    u8 pad30[4];
    f32 ratio;
    u8 pad38[4];
    f32 scale;
    u8 pad40[0xC];
    u8 flags;
} R5CFxTimer;
typedef struct R5CFxRecord {
    Vec3f pos;
    Vec3f vel;
    f32 pad18;
    u8 alpha;
    u8 pad1D[3];
    f32 pad20;
} R5CFxRecord;
typedef struct R5CFxState {
    u8 pad0[0x10];
    Vec3f origin;
    u8 pad1C[9];
    u8 capacity;
    u8 pad26[6];
    s8 mode;
    s8 stop;
    s8 current;
    u8 pad2F[0x65];
    R5CFxRecord *samples;
    R5CFxTimer *timer;
} R5CFxState;
extern f32 D_800A0B54;
extern f32 D_800A0B58;
extern f32 D_800A0B5C;
extern f32 D_800A0B60;
extern f32 D_800A0B64;

s32 func_150D8FAC(R5CFxState *arg0) {
    R5CFxTimer *timer;
    R5CFxRecord *samples;
    R5CFxOwner *owner;
    Vec3f pos;
    Vec3f vel;
    f32 mx;
    f32 my;
    f32 mz;
    f32 step;
    f32 dz;
    f32 dy;
    f32 dx;
    Vec3f dvel;
    Vec3f curPos;
    Vec3f curVel;

    timer = arg0->timer;
    samples = arg0->samples;
    owner = timer->owner;
    if (owner->sub->mode != 3 || owner->count <= 0) {
        func_150D8E1C(arg0);
    }
    if (owner->active == 0 || owner->kind != timer->kind) {
        return 0;
    }
    func_150D8B10(owner, &pos);
    func_150D8B3C(owner, &vel);
    arg0->origin = pos;
    if (timer->flags & 1) {
        u16 flags;

        flags = owner->sub->flags;
        if (flags & 0x2000) {
            f32 limit;

            limit = D_800A0B54;
            timer->scale += D_800A0B58 * frameDelta;
            if (limit < timer->scale) {
                timer->scale = limit;
            }
        } else {
            f32 limit;

            limit = D_800A0B5C;
            timer->scale -= D_800A0B60 * frameDelta;
            if (timer->scale < limit) {
                timer->scale = limit;
            }
        }
    }
    timer->ratio += D_800A0B64 * frameDelta;
    if (1.0f < timer->ratio) {
        f32 time;
        f32 inv;
        R5CFxRecord *rec;
        Vec3f *posp;
        Vec3f *velp;

        posp = &timer->pos;
        velp = &timer->vel;
        curPos = *posp;
        time = timer->time + frameDelta;
        inv = 1.0f / timer->ratio;
        curVel = *velp;
        dx = pos.x - timer->pos.x;
        dy = pos.y - timer->pos.y;
        dz = pos.z - timer->pos.z;
        dvel.x = vel.x - timer->vel.x;
        dvel.y = vel.y - timer->vel.y;
        dvel.z = vel.z - timer->vel.z;
        mx = dx * inv;
        my = dy * inv;
        mz = dz * inv;
        step = time * inv;
        do {
            rec = &samples[arg0->current];
            rec->pos = curPos;
            rec->vel.x = timer->scale * curVel.x;
            rec->vel.y = timer->scale * curVel.y;
            rec->vel.z = timer->scale * curVel.z;
            rec->pad18 = 0.0f;
            rec->alpha = 0xFF;
            rec->pad20 = 0.0f;
            func_150D8D84(&rec->pos, &rec->vel, time);
            arg0->current++;
            time -= step;
            if (arg0->capacity == arg0->current) {
                arg0->current = 0;
            }
            arg0->mode++;
            if (arg0->stop == arg0->current) {
                arg0->stop++;
                if (arg0->capacity == arg0->stop) {
                    arg0->stop = 0;
                }
                arg0->mode--;
            }
            curPos.x += mx;
            curPos.y += my;
            curPos.z += mz;
            curVel.x += dvel.x * inv;
            curVel.y += dvel.y * inv;
            curVel.z += dvel.z * inv;
            timer->ratio -= 1.0f;
        } while (1.0f < timer->ratio);
        *posp = curPos;
        *velp = curVel;
        timer->time = time;
    }
    return 1;
}
