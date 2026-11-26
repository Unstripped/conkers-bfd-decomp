// func_1516D738 (src/game/game_19A8B0.c): stage 4: full=105 text=99 reloc=6 shape=10; frame 0x98 + callee-saved {s0,ra} and every stack offset match (sprite 0x84, resource 0x7C, sync 0x78, renderFlags 0x5C). Remaining: $tN ring offset by 2 from the first func_15142E24 call (target evaluates arg2's lbu 0x1B(s0) after the two 0x100 constants: t8/t9 then t0; C evaluates it first), cascading through the function; &D_800DD1C8 CSE in v1 vs t0. Found: resource must be assigned AND the call must repeat D_8008CA4C[arg1->pad1A[0]] (memory-homed resource, sw right after the lw); arg2 needs (x & 0xFF) << 8 and the FBC arg renderFlags | D_800D2C9C | 0x2000 | 0xC00 to avoid lbu-into-a2 + move; 4-arg func_15095760 call gives red/green/blue in a1-a3. Layout steers (FAKE): x80/e/f/g/h pads + S19A8B0SpriteBox output word. Permuter (900s, 941->570) only hint: short red.
typedef struct S19A8B0SpriteBox {
    Game19A8B0Sprite s;
    void *output;
} S19A8B0SpriteBox;

Game19A8B0Command *func_1516D738(Game19A8B0Command *gdl, Game19A8B0Motion *arg1, s32 arg2) {
    S19A8B0SpriteBox sprite;
    s32 x80;
    Game19A8B0Resource *resource;
    s32 sync;
    s32 e;
    s32 f;
    s16 mode;
    u8 red;
    u8 green;
    u8 blue;
    s32 g;
    s32 h;
    s32 renderFlags;

    sync = 0;
    D_800D2DAB = 0;
    resource = D_8008CA4C[arg1->pad1A[0]];
    gdl = (Game19A8B0Command *)func_15142E24((s32)gdl, (s32)D_8008CA4C[arg1->pad1A[0]], (arg1->pad1A[1] & 0xFF) << 8,
        2, 0x100, 0x100, 0, 6, (s32)&sprite.s, (u8 *)&sync, 3);
    mode = resource->type == 5 ? 2 : 1;
    if (mode != D_800DD1BC) {
        if (sync == 0) {
            { Game19A8B0Command *command = gdl++; command->word0 = _SHIFTL(0xE7, 24, 8); command->word1 = 0; };
            sync = 1;
        }
        D_800DD1BC = mode;
        if (mode == 1) {
            renderFlags = 0;
            { Game19A8B0Command *command = gdl++; command->word0 = 0xFC30B261; command->word1 = 0x5566FF7F; };
        } else {
            renderFlags = 0x100000;
            { Game19A8B0Command *command = gdl++; command->word0 = 0xFC30B5FF; command->word1 = 0x5FFEFE38; };
        }
    }
    gdl = func_15142FBC(gdl, renderFlags | D_800D2C9C | 0x2000 | 0xC00, 0x5049DC, (u8 *)&sync);
    sprite.s.x = arg1->x;
    sprite.s.y = arg1->y;
    sprite.s.z = arg1->z;
    sprite.s.scaleX = arg1->scaleX;
    sprite.s.scaleY = arg1->scaleY;
    sprite.s.alpha = arg1->alpha;
    sprite.s.flags = 0;
    D_800D2DA8 = arg1->pad1A[2];
    D_800D2DA9 = arg1->pad1A[3];
    D_800D2DAA = arg1->pad1A[4];
    red = arg1->pad20[0];
    green = arg1->pad20[1];
    blue = arg1->pad20[2];
    if (red != D_800DD1C8 || green != D_800DD1CA || blue != D_800DD1CC) {
        D_800DD1C8 = red;
        D_800DD1CA = green;
        D_800DD1CC = blue;
        if (sync == 0) {
            { Game19A8B0Command *command = gdl++; command->word0 = _SHIFTL(0xE7, 24, 8); command->word1 = 0; };
        }
        { Game19A8B0Command *command = gdl++; command->word0 = 0xFB000000; command->word1 = _SHIFTL(red, 24, 8) | _SHIFTL(green, 16, 8) | _SHIFTL(blue, 8, 8) | _SHIFTL(0, 0, 8); };
    }
    return func_15095760(gdl, &sprite.s, green, blue);
}
