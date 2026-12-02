#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_129EE0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_recovered_pointer_helper_groups_continued.md
 */

/* The 8-byte descriptor func_151D8868 takes (game_205C90.c Game205C90Descriptor). */
typedef struct Game129EE0Descriptor {
    u8 flags;
    u8 pad1;
    s16 timer;
    u8 level;
    u8 playerMask;
    s8 updateIndex;
    u8 pad7;
} Game129EE0Descriptor;

void func_15164F0C(u8, u8, void *, u8, s32);
void func_150FCBC0(u8);
void *func_151D8868(Game129EE0Descriptor *, s32, u8, s32);
extern u8 D_1000EC24[];
extern s32 maxPlayerIndex;

void func_150FCA30(void) {
    s32 pad;
    Game129EE0Descriptor spawn;
    s32 index;

    func_150FCBC0(0);
    func_150FCBC0(1);
    func_150FCBC0(2);
    func_1000FA64(0x2B8, -0x7F6, 0x618, -0xA47, 0x6D60, 0x2328, 0x1B58,
                  D_1000EC24, 0x2D, 0, 0, 0);
    func_1000FA64(0x2B7, -0x13F, -0x111, -0xD5B, 0x6D60, 0x2328, 0x1B58,
                  D_1000EC24, 0, 0, 0, 0);
    func_1000FA64(0x2B6, 0x5EF, 0x3B3, -0xA49, 0x6D60, 0x2328, 0x1B58,
                  D_1000EC24, 0x5A, 0, 0, 0);
    index = 0;
    if (maxPlayerIndex + 1 > 0) {
        do {
            func_15164F0C(4, index, 0, 0xFF, 1);
            index++;
        } while (maxPlayerIndex >= index);
    }
    spawn.flags = 1;
    spawn.timer = 0x64;
    spawn.playerMask = 0xF;
    spawn.level = 8;
    spawn.updateIndex = -1;
    func_151D8868(&spawn, 0, 0xFF, 0);
}
f32 randomUnitFloat(void);
void func_1514FCE8(s16 *, u8, s32);
void *func_151541B8(void *, f32, f32, f32, f32, u8, s32);
extern void *scenePointSlots[];
extern s16 D_800A1EE0[][2];
extern f32 D_800A1F14, D_800A1F18, D_800A1F1C, D_800A1F20;
extern f32 D_800A1F24, D_800A1F28;

typedef struct Game129EE0Values {
    f32 value0;
    f32 value1;
    f32 value2;
} Game129EE0Values;

typedef struct {
    s16 angle, spread, pitch, pitchSpread;
    s32 count, countSpread;
    Game129EE0Values position;
    f32 field1C, field20, field24, field28, field2C, field30;
    s32 field34, field38;
    f32 field3C, field40, field44, field48;
    s16 field4C, field4E, field50, field52, field54, field56;
    s8 field58;
} Game129EE0Particle;

void func_150FCBC0(u8 arg0) {
    s16 count;
    Game129EE0Values position;
    u8 angle;
    Game129EE0Particle particle;
    s16 *region;

    if (arg0 < 3) {
        region = scenePointSlots[arg0];
        if (region != 0) {
            position.value0 = (f32)region[0];
            position.value1 = (f32)region[4] * 0.5f + (f32)region[1];
            position.value2 = (f32)region[2];
            func_151541B8(&position, randomUnitFloat() * 4.0f + 12.0f, 6.694309711456299f, (f32)(randomU32() % 56U + 200), D_800A1F14, 0xFF, 1);
            count = (randomU32() & 1) + 3;
            if (count > 0) {
                particle.field1C = 249.0f;
                particle.field20 = D_800A1F18;
                particle.field24 = 506.0f;
                particle.field28 = 100.0f;
                particle.spread = 80;
                particle.pitch = -32;
                particle.pitchSpread = 43;
                particle.count = 1;
                particle.countSpread = 8;
                particle.field34 = 3;
                particle.field38 = 2;
                particle.field4C = 12;
                particle.field4E = 50;
                particle.field50 = 100;
                particle.field52 = 100;
                particle.field54 = 12;
                particle.field56 = 12;
                particle.field58 = -1;
                particle.field2C = D_800A1F1C;
                particle.field30 = D_800A1F20;
                particle.field3C = 90.0f;
                particle.field40 = D_800A1F24;
                particle.field44 = -2.0f;
                particle.field48 = D_800A1F28;
                do {
                    angle = D_800A1EE0[arg0][0] + randomU32() % (D_800A1EE0[arg0][1] + 1);
                    particle.angle = angle - 40;
                    yawRadiusToXZOffset(angle, (f32)region[3], &particle.position.value0, &particle.position.value2);
                    particle.position.value0 += (f32)region[0];
                    particle.position.value2 += (f32)region[2];
                    particle.position.value1 = (f32)region[1] + (f32)region[4] * randomUnitFloat();
                    func_1514FCE8(&particle.angle, 0xFF, 1);
                    count--;
                } while (count > 0);
            }
        }
    }
}
f32 func_15165BB0(void *, void *, f32, f32, f32);
extern f32 D_800A1F2C;

f32 func_150FCF1C(void *arg0) {
    s16 *source;
    Game129EE0Values position;

    source = scenePointSlots[0];

    if (source == 0) {
        return 1.0f;
    }
    position.value0 = (f32)source[0];
    position.value1 = (f32)source[1];
    position.value2 = (f32)source[2];
    return func_15165BB0(arg0, &position, 2007.0f, 9005.0f, D_800A1F2C);
}
