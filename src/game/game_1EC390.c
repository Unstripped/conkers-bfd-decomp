#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1EC390.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 *
 * TODO: Implement these source-unit functions:
 * - func_151BEEE0
 * - func_151BF340
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct Game1EC390Selector {
    u8 values[3];
} Game1EC390Selector;

typedef struct Game1EC390Position {
    s32 values[3];
} Game1EC390Position;

typedef struct Game1EC390Spawn {
    f32 scale0;
    f32 scale4;
    f32 scale8;
    f32 scaleC;
    f32 zero10;
    f32 amount;
    f32 zero18;
    f32 scale1C;
    f32 scale20;
    f32 scale24;
    Game1EC390Position position;
    f32 zeros[7];
    s32 flags;
    s16 lifetime;
    s16 kind;
    u8 selector;
    u8 pad59[3];
    s32 owner;
    u8 alpha;
    u8 state;
    u8 zero62;
    u8 zero63;
    u8 zero64;
    u8 zero65;
    u8 zero66;
    u8 zero67;
    u8 mode;
    u8 pad69;
    u8 zero6A;
    u8 pad6B;
    s32 zero6C;
    u8 zero70;
    u8 pad71;
    s16 one72;
    s16 maximum;
} Game1EC390Spawn;

void *func_15132A4C(void *, s32, s32, s32, u8, s32);
extern Game1EC390Selector D_8008FBC0;
extern f32 D_800AA8E4;
extern s32 currentLevel;

#if 0 /* CONKER_DEFERRED_CANDIDATE func_151BEEE0 CURRENT (1392) */
void *func_151BEEE0(f32 arg0, Game1EC390Position *arg1, s32 arg2,
                   u8 arg3, s32 arg4, s32 arg5, s32 arg6,
                   s32 arg7, s32 arg8) {
    s32 offset;
    Game1EC390Selector selectors;
    s32 flags;
    Game1EC390Spawn spawn;
    u8 *object;
    u8 *transform;

    offset = (u8)arg4;
    selectors = D_8008FBC0;
    if (offset >= 3) {
        return 0;
    }
    spawn.scale0 = 1.0f;
    spawn.scale4 = 1.0f;
    spawn.scaleC = D_800AA8E4;
    spawn.scale8 = D_800AA8E4;
    spawn.zero10 = 0.0f;
    spawn.amount = arg0;
    spawn.zero18 = 0.0f;
    spawn.scale1C = 1.0f;
    spawn.scale20 = 1.0f;
    spawn.scale24 = 1.0f;
    spawn.position = *arg1;
    spawn.zeros[0] = 0.0f;
    spawn.zeros[1] = 0.0f;
    spawn.zeros[2] = 0.0f;
    spawn.zeros[3] = 0.0f;
    spawn.zeros[4] = 0.0f;
    spawn.zeros[5] = 0.0f;
    spawn.zeros[6] = 0.0f;
    if ((u8)arg5 != 0) {
        flags = 0x4000;
    } else {
        flags = 0;
    }
    spawn.flags = flags | 0x1D00 | 0x80000 | 0x40000;
    spawn.lifetime = 0x12C;
    spawn.kind = 0x26;
    spawn.alpha = 0xFF;
    spawn.selector = selectors.values[offset];
    spawn.owner = arg6;
    if (currentLevel == 7) {
        spawn.state = 0x18;
    } else {
        spawn.state = 0;
    }
    spawn.zero62 = 0;
    spawn.zero63 = 0;
    spawn.zero64 = 0;
    spawn.zero65 = 0;
    spawn.zero66 = 0;
    spawn.zero67 = 0;
    spawn.mode = 2;
    spawn.zero6A = 0;
    spawn.zero6C = 0;
    spawn.zero70 = 0;
    spawn.one72 = 1;
    spawn.maximum = 0xFF;
    object = func_15132A4C(&spawn, arg2, arg3, 0, (u8)arg7, arg8);
    if (object != 0) {
        offset = 0;
        transform = object + 0x90;
        do {
            func_15133760((s32)transform, object);
            offset += 0x40;
            transform += 0x40;
        } while (offset != 0x80);
    }
    return object;
}
#endif /* CONKER_DEFERRED_CANDIDATE func_151BEEE0 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_1EC390/func_151BEEE0.s")
typedef struct {
    s32 countBase, countRange;
    Game1EC390Position position;
    f32 speedBase, speedRange;
    s16 angleBase, angleRange, pitchBase, pitchRange;
    f32 directionBase, directionRange, jitter;
    f32 sizeBase, sizeRange, scale;
    u8 kind, pad3D;
    s16 lifeBase, lifeRange;
} Game150F90Config;
typedef struct {
    s16 countBase, countRange;
    u8 kind, pad5;
    u16 texture;
    s32 flags, zeroC;
    s16 field10, field12;
    s32 zero14, zero18;
    u8 field1C, field1D, field1E, field1F, field20;
    u8 field21, field22, field23, field24, field25;
    s16 field26, field28, field2A;
    f32 field2C, field30, field34;
    Game1EC390Position position;
    s16 angleBase, angleRange, pitchBase, pitchRange;
    f32 field4C, field50, field54, field58;
    s32 field5C;
    u8 field60;
    s8 field61;
    u8 field62, field63, field64;
    u8 pad65[3];
    f32 field68;
} GameBF0C8Burst;
void func_15150F90(Game150F90Config *, u8, u8, s32);
void func_15153634(GameBF0C8Burst *, u8, u8, s32);
extern f32 D_800AA8E8, D_800AA8EC, D_800AA8F0, D_800AA8F4;
extern f32 D_800AA8F8, D_800AA8FC, D_800AA900;
extern f32 D_800AA904, D_800AA908, D_800AA90C;

void func_151BF0C8(f32 *arg0) {
    Game150F90Config first;
    GameBF0C8Burst second;

    first.countBase = 24;
    first.countRange = 10;
    first.position = *(Game1EC390Position *)arg0;
    first.angleBase = 0;
    first.angleRange = 255;
    first.pitchBase = -50;
    first.pitchRange = 60;
    first.directionBase = 13.0f;
    first.directionRange = 13.0f;
    first.kind = 3;
    first.lifeBase = 65;
    first.lifeRange = 30;
    first.speedBase = D_800AA8E8;
    first.speedRange = D_800AA8EC;
    first.jitter = D_800AA8F0;
    first.sizeBase = D_800AA8F4;
    first.sizeRange = D_800AA8F8;
    first.scale = D_800AA8FC;
    func_15150F90(&first, 1, 255, 1);
    second.countBase = 20;
    second.countRange = 8;
    second.kind = 108;
    second.texture = 0x5103;
    second.flags = 0x200005;
    second.field10 = 40;
    second.field12 = 40;
    second.field1F = 255;
    second.field1C = 255;
    second.zeroC = 0;
    second.zero14 = 0;
    second.zero18 = 0;
    second.field1D = 145;
    second.field1E = 6;
    second.field20 = 255;
    second.field21 = 255;
    second.field22 = 0;
    second.field23 = 20;
    second.field24 = 200;
    second.field25 = 255;
    second.field26 = 50;
    second.field28 = 5;
    second.field2A = 50;
    second.field2C = D_800AA900;
    second.field30 = 175.0f;
    second.field34 = 160.0f;
    second.position = *(Game1EC390Position *)arg0;
    second.angleBase = 0;
    second.angleRange = -51;
    second.pitchBase = 255;
    second.pitchRange = 80;
    second.field5C = 0x840E07;
    second.field60 = 16;
    second.field61 = -1;
    second.field62 = 8;
    second.field63 = 6;
    second.field64 = 1;
    second.field4C = 4.0f;
    second.field50 = 13.0f;
    second.field54 = D_800AA904;
    second.field58 = D_800AA908;
    second.field68 = D_800AA90C;
    func_15153634(&second, 255, 255, 1);
}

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
s32 effectModelSpawn(s32, s32, f32, s32, s32, s32, s32, s32);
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
    slot = effectTimedCreate(0x12C, -1, 0x60, -1, 0, 0x49, 0x18, arg0, arg1);
    if (slot != NULL) {
        slot = (T2CAnim *)((u8 *)slot + 0x28);
        func_10022EC0(slot, &anim, 0x18);
        {
            f32 gap; // FAKE: block-scope local = as1 barrier (.bgnb) after the hoisted constants; the block ends after the if below (.endb before the table copy fixes the addiu s4 order)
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
        gap = D_800AA914;
        place.position = D_800A5480;
        place.x = gap;
        place.y = gap;
        slot->primary = (void *)effectModelSpawn((s32)&spawn, 0, 1.0f, 0, 0, 0x14, arg0, arg1);
        if (slot->primary != NULL) {
            func_10022EC0((u8 *)slot->primary + 0x120, &place, 0x14);
        }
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
            if (D_800AA910 == 1.0f) {}  // FAKE: deadsweep dead statement (steers uopt: 1.0f gets the higher-priority FP colour f2)
        }
    }
}
typedef struct Game1EC390Animation {
    void *primary;
    void *secondary[2];
    f32 timer;
    f32 amount;
    u8 flags;
} Game1EC390Animation;

s32 screenFadeAlpha(s32);
s32 func_15181CC8(s32);
extern f32 D_800AA918, D_800AA91C, D_800AA920;
extern f32 D_800AA924, D_800AA928, D_800AA92C;
extern f32 frameDelta;
extern u8 levelJustLoaded, gamePaused, pauseRequested, D_800C35EA, D_800D2458;

void func_151BF81C(void *arg0) {
    f32 amount;
    Game1EC390Animation *animation;

    if (pauseRequested != 0 || (animation = (Game1EC390Animation *)((u8 *)arg0 + 0x28), gamePaused != 0)) {
        *(s16 *)((u8 *)arg0 + 0xE) = -1;
        *((u8 *)arg0 + 0xD) |= 1;
        return;
    }
    if (!(animation->flags & 1)) {
        if (D_800C35EA == 1) return;
        if (func_15181CC8(0) == 0) return;
        if (screenFadeAlpha(0) != 0 || levelJustLoaded != 0) return;
        animation->flags |= 1;
    }
    if (animation->timer < D_800AA918) {
        amount = func_15047D60(animation->timer * D_800AA91C * D_800AA920);
    } else if (D_800AA924 < animation->timer) {
        amount = func_15047D60((110.0f - animation->timer) * D_800AA928 * D_800AA92C);
    } else {
        amount = animation->amount;
    }
    if (animation->primary != NULL) {
        *(f32 *)((u8 *)animation->primary + 0x54) = amount * -85.0f + 150.0f;
        if (D_800D2458 != 0) *(f32 *)((u8 *)animation->primary + 0x58) = 32.0f;
        else *(f32 *)((u8 *)animation->primary + 0x58) = 79.0f;
    }
    if (animation->secondary[0] != NULL) {
        *(f32 *)((u8 *)animation->secondary[0] + 0x10) = ((amount * -85.0f + 150.0f) / 1.0f + 48.0f) - 12.0f;
        if (D_800D2458 != 0) *(f32 *)((u8 *)animation->secondary[0] + 0x14) = -15.0f;
        else *(f32 *)((u8 *)animation->secondary[0] + 0x14) = -62.0f;
    }
    if (animation->secondary[1] != NULL) {
        *(f32 *)((u8 *)animation->secondary[1] + 0x10) = ((amount * -85.0f + 150.0f) / 1.0f + 48.0f) + 12.0f;
        if (D_800D2458 != 0) *(f32 *)((u8 *)animation->secondary[1] + 0x14) = -15.0f;
        else *(f32 *)((u8 *)animation->secondary[1] + 0x14) = -62.0f;
    }
    animation->timer -= frameDelta;
    if (animation->timer < 0.0f) {
        *(s16 *)((u8 *)arg0 + 0xE) = -1;
        *((u8 *)arg0 + 0xD) |= 1;
    }
}

typedef struct Game1EC390Resources {
    void *primary;
    void *secondary[2];
} Game1EC390Resources;

typedef struct {
    u8 pad0[0x28];
    Game1EC390Resources resources;
} Game1EC390ResourceOwner;

void func_151BFB2C(Game1EC390ResourceOwner *arg0) {
    u8 i;
    Game1EC390Resources *resources = &arg0->resources;

    if (resources->primary != NULL) {
        effectNodeDestroy(resources->primary);
    }
    for (i = 0; i < 2; i++) {
        if (resources->secondary[i] != NULL) {
            effectNodeDestroy(resources->secondary[i]);
        }
    }
}

void func_151BFBA4(void *arg0) {
    func_151BFB2C(arg0);
    func_1514933C(arg0);
}
