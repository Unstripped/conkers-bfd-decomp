// func_15199C34 (src/game/effects/characterflamethrower.c): from .scratch/FxCf9C34/func_15199C34_best.c
typedef struct FxCf9C34Link {
    char pad0[0x1AA];
    s16 count;
} FxCf9C34Link;

typedef struct FxCf9C34Aux {
    char pad0[0x23D];
    u8 shift;
} FxCf9C34Aux;

typedef struct FxCf9C34Identity {
    s32 unk0;
    char pad4[0x10];
    Vec3f position;
    char pad20[0x1B];
    u8 unk3B;
    char pad3C[0x38];
    u8 flags74;
    char pad75[0x15F];
    u8 *joints;
    char pad1D8[0x140];
    FxCf9C34Aux *aux;
    FxCf9C34Link *link;
} FxCf9C34Identity;

typedef struct FxCf9C34State {
    FxCf9C34Identity *identity;
    u8 generation;
    u8 joint;
    char pad6[2];
    Vec3f anchor08;
    Vec3f anchor14;
    f32 gravity;
    f32 rate;
    char pad28[4];
    f32 value;
    f32 growth;
    char pad34[6];
    u8 alpha;
    char pad3B[0x55];
    Vec3f anchor90;
    f32 fieldA9C;
    f32 fieldAA0;
    s32 fieldA4;
    s32 fieldA8;
    s16 lifeBase;
    s16 lifeRange;
    f32 sizeBase;
    f32 sizeRange;
    f32 scaleBase;
    f32 scaleRange;
    f32 angleRange;
    f32 growthBase;
    f32 growthRange;
    s16 alphaBase;
    s16 alphaRange;
    s16 tintA;
    s16 tintB;
    Vec3f anchorD4;
    f32 fieldE0;
    f32 fieldE4;
    s16 fadeBase;
    s16 fadeRange;
    s16 lifeBaseB;
    s16 lifeRangeB;
    f32 sizeBaseB;
    f32 sizeRangeB;
    f32 scaleBaseB;
    f32 scaleRangeB;
    f32 angleRangeB;
    f32 growthBaseB;
    f32 growthRangeB;
    s16 shortA;
    s16 shortB;
    Vec3f prevA;
    Vec3f prevB;
    f32 prevT;
    f32 accum;
    char pad130[8];
    f32 accumA;
    f32 accumB;
    char pad140[4];
    f32 texture;
    char pad148[8];
    u8 flags150;
    s8 counter;
    s16 timer;
} FxCf9C34State;

typedef struct FxCf9C34Slot {
    Vec3f position;
    Vec3f direction;
    f32 value;
    f32 length;
    u8 alpha;
    u8 pad21[3];
    f32 texture;
} FxCf9C34Slot;

typedef struct FxCf9C34Actor {
    u8 pad0;
    u8 flags01;
    char pad2[0xA];
    u8 flags0C;
    char pad0D[3];
    Vec3f position;
    char pad1C[9];
    u8 capacity;
    char pad26[6];
    s8 count;
    s8 tail;
    s8 head;
    char pad2F[0x65];
    FxCf9C34Slot *points;
    FxCf9C34State *state;
} FxCf9C34Actor;

typedef struct FxCf9C34Motion {
    f32 size;
    Vec3f velocity;
    f32 growth;
    f32 field14;
    u8 red, green, blue, alpha;
    s16 field1C, field1E;
} FxCf9C34Motion;

typedef struct FxCf9C34Packet {
    s32 word0;
    s32 word4;
    s16 kind;
    s16 life;
    s32 wordC;
    s32 word10;
    u8 color[7];
    u8 fade;
    u8 pad1C;
    u8 flags;
    s16 x, y, one;
    f32 unit;
    f32 a, b;
    Vec3f position;
    Vec3f zero;
    Vec3f velocity;
    f32 size;
    s32 word58;
    u8 pad5C[4];
    u8 tail[6];
    u8 pad66[0xA];
} FxCf9C34Packet;

typedef struct FxCf9C34Tail {
    u8 one;
    u8 pad1;
    s16 life;
    u8 flag;
    u8 bit;
    s8 mode;
    u8 pad7;
} FxCf9C34Tail;

void func_15145740(void *, void *, void *, void *, f32);
s32 func_15146078(void *, void *, void *);
void *func_151D8868(u8 *, s32, u8, s32);
extern f32 D_800A8AE0;
extern f32 D_800A8AE4;

s32 func_15199C34(FxCf9C34Actor *actor) {
    FxCf9C34State *state;
    FxCf9C34Slot *points;
    FxCf9C34Identity *identity;
    Vec3f pos;
    Vec3f endPos;
    Vec3f vec280;
    Vec3f vec274;
    s32 *in[4];
    s32 *out[4];
    Vec3f fwd;
    Vec3f up;
    f32 step;
    Vec3f deltaA;
    Vec3f deltaB;
    Vec3f a;
    Vec3f b;
    f32 inv;
    f32 t;
    f32 da1, da2, da3, db1, db2, db3;
    FxCf9C34Slot *slot;
    CharacterFlamethrowerBurstFlags flags;
    FxCf9C34Motion motion;
    CharacterFlamethrowerFullSpawn spawn;
    Vec3f dir;
    Vec3f basisA;
    Vec3f basisB;
    f32 cosv, sinv;
    f32 scale;
    FxCf9C34Packet packet;
    Vec3f dir2;
    Vec3f basisA2;
    Vec3f basisB2;
    f32 cos2, sin2;
    f32 scale2;
    FxCf9C34Tail tail;

    state = actor->state;
    points = actor->points;
    identity = state->identity;
    if (identity->unk0 == 0 || state->generation != identity->unk3B) {
        return 0;
    }
    if ((identity->flags74 & 0xF) == 0xF) {
        state->flags150 |= 0x10;
    } else {
        state->flags150 &= ~0x10;
    }
    if (identity->joints != 0) {
        in[0] = (s32 *)&state->anchor08;
        in[1] = (s32 *)&state->anchor14;
        in[2] = (s32 *)&state->anchor90;
        in[3] = (s32 *)&state->anchorD4;
        out[0] = (s32 *)&pos;
        out[1] = (s32 *)&endPos;
        out[2] = (s32 *)&vec280;
        out[3] = (s32 *)&vec274;
        func_15145EA4((s32 *)in, (s32 *)out, (s32)identity->joints + (state->joint << 6), 4);
        state->flags150 &= ~1;
    } else {
        func_15145740(identity, &fwd, &up, 0, 0.0f);
        pos.x = identity->position.x;
        pos.y = identity->position.y + 33.0f;
        pos.z = identity->position.z;
        endPos.x = fwd.x * D_800A8AE0 + pos.x;
        endPos.y = fwd.y * D_800A8AE0 + pos.y;
        endPos.z = fwd.z * D_800A8AE0 + pos.z;
        state->flags150 |= 1;
    }
    actor->position = pos;
    state->accum += state->rate * frameDelta;
    if (state->accum > 1.0f) {
        inv = 1.0f / state->accum;
        t = state->prevT + frameDelta;
        step = t * inv;
        a = state->prevA;
        b = state->prevB;
        deltaA.x = pos.x - state->prevA.x;
        deltaA.y = pos.y - state->prevA.y;
        deltaA.z = pos.z - state->prevA.z;
        deltaB.x = endPos.x - state->prevB.x;
        deltaB.y = endPos.y - state->prevB.y;
        deltaB.z = endPos.z - state->prevB.z;
        da1 = deltaA.x * inv;
        da2 = deltaA.y * inv;
        da3 = deltaA.z * inv;
        db1 = deltaB.x * inv;
        db2 = deltaB.y * inv;
        db3 = deltaB.z * inv;
        do {
            slot = &points[actor->head];
            slot->position = a;
            slot->direction.x = b.x - a.x;
            slot->direction.y = b.y - a.y;
            slot->direction.z = b.z - a.z;
            slot->length = 0.0f;
            slot->value = state->value;
            slot->alpha = state->alpha;
            slot->texture = state->texture;
            func_1519BE1C(&slot->position, &slot->direction, state->gravity, t);
            slot->value += state->growth * t;
            actor->head++;
            if (actor->capacity == actor->head) {
                actor->head = 0;
            }
            actor->count++;
            if (actor->tail == actor->head) {
                actor->tail++;
                if (actor->capacity == actor->tail) {
                    actor->tail = 0;
                }
                actor->count--;
            }
            a.y += da2;
            a.x += da1;
            a.z += da3;
            b.x += db1;
            b.y += db2;
            b.z += db3;
            t -= step;
            state->accum -= 1.0f;
        } while (state->accum > 1.0f);
        state->prevA = a;
        state->prevB = b;
        state->prevT = t;
    }
    if (identity->joints != 0 && (identity->flags74 & 0xF) != 0xF) {
        state->accumA += (func_150ADA68() * state->fieldAA0 + state->fieldA9C) * frameDelta;
        if (state->accumA > 1.0f) {
            flags.words[0] = 0;
            flags.words[1] = 0x200005;
            flags.words[2] = 0x1F0600;
            flags.words[3] = 3;
            flags.words[4] = 0x22;
            flags.words[5] = 0x80;
            flags.words[6] = 0x20;
            flags.callback = 0;
            flags.endCallback = 7;
            motion.field14 = D_800A8AE4;
            motion.red = 0x68;
            motion.green = 0xA;
            motion.blue = 0xFF;
            motion.field1C = state->tintA;
            motion.field1E = state->tintB;
            spawn.kind = 0x15;
            spawn.flags = 1;
            spawn.mode = -1;
            do {
                spawn.id = func_150ADA20() % (u32)(state->fieldA8 + 1) + state->fieldA4;
                spawn.lifetime = func_150ADA20() % (u32)(state->lifeRange + 1) + state->lifeBase;
                motion.size = func_150ADA68() * state->sizeRange + state->sizeBase;
                spawn.position.vector = pos;
                dir = vec280;
                dir.x -= spawn.position.vector.x;
                dir.y -= spawn.position.vector.y;
                dir.z -= spawn.position.vector.z;
                if (func_15146078(&dir, &basisA, &basisB) != 0) {
                    scale = func_150ADA68() * state->scaleRange + state->scaleBase;
                    func_15143874((s16)(func_150ADA20() & 0xFF), func_150ADA68() * state->angleRange, &cosv, &sinv);
                    motion.velocity.x = (basisA.x * cosv + basisB.x * sinv + dir.x) * scale;
                    motion.velocity.y = (basisA.y * cosv + basisB.y * sinv + dir.y) * scale;
                    motion.velocity.z = (basisA.z * cosv + basisB.z * sinv + dir.z) * scale;
                    motion.growth = func_150ADA68() * state->growthRange + state->growthBase;
                    motion.alpha = (u8)(func_150ADA68() * state->alphaRange + state->alphaBase);
                    func_15147DA0(&spawn, &motion, 0, 1, 0, 0, 0, 0, 0, 0, 0, &flags, 0,
                                  actor->flags0C, actor->flags01);
                }
                state->accumA -= 1.0f;
            } while (state->accumA > 1.0f);
        }
    }
    if (identity->joints != 0 && (identity->flags74 & 0xF) != 0xF) {
        state->accumB += (func_150ADA68() * state->fieldE4 + state->fieldE0) * frameDelta;
        if (state->accumB > 1.0f) {
            packet.flags = 0x28;
            packet.kind = 0x2203;
            packet.word4 = 0x1F0600;
            packet.word0 = 0x200005;
            packet.wordC = 0;
            packet.word10 = 0;
            packet.color[0] = 0xFF;
            packet.color[1] = 0xFF;
            packet.color[2] = 0xFF;
            packet.color[3] = 0xFF;
            packet.color[4] = 0xFF;
            packet.color[5] = 0xFF;
            packet.color[6] = 0xFF;
            packet.position = pos;
            packet.zero.x = 0.0f;
            packet.zero.y = 0.0f;
            packet.zero.z = 0.0f;
            packet.x = state->shortA;
            packet.y = state->shortB;
            packet.one = 1;
            packet.unit = 1.0f;
            packet.word58 = 0xC207;
            packet.tail[0] = 6;
            packet.tail[1] = 8;
            packet.tail[2] = -1;
            packet.tail[3] = -1;
            packet.tail[4] = -1;
            packet.tail[5] = 0;
            do {
                packet.life = func_150ADA20() % (u32)(state->fadeRange + 1) + state->fadeBase;
                packet.fade = func_150ADA20() % (u32)(state->lifeRangeB + 1) + state->lifeBaseB;
                packet.a = packet.b = func_150ADA68() * state->sizeRangeB + state->sizeBaseB;
                dir2 = vec274;
                dir2.x -= packet.position.x;
                dir2.y -= packet.position.y;
                dir2.z -= packet.position.z;
                if (func_15146078(&dir2, &basisA2, &basisB2) != 0) {
                    scale2 = func_150ADA68() * state->scaleRangeB + state->scaleBaseB;
                    func_15143874((s16)(func_150ADA20() & 0xFF), func_150ADA68() * state->angleRangeB, &cos2, &sin2);
                    packet.velocity.x = (basisA2.x * cos2 + basisB2.x * sin2 + dir2.x) * scale2;
                    packet.velocity.y = (basisA2.y * cos2 + basisB2.y * sin2 + dir2.y) * scale2;
                    packet.velocity.z = (basisA2.z * cos2 + basisB2.z * sin2 + dir2.z) * scale2;
                    packet.size = func_150ADA68() * state->growthRangeB + state->growthBaseB;
                    func_15130280(&packet, 1, 0, 0, actor->flags0C, actor->flags01);
                }
                state->accumB -= 1.0f;
            } while (state->accumB > 1.0f);
        }
    }
    state->counter += frameTicks;
    if (state->counter >= 0x3D) {
        if (state->identity != 0 && state->identity->link != 0) {
            state->identity->link->count++;
        }
        state->counter = 0;
    }
    if ((state->flags150 & 8) && identity->aux != 0) {
        state->timer -= frameTicks;
        if (state->timer < 0) {
            tail.one = 1;
            tail.life = func_150ADA20() % 0x15U + 0x14;
            tail.bit = 1 << identity->aux->shift;
            tail.flag = func_150ADA20() % 7U + 2;
            tail.mode = -1;
            func_151D8868(&tail.one, 0, actor->flags0C, actor->flags01);
            state->timer = func_150ADA20() % 0x15U + 0x78;
        }
    }
    return 1;
}
