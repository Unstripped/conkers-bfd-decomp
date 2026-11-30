// func_1502C408 (src/game/game_58F80.c): stage 3: full=74 text=79 reloc=0 shape=67; frame 0x88 vs 0x80 (target homes: sprite 0x6C, width 0x68, height 0x64, s32 @0x60 (texture?), narrow @0x5F, s16 angle 0x5C, alpha 0x58, 4 words 0x48-0x54, actor 0x44, scale 0x40, two block g's 0x38/0x3C; mdebug.py confirms this declaration order reproduces those homes). Target keeps actor/scale/alpha/width/height in t0-t4 with save before and reload after EACH call: a block boundary right after texture=func_1502C3BC() (FAKE if(1){}) reproduces it (Q0877/Q1305/Q0561); without it uopt splits them to stack temps (+2 words). Remaining: scale loaded into v1 then copied to t1 (ilod CSE + variable), texture move t5,v0 (no andi: texture s32?), first two g pointers v1/a0 (mine v0/v1), natural source of the label unknown. D4G.
void *func_1502C408(void *arg0, s32 arg1) {
    Game58F80Sprite sprite;
    s32 width;
    s32 height;
    s32 unused60;
    u8 texture;
    s16 angle;
    s32 alpha;
    s32 unused54;
    s32 unused50;
    s32 unused4C;
    s32 unused48;
    u8 *actor;
    s32 scale;

    if (gamePaused != 0) {
        return arg0;
    }
    actor = &actors + arg1 * 0x32C;
    alpha = actor[7];
    scale = actor[0x122];
    angle = *(s16 *)(actor + 0x60);
    if (alpha == 0) {
        return arg0;
    }
    height = scale * 19;
    width = height;
    if (*(s32 *)actor == 3) {
        height = scale * 15;
        width = height;
    }
    texture = func_1502C3BC(arg1);
    if (1) {} // FAKE: uopt block boundary after call1 (eager caller-save reload/save around both calls, texture coloured t5)
    {
        Game58F80Command *g = arg0;
        arg0 = g + 1;
        g->first = 0xDE000000;
        g->second = (u32)D_800873D0;
    }
    {
        Game58F80Command *g = arg0;
        arg0 = g + 1;
        g->first = 0xE7000000;
        g->second = 0;
    }
    arg0 = (void *)func_15094F70(arg0, D_8008CA4C[texture], angle, &sprite, 0, 0, 0, 2, 3);
    sprite.mode = 0;
    sprite.alpha = alpha;
    sprite.width = width;
    sprite.height = height;
    sprite.x = (s32)*(f32 *)(actor + 0x14);
    sprite.z = (s32)*(f32 *)(actor + 0x1C);
    sprite.y = (s32)(*(f32 *)(actor + 0x18) + (f32)(scale / 2));
    arg0 = func_15095760(arg0, &sprite.x);
    ((Game58F80Command *)arg0)->first = 0xDE000000;
    ((Game58F80Command *)arg0)->second = (u32)D_80087408;
    return (Game58F80Command *)arg0 + 1;
}
