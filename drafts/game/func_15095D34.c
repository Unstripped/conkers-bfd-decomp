// func_15095D34 (src/game/game_C2350.c): stage 3: full=308 text=298 reloc=4 shape=128 (frame 0x98 vs 0x88, 6816 vs 6864 bytes); D2B4: spill-temp model: no named xh/yh/flags (repeat (s16)(px*4), py*4, sprite->flags exprs), 32 int literal multiplier (separate f-const), block-scoped arm temps; open: ys/flags memory residency, arm if/else with unfilled blez+nop+b shape
extern u8 D_800BE9A0;
extern u8 D_800D2DA8;
extern u8 D_800D2DA9;
extern u8 D_800D2DAA;
extern s8 D_800D2DAB;

typedef struct D2B4Sprite {
    u8 pad0[0xA];
    u8 alpha;
    u8 speed;
    u8 scroll;
    u8 flags;
    u8 padE[2];
    GameC2350Output *tex;
} D2B4Sprite;

#define D2B4_SPRITE ((D2B4Sprite *)arg1)
s32 func_15095D34(s32 arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4) {
    f32 x;
    f32 y;
    f32 w;
    f32 h;
    f32 zoom;
    s32 sw;
    s32 sh;
    s32 px;
    s32 py;
    s32 dsdx;
    s32 dsdy;
    s32 sdx;
    s32 sdy;
    s32 top;
    s32 s;
    s32 t;
    s32 num;
    s32 ox;
    s32 oy;
    s16 ys;
    s32 prod;
    s32 cur;
    GameC2350Command *dl;
    GameC2350Output *tex;

    sw = (s32)D_800D2C70;
    sh = (s32)D_800D2C74;
    x = D_800D2C78;
    y = D_800D2C7C;
    zoom = D_800D2C80;
    if (arg3 != 0) {
        D_800D2C84 -= (2.0f * D_800D2C70) / D_800D2C80;
        D_800D2C88 -= (2.0f * D_800D2C74) / D_800D2C80;
        x += D_800D2C70 / D_800D2C80;
        y += D_800D2C74 / D_800D2C80;
    }
    w = D_800D2C84;
    num = (s32)zoom << 10;
    h = D_800D2C88;
    if (w < 2.0f) {
        w = 2.0f;
    }
    dsdx = num / sw;
    dsdy = num / sh;
    sdx = dsdx;
    sdy = dsdy;
    if (*(u8 *)&D_800D2DAB == 0) {
        dl = (GameC2350Command *)arg0;
        arg0 += 8;
        dl->w0 = 0xFA000100;
        dl->w1 = (D_800D2DA8 << 24) | (D_800D2DA9 << 16) | (D_800D2DAA << 8) | D2B4_SPRITE->alpha;
    }
    px = (s32)x;
    py = (s32)y;
    s = (s32)(((32.0f - ((x - (f32)px) * 32)) * zoom) / (f32)sw) + arg2 + 0x2000;
    top = (s32)(((32.0f - ((y - (f32)py) * 32)) * zoom) / (f32)sh);
    t = top + arg3 + 0x2000;
    if (D2B4_SPRITE->flags != 0) {
        if (D2B4_SPRITE->flags & 1) {
            sdx = -dsdx & 0xFFFF;
            s = (D2B4_SPRITE->tex->field_4 + 0xFF) << 5;
        }
        if (D2B4_SPRITE->flags & 2) {
            sdy = -dsdy & 0xFFFF;
            t = ((D2B4_SPRITE->tex->field_6 + 0xFF) << 5) - top;
        }
    }
    dl = (GameC2350Command *)arg0;
    {
        GameC2350Command *c = dl++;

        if ((s16)(((s32)(((f32)arg4 + w) - 1.0f) + px) * 4) > 0) {
            ox = (s16)(((s32)(((f32)arg4 + w) - 1.0f) + px) * 4);
        } else {
            ox = 0;
        }
        if ((s16)(((s32)(h - 1.0f) + py) * 4) > 0) {
            oy = (s16)(((s32)(h - 1.0f) + py) * 4);
        } else {
            oy = 0;
        }
        c->w0 = (oy & 0xFFF) | 0xE4000000 | ((ox & 0xFFF) << 12);
        if ((s16)(px * 4) > 0) {
            ox = (s16)(px * 4);
        } else {
            ox = 0;
        }
        ys = py * 4;
        if (ys > 0) {
            oy = ys;
        } else {
            oy = 0;
        }
        c->w1 = (oy & 0xFFF) | ((ox & 0xFFF) << 12);
    }
    {
        GameC2350Command *c = dl++;

        c->w0 = 0xE1000000;
        ox = 0;
        if ((s16)(px * 4) < 0) {
            if ((s16)sdx < 0) {
                s32 t0 = ((s16)(px * 4) * (s16)sdx) >> 7;

                if (t0 > 0) {
                    ox = t0;
                } else {
                    ox = 0;
                }
            } else {
                s32 t1;
                s32 t2 = 0;

                t1 = ((s16)(px * 4) * (s16)sdx) >> 7;
                if (t1 < 0) {
                    t2 = t1;
                }
                ox = t2;
            }
        }
        oy = 0;
        if (py * 4 < 0) {
            if ((s16)sdy < 0) {
                s32 t3 = 0;
                s32 t4 = (ys * (s16)sdy) >> 7;

                if (t4 > 0) {
                    t3 = t4;
                }
                oy = t3;
            } else {
                s32 t5 = 0;
                s32 t6 = (ys * (s16)sdy) >> 7;

                if (t6 < 0) {
                    t5 = t6;
                }
                oy = t5;
            }
        }
        c->w1 = ((t - oy) & 0xFFFF) | ((s - ox) << 16);
    }
    {
        GameC2350Command *c = dl++;

        c->w0 = 0xF1000000;
        c->w1 = (sdx << 16) | (sdy & 0xFFFF);
    }
    tex = D2B4_SPRITE->tex;
    if (tex->field_A != 0) {
        prod = D2B4_SPRITE->speed * D_800BE9A0;
        if (tex->field_A & 0x80) {
            cur = D2B4_SPRITE->scroll;
            if (cur & 0x80) {
                D2B4_SPRITE->scroll = cur - prod;
                cur = D2B4_SPRITE->scroll;
                if (!(cur & 0x80)) {
                    D2B4_SPRITE->scroll = (cur + prod) & 0x7F;
                }
            } else {
                D2B4_SPRITE->scroll = cur + prod;
                cur = D2B4_SPRITE->scroll;
                if (cur >= (tex->field_A & 0x7F) * 8) {
                    D2B4_SPRITE->scroll = (cur - prod) | 0x80;
                }
            }
        } else {
            D2B4_SPRITE->scroll = D2B4_SPRITE->scroll + prod;
            cur = D2B4_SPRITE->scroll;
            if (cur >= tex->field_A * 8) {
                D2B4_SPRITE->scroll = cur - tex->field_A * 8;
            }
        }
    }
    return (s32)dl;
}
