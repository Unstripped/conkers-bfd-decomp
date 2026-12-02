// func_150F16DC (src/game/game_11D830.c): stage 3 (D8H note stands; D8M base 3e32e17f re-score full=84 text=74 shape=28, 238 vs 235; not advanced this pass). Target spill temps 0x48 (&D_800A180C[variant][arg1]) and 0x4C (D_800A168C row) are coloured cross-call items; check their slot order with as1probe ucode def Mmt len and -l 4 coloreditems before reordering locals. | stage 3: full=84 text=74 reloc=0 shape=28 (238 vs 235 lines); params/variant memory-resident and frame 0x90 reached by indexing typed tables (pointer-to-array casts of D_800A168C/174C/180C, no ucvt CSE of the u8 params); remaining: &flags (sp+0x80) not hoisted into the kind==0x23 test block, a2/a3 arg1*12 not CSE'd at the end (+3 insns), row/bone spill temps one word low. Tried: K&R/volatile params, early-return vs nested ifs, sibling-style nested randomU32()%1+255 / size[2] (fixes 0x58/0x50 hidden temps but frame 0x88), block-scoped row/lifetime, pointer-add end forms (break block-1 association)
#include "types.h"
#include "game_functions.h"

typedef union { u16 word; u8 bytes[2]; } Game11D830Flags;
typedef struct Game11D830Light {
    u8 kind;
    s8 mode;
    s16 lifetime;
    u8 field4;
    u8 pad5[3];
} Game11D830Light;
typedef struct Game11D830Motion {
    u32 seed;
    f32 values[2];
} Game11D830Motion;
u32 randomU32();
f32 randomUnitFloat(void);
void matrixTransformOffsets(f32 **, f32 **, s32, s32);
s32 lightEffectCreate(u8 *, s32 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void *func_15102B38(s32, u8, s32, s32, f32 *, s16, u8, f32, s32, u8, s32, s16, u8, s32);
extern u8 D_800A168C[], D_800A174C[], D_800A180C[];
extern Game11D830Flags D_800A1810;
extern f32 D_800A1898, D_800A189C, D_800A18A0, D_800A18A4;
extern f32 D_800A18A8, D_800A18AC, D_800A18B0, D_800A18B4;
#define D8H_D_800A168C ((f32 (*)[4][2][3])D_800A168C)
#define D8H_D_800A174C ((f32 (*)[4][2][3])D_800A174C)
#define D8H_D_800A180C ((u8 (*)[2])D_800A180C)
void func_150F16DC(void *arg0, u8 arg1, u8 arg2, u8 arg3, s32 arg4) {
    f32 position[3];
    u8 variant;
    Game11D830Flags flags;
    f32 *input;
    f32 *output;
    Game11D830Light light;
    s32 lightPosition[3];
    Game11D830Motion motion;
    s32 brightness;
    u32 lifetime;

    if (arg0 == NULL) {
        return;
    }
    if (arg2 >= 4) {
        return;
    }
    if (arg1 >= 2) {
        return;
    }
    if (*((u8 *)arg0 + 4) == 0x23) {
        variant = 1;
    } else {
        flags = D_800A1810;
        if (flags.bytes[arg1] & *(s32 *)((u8 *)arg0 + 0x94)) {
            return;
        }
        variant = 0;
    }
    if (*(s32 *)((u8 *)arg0 + 0x1D4) == 0) {
        return;
    }
    input = D8H_D_800A168C[variant][arg2][arg1];
    output = position;
    matrixTransformOffsets(&input, &output, (D8H_D_800A180C[variant][arg1] << 6) + *(s32 *)((u8 *)arg0 + 0x1D4), 1);
    light.kind = 3;
    light.mode = -1;
    light.lifetime = randomU32() % 5 + 4;
    lightPosition[0] = position[0];
    lightPosition[1] = position[1];
    lightPosition[2] = position[2];
    light.field4 = 0;
    brightness = randomU32() % 51 + 80;
    lightEffectCreate((u8 *)&light, lightPosition, brightness, 255, 255, 255, 255, 0, 0, arg3, arg4);
    motion.values[1] = (randomUnitFloat() * D_800A1898 + D_800A189C) * D_800A18A0;
    motion.values[0] = (randomUnitFloat() * D_800A18A4 + D_800A18A8) * D_800A18AC;
    lifetime = randomU32();
    motion.seed = randomU32();
    func_15102B38((s32)arg0, D8H_D_800A180C[variant][arg1], (s32)D8H_D_800A168C[variant][arg2][arg1],
                  (s32)D8H_D_800A174C[variant][arg2][arg1], motion.values, lifetime % 6 + 8, 255,
                  randomUnitFloat() * D_800A18B0 + D_800A18B4, (s32)position, 255, 0, -1, arg3, arg4);
}
