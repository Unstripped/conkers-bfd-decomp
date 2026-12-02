// func_151A6068 (src/game/game_1D3420.c): stage 6: full=12 text=12 reloc=0 shape=2; D7K first pass. Frame 0xD8 and all local offsets match (u8 narrow params, 16-byte light record, phase = randomU32() & 0xFF burns the ring temp, elapsed/enabled stored right after brightness). Remaining: target spills result+0x110 to a temp at sp+0x40, ours spills the named payload to its home 0x44, which shifts $t5-$t7 in the arg2 block. Derived rule: with no payload variable uopt folds ((u8*)result+0x110)->light into result+0x120 and keeps result live (home 0xD4); a named payload defined before the if keeps a home, a payload defined inside the if is copy-propagated but its temp lands 3 words down (frame 0xE0). Next: find a payload definition that is copy-propagated and spills directly below position (Q1771/Q2048 spill-slot rule); permuter 600s best was the payload-before-if form
typedef struct Game1D3420Spawn {
    u8 kind, subtype;
    s16 flags, life;
    u8 reserved6[2];
    s32 frame, rate;
    u8 colors[4];
    f32 radius, height;
    f32 position[3], angles[3], scale[3];
    s32 options;
    u8 alpha, color, mode46, mode47;
    s32 control;
    u8 unused50, inactive51[7];
} Game1D3420Spawn;

typedef struct Game1D3420Extension {
    void *owner;
    f32 angle, velocity, scale;
    s32 light;
    u8 phase, step, brightness, enabled;
    f32 elapsed;
} Game1D3420Extension;

typedef struct Game1D3420Light {
    u8 flags, callback;
    s16 life;
    u8 kind;
    u8 pad5[11]; /* 16-byte record: puts position[3] at sp+0x48 */
} Game1D3420Light;

void *func_1513D2F0(s32, s32, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);
void *func_10022EC0(void *, const void *, u32);
s32 func_1516284C(u8 *, s32 *, s32, s32, s32, u8, u8, s32, u8, u8, s32);
f32 randomUnitFloat(void);
extern u8 defaultVertexColors[], D_1000EF40[];
extern f32 D_800A8D98, D_800A8D9C;

void func_151A6068(void *arg0, s32 arg1, u8 arg2, u8 arg3, u8 arg4, s32 arg5) {
    void *result;
    Game1D3420Spawn spawn;
    Game1D3420Extension extension;
    Game1D3420Light light;
    s32 position[3];
    Game1D3420Extension *payload;

    extension.owner = arg0;
    extension.angle = 0.0f;
    extension.velocity = randomUnitFloat() * 80.0f + -380.0f;
    extension.scale = randomUnitFloat() * D_800A8D98 + D_800A8D9C;
    extension.light = 0;
    extension.phase = randomU32() & 0xFF;
    extension.step = (randomU32() & 3) + 4;
    extension.brightness = 255;
    extension.elapsed = 0.0f;
    extension.enabled = arg3;
    spawn.kind = 0x6B;
    spawn.subtype = 10;
    spawn.flags = 0x4C03;
    spawn.life = 240;
    spawn.frame = 0;
    spawn.rate = 0;
    spawn.colors[0] = 255;
    spawn.colors[1] = 255;
    spawn.colors[2] = 255;
    spawn.colors[3] = 255;
    spawn.radius = ((s16 *)arg0)[3];
    spawn.height = ((s16 *)arg0)[4];
    spawn.position[0] = ((s16 *)arg0)[0];
    spawn.position[1] = ((s16 *)arg0)[1];
    spawn.position[2] = ((s16 *)arg0)[2];
    spawn.angles[0] = 0.0f;
    spawn.angles[1] = 0.0f;
    spawn.angles[2] = 0.0f;
    spawn.scale[0] = 1.0f;
    spawn.scale[1] = 1.0f;
    spawn.scale[2] = 1.0f;
    spawn.options = 0x01EC0009;
    spawn.alpha = 255;
    spawn.color = 255;
    spawn.mode46 = 0;
    spawn.mode47 = 0;
    spawn.control = arg1;
    spawn.unused50 = 255;
    result = func_1513D2F0((s32)&spawn, (s32)defaultVertexColors, 0, 0x28, 0, 0x20, 0, 0, 0, 0x1C, arg4, arg5);
    payload = (Game1D3420Extension *)((u8 *)result + 0x110);
    if (result != NULL) {
        func_10022EC0(payload, &extension, 0x1C);
        if (arg2 != 0) {
            position[0] = ((s16 *)arg0)[0];
            position[1] = ((s16 *)arg0)[1] + (((s16 *)arg0)[4] >> 1);
            position[2] = ((s16 *)arg0)[2];
            light.flags = 2;
            light.callback = 2;
            light.life = 300;
            light.kind = 6;
            payload->light = func_1516284C(&light.flags, position, 255, 0x79, 0, 255, 0, 0, 14, arg4, arg5);
        }
    }
    if (arg2 != 0) {
        func_1000FA64(0x1AA, ((s16 *)arg0)[0], ((s16 *)arg0)[1], ((s16 *)arg0)[2], 0x4000, 1000, 750, D_1000EF40,
                      arg0, 0, 8, randomU32() & 0x300);
    }
}
