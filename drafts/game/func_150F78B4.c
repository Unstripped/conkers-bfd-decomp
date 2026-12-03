// func_150F78B4 (src/game/game_124920.c): stage 3: full=186 text=174 reloc=10 shape=105 (unchanged; D8BI 2026-12-03 re-scored the stored draft against base 4a81b282 only, no new route tried: budget went to scriptEvalActorCondition (matched) and the 151DE8F0/150E4928 diagnoses). | stage 3: full=186 text=174 reloc=10 shape=105; frame 0x1C0 vs 0x1B8 (uopt temploc holes +2 words), same s0-s6/fs0-fs5 set, text size equal; first half matches except flags in v0 not v1 (named u32 passThrough=flags&4 gives andi v0,v1,4 like target but grows frame); loop constants are C literals 0.014285714f/8.318001f/0.467f/6.4814816f/4.712389f (D_800A1BC4..1BD4), 27.0/70.0/1.0 literals; owner/step/travel/remaining named, emitter ptr (no word)
typedef struct D2H2Emitter {
    u8 pad0[0x38];
    Vec3f hitPos;
    u8 pad44[0x24];
    f32 timer;
    f32 rate;
    u8 flags;
    u8 pad71[3];
    Vec3f first;
    Vec3f second;
    f32 accum;
    f32 age;
    f32 ageStep;
    Vec3f pos;
    Vec3f vel;
    s8 callback;
} D2H2Emitter;
typedef struct D2H2Obj {
    u8 pad0[1];
    u8 field1;
    u8 pad2[0xA];
    u8 fieldC;
    u8 padD[0x2B];
    Vec3f pos;
    Vec3f vel;
    u8 pad50[0x2C];
    void *owner;
    u8 pad80[8];
    u32 sound;
    u8 pad8C[0xE4];
    D2H2Emitter emitter;
} D2H2Obj;
typedef struct D2H2Hit {
    void *obj;
    f32 field4;
    Vec3f point;
    u8 field14[0xC];
    u8 field20[0x39];
    u8 kind;
    u8 tail[0x1E];
} D2H2Hit;
typedef struct D2H2Packet {
    u8 kind, field1;
    u16 mode;
    s16 lifetime;
    u8 pad6[2];
    s32 field8, fieldC;
    u8 r, g, b, a;
    f32 field14, field18;
    Vec3f position, velocity;
    f32 scaleX, scaleY, scaleZ;
    u32 flags;
    u8 alpha, field45, field46, field47;
    s32 field48;
    u8 field4C, pad4D[3];
    s32 field50, field54;
} D2H2Packet;
typedef struct D2H2Motion {
    Vec3f first, second;
    f32 phase, rate, amplitude, offset, scale;
} D2H2Motion;

extern f32 frameDelta;
extern u8 defaultVertexColors[];
void func_1000F9D4(s32, s32, s32, s32);
void func_15081690(void *, f32, f32, f32, f32, f32, f32, void *, f32, s32, s32, s32, s8, s32, s32);
void func_151D4DAC(void *, s32, void *, void *, void *, s32, s32, s32, s32);
void func_150F7F8C(void *, u8, s32);
void *func_1513D2F0(s32, s32, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);

s32 func_150F78B4(D2H2Obj *arg0) {
    void *owner;
    f32 step;
    s8 alive;
    D2H2Hit hit;
    f32 travel;
    D2H2Packet packet;
    D2H2Motion motion;
    f32 remaining;
    D2H2Emitter *emitter;



    alive = 1;
    owner = arg0->owner;
    emitter = &arg0->emitter;
    if (arg0->emitter.timer < frameDelta) {
        step = emitter->timer;
    } else {
        step = frameDelta;
    }
    if (arg0->sound != 0) {
        func_1000F9D4(arg0->sound & 0xFFFF, (s16)(s32)arg0->pos.x, (s16)(s32)arg0->pos.y,
                      (s16)(s32)arg0->pos.z);
    }
    travel = emitter->rate * step;
    if (emitter->flags & 2) {

        func_15081690(owner, arg0->pos.x, arg0->pos.y, arg0->pos.z, emitter->hitPos.x,
                      emitter->hitPos.y, emitter->hitPos.z, &hit, travel, 1, 0,
                      (emitter->flags & 4) == 0, emitter->callback, 0, 0);
        if (hit.kind >= 2) {
            func_151D4DAC(hit.obj, (s32)owner, &hit.point, hit.field20, &hit, 0x1A,
                          (s32)&emitter->hitPos, arg0->fieldC, arg0->field1);
            if (emitter->flags & 1) {
                func_150F7F8C(&hit.point, arg0->fieldC, arg0->field1);
            }
            alive = 0;
        }
    }
    arg0->pos.x = arg0->pos.x + arg0->vel.x * step;
    arg0->pos.y = arg0->pos.y + arg0->vel.y * step;
    arg0->pos.z = arg0->pos.z + arg0->vel.z * step;
    if (alive == 1) {
        emitter->timer -= frameDelta;
        if (emitter->timer <= 0.0f) {
            alive = 0;
            if (emitter->flags & 1) {
                func_150F7F8C(&arg0->pos, arg0->fieldC, arg0->field1);
            }
        }
    }
    emitter->accum += travel;
    emitter->age += step;
    remaining = emitter->accum * 0.014285714f;
    if (remaining > 1.0f) {
        motion.first = emitter->first;
        motion.second = emitter->second;
        packet.kind = 0x7A;
        packet.field1 = 0;
        packet.mode = 0x4404;
        packet.lifetime = 0xA;
        packet.field8 = 0;
        packet.fieldC = 0;
        packet.r = 0xFF;
        packet.g = 0xFF;
        packet.b = 0xFF;
        packet.a = 0xFF;
        motion.amplitude = 0.467f;
        motion.offset = 8.318001f;
        motion.scale = 8.318001f;
        packet.field18 = 0.0f;
        packet.field14 = 0.0f;
        packet.velocity = *(Vec3f *)D_800A5480;
        packet.scaleX = 1.0f;
        packet.scaleY = 1.0f;
        packet.scaleZ = 1.0f;
        packet.flags = 0xCC0008;
        packet.field45 = 0xFF;
        packet.field46 = 0;
        packet.field47 = 6;
        packet.field48 = 0;
        packet.field4C = 0xFF;
        packet.field50 = 0;
        do {
            motion.rate = 4.712389f;
            motion.phase = 27.0f - emitter->age;
            packet.position = emitter->pos;
            packet.alpha = (u32)(motion.phase * 6.4814816f);
            {
                void *result = func_1513D2F0((s32)&packet, (s32)defaultVertexColors, 0x24, 0, 0, 0x21, 0,
                                             0, 0, 0x2C, arg0->fieldC, arg0->field1);
                if (result != NULL) {
                    func_10022EC0((u8 *)result + 0x110, &motion, 0x2C);
                }
            }
            emitter->accum -= 70.0f;
            emitter->age -= emitter->ageStep;
            emitter->pos.x += emitter->vel.x;
            emitter->pos.y += emitter->vel.y;
            emitter->pos.z += emitter->vel.z;
            remaining -= 1.0f;
        } while (remaining > 1.0f);
    }
    return alive;
}
