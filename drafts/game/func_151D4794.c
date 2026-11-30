// func_151D4794 (src/game/game_200930.c): stage 6 text-identical in deadsweep's reduced TU (O1 body: full=2 text=0 reloc=2 shape=2; the 2 reloc lines are the 0.298f literal as own .rodata vs D_800AB20C). Blocked only by rodata placement: the 0.298f literal (fs0 across calls, Q1648/Q1656) adds an own-.rodata word, so split_game_rodata.py errors (nonzero object alignment bytes). Needs D_800AB1FC..D_800AB214 (7 words, first-use order = address order) as literals 0.2f,0.209f,0.915686f,1.02555f,0.298f,0.18f,0.13f plus a reviewed placement (pool 0 grows 0x28->0x44 at 0x800AB1D4; D_800AB218 is func_151D4DAC's 10430.378f). Keys: u8 trail; function-scope owner/packet/position/trail/delta; block A {descriptor,aux,t}; block B {r,effect} opening with aux.fieldC/field24; loop scope {flipY,flipX} from field48 (as1 barrier); random bytes % 256U; (u32) cast on flips; field28 = field2C read-back; descriptor colour fields u8.
/* D4P: Game200930TrailDescriptor field14..field1D changed s8 -> u8 (only this function uses the struct). */
extern void (*D_8008FC70[])(u8 *, s16, void *);
extern f32 D_800AB1FC;
extern f32 D_800AB200;
extern f32 D_800AB204;
extern f32 D_800AB208;
extern f32 D_800AB210;
extern f32 D_800AB214;
extern f32 frameDelta;
extern f32 frameDeltaInverse;
typedef struct Game200930SpawnPacket {
    u8 *owner;
    u8 type;
    u8 pad5;
    s16 variant;
    u8 subtype;
    u8 pad9[3];
    f32 value;
    u8 flags;
    u8 pad11[3];
    s32 callback_data[3];
} Game200930SpawnPacket;

extern f32 D_800AB1FC;
extern f32 D_800AB200;
extern f32 D_800AB204;
extern f32 D_800AB208;
extern f32 D_800AB20C;
extern f32 D_800AB210;
extern f32 D_800AB214;
extern f32 frameDeltaInverse;

typedef struct Game200930TrailDescriptor {
    s32 field00;
    s32 field04;
    s16 field08;
    s16 field0A;
    s32 field0C;
    s32 field10;
    u8 field14;
    u8 field15;
    u8 field16;
    u8 field17;
    u8 field18;
    u8 field19;
    u8 field1A;
    u8 field1B;
    u8 field1C;
    u8 field1D;
    s16 field1E;
    s16 field20;
    s16 field22;
    f32 field24;
    f32 field28;
    f32 field2C;
    f32 field30;
    f32 field34;
    f32 field38;
    f32 field3C;
    f32 field40;
    f32 field44;
    f32 field48;
    f32 field4C;
    f32 field50;
    f32 field54;
    s32 field58;
    u8 pad5C[0x4];
    s8 field60;
    s8 field61;
    s8 field62;
    s8 field63;
    s8 field64;
    s8 field65;
    u8 pad66[0xA];
} Game200930TrailDescriptor;

typedef struct Game200930TrailAux {
    s8 field0, field1, field2, field3;
    f32 field4, field8, fieldC;
} Game200930TrailAux;

void func_151D4794(void *arg0) {
    u8 *owner;
    Game200930SpawnPacket *packet;
    Vec3f position;
    u8 trail;
    Vec3f delta;

    owner = *(u8 **)((u8 *)arg0 + 0x28);
    position = *(Vec3f *)((u8 *)arg0 + 0x3C);
    packet = (Game200930SpawnPacket *)((u8 *)arg0 + 0x28);
    trail = *((u8 *)arg0 + 0x38) & 1;
    if ((*(s32 *)owner == 0) || (packet->type != owner[0x3B])) {
        *(s16 *)((u8 *)arg0 + 0xE) = -1;
        return;
    }
    if ((*(s32 *)(owner + 0x1D4) != 0) && ((owner[0x74] & 0xF) != 0xF)) {
        D_8008FC70[packet->subtype](owner, packet->variant, packet->callback_data);
        packet->flags |= 1;
    }
    if (trail != 0) {
        delta.x = ((Vec3f *)packet->callback_data)->x - position.x;
        delta.y = ((Vec3f *)packet->callback_data)->y - position.y;
        delta.z = ((Vec3f *)packet->callback_data)->z - position.z;
        if (!(func_15143E64(&delta) > 5.0f)) {
            Game200930TrailDescriptor descriptor;
            Game200930TrailAux aux;
            f32 t;

            t = randomUnitFloat();
            packet->value += (D_800AB1FC + t * D_800AB200) * frameDelta;
            if (packet->value > 1.0f) {
                f32 r;
                void *effect;

                aux.fieldC = D_800AB204;
                descriptor.field24 = D_800AB208;
                descriptor.field1D = 0x6C;
                descriptor.field08 = 0x5103;
                descriptor.field00 = 0x200005;
                descriptor.field1E = 0x46;
                descriptor.field20 = 3;
                descriptor.field58 = 0x90DE07;
                descriptor.field60 = 8;
                descriptor.field61 = 6;
                descriptor.field62 = 0x20;
                descriptor.field63 = -1;
                descriptor.field04 = 0;
                descriptor.field0C = 0;
                descriptor.field10 = 0;
                descriptor.field64 = -1;
                descriptor.field65 = 0;
                descriptor.field22 = 0x46;
                descriptor.field14 = 0xDD;
                descriptor.field15 = 0xD3;
                descriptor.field16 = 0xCD;
                descriptor.field17 = 0xFF;
                descriptor.field18 = 0x57;
                descriptor.field19 = 0x55;
                descriptor.field1A = 0x5A;
                descriptor.field1C = 0xFF;
                descriptor.field3C = 0.0f;
                descriptor.field40 = 0.0f;
                descriptor.field44 = 0.0f;
                do {
                    r = randomUnitFloat();
                    descriptor.field30 = delta.x * r + position.x;
                    descriptor.field34 = delta.y * r + position.y;
                    descriptor.field38 = delta.z * r + position.z;
                    {
                        s32 flipY;
                        s32 flipX;

                        descriptor.field48 = delta.x * frameDeltaInverse * 0.298f;
                        descriptor.field4C = delta.y * frameDeltaInverse * 0.298f;
                        descriptor.field50 = delta.z * frameDeltaInverse * 0.298f;
                        aux.field0 = randomU32() % 256U;
                        aux.field1 = randomU32() % 256U;
                        aux.field2 = (randomU32() % 5U) + 4;
                        aux.field3 = (randomU32() % 5U) + 4;
                        aux.field4 = randomUnitFloat() * 6.0f;
                        aux.field8 = randomUnitFloat() * 6.0f;
                        descriptor.field54 = randomUnitFloat() * D_800AB210 + D_800AB214;
                        descriptor.field58 &= ~0xC0;
                        flipX = (randomU32() & 1) ? 0x80 : 0;
                        flipY = (randomU32() & 1) ? 0x40 : 0;
                        descriptor.field58 |= (u32)(flipY | flipX);
                        descriptor.field1B = (randomU32() % 61U) + 0x3C;
                        descriptor.field0A = (randomU32() % 11U) + 0x46;
                        descriptor.field2C = randomUnitFloat() * 40.0f + 40.0f;
                        descriptor.field28 = descriptor.field2C;
                        effect = func_15130280(&descriptor, 1, 0, 0x10, *((u8 *)arg0 + 0xC), *((u8 *)arg0 + 1));
                        if (effect != 0) {
                            func_10022EC0((u8 *)effect + 0xA8, &aux, 0x10U);
                        }
                    }
                    packet->value -= 1.0f;
                } while (packet->value > 1.0f);
            }
        }
    }
}
