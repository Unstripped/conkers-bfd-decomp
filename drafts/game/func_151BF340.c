// func_151BF340 (src/game/game_1EC390.c): stage 5 (park): full=16 text=12 reloc=4 shape=10; frame 0x178, s0-s7 set and count (331) match; hoisted-constant barrier needs FAKE block-scope pad (.bgnb) after memcpy; remaining 3 hunks: D_800AA914 lwc1 target before la D_800A5480 copy (mine after), lui t1/addiu s4 order after join, FP candidate colours 1.0f->f2 0.0f->f12 (mine swapped: 0.0 const web numbered first). Constants coloured by uopt in first-appearance order: spawn fields in order type,f1,f2,f3,f4,lifetime,field8,fieldC,field10,field14,field18,field2D,field1C,field20,field24,field28,field2C,colors..; field38 first of all; f54/f56 before position; particle field40/41 before field30; scaleX=scaleY chain
extern u8 D_800D2458;
f32 func_15047D60(f32);

typedef struct T2CAnim {
    void *primary;
    void *secondary[2];
    f32 timer;
    f32 amount;
    u8 flags;
} T2CAnim;
typedef struct T2CSpawn {
    u8 type;
    s8 field1, field2, field3, field4, pad5;
    s16 lifetime;
    s32 field8, fieldC, field10, field14, field18, field1C, field20, field24, field28;
    u8 field2C, field2D, pad2E[2];
    u8 colors[8];
    u8 field38, pad39[3];
    void *owner;
    u8 mode, enabled, pad42[2];
    f32 position[3];
    u8 pad50[4];
    s16 field54, field56;
} T2CSpawn;
typedef struct T2CPlacement {
    Game1EC390Position position;
    f32 x, y;
} T2CPlacement;
typedef struct T2CParticle {
    f32 x, y;
    f32 scaleX, scaleY;
    u8 selector;
    u8 pad11;
    s16 lifetime, flags, field16, field18;
    u8 color0, color1, color2, color3, color4;
    u8 color5, color6, color7, color8, color9;
    s32 field24, field28, field2C, field30, field34, field38, field3C;
    u8 field40, field41;
    u8 pad42[2];
    u8 field44;
    u8 pad45[3];
    f32 scale48, scale4C, zero50, zero54;
} T2CParticle;
typedef struct T2CTable {
    s32 values[10];
} T2CTable;

void *func_10022EC0(void *, const void *, u32);
void func_100226F0(void *, s32);
s32 func_150859AC(s16, s16);
s32 func_15157010(s32, s32, f32, s32, s32, s32, s32, s32);
extern T2CTable D_800AA8B4;
extern Game1EC390Position D_800A5480;
extern f32 D_800AA910, D_800AA914;

void func_151BF340(u8 arg0, s32 arg1) {
    T2CAnim anim;
    s32 digits[4];
    s32 n;
    T2CSpawn spawn;
    T2CPlacement place;
    u8 i;
    T2CParticle particle;
    T2CTable table;
    T2CAnim *slot;

    func_151494E0(0, 0x57);
    n = func_150859AC(0, 3);
    if (n != 0) {
        n -= 1;
    }
    if (n >= 100) {
        n = 99;
    }
    digits[0] = n / 10;
    digits[1] = n % 10;
    anim.primary = NULL;
    func_100226F0(anim.secondary, 8);
    anim.timer = 110.0f;
    anim.amount = func_15047D60(D_800AA910);
    anim.flags = 0;
    slot = func_15149130(0x12C, -1, 0x60, -1, 0, 0x49, 0x18, arg0, arg1);
    if (slot != NULL) {
        slot = (T2CAnim *)((u8 *)slot + 0x28);
        func_10022EC0(slot, &anim, 0x18);
        {
            s32 pad; // FAKE: unused block-scope local, .bgnb = as1 barrier after the hoisted constants
        spawn.field38 = 0;
        spawn.type = 0xC0;
        spawn.field1 = -1;
        spawn.field2 = 5;
        spawn.field3 = 3;
        spawn.field4 = 0;
        spawn.lifetime = 0x12C;
        spawn.field8 = 0xA3;
        spawn.fieldC = 8;
        spawn.field14 = 0x200004;
        spawn.field10 = 0x100000;
        spawn.field18 = 0x60601;
        spawn.field2D = 8;
        spawn.field1C = 1;
        spawn.field20 = 0x38;
        spawn.field24 = 0x80;
        spawn.field2C = 0;
        spawn.field28 = 0x20;
        spawn.colors[0] = 0xFF;
        spawn.colors[1] = 0xFF;
        spawn.colors[2] = 0xFF;
        spawn.colors[3] = 0xFF;
        spawn.colors[4] = 0xFF;
        spawn.colors[5] = 0xFF;
        spawn.colors[6] = 0xFF;
        spawn.colors[7] = 0xFF;
        spawn.owner = NULL;
        spawn.mode = 0;
        spawn.enabled = 1;
        spawn.field54 = 1;
        spawn.field56 = 0xFF;
        spawn.position[0] = 300.0f;
        if (D_800D2458 != 0) {
            spawn.position[1] = 32.0f;
        } else {
            spawn.position[1] = 79.0f;
        }
        spawn.position[2] = 0.0f;
        place.position = D_800A5480;
        place.x = D_800AA914;
        place.y = D_800AA914;
        slot->primary = (void *)func_15157010((s32)&spawn, 0, 1.0f, 0, 0, 0x14, arg0, arg1);
        if (slot->primary != NULL) {
            func_10022EC0((u8 *)slot->primary + 0x120, &place, 0x14);
        }
        table = D_800AA8B4;
        particle.x = -500.0f;
        if (D_800D2458 != 0) {
            particle.y = -15.0f;
        } else {
            particle.y = -62.0f;
        }
        particle.scaleX = particle.scaleY = 16.0f;
        particle.lifetime = 0x12C;
        particle.flags = 0x20;
        particle.field16 = 1;
        particle.field18 = 0xFF;
        particle.color0 = 0;
        particle.color1 = 0xFF;
        particle.color2 = 0xFF;
        particle.color3 = 0xFF;
        particle.color4 = 0xFF;
        particle.color5 = 0xFF;
        particle.color6 = 0xFF;
        particle.color7 = 0xFF;
        particle.color8 = 0xFF;
        particle.color9 = 0xFF;
        particle.field24 = 0;
        particle.field28 = 0x200004;
        particle.field2C = 0x9F0601;
        particle.field40 = 0;
        particle.field41 = 0;
        particle.field30 = 0x19;
        particle.field34 = 0x13;
        particle.field38 = 0x80;
        particle.field3C = 0x20;
        particle.field44 = 0;
        particle.scale48 = 1.0f;
        particle.scale4C = 1.0f;
        particle.zero50 = 0.0f;
        particle.zero54 = 0.0f;
        if (digits[0] == 0) {
            particle.selector = table.values[digits[1]];
            slot->secondary[0] = func_1515548C(&particle, 0, 0, 0, 0, arg0, arg1);
            slot->secondary[1] = NULL;
        } else {
            for (i = 0; i < 2; i++) {
                particle.selector = table.values[digits[i]];
                slot->secondary[i] = func_1515548C(&particle, 0, 0, 0, 0, arg0, arg1);
            }
        }
        }
    }
}
