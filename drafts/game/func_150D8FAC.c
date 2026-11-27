// func_150D8FAC (src/game/game_105FC0.c): stage 3: full=142 text=142 reloc=0 shape=68 (frame 0x118 vs 0x110, 309 vs 308 insns); mx/my/mz + mvx/mvy/mvz named f32 locals (declared in that order, step last) reproduce fs3-5 / f2,f12,f14 / f16 colouring and spill slots; left: t-ring phase +1 from the first temp, FP ring phase, early addiu s4/v1 hoist of &curPos/&timer->vel, bne operand order, loop-tail bc1t vs bc1tl
extern f32 frameDelta;
typedef struct T2AFxSub {
    u8 pad0[0x78];
    u8 mode;
    u8 pad79[0x11];
    u16 flags;
} T2AFxSub;
typedef struct T2AFxOwner {
    s32 active;
    u8 pad4[0x37];
    u8 kind;
    u8 pad3C[0x18E];
    u8 count;
    u8 pad1CB[0x151];
    T2AFxSub *sub;
} T2AFxOwner;
typedef struct T2AFxTimer {
    T2AFxOwner *owner;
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
} T2AFxTimer;
typedef struct T2AFxRecord {
    Vec3f pos;
    Vec3f vel;
    f32 pad18;
    u8 alpha;
    u8 pad1D[3];
    f32 pad20;
} T2AFxRecord;
typedef struct T2AFxState {
    u8 pad0[0x10];
    Vec3f origin;
    u8 pad1C[9];
    u8 capacity;
    u8 pad26[6];
    s8 mode;
    s8 stop;
    s8 current;
    u8 pad2F[0x65];
    T2AFxRecord *samples;
    T2AFxTimer *timer;
} T2AFxState;
extern f32 D_800A0B54;
extern f32 D_800A0B58;
extern f32 D_800A0B5C;
extern f32 D_800A0B60;
extern f32 D_800A0B64;

s32 func_150D8FAC(T2AFxState *arg0) {
    T2AFxTimer *timer;
    T2AFxRecord *samples;
    T2AFxOwner *owner;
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
    f32 limit;
    f32 time;
    f32 inv;
    T2AFxRecord *rec;
    Vec3f *posp;
    Vec3f *velp;
    f32 mvx;
    f32 mvy;
    f32 mvz;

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
    posp = &timer->pos;
    arg0->origin = pos;
    if (timer->flags & 1) {
        if (owner->sub->flags & 0x2000) {
            limit = D_800A0B54;
            timer->scale += D_800A0B58 * frameDelta;
            if (limit < timer->scale) {
                timer->scale = limit;
            }
        } else {
            limit = D_800A0B5C;
            timer->scale -= D_800A0B60 * frameDelta;
            if (timer->scale < limit) {
                timer->scale = limit;
            }
        }
    }
    velp = &timer->vel;
    timer->ratio += D_800A0B64 * frameDelta;
    if (1.0f < timer->ratio) {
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
        mvx = dvel.x * inv;
        mvy = dvel.y * inv;
        mvz = dvel.z * inv;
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
            curVel.x += mvx;
            curVel.y += mvy;
            curVel.z += mvz;
            timer->ratio -= 1.0f;
        } while (1.0f < timer->ratio);
        *posp = curPos;
        *velp = curVel;
        timer->time = time;
    }
    return 1;
}
