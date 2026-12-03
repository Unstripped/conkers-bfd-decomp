#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1045D0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 */

typedef struct Game1045D0Effect {
    s16 control0;
    s16 control1;
    s16 control2;
    s16 control3;
    s32 control4;
    s32 control5;
    Vec3f position;
    f32 values[6];
    s32 control6;
    s32 control7;
    f32 values2[4];
    s16 ends[6];
    s8 final;
} Game1045D0Effect;

void func_1514FCE8(s16 *, u8, s32);
extern f32 D_800A0AE0;
extern f32 D_800A0AE4;
extern f32 D_800A0AE8;

void func_150D7120(Vec3f *position, u8 screen, s32 layer) {
    Game1045D0Effect effect;

    func_151C04F8(&position->x, screen, layer);
    func_151C05A4(&position->x, screen, layer);
    func_151C05F0(&position->x, screen, layer);
    effect.control0 = 0;
    effect.control1 = 0xFF;
    effect.control2 = -0x40;
    effect.control3 = 0x47;
    effect.control4 = 6;
    effect.control5 = 4;
    effect.position = *position;
    effect.values[0] = 23.0f;
    effect.values[1] = 30.0f;
    effect.values[2] = 45.0f;
    effect.values[3] = 53.0f;
    effect.control6 = 7;
    effect.control7 = 3;
    effect.ends[0] = 0x19;
    effect.ends[1] = 0xF;
    effect.ends[2] = 0x64;
    effect.ends[3] = 0x64;
    effect.ends[4] = 0xC;
    effect.ends[5] = 0x14;
    effect.final = 0;
    effect.values[4] = 203.0f;
    effect.values[5] = 414.0f;
    effect.values2[0] = 15.0f;
    effect.values2[1] = D_800A0AE0;
    effect.values2[2] = D_800A0AE4;
    effect.values2[3] = D_800A0AE8;
    func_1514FCE8(&effect.control0, screen, layer);
}
typedef struct GameD728CPayload {
    s16 values[9];
} GameD728CPayload;

void func_151BFC40(void *, f32 *);
void func_1514FBFC(void *, u8, s32);
void func_1514FB98(void *, u8, s32);

void func_150D728C(GameD728CPayload *surface, Vec3f *position,
                   Vec3f *direction, u8 screen, s32 layer) {
    typedef struct {
        s32 field00, field04;
        Vec3f position;
        f32 field14, field18, field1C, field20, field24, field28;
        s32 field2C, field30;
        f32 field34, field38, field3C, field40;
        s16 fields44[6];
        s8 field50;
    } Config;
    struct {
        Vec3f velocity;
        GameD728CPayload triangle;
        f32 scale;
        Config config;
    } upper;
    struct {
        Vec3f velocity;
        f32 scale;
        Config config;
    } lower;

    func_151C04F8(&position->x, screen, layer);
    func_151C05A4(&position->x, screen, layer);
    func_151C05F0(&position->x, screen, layer);
    if (surface != NULL) {
        upper.velocity.x = -direction->x;
        upper.velocity.y = -direction->y;
        upper.velocity.z = -direction->z;
        upper.triangle = *surface;
        upper.config.position = *position;
        func_151BFC40(&upper.config, &upper.scale);
        func_1514FBFC(&upper, screen, layer);
        return;
    }
    lower.velocity.x = -direction->x;
    lower.velocity.y = -direction->y;
    lower.velocity.z = -direction->z;
    func_151BFC40(&lower.config, &lower.scale);
    lower.config.position = *position;
    func_1514FB98(&lower, screen, layer);
}
