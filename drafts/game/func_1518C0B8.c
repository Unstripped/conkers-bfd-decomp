// func_1518C0B8 (src/game/game_1B9210.c): stage 3: full=17 text=17 reloc=0 shape=7; text 2960 vs 2976 bytes (4 nops missing: sqrt arm lacks nop before b; else-arm FP schedule differs; tail++/num++ lb t7/t8 order). Matches: frame 0x60, int regs recs=v0 state=v1 link=a1 p=a2 i=a3 (assign recs,state,link,p,i consecutively), FP f0 zero (literal 0.0f x6, len2 != 0 int zero), dx=0x20 dz=0x1C inv=4; remaining stack diff turn 0x14 vs 0x10 (a pad shifts frame to 0x68). Source: locals a,b,len2,dirX,dirZ,angle/step,sumX,dx,dz,invDelta,turn,inv function-scope (each a frame word)
typedef struct T1A2Vec3 {
    f32 x;
    f32 y;
    f32 z;
} T1A2Vec3;

typedef struct T1A2Actor {
    s32 first;
    u8 pad4[0x37];
    u8 field3B;
    u8 pad3C[0x170];
    s16 offsets[3];
    u8 pad1B2[6];
    s8 stickX;
    u8 pad1B9;
    s8 stickY;
    u8 pad1BB[0x19];
    s32 field1D4;
} T1A2Actor;

typedef struct T1A2Owner {
    u8 pad0[0x24];
    T1A2Actor *actor;
    u8 field28;
    u8 pad29[0xB];
    f32 fx[2];
    f32 fz[2];
} T1A2Owner;

typedef struct T1A2Rec {
    T1A2Vec3 pos;
    f32 w;
    u16 angle;
    u8 pad12[2];
} T1A2Rec;

typedef struct T1A2Link {
    T1A2Owner *owner;
    s8 index;
} T1A2Link;

typedef struct T1A2State {
    u8 pad0[4];
    f32 f4;
    u8 pad8[4];
    f32 fC;
    f32 f10;
    u8 pad14[4];
    u8 flags18;
    u8 pad19[7];
    u8 field20;
    u8 pad21[0x27];
    T1A2Link link;
    T1A2Vec3 points[1];
} T1A2State;

typedef struct T1A2Obj {
    u8 pad0[0x25];
    u8 count;
    u8 pad26[6];
    s8 num;
    s8 head;
    s8 tail;
    u8 pad2F[0x65];
    T1A2Rec *recs;
    T1A2State *state;
} T1A2Obj;

extern f32 frameDelta;
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

s32 func_1518C0B8(T1A2Obj *arg0) {
    T1A2Rec *recs;
    T1A2State *state;
    T1A2Link *link;
    T1A2Vec3 *p;
    s32 i;
    T1A2Vec3 target;
    f32 a;
    f32 b;
    f32 len2;
    f32 dirX;
    f32 dirZ;
    u16 angle;
    u16 step;
    f32 sumX;
    f32 dx;
    f32 dz;
    f32 invDelta;
    f32 turn;
    f32 inv;

    recs = arg0->recs;
    state = arg0->state;
    link = &state->link;
    p = state->points;
    i = arg0->head;
    if (state->link.owner->actor == 0 || link->owner->actor->first == 0 || link->owner->actor->field1D4 == 0 ||
        link->owner->actor->field3B != link->owner->field28) {
        return 0;
    }
    target.x = (f32)*(s16 *)((u8 *)link->owner->actor + link->index * 6 + 0x1AC);
    target.y = (f32)*(s16 *)((u8 *)link->owner->actor + link->index * 6 + 0x1AE);
    target.z = (f32)*(s16 *)((u8 *)link->owner->actor + link->index * 6 + 0x1B0);
    a = (f32)link->owner->actor->stickX * 0.00390625f;
    b = (f32)link->owner->actor->stickY * 0.00390625f;
    len2 = a * a + b * b;
    if (len2 != 0) {
        inv = 1.0f / sqrtf(len2);
        dirX = a * inv;
        dirZ = b * inv;
    } else {
        dirX = 0.0f;
        dirZ = 0.0f;
    }
    while (i != arg0->tail) {
        recs[i].w -= state->f10 * frameDelta;
        p[i].x += state->f4 * frameDelta;
        p[i].y += recs[i].w;
        p[i].z += state->fC * frameDelta;
        recs[i].pos.x = target.x + p[i].x * dirZ + p[i].z * dirX;
        recs[i].pos.y = p[i].y + target.y;
        recs[i].pos.z = target.z + p[i].z * dirZ - p[i].x * dirX;
        i++;
        if (i == arg0->count) {
            i = 0;
        }
    }
    if (arg0->num < arg0->count - 1) {
        angle = 0;
        step = 0;

        if (arg0->num != 0) {
            step = 0x1000 / arg0->num;
        }
        recs[arg0->tail].pos = target;
        recs[arg0->tail].w = 0.0f;
        p[arg0->tail].x = 0.0f;
        p[arg0->tail].y = 0.0f;
        p[arg0->tail].z = 0.0f;
        arg0->tail++;
        arg0->num++;
        if (arg0->count == arg0->tail) {
            arg0->tail = 0;
        }
        i = arg0->head;
        while (i != arg0->tail) {
            recs[i].angle = angle;
            i++;
            angle += step;
            if (i == arg0->count) {
                i = 0;
            }
        }
        return 1;
    }
    {
        invDelta = 1.0f / frameDelta;
        sumX = state->f4 * dirZ + state->fC * dirX;
        turn = state->fC * dirZ - state->f4 * dirX;
        dx = (target.x - link->owner->fx[link->index]) * invDelta;
        dz = (target.z - link->owner->fz[link->index]) * invDelta;

        state->f4 = sumX + dx;
        state->fC = turn + dz;
        if (state->flags18 & 0x17) {
            state->field20 = 3;
        } else {
            state->field20 = 2;
        }
    }
    return 1;
}
