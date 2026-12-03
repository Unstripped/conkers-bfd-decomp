// func_1516D738 (src/game/game_19A8B0.c): stage 6: full=4 text=4 reloc=0 shape=0 (180/180 lines; frame, callee-saved, schedule exact; only blue's colour web lbu/compare/store/andi in t0 vs target a3). D8BL (base f6e652df): LEVER applied: spriteDrawWorld declared with its definition's 2 params (game_C2350.c). Derived: the target ring excludes t0 because uopt colours the pad1A[1] value (a named local `x = arg1->pad1A[1]; ... x << 8`, assigned AFTER the resource store) into t0; a single-block local gets v1 (full=81 shape=2: everything else exact), so v1 must be held by a higher-priority candidate interfering with it. A local reused for the later colour value (the draft: `blue`) gives t0 because its union live range interferes with the env-block command temp (v1) and has a0-a3 forbidden by the first call's argument setup; but the same union forbids a3 for the colour web (target a3), so the original lut variable is NOT blue. Other v1 holders tried: s32/u8 texture-index local `tex = arg1->pad1A[0]` (lut t0, shape 0, but tex visible as lbu v1 instead of ring t6, full=93); dead `if (resource) {}` (resource coloured v1 across the call, reload in v1); resource as s32 / (s32)resource arg / assignment inside the argument / pointer-typed effectGfxSetTexture prototype (value then prefers a1 and lut takes v0); reuse of green/red/mode (8/12/11), arg2 (65). Permuter 600 s -j2 from the lut form: best = reuse of a colour variable (same rule). Next: find an invisible bb0 v1 holder (resource bb0 piece coloured while its post-call piece stays in memory).
void *spriteDrawWorld(void *, Game19A8B0Sprite *);

typedef struct D8BLSpriteBox {
    Game19A8B0Sprite s;
    void *output;
} D8BLSpriteBox;

Game19A8B0Command *func_1516D738(Game19A8B0Command *gdl, Game19A8B0Motion *arg1, s32 arg2) {
    D8BLSpriteBox sprite;
    s32 x80;
    Game19A8B0Resource *resource;
    s32 sync;
    s32 e;
    s32 f;
    s16 mode;
    s16 red;
    u8 green;
    u8 blue;
    s32 g;
    s32 h;
    s32 renderFlags;

    sync = 0;
    D_800D2DAB = 0;
    resource = effectTextureResources[arg1->pad1A[0]];
    blue = arg1->pad1A[1];
    gdl = (Game19A8B0Command *)effectGfxSetTexture((s32)gdl, (s32)effectTextureResources[arg1->pad1A[0]], blue << 8,
        2, 0x100, 0x100, 0, 6, (s32)&sprite.s, (u8 *)&sync, 3);
    mode = resource->type == 5 ? 2 : 1;
    if (mode != effectCachedTextureMode) {
        if (sync == 0) {
            { Game19A8B0Command *command = gdl++; command->word0 = _SHIFTL(0xE7, 24, 8); command->word1 = 0; };
            sync = 1;
        }
        effectCachedTextureMode = mode;
        if (mode == 1) {
            renderFlags = 0;
            { Game19A8B0Command *command = gdl++; command->word0 = 0xFC30B261; command->word1 = 0x5566FF7F; };
        } else {
            renderFlags = 0x100000;
            { Game19A8B0Command *command = gdl++; command->word0 = 0xFC30B5FF; command->word1 = 0x5FFEFE38; };
        }
    }
    gdl = effectGfxSetOtherMode(gdl, renderFlags | textureLutMode | 0x2000 | 0xC00, 0x5049DC, (u8 *)&sync);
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
    if (effectCachedEnvRed != red || effectCachedEnvGreen != green || effectCachedEnvBlue != blue) {
        effectCachedEnvRed = red;
        effectCachedEnvGreen = green;
        effectCachedEnvBlue = blue;
        if (sync == 0) {
            { Game19A8B0Command *command = gdl++; command->word0 = _SHIFTL(0xE7, 24, 8); command->word1 = 0; };
        }
        { Game19A8B0Command *command = gdl++; command->word0 = 0xFB000000; command->word1 = _SHIFTL(red, 24, 8) | _SHIFTL(green, 16, 8) | _SHIFTL(blue, 8, 8) | _SHIFTL(0, 0, 8); };
    }
    return spriteDrawWorld(gdl, &sprite.s);
}
