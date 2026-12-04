// func_150DC558 (src/game/game_109220.c): stage 6: full=40 text=38 reloc=0 shape=8; frame 0x198 + callee-saved set match (per-section block locals; timer must not be a named word: reusing index gives s7 vs target v1). Remaining: post-loop alpha marking uses record in v0/v1 instead of s5 and ring t8/t9 swap around lw records/mflo; timer lives in s7 (target v1). Sibling style from game_10A350 func_150DCEA0; D_800A0CF0 (1.7f) is likely this TU's literal (0x800A0CF0, right after the 0xB0 game_109220 rodata).
typedef struct D9ASC558Vec3 {
    f32 x;
    f32 y;
    f32 z;
} D9ASC558Vec3;

typedef struct D9ASC558Record {
    D9ASC558Vec3 position;
    f32 speed;
    f32 width;
    s16 alpha;
    u8 color;
    u8 pad17;
} D9ASC558Record;

typedef struct D9ASC558Actor {
    u8 pad0;
    u8 field1;
    u8 pad2[0xA];
    u8 fieldC;
    u8 padD[0x18];
    u8 capacity;
    u8 pad26[6];
    s8 count;
    s8 head;
    s8 tail;
    u8 pad2F[0x25];
    D9ASC558Vec3 position;
    u8 pad60[0x34];
    D9ASC558Record *records;
    Game109220Data *data;
} D9ASC558Actor;

typedef struct D9ASC558Emission {
    s32 texture;
    char pad4[8];
    s16 frame;
    s16 frame_rate;
    s16 position[3];
    s16 velocity_x;
    s16 velocity_z;
    char pad1A[2];
    u8 fraction_x;
    u8 fraction_y;
    u8 fraction_z;
    s8 callback;
    s16 velocity_y;
    s16 acceleration;
    s16 width;
    s16 height;
    s16 lifetime;
    s8 fade;
    char pad2B;
    u8 red;
    u8 green;
    u8 blue;
    u8 alpha;
    u8 environment[3];
    char pad33;
    u16 flags;
    char pad36[2];
} D9ASC558Emission;

typedef struct D9ASC558Quad {
    s32 flags;
    s16 duration;
    u8 type, mode;
    s32 field8, fieldC;
    u8 selector, alpha, red, green, blue, flag15, flag16, flag17;
    s32 field18, field1C;
    u8 field20;
    s16 field22, field24;
} D9ASC558Quad;

u32 randomU32();
f32 randomUnitFloat(void);
f32 byteAngleSin(u8);
void *particleSpawn(f32 *, f32 *, f32, s16, u8, f32, s32, u8, f32, f32, u8, u8, s32, s16, s16, s32, u8, s32);
void *func_15167D84(void *, s32, s32, s8, u8, s32);
void *func_1513C5B0(void *, void *, u8, u8, f32, f32, f32, f32, f32, u8, u8, s32, u8, s32);
void func_10010F30(s32, s32, s32, s32, s32);
extern f32 frameDelta;
extern s32 frameTicks;
extern f32 D_800A0CF0;

s32 func_150DC558(D9ASC558Actor *arg0) {
    Game109220Data *data;
    D9ASC558Record *records;
    s32 index;
    D9ASC558Vec3 pos;
    D9ASC558Vec3 vel;
    D9ASC558Record *record;
    f32 speed;
    u8 angle;
    f32 sine1;
    f32 cosine1;
    u8 angle2;
    f32 sine2;
    f32 cosine2;
    f32 radius;

    data = arg0->data;
    records = arg0->records;
    index = arg0->tail;
    while (index != arg0->head) {
        index--;
        if (index < 0) {
            index = arg0->capacity - 1;
        }
        record = (D9ASC558Record *)((u8 *)records + index * sizeof(D9ASC558Record));
        record->speed += data->field18 * frameDelta;
        record->position.y += record->speed * frameDelta;
        if (record->position.y < data->field24) {
            data->fieldA0 += data->field9C;
            while (data->fieldA0 > 1.0f) {
                speed = randomUnitFloat() * data->fieldB0 + data->fieldAC;
                angle = randomU32();
                sine1 = byteAngleSin(angle);
                cosine1 = byteAngleSin((u8)(angle - 0x40));
                angle2 = (randomU32() % (u32)(data->fieldAA + 1)) + data->fieldA8;
                sine2 = byteAngleSin(angle2);
                cosine2 = byteAngleSin((u8)(angle2 - 0x40));
                radius = randomUnitFloat() * data->fieldA4;
                pos.x = record->position.x + radius * cosine1;
                pos.y = data->field24;
                pos.z = record->position.z + radius * sine1;
                vel.x = speed * sine2 * cosine1;
                vel.y = -speed * cosine2;
                vel.z = speed * sine2 * sine1;
                particleSpawn(&pos.x, &vel.x, randomUnitFloat() * data->fieldC0 + data->fieldBC, data->fieldC4,
                              (data->field41 == 0x18) ? 0x7D : 0xFF, randomUnitFloat() * data->fieldB8 + data->fieldB4,
                              (randomU32() % (u32)(data->fieldC8 + 1)) + data->fieldC6, 1, D_800A0CF0, D_800A0CF0, 1,
                              (data->field41 == 0x18) ? 7 : 2, 0, 0x10, 0xF, 0, arg0->fieldC, arg0->field1);
                data->fieldA0 -= 1.0f;
            }
            data->fieldD0 += data->fieldCC;
            if (data->fieldD0 > 1.0f) {
                D9ASC558Emission packet;
                f32 speed;
                u8 angle;
                f32 sine1;
                f32 cosine1;
                u8 angle2;
                f32 sine2;
                f32 cosine2;
                f32 radius;
                s32 ok;

                packet.fraction_x = 0;
                packet.fraction_z = 0;
                packet.fraction_y = 0;
                packet.red = 0xFF;
                packet.green = 0xFF;
                packet.blue = 0xFF;
                packet.environment[0] = 0;
                packet.environment[1] = 0;
                packet.environment[2] = 0;
                packet.alpha = 0xFF;
                packet.callback = data->fieldFC;
                packet.flags = 0x12;
                packet.frame = 0;
                ok = 1;
                packet.frame_rate = data->fieldF8;
                packet.texture = (s32)data->fieldF4;
                packet.position[1] = (s16)data->field24;
                packet.lifetime = data->fieldE4;
                do {
                    speed = randomUnitFloat() * data->fieldE0 + data->fieldDC;
                    angle = randomU32();
                    sine1 = byteAngleSin(angle);
                    cosine1 = byteAngleSin((u8)(angle - 0x40));
                    angle2 = (randomU32() % (u32)(data->fieldDA + 1)) + data->fieldD8;
                    sine2 = byteAngleSin(angle2);
                    cosine2 = byteAngleSin((u8)(angle2 - 0x40));
                    radius = randomUnitFloat() * data->fieldD4;
                    packet.position[0] = (s16)(record->position.x + radius * cosine1);
                    packet.position[2] = (s16)(record->position.z + radius * sine1);
                    packet.velocity_x = (s16)(speed * sine2 * cosine1);
                    packet.velocity_y = (s16)(-speed * cosine2);
                    packet.velocity_z = (s16)(speed * sine2 * sine1);
                    packet.acceleration = (randomU32() % (u32)(data->fieldE8 + 1)) + data->fieldE6;
                    packet.fade = (randomU32() % (u32)(data->fieldEC + 1)) + data->fieldEA;
                    packet.width = packet.height = (s32)(randomUnitFloat() * data->fieldF0 + data->fieldEE);
                    if (func_15167D84(&packet, 0, 0, -1, arg0->fieldC, arg0->field1) == NULL) {
                        ok = 0;
                    }
                    data->fieldD0 -= 1.0f;
                } while (data->fieldD0 > 1.0f && ok != 0);
                while (data->fieldD0 > 1.0f) {
                    data->fieldD0 -= 1.0f;
                }
            }
            data->field108 += data->field104;
            if (data->field108 > 1.0f) {
                D9ASC558Quad quad;
                s32 ok;
                f32 size;

                ok = 1;
                quad.field8 = 0;
                quad.fieldC = 0;
                quad.flags = 1;
                quad.duration = 0x64;
                quad.selector = 0xFF;
                quad.alpha = 0xFF;
                quad.red = 0;
                quad.green = 0;
                quad.blue = 0;
                quad.flag15 = 0xFF;
                quad.field18 = 0x30001;
                do {
                    size = randomUnitFloat() * data->field110 + data->field10C;
                    switch (randomU32() & 1) { // NUMERIC: random coin flip picking the decal type
                        case 0:
                            quad.type = 0x1D;
                            break;
                        case 1:
                            quad.type = 0x1E;
                            break;
                    }
                    if (func_1513C5B0(&quad, 0, 5, 0, record->position.x, data->field100, record->position.z, size, size,
                                      randomU32() & 0xFF, (randomU32() & 1) + (randomU32() & 1), 0, 0xFF, 0) == NULL) {
                        ok = 0;
                    }
                    data->field108 -= 1.0f;
                } while (data->field108 > 1.0f && ok != 0);
                while (data->field108 > 1.0f) {
                    data->field108 -= 1.0f;
                }
            }
            while (index != arg0->head) {
                arg0->head++;
                if (arg0->head == arg0->capacity) {
                    arg0->head = 0;
                }
                arg0->count--;
            }
            records[arg0->head].position.y = data->field24;
        }
    }
    index = arg0->head;
    records[index].alpha = 0;
    index++;
    if (index == arg0->capacity) {
        index = 0;
    }
    record = &records[index];
    record->alpha = 0x3F;
    index++;
    record++;
    if (index == arg0->capacity) {
        index = 0;
        record = records;
    }
    record->alpha = 0x7F;
    index++;
    record++;
    if (index == arg0->capacity) {
        index = 0;
        record = records;
    }
    record->alpha = 0xBE;
    if (data->field116 != 0) {
        index = data->pad114[0] - frameTicks;
        if (index <= 0) {
            func_10010F30((randomU32() % 10U) + data->field116, 0x7FFF, 0x40, 0, 0);
            index = randomU32() & 0xC;
        }
        data->pad114[0] = index;
    }
    if (arg0->count > 0) {
        arg0->position = records[arg0->head].position;
    } else {
        arg0->position.x = arg0->position.y = arg0->position.z = 0.0f;
    }
    return 1;
}
